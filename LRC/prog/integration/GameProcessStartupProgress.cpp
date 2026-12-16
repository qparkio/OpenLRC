#define NOMINMAX
#include "GameProcessStartupProgress.h"
#include "GameApplicationFrame.h"
#include "LrcLog.h"
#include <d3d9.h>
#include <algorithm>
#include <stdexcept>

namespace lrc::game {
namespace {
namespace dx = dagor_native::dx9;
struct ProgressVertex { float x, y, z, rhw; DWORD color; };
}

struct GameProcessStartupProgress::State final : GameStartupProgressEngine {
    GameApplicationFrameServices& frame;
    NativeScoreString filename{};
    std::int32_t expectedMilliseconds = 0;
    ScoreNativeTable<std::int32_t> durations{};
    std::int32_t currentPoint = 0, actualMilliseconds = 0, completedMilliseconds = 0;
    std::uint32_t previousMilliseconds = 0;
    std::array<dx::TextureResourceRecord*, 3> textures{};
    std::int32_t expectedPoints = 0;
    float lastFraction = -1.0f;
    NativeGameStartupProgressCallback callback = nullptr;
    GameStartupProgressServices services;
    std::int32_t phaseCount = 0;
    bool initialized = false, active = false;
    HRESULT lastDrawError = S_OK;

    explicit State(GameApplicationFrameServices& owner)
        : frame(owner), services({filename, expectedMilliseconds, durations, currentPoint,
            actualMilliseconds, completedMilliseconds, previousMilliseconds, textures,
            expectedPoints, lastFraction, callback}, owner.foundation.Bridge(),
            owner.foundation.Clock(), owner.foundation.Exits(), owner.device, *this) {
        services.host = {this,
            [](void* context, float recovered) {
                auto& self = *static_cast<State*>(context);
                return self.active ? std::min(1.0f,
                    static_cast<float>(self.currentPoint) / self.phaseCount) : recovered;
            },
            [](void* context, float left, float top, float right, float bottom,
                std::uint32_t width, std::uint32_t height, std::uint32_t color) {
                static_cast<State*>(context)->DrawRectangle(left, top, right, bottom,
                    width, height, color);
            }};
    }
    void RenderFrame(std::uint32_t) override {
        // Synchronous loading still pumps the HWND owner. Acquiring DirectInput
        // from a worker during an inactive/active transition caused the hang.
        PumpGameWindowMessages();
        frame.input.PumpAcquisitions(frame.window.state.active != 0);
        frame.DrawFrame(0);
    }
    void Report(HRESULT error, const char* operation) {
        if (error != lastDrawError)
            LrcLog("[PROGRESS] %s failed: 0x%08X\n", operation, static_cast<unsigned>(error));
        lastDrawError = error;
    }
    void DrawRectangle(float left, float top, float right, float bottom,
        std::uint32_t width, std::uint32_t height, std::uint32_t color) {
        if (!width || !height || right <= left) return;
        auto* driver = frame.video.Driver().current;
        auto* device = driver ? reinterpret_cast<IDirect3DDevice9*>(
            dx::Methods(*driver).GetDriverDevice(driver)) : nullptr;
        if (!device) return;
        IDirect3DStateBlock9* saved = nullptr;
        auto result = device->CreateStateBlock(D3DSBT_ALL, &saved);
        if (FAILED(result)) { Report(result, "Capture render state"); return; }
        result = saved->Capture();
        if (FAILED(result)) { saved->Release(); Report(result, "Capture render state"); return; }

        // Original core font drawing scales logical640x480 coordinates over
        // the target. Its half-pixel arguments are UV values (unused here
        // because the original progress rectangle has no texture).
        const float scaleX = static_cast<float>(width) / 640.0f;
        const float scaleY = static_cast<float>(height) / 480.0f;
        left *= scaleX; right *= scaleX; top *= scaleY; bottom *= scaleY;
        if (frame.video.Globals().capabilityFlags2Bit3)
            color = (color & 0xff00ff00u) | ((color & 0xffu) << 16) | ((color >> 16) & 0xffu);
        const ProgressVertex quad[]{{left, top, 0, 1, color}, {right, top, 0, 1, color},
            {left, bottom, 0, 1, color}, {right, bottom, 0, 1, color}};
        const D3DVIEWPORT9 viewport{0, 0, width, height, 0, 1};
        auto set = [&result](HRESULT next) { if (FAILED(next) && SUCCEEDED(result)) result = next; };
        set(device->SetViewport(&viewport));
        set(device->SetVertexShader(nullptr)); set(device->SetPixelShader(nullptr));
        set(device->SetFVF(D3DFVF_XYZRHW | D3DFVF_DIFFUSE));
        set(device->SetTexture(0, nullptr));
        set(device->SetTextureStageState(0, D3DTSS_COLOROP, D3DTOP_SELECTARG1));
        set(device->SetTextureStageState(0, D3DTSS_COLORARG1, D3DTA_DIFFUSE));
        set(device->SetTextureStageState(0, D3DTSS_ALPHAOP, D3DTOP_SELECTARG1));
        set(device->SetTextureStageState(0, D3DTSS_ALPHAARG1, D3DTA_DIFFUSE));
        set(device->SetTextureStageState(1, D3DTSS_COLOROP, D3DTOP_DISABLE));
        set(device->SetTextureStageState(1, D3DTSS_ALPHAOP, D3DTOP_DISABLE));
        set(device->SetRenderState(D3DRS_ZENABLE, FALSE));
        set(device->SetRenderState(D3DRS_ZWRITEENABLE, FALSE));
        set(device->SetRenderState(D3DRS_LIGHTING, FALSE)); set(device->SetRenderState(D3DRS_FOGENABLE, FALSE));
        set(device->SetRenderState(D3DRS_CULLMODE, D3DCULL_NONE));
        set(device->SetRenderState(D3DRS_ALPHABLENDENABLE, TRUE));
        // Original PrepareGuiFontDrawing uses SetAlphaBlend(2,6).
        set(device->SetRenderState(D3DRS_SRCBLEND, D3DBLEND_ONE));
        set(device->SetRenderState(D3DRS_DESTBLEND, D3DBLEND_INVSRCALPHA));
        set(device->SetRenderState(D3DRS_BLENDOP, D3DBLENDOP_ADD));
        set(device->SetRenderState(D3DRS_SEPARATEALPHABLENDENABLE, FALSE));
        set(device->SetRenderState(D3DRS_ALPHATESTENABLE, FALSE));
        set(device->SetRenderState(D3DRS_SCISSORTESTENABLE, FALSE));
        set(device->SetRenderState(D3DRS_COLORWRITEENABLE, 15));
        set(device->SetRenderState(D3DRS_SRGBWRITEENABLE, FALSE));
        if (SUCCEEDED(result))
            result = device->DrawPrimitiveUP(D3DPT_TRIANGLESTRIP, 2, quad, sizeof(ProgressVertex));
        const auto restored = saved->Apply();
        saved->Release();
        if (FAILED(result)) Report(result, "Draw bar");
        else if (FAILED(restored)) Report(restored, "Restore render state");
        else lastDrawError = S_OK;
    }
};

GameProcessStartupProgress::GameProcessStartupProgress(GameApplicationFrameServices& frame)
    : state_(std::make_unique<State>(frame)) {}
GameProcessStartupProgress::~GameProcessStartupProgress() = default;
void GameProcessStartupProgress::Initialize() {
    auto& state = *state_;
    if (state.initialized) return;
    state.services.Activate();
    state.services.InitializeStorage();
    state.initialized = true;
}
void GameProcessStartupProgress::Begin(const char* statisticsBase, std::int32_t phaseCount) {
    if (!statisticsBase || !*statisticsBase || phaseCount <= 0)
        throw std::invalid_argument("Initial startup progress requires a statistics path and phase count");
    auto& state = *state_;
    if (!state.initialized) Initialize();
    if (state.active) throw std::logic_error("Initial startup progress is already active");
    StartGameStartupProgress(statisticsBase, phaseCount);
    state.phaseCount = phaseCount;
    state.active = true;
    DrawGameStartupProgress(0.0f, 0.0f);
    state.lastFraction = 0.0f;
    LrcLog("[PROGRESS] Initial startup began: %d real phases; native timing file=%s\n",
        phaseCount, state.filename.characters);
}
void GameProcessStartupProgress::Point(const char* phaseName) {
    auto& state = *state_;
    if (!state.active) throw std::logic_error("Initial startup progress has not begun");
    if (state.currentPoint >= state.phaseCount)
        throw std::logic_error("Initial startup progress received more phases than declared");
    GameStartupProgressPoint();
    LrcLog("[PROGRESS] Completed %d/%d (%d%%): %s\n", state.currentPoint, state.phaseCount,
        static_cast<int>(100.0f * state.currentPoint / state.phaseCount), phaseName ? phaseName : "service phase");
}
void GameProcessStartupProgress::Finish() {
    auto& state = *state_;
    if (!state.active) return;
    if (state.currentPoint != state.phaseCount)
        throw std::logic_error("Initial startup progress cannot finish before all real phases complete");
    FinishGameStartupProgress();
    state.active = false;
    LrcLog("[PROGRESS] Initial startup finished; saved measured phase durations\n");
}
bool GameProcessStartupProgress::Active() const noexcept { return state_->active; }
float GameProcessStartupProgress::Fraction() const noexcept { return state_->lastFraction; }
NativeGameStartupProgressCallback& GameProcessStartupProgress::NativeCallbackCell() noexcept { return state_->callback; }
GameStartupProgressServices& GameProcessStartupProgress::Services() noexcept { return state_->services; }
}
