#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d9.h>
#include "GameProcessMovies.h"
#include "GameApplicationFrame.h"
#include "LrcLog.h"
#include "drv/drvdx9/RecoveredDx9TextureInternal.h"
#include <algorithm>
#include <array>
#include <cstring>
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
namespace dx = dagor_native::dx9;
GameProcessMovies* activeMovies = nullptr;
struct VideoVertex { float x, y, z, rhw; DWORD color; float u, v; };
struct MovieResetClient : dx::DeviceResetClient { GameProcessMovies* owner; };
void __fastcall beforeReset(dx::DeviceResetClient* c, void*) { static_cast<MovieResetClient*>(c)->owner->BeforeReset(); }
void __fastcall afterReset(dx::DeviceResetClient* c, void*) { static_cast<MovieResetClient*>(c)->owner->AfterReset(); }
const dx::DeviceResetClientMethods resetMethods{
    reinterpret_cast<decltype(dx::DeviceResetClientMethods::BeforeReset)>(&beforeReset),
    reinterpret_cast<decltype(dx::DeviceResetClientMethods::AfterReset)>(&afterReset)};

std::array<std::uint32_t, 8> keyboardSnapshot(GameProcessInput& input) {
    return input.Keyboard().state.keys;
}
bool keysReleased(const std::array<std::uint32_t, 8>& before,
    const std::array<std::uint32_t, 8>& after) {
    for (std::size_t n = 0; n < before.size(); ++n)
        if (before[n] & ~after[n]) return true;
    return false;
}
bool anyKey(const std::array<std::uint32_t, 8>& keys) {
    for (auto value : keys) if (value) return true;
    return false;
}
struct MovieLifetime {
    NativeOggVideo* movie = nullptr;
    const GameAudioImports* audio = nullptr;
    NativeAudioSound* sound = nullptr;
    NativePreferenceChannel* channel = nullptr;
    ~MovieLifetime() {
        if (channel && audio) audio->stopChannel(channel);
        if (sound && audio) audio->releaseSound(sound);
        if (movie) movie->methods->release(movie);
    }
};
}

struct GameProcessMovies::State final : resources::ManagedTextureServices {
    GameProcessFoundation& foundation;
    GameProcessInput& input;
    GameProcessVideo& video;
    ScoreNativeTable<NativeOggVideo*> players{};
    ScoreNativeTable<float> weights{};
    std::int32_t textureSerial = 0;
    std::uint32_t tablesInitialized = 0;
    std::array<std::int32_t, 256> blue{}, greenU{}, greenV{}, red{}, luminance{};
    resources::ManagedTextureFactory* normalFactory = nullptr;
    resources::ManagedTextureFactory* embmFactory = nullptr;
    void* nameContext = nullptr;
    const char* (*nameResolver)(void*, std::uint32_t) = nullptr;
    resources::ManagedTextureManager textures;
    GameVideoClockServices clock;
    GameOggVideoServices ogg;
    MovieResetClient reset;
    const GameAudioImports* audio = nullptr;
    NativeAudioSystem** audioSystem = nullptr;
    std::uint32_t* soundMode = nullptr;
    bool initialized = false;
    HRESULT drawError = S_OK;

    State(GameProcessFoundation& f, GameProcessInput& i, GameProcessVideo& v, GameProcessMovies& owner)
        : foundation(f), input(i), video(v), textures(*this),
          clock({v.CyclesPerMicrosecond(), v.ClockInitialized(), f.AnimationRandom()}),
          ogg({players, weights, textureSerial, tablesInitialized, blue, greenU, greenV, red, luminance},
              f.Bridge(), clock, v.Driver().current, textures), reset{{&resetMethods}, &owner} {
        ogg.frameTextureContext = this;
        ogg.createFrameTexture = [](void* context, std::int32_t width, std::int32_t height,
            std::uint32_t flags, std::int32_t levels) {
            return static_cast<State*>(context)->CreateFrameTexture(width, height, flags, levels);
        };
        ogg.failClosedOnLoadError = true;
    }
    resources::ManagedTextureFactory* DefaultFactory() override {
        if (!normalFactory) throw std::logic_error("GUI image texture factory must be composed");
        return normalFactory;
    }
    resources::ManagedTextureFactory* EmbmFactory() override {
        if (!embmFactory) throw std::logic_error("EMBM texture factory must be composed");
        return embmFactory;
    }
    const char* TextureName(std::uint32_t token) override {
        if (!nameResolver) throw std::logic_error("Texture token name map must be composed");
        return nameResolver(nameContext, token);
    }
    IDirect3DDevice9* Device() const {
        auto* driver = video.Driver().current;
        return driver ? reinterpret_cast<IDirect3DDevice9*>(dx::Methods(*driver).GetDriverDevice(driver)) : nullptr;
    }
    bool RestoreFrameTexture(dx::Texture2DRecord& texture) {
        auto* device = Device();
        if (!device) return false;
        IDirect3DTexture9* resource = nullptr;
        const auto result = device->CreateTexture(texture.width, texture.height, 1,
            D3DUSAGE_DYNAMIC, D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &resource, nullptr);
        if (FAILED(result)) {
            LrcLog("[MOVIE] Frame texture allocation failed: 0x%08X\n", static_cast<unsigned>(result));
            return false;
        }
        texture.texture = reinterpret_cast<dx::Texture9*>(resource);
        texture.sampler.resource = reinterpret_cast<dx::BaseTexture9*>(resource);
        return true;
    }
    dx::Texture2DRecord* CreateFrameTexture(std::int32_t width, std::int32_t height,
        std::uint32_t flags, std::int32_t levels) {
        if (width <= 0 || height <= 0 || width > 65535 || height > 65535 || levels != 1) return nullptr;
        auto& objects = *video.Dispatch().Resources().textures;
        auto* texture = static_cast<dx::Texture2DRecord*>(
            objects.objectAllocator.allocate(objects.objectAllocator.context, sizeof(dx::Texture2DRecord)));
        if (!texture) return nullptr;
        std::memset(texture, 0, sizeof(*texture));
        auto* driver = video.Driver().current;
        dx::texture_detail::InitializeTexture2D(*texture, objects,
            driver ? reinterpret_cast<void*>(driver->field4) : nullptr, flags);
        texture->width = static_cast<std::uint16_t>(width);
        texture->height = static_cast<std::uint16_t>(height);
        texture->sampler.format = D3DFMT_A8R8G8B8;
        texture->sampler.mipCount = 1;
        if (!RestoreFrameTexture(*texture)) {
            objects.objectAllocator.release(objects.objectAllocator.context, texture);
            return nullptr;
        }
        const auto index = dx::texture_detail::RegisterTexture(objects, &texture->sampler);
        if (index < 0) {
            reinterpret_cast<IDirect3DTexture9*>(texture->texture)->Release();
            objects.objectAllocator.release(objects.objectAllocator.context, texture);
            return nullptr;
        }
        texture->sampler.registryIndex = index;
        return texture;
    }
    bool Pump() {
        PumpGameWindowMessages();
        auto& window = GameApplicationFrameServices::Required().window.state;
        input.PumpAcquisitions(window.active != 0);
        return window.closing == 0;
    }
    void ReportDraw(HRESULT error) {
        if (error != drawError)
            LrcLog("[MOVIE] Draw failed: 0x%08X\n", static_cast<unsigned>(error));
        drawError = error;
    }
};

GameProcessMovies::GameProcessMovies(GameProcessFoundation& f, GameProcessInput& i, GameProcessVideo& v)
    : state_(std::make_unique<State>(f, i, v, *this)) {}
GameProcessMovies::~GameProcessMovies() {
    Shutdown();
    if (activeMovies == this) activeMovies = nullptr;
}
void GameProcessMovies::Activate() {
    if (activeMovies && activeMovies != this) throw std::logic_error("The process movie owner is already active");
    if (!state_->initialized) {
        auto* allocator = state_->foundation.Bridge().RequiredScoreAllocator();
        state_->players.initialize(allocator);
        state_->weights.initialize(allocator);
        state_->initialized = true;
    }
    state_->clock.Activate();
    state_->ogg.Activate();
    activeMovies = this;
}
void GameProcessMovies::Shutdown() {
    auto& state = *state_;
    if (!state.initialized) return;
    while (state.players.count > 0) state.players.entries[state.players.count - 1]->methods->release(
        state.players.entries[state.players.count - 1]);
    state.weights.release();
    state.players.release();
    for (const auto& record : state.textures.Records()) if (record) {
        for (const auto& variant : record->variants) if (variant.references && variant.texture)
            LrcLog("[TEXTURE_BORROW] id=%d variant=%d refs=%u raw=%08X name=%s\n",
                record->id, variant.variant, variant.references,
                static_cast<unsigned>(variant.texture), record->name.c_str());
    }
    state.textures.Clear();
    state.ogg.Deactivate();
    state.clock.Deactivate();
    state.initialized = false;
    if (activeMovies == this) activeMovies = nullptr;
}
GameProcessMovies& GameProcessMovies::Required() {
    if (!activeMovies) throw std::logic_error("The process movie owner must be composed");
    return *activeMovies;
}
GameOggVideoServices& GameProcessMovies::Ogg() noexcept { return state_->ogg; }
resources::ManagedTextureManager& GameProcessMovies::Textures() noexcept { return state_->textures; }
dx::Texture2DRecord* GameProcessMovies::CreateTexture(std::int32_t width,
    std::int32_t height, std::uint32_t flags) { return state_->CreateFrameTexture(width,height,flags,1); }
bool GameProcessMovies::RestoreTexture(dx::Texture2DRecord& texture) { return state_->RestoreFrameTexture(texture); }
void GameProcessMovies::SetTextureFactories(resources::ManagedTextureFactory* normal,
    resources::ManagedTextureFactory* embm) noexcept {
    state_->normalFactory = normal;
    state_->embmFactory = embm;
}
void GameProcessMovies::SetEmbmTextureFactory(resources::ManagedTextureFactory* embm) noexcept {
    state_->embmFactory = embm;
}
void GameProcessMovies::SetTextureNameResolver(void* context,
    const char* (*resolver)(void*, std::uint32_t)) noexcept {
    state_->nameContext = context;
    state_->nameResolver = resolver;
}
void GameProcessMovies::SetAudio(GameAudioState audio, const GameAudioImports& imports) {
    state_->audio = &imports;
    state_->audioSystem = &audio.system;
    state_->soundMode = &audio.soundCreationMode;
}

bool GameProcessMovies::DrawFrame(dx::Texture2DRecord* texture, float x, float y,
    float width, float height, float uMax, float vMax) {
    auto& state = *state_;
    auto* device = state.Device();
    if (!device || !texture || !texture->texture || width <= 0 || height <= 0) return false;
    IDirect3DStateBlock9* saved = nullptr;
    auto result = device->CreateStateBlock(D3DSBT_ALL, &saved);
    if (FAILED(result)) { state.ReportDraw(result); return false; }
    result = saved->Capture();
    if (FAILED(result)) { saved->Release(); state.ReportDraw(result); return false; }
    const VideoVertex quad[]{{x - .5f, y - .5f, 0, 1, 0xffffffff, 0, 0},
        {x + width - .5f, y - .5f, 0, 1, 0xffffffff, uMax, 0},
        {x - .5f, y + height - .5f, 0, 1, 0xffffffff, 0, vMax},
        {x + width - .5f, y + height - .5f, 0, 1, 0xffffffff, uMax, vMax}};
    auto set = [&result](HRESULT next) { if (FAILED(next) && SUCCEEDED(result)) result = next; };
    set(device->SetVertexShader(nullptr)); set(device->SetPixelShader(nullptr));
    set(device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1));
    set(device->SetRenderState(D3DRS_ZENABLE, FALSE)); set(device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE));
    set(device->SetRenderState(D3DRS_LIGHTING, FALSE)); set(device->SetRenderState(D3DRS_FOGENABLE, FALSE));
    set(device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE));
    set(device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE)); set(device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE));
    set(device->SetRenderState(D3DRS_COLORWRITEENABLE, 15)); set(device->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE));
    set(device->SetTexture(0, reinterpret_cast<IDirect3DTexture9*>(texture->texture)));
    set(device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1));
    set(device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_TEXTURE));
    set(device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1));
    set(device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_TEXTURE));
    set(device->SetTextureStageState(0, D3DTSS_TEXCOORDINDEX, 0));
    set(device->SetTextureStageState(0, D3DTSS_TEXTURETRANSFORMFLAGS, D3DTTFF_DISABLE));
    set(device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE));
    set(device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE));
    set(device->SetSamplerState(0, D3DSAMP_ADDRESSU, D3DTADDRESS_CLAMP));
    set(device->SetSamplerState(0, D3DSAMP_ADDRESSV, D3DTADDRESS_CLAMP));
    set(device->SetSamplerState(0, D3DSAMP_MINFILTER, D3DTEXF_LINEAR));
    set(device->SetSamplerState(0, D3DSAMP_MAGFILTER, D3DTEXF_LINEAR));
    set(device->SetSamplerState(0, D3DSAMP_MIPFILTER, D3DTEXF_NONE));
    set(device->SetSamplerState(0, D3DSAMP_SRGBTEXTURE, FALSE));
    if (SUCCEEDED(result)) result = device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, quad, sizeof(VideoVertex));
    const auto restored = saved->Apply();
    saved->Release();
    if (SUCCEEDED(result)) result = restored;
    state.ReportDraw(result);
    return SUCCEEDED(result);
}

bool GameProcessMovies::PlayMovie(const char* filename) {
    auto& state = *state_;
    if (!state.initialized) throw std::logic_error("Activate movies before playback");
    if (!state.Pump()) return false;
    auto previousKeys = keyboardSnapshot(state.input);
    MovieLifetime lifetime;
    lifetime.movie = CreateGameOggVideo(filename);
    if (!lifetime.movie) throw std::runtime_error(std::string("Cannot open original movie: ") + (filename ? filename : "<null>"));
    auto& movie = *lifetime.movie;
    movie.methods->setAutoRewind(&movie, 0);
    movie.methods->start(&movie, 10); // original movie.cpp00438e04
    LrcLog("[MOVIE] Begin: %s (%dx%d)\n", filename, movie.width, movie.height);
    lifetime.audio = state.audio;
    if (state.audio && state.audioSystem && *state.audioSystem) {
        std::string audioFilename(filename);
        const auto extension = audioFilename.find_last_of('.');
        if (extension != std::string::npos) audioFilename.resize(extension);
        audioFilename += ".audio.ogg";
        auto result = state.audio->createSound(*state.audioSystem, audioFilename.c_str(),
            (state.soundMode ? *state.soundMode : 0) | 0x4008u, nullptr, &lifetime.sound);
        if (result == 0) result = state.audio->playSound(*state.audioSystem, -1, lifetime.sound, false, &lifetime.channel);
        if (result == 0 && lifetime.channel) result = state.audio->setChannelPaused(lifetime.channel, false);
        if (result != 0) LrcLog("[MOVIE] Audio: %s (%s)\n", audioFilename.c_str(), GameAudioErrorString(result));
    }
    bool audioPositioned = false, skipped = false;
    while (!movie.methods->isFinished(&movie)) {
        if (!state.Pump()) return false;
        if (!state.video.Driver().current)
            throw std::runtime_error("Original movie playback lost its DirectX driver");
        CheckGameVideoDevice();
        auto* driver = state.video.Driver().current;
        auto* device = state.Device();
        if (!driver || !device)
            throw std::runtime_error("Original movie playback lost its DirectX device");
        if (FAILED(device->TestCooperativeLevel())) {
            //A lost device cannot lock DEFAULT-pool frames. Keep close/skip
            //responsive while the existing recovery owner waits for a reset.
            const auto currentKeys=keyboardSnapshot(state.input);
            skipped=keysReleased(previousKeys,currentKeys);
            previousKeys=currentKeys;
            if (skipped) break;
            MsgWaitForMultipleObjectsEx(0,nullptr,5,QS_ALLINPUT,MWMO_ALERTABLE);
            continue;
        }
        const auto& methods = dx::Methods(*driver);
        methods.RestoreBackbuffer(driver);
        // Preserve native decoding and frame skipping while allowing close and
        // focus messages between bounded portions of the original 1s budget.
        movie.methods->advance(&movie, 8000);
        if (!audioPositioned && lifetime.channel) {
            const auto result=state.audio->setChannelPosition(lifetime.channel,
                static_cast<std::uint32_t>(movie.methods->positionMilliseconds(&movie)), 1);
            if (result!=0) LrcLog("[MOVIE] Audio seek: %s\n",GameAudioErrorString(result));
            audioPositioned = true;
        }
        std::uint32_t width = 0, height = 0;
        methods.GetRenderTargetSize(driver, &width, &height);
        device->Clear(0, nullptr, D3DCLEAR_TARGET, 0xff000000, 1, 0);
        if (methods.BeginScene(driver)) {
            auto* frame = movie.methods->frame(&movie, nullptr);
            if (frame && movie.width > 0 && movie.height > 0) {
                //00438f0c..00438f54/00439042..00439055 use a640x480
                //virtual canvas: fill its width, center(height/width*640).
                //The original2D viewport scales both canvas axes to the target.
                const float aspect=static_cast<float>(movie.height)/movie.width*(4.0f/3.0f);
                const float drawWidth=static_cast<float>(width),drawHeight=height*aspect;
                const D3DVIEWPORT9 viewport{0, 0, width, height, 0, 1};
                device->SetViewport(&viewport);
                device->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE);
                DrawFrame(frame, 0, (height - drawHeight) * .5f,
                    drawWidth, drawHeight, static_cast<float>(movie.width) / frame->width,
                    static_cast<float>(movie.height) / frame->height);
            }
            methods.EndScene(driver);
        }
        methods.Present(driver, true);
        const auto currentKeys = keyboardSnapshot(state.input);
        skipped = keysReleased(previousKeys, currentKeys);
        previousKeys = currentKeys;
        if (skipped) break;
        MsgWaitForMultipleObjectsEx(0, nullptr, 2, QS_ALLINPUT, MWMO_ALERTABLE);
    }
    // A held key may take arbitrarily long to be released. End this intro's
    // soundtrack with its video; keep only the sound object for RAII cleanup.
    if(lifetime.channel&&lifetime.audio) {
        const auto result=lifetime.audio->stopChannel(lifetime.channel);
        if(result!=0)LrcLog("[MOVIE] Audio stop: %s\n",GameAudioErrorString(result));
        lifetime.channel=nullptr;
    }
    // The original prevents a held skip key from leaking into the next movie.
    while (anyKey(keyboardSnapshot(state.input))) {
        if (!state.Pump()) return false;
        MsgWaitForMultipleObjectsEx(0, nullptr, 5, QS_ALLINPUT, MWMO_ALERTABLE);
    }
    LrcLog("[MOVIE] End: %s (%s at %dms)\n", filename, skipped ? "key release" : "finished",
        movie.methods->positionMilliseconds(&movie));
    return true;
}

void GameProcessMovies::BeforeReset() {
    auto& state = *state_;
    for (std::int32_t n = 0; n < state.players.count; ++n) {
        auto& movie = *state.players.entries[n];
        movie.frameCount = movie.readFrame = movie.writeFrame = 0;
        for (auto& frame : movie.frames) if (frame.texture) dx::DropTexture2DForReset(frame.texture->sampler);
    }
}
void GameProcessMovies::AfterReset() {
    auto& state = *state_;
    for (std::int32_t n = 0; n < state.players.count; ++n) {
        auto& movie = *state.players.entries[n];
        for (auto& frame : movie.frames)
            if (frame.texture && !state.RestoreFrameTexture(*frame.texture))
                throw std::runtime_error("Cannot restore the original movie frame texture");
    }
}
dx::DeviceResetClient& GameProcessMovies::ResetClient() noexcept { return state_->reset; }
}
