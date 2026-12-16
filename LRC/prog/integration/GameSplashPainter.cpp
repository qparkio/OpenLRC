#define NOMINMAX
#include "GameSplashPainter.h"
#include "GameApplicationFrame.h"
#include "LrcLog.h"
#include <d3d9.h>
#include <algorithm>
#include <cstddef>
#include <cstring>
#include <string>
#include <vector>

namespace lrc::game {
namespace {
namespace dx = dagor_native::dx9;
GameSplashPainter& owner(dx::VideoFramePainter* painter) {
    return *static_cast<GameSplashPainter*>(painter);
}
void __fastcall draw(dx::VideoFramePainter* painter, void*) { owner(painter).Draw(); }
__declspec(naked) void __fastcall begin(dx::VideoFramePainter*,void*) {__asm ret} //00453994
__declspec(naked) void __fastcall unused(dx::VideoFramePainter*,void*,std::uint32_t,std::uint32_t) {__asm ret 8} //0070310c
void __fastcall prepare(dx::VideoFramePainter* painter, void*, std::uint32_t milliseconds) { owner(painter).Prepare(milliseconds); }
void __fastcall bind(dx::VideoFramePainter* painter, void*) { owner(painter).Bind(); }
void __fastcall replaced(dx::VideoFramePainter* painter, void*, dx::VideoFramePainter* next) { owner(painter).Replaced(next); }
struct SplashMethods {
    dx::VideoFramePainterMethods frame;
    void (__thiscall* bind)(dx::VideoFramePainter*);
    void (__thiscall* replaced)(dx::VideoFramePainter*, dx::VideoFramePainter*);
};
const SplashMethods splashMethods{
    {{reinterpret_cast<dx::OpaqueMethod>(begin),reinterpret_cast<dx::OpaqueMethod>(unused)}, reinterpret_cast<decltype(dx::VideoFramePainterMethods::Draw)>(&draw),
        reinterpret_cast<decltype(dx::VideoFramePainterMethods::Prepare)>(&prepare)},
    reinterpret_cast<decltype(SplashMethods::bind)>(&bind),
    reinterpret_cast<decltype(SplashMethods::replaced)>(&replaced)
};
static_assert(sizeof(SplashMethods)==0x18&&offsetof(SplashMethods,bind)==0x10&&offsetof(SplashMethods,replaced)==0x14);
struct SplashResetClient : dx::DeviceResetClient { GameSplashPainter* owner; };
void __fastcall beforeReset(dx::DeviceResetClient* client, void*) { static_cast<SplashResetClient*>(client)->owner->BeforeReset(); }
void __fastcall afterReset(dx::DeviceResetClient* client, void*) { static_cast<SplashResetClient*>(client)->owner->AfterReset(); }
const dx::DeviceResetClientMethods resetMethods{
    reinterpret_cast<decltype(dx::DeviceResetClientMethods::BeforeReset)>(&beforeReset),
    reinterpret_cast<decltype(dx::DeviceResetClientMethods::AfterReset)>(&afterReset)
};
struct SplashVertex { float x, y, z, rhw; DWORD color; float u, v; };
}

struct GameSplashPainter::State {
    GameProcessVideo& video;
    SplashResetClient reset;
    std::string filename;
    std::vector<std::uint32_t> pixels;
    IDirect3DTexture9* texture = nullptr;
    std::uint32_t width = 0, height = 0;
    bool active = false, attempted = false, drawReported = false;
    HRESULT lastError = S_OK;
    explicit State(GameProcessVideo& video, GameSplashPainter& painter)
        : video(video), reset{{&resetMethods}, &painter} {}
    IDirect3DDevice9* Device() const {
        auto* driver = video.Driver().current;
        return driver ? reinterpret_cast<IDirect3DDevice9*>(dx::Methods(*driver).GetDriverDevice(driver)) : nullptr;
    }
    void ReleaseTexture() {
        if (texture) { texture->Release(); texture = nullptr; }
    }
    void Report(HRESULT error, const char* operation) {
        if (error != lastError) LrcLog("[SPLASH] %s failed: 0x%08X\n", operation, static_cast<unsigned>(error));
        lastError = error;
    }
    void Upload() {
        auto* device = Device();
        if (!device || pixels.empty()) return;
        // Managed textures are unavailable on DX9Ex. Keep decoded pixels for
        // reset recovery and upload through a temporary SYSTEMMEM texture.
        IDirect3DTexture9* staging = nullptr;
        auto result = device->CreateTexture(width, height, 1, 0, D3DFMT_A8R8G8B8,
            D3DPOOL_SYSTEMMEM, &staging, nullptr);
        if (FAILED(result)) { Report(result, "Create staging texture"); return; }
        D3DLOCKED_RECT locked{};
        result = staging->LockRect(0, &locked, nullptr, 0);
        if (SUCCEEDED(result)) {
            for (std::uint32_t row = 0; row < height; ++row)
                std::memcpy(static_cast<char*>(locked.pBits) + row * locked.Pitch,
                    pixels.data() + row * width, width * 4);
            result = staging->UnlockRect(0);
        }
        if (SUCCEEDED(result)) result = device->CreateTexture(width, height, 1, 0,
            D3DFMT_A8R8G8B8, D3DPOOL_DEFAULT, &texture, nullptr);
        if (SUCCEEDED(result)) result = device->UpdateTexture(staging, texture);
        staging->Release();
        if (FAILED(result)) { ReleaseTexture(); Report(result, "Upload texture"); }
        else { lastError = S_OK; LrcLog("[SPLASH] Texture ready: %s (%ux%u)\n", filename.c_str(), width, height); }
    }
};

GameSplashPainter::GameSplashPainter(GameProcessVideo& video)
    : state_(std::make_unique<State>(video, *this)) { methods = &splashMethods.frame; }
GameSplashPainter::~GameSplashPainter() { Destroy(0); }
void GameSplashPainter::Begin(const char* name) {
    Destroy(0);
    state_->filename = name ? name : "";
    state_->attempted = false;
    state_->drawReported = false;
    state_->lastError = S_OK;
    if (state_->filename.empty()) return;
    // bind does no GPU work. The existing VideoModule calls Prepare/Draw
    // only after InitializeDriver has created the Direct3D device.
    SetGameVideoFramePainter(this);
    LrcLog("[SPLASH] Queued: %s\n", state_->filename.c_str());
}
void GameSplashPainter::Bind() { state_->active = true; }
void GameSplashPainter::Prepare(std::uint32_t) {
    auto& state = *state_;
    if (!state.active || state.attempted || !state.Device()) return;
    state.attempted = true;
    auto& images = state.video.Images();
    auto* image = dx::LoadRendererImage(images.readers, state.filename.c_str(), *images.temporary);
    if (!image) { LrcLog("[SPLASH] Image unavailable: %s; using diagnostic background\n", state.filename.c_str()); return; }
    if (image->width > 0 && image->height > 0) {
        state.width = static_cast<std::uint32_t>(image->width);
        state.height = static_cast<std::uint32_t>(image->height);
        state.pixels.assign(reinterpret_cast<const std::uint32_t*>(image + 1),
            reinterpret_cast<const std::uint32_t*>(image + 1) + state.width * state.height);
    }
    auto* allocator = images.temporary;
    allocator->release(allocator->context, image);
    state.Upload();
}
void GameSplashPainter::Draw() {
    auto& state = *state_;
    auto* device = state.Device();
    if (!state.active || !device) return;
    auto result = device->Clear(0, nullptr, D3DCLEAR_TARGET, GameEmptyFrameColor, 1.0f, 0);
    if (FAILED(result)) { state.Report(result, "Clear"); return; }
    if (!state.texture) return;
    IDirect3DStateBlock9* saved = nullptr;
    result = device->CreateStateBlock(D3DSBT_ALL, &saved);
    if (FAILED(result)) { state.Report(result, "Capture render state"); return; }
    result = saved->Capture();
    if (FAILED(result)) { saved->Release(); state.Report(result, "Capture render state"); return; }
    std::uint32_t width = 0, height = 0;
    auto* driver = state.video.Driver().current;
    dx::Methods(*driver).GetRenderTargetSize(driver, &width, &height);
    if (!width || !height) { saved->Release(); return; }
    {
        const float scale = std::min(static_cast<float>(width) / state.width, static_cast<float>(height) / state.height);
        const float left = (width - state.width * scale) * 0.5f - 0.5f;
        const float top = (height - state.height * scale) * 0.5f - 0.5f;
        const float right = left + state.width * scale, bottom = top + state.height * scale;
        const SplashVertex quad[]{{left, top, 0, 1, 0xffffffff, 0, 0}, {right, top, 0, 1, 0xffffffff, 1, 0},
            {left, bottom, 0, 1, 0xffffffff, 0, 1}, {right, bottom, 0, 1, 0xffffffff, 1, 1}};
        const D3DVIEWPORT9 viewport{0, 0, width, height, 0, 1};
        auto set = [&result](HRESULT next) { if (FAILED(next) && SUCCEEDED(result)) result = next; };
        set(device->SetViewport(&viewport));
        set(device->SetVertexShader(nullptr)); set(device->SetPixelShader(nullptr));
        set(device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE | D3DFVF_TEX1));
        set(device->SetRenderState(D3DRS_ZENABLE, FALSE)); set(device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE));
        set(device->SetRenderState(D3DRS_LIGHTING, FALSE)); set(device->SetRenderState(D3DRS_FOGENABLE, FALSE));
        set(device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE));
        set(device->SetRenderState(D3DRS_ALPHABLENDENABLE, FALSE)); set(device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE));
        set(device->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE));
        set(device->SetRenderState(D3DRS_COLORWRITEENABLE, 15)); set(device->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE));
        set(device->SetTexture(0, state.texture));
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
        if (SUCCEEDED(result)) result = device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, quad, sizeof(SplashVertex));
    }
    const auto restored = saved->Apply();
    saved->Release();
    if (FAILED(result)) state.Report(result, "Draw");
    else if (FAILED(restored)) state.Report(restored, "Restore render state");
    else if (!state.drawReported) { LrcLog("[SPLASH] First draw: %ux%u; source aspect preserved\n", width, height); state.drawReported = true; }
}
void GameSplashPainter::Replaced(dx::VideoFramePainter*) { Destroy(0); }
void GameSplashPainter::Destroy(std::uint32_t) {
    // Process-owned painter: the recovered deleting flag must not delete it.
    if (state_->video.Painter() == this) state_->video.Painter() = nullptr;
    state_->active = false;
    state_->ReleaseTexture();
    state_->pixels.clear();
}
void GameSplashPainter::BeforeReset() { state_->ReleaseTexture(); }
void GameSplashPainter::AfterReset() { if (state_->active) state_->Upload(); }
dx::DeviceResetClient& GameSplashPainter::ResetClient() noexcept { return state_->reset; }
GameSplashPainter& StartupSplashPainter() {
    static GameSplashPainter painter(GameProcessVideo::Required());
    return painter;
}
}
