#pragma once
#include "GamePhysicalSceneEnvironment.h"
#include "GameCurrentScene.h"
#include "GameGarageTextureCapture.h"
#include "game/GameCubemap.h"

namespace lrc::game {
struct NativeEditorCameraSource;
struct NativeEditorCameraSourceMethods {
    std::uintptr_t unknown00;
    const char* (__thiscall* name)(NativeEditorCameraSource*);
    std::uintptr_t unknown08[6];
    void (__thiscall* beforeFrame)(NativeEditorCameraSource*);
    using Draw = void (__thiscall*)(NativeEditorCameraSource*, const NativeScoreTransform*, const NativeScoreTransform*);
    Draw beforeDraw, draw;
    std::uintptr_t unknown2c[3];
    std::uint8_t (__thiscall* writeTransform)(NativeEditorCameraSource*,NativeScoreTransform*); //+38,RET4,AL
};
struct NativeEditorCameraSource {const NativeEditorCameraSourceMethods* methods;};
//Borrowed prefix of the actual current viewport context009b2d04. This neither
//constructs a viewport nor substitutes CameraSelection or replay-track pose.
struct NativeEditorViewportCameraContext {
    std::uint8_t unknown00[0x6c];
    NativeEditorCameraSource* primary; //+6c,0075b8c4
    NativeEditorCameraSource* overrideSource; //+70,0075b8d4
    NativeEditorCameraSource* source() const { return overrideSource ? overrideSource : primary; }
};
using NativeEditorPreparationOverride=std::uint32_t (__cdecl*)(); //0092d348,AL consumed
struct NativeEditorEnvironmentCameraState {
    dagor_native::dx9::InitializingDriver*& driver; //009b560c
    NativeGameCamera& camera; //009799c0..00979a28
    NativeGameRenderModules& renderModules; //009a1488
    NativeReplaySceneActivation*& currentScene; //009a1a68,same GameMode/Replay
    NativeEditorViewportCameraContext*& currentViewport; //009b2d04
    float& perspective; //0092d358,same CarViewer/PhysicalRuntime
    float& viewportScaleX; //0092d35c
    float& viewportScaleY; //0092d360
    float& nearPlane; //0092cffc,same SceneLoading
    float& farPlane; //0092cfec
    NativeEditorPreparationOverride& overridePreparation; //0092d348,mutable callback
    //Borrowed menu identity retained by existing composition. The original
    //MenuScene has14 slots, including getCamera+28; it is a valid camera source.
    const NativeReplaySceneActivation* legacyMenuScene;

    void ResolvePose(NativeGameEditorEnvironment&) const;
    void SetView(const NativeGameEditorEnvironment&, bool publishPose) const;
};
//Cold binding for only the original006f1b74/006f6398 bodies. There is no
//controller construction,7-slot table,environment initialization/publication,
//INI load,frame painter or new camera/scalar storage in this service.
class GameEditorEnvironmentCameraServices final {
public:
    explicit GameEditorEnvironmentCameraServices(NativeEditorEnvironmentCameraState) noexcept;
    ~GameEditorEnvironmentCameraServices();
    GameEditorEnvironmentCameraServices(const GameEditorEnvironmentCameraServices&)=delete;
    GameEditorEnvironmentCameraServices& operator=(const GameEditorEnvironmentCameraServices&)=delete;
    void Activate();
    void Deactivate() noexcept;
    static GameEditorEnvironmentCameraServices& Required();
    NativeEditorEnvironmentCameraState state;
private:
    bool active_=false;
};
NativeEditorCameraSource* PrimaryGameEditorCameraSource(); //actual0075b8c4 getter
NativeEditorCameraSource* OverrideGameEditorCameraSource(); //actual0075b8d4 getter
std::uint32_t __cdecl DefaultGameEditorPreparationOverride(); //actual007ef7e8 XOR EAX,EAX;RET
//Fastcall reserved EDX is unused; ECX/self and RET0/RET4 are the original
//thiscall contracts. The full ordinary editor runtime binds these two slots;
//the explicit unpublished DATA preparation keeps its table null.
void __fastcall BindGameEditorEnvironmentCamera(NativeGameEditorEnvironment*,void*);
void __fastcall PrepareGameEditorEnvironmentCamera(NativeGameEditorEnvironment*,void*,std::int32_t milliseconds);
}
static_assert(sizeof(lrc::game::NativeEditorCameraSourceMethods)==0x3c);
static_assert(offsetof(lrc::game::NativeEditorCameraSourceMethods,beforeFrame)==0x20);
static_assert(offsetof(lrc::game::NativeEditorCameraSourceMethods,beforeDraw)==0x24);
static_assert(offsetof(lrc::game::NativeEditorCameraSourceMethods,draw)==0x28);
static_assert(offsetof(lrc::game::NativeEditorCameraSourceMethods,writeTransform)==0x38);
static_assert(sizeof(lrc::game::NativeEditorViewportCameraContext)==0x74);
static_assert(offsetof(lrc::game::NativeEditorViewportCameraContext,primary)==0x6c);
static_assert(offsetof(lrc::game::NativeEditorViewportCameraContext,overrideSource)==0x70);
static_assert(sizeof(lrc::game::NativeGameCamera)==0x6c);
