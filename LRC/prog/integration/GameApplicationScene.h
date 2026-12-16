#pragma once
#include "GameGarageTextureCapture.h"
#include "GameAudioRuntime.h"
#include "game/GameCubemap.h"
#include "recovery/streaming_resources.h"

namespace lrc::game {
struct NativeAdrenalinSceneElement {
    NativeGameRenderModule module; //00930a18, full0x14 render prefix
    NativeScoreVector previousListener; //+14, constructor leaves BSS storage unchanged
    std::uint8_t previousListenerValid; //+20
    std::uint8_t untouched21[3];
};
struct NativeAdrenalinSceneMethods {
    void (__thiscall* beforeRender)(NativeGameRenderModule*, std::int32_t); //+00,0042ec00,RET4
    void (__thiscall* unusedWord)(NativeGameRenderModule*, std::uint32_t); //+04,004010c4,RET4
    void (__thiscall* renderOpaque)(NativeGameRenderModule*); //+08,0042eee4
    void (__thiscall* renderTransparent)(NativeGameRenderModule*); //+0c,0042f114
    void (__thiscall* unused)(NativeGameRenderModule*); //+10,00453994,RET0
    void (__thiscall* act)(NativeGameRenderModule*); //+14,0042e950
    const char* (__thiscall* name)(NativeGameRenderModule*); //+18,0042e948
};
struct NativeGameOpaqueRenderGate {
    std::uint8_t unknown00[0xc0];
    std::uint8_t suppressed; //postprocessing owner00934e4c+c0
};
// Existing Engine owners are borrowed through explicit interfaces. The world
// registry is the same SceneRegistry used for streaming, not a native overlay
// or a second catalog. No implementations of frozen Engine bodies are added.
struct GameApplicationSceneEngine {
    virtual ~GameApplicationSceneEngine() = default;
    virtual void SetShaderTimeMicroseconds(std::int32_t) = 0; //00664c4c, ECX integer
    virtual void SetCameraFrustum(const NativeGameCamera&, float scaleX, float scaleY,
        float nearPlane, std::uint32_t flags) = 0; //006b1c3c
    virtual void UpdateEnvironment(void*, const NativeGameCamera&) = 0; //006a5880
    virtual void UpdateSceneController(void*) = 0; //Engine scene controller virtual+08
    virtual void AdvanceDiagnosticEnvironment(void*, float) = 0; //006a86bc
    virtual void DrawDiagnosticEnvironment(void*, std::int32_t stage) = 0; //006a8680
    virtual void EnableHdrShader(std::int32_t nameId, std::uint32_t) = 0; //00653b4c
    virtual void DrawSceneAdditionalGeometry() = 0; //006a6a34
};
struct NativeGameApplicationSceneState {
    NativeAdrenalinSceneElement& scene; //00930a18
    NativeGameRenderModule& background; //00930a3c
    NativeGameRenderModules& renderModules; //009a1488, same canonical registry
    NativeAudioEventSystem*& audioEvents; //00930b60
    void*& environment; //009309d0
    void*& sceneController; //009309cc, existing Engine owner
    void*& diagnosticEnvironment; //00930b80
    void*& activeSceneContext; //00930b64, published during each render pass
    NativeGameOpaqueRenderGate*& renderGate; //00934e4c
    streaming::SceneRegistry& worldScenes; //native00930984 semantic Engine owner
    std::uint8_t& drawBackground; //0092a644
    std::uint8_t& drawWorld; //0092a648
    std::uint8_t& drawVehicles; //0092a64c
    std::uint8_t& drawActors; //0092a650
    std::uint8_t& drawRoads; //0092a654
    std::uint8_t& drawStreamingRegions; //00930a14
    float& worldVisibleScale; //0092a65c
    float& worldVisibleRange; //0092a660
    std::uint8_t& fogEnabled; //0092d17c
    std::uint32_t& fogColor; //00930a08
    std::uint8_t& exponentialFog; //00930a0c
    float& fogDensity; //00930a10
    std::uint8_t& rangeFog; //009a1218
    std::uint32_t& appliedFogColor; //00979a2c
    std::uint32_t& appliedFogPipeline; //00979a30
    std::uint32_t& appliedFogMode; //00979a34
    float& appliedFogDensity; //00979a40
    std::uint64_t& profileStart; //00934fe8..ec
    std::uint64_t& profileElapsed; //00934ff0..f4
    std::uint8_t& profileActive; //00934ffc
    std::uint8_t& profileStarted; //00934ffd
    std::uint32_t& profileDrawCount; //00935018
};
class GameApplicationSceneServices {
public:
    GameApplicationSceneServices(NativeGameApplicationSceneState state, GameFoundationBridge& foundation,
        GameApplicationSceneEngine& engine) noexcept : state(state), foundation(foundation), engine(engine) {}
    ~GameApplicationSceneServices();
    void Activate();
    void Deactivate() noexcept;
    static GameApplicationSceneServices& Required();
    void InitializeRenderRecords(); //004360bc background and SceneElem slices only
    void RegisterRenderRecords(); //0042f328 registration slice, real Engine00696a40 contract
    void RemoveRenderRecords(); //0043137c removal slice
    void Act(); //0042e950
    void BeforeRender(NativeAdrenalinSceneElement&, std::int32_t milliseconds); //0042ec00
    void RenderOpaque(); //0042eee4
    void RenderTransparent(); //0042f114
    void RenderBackground(); //0042e644
    NativeGameApplicationSceneState state;
    GameFoundationBridge& foundation;
    GameApplicationSceneEngine& engine;
private:
    friend void __fastcall DrawGameWorld(std::int32_t);
    void ApplyFog(); //shared inlined native sequence, no separate original claim
};
static_assert(sizeof(NativeAdrenalinSceneElement) == 0x24);
static_assert(offsetof(NativeAdrenalinSceneElement, previousListener) == 0x14);
static_assert(offsetof(NativeAdrenalinSceneElement, previousListenerValid) == 0x20);
static_assert(sizeof(NativeAdrenalinSceneMethods) == 0x1c);
}
