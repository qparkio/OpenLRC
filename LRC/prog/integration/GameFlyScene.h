#pragma once
#include "GameCurrentScene.h"
#include "GameFoundationBridge.h"
#include "game/GameCubemap.h"
#include "core/GuiShortcutCreation.h"
#include "core/ConsoleControls.h"
#include "recovery/foundation_lifecycle.h"
#include <memory>

namespace lrc::game {
//006d1d98's complete allocation. This scene has its own shortcut set; its
//ClassIds belong to the same009a1e24 map used by GUI and physical input.
struct NativeGameFlyScene : NativeReplaySceneActivation {
    input::GuiShortcutSet* shortcutSet; //+04
    std::int32_t shortcutClasses[9]; //+08, constructor-1
    NativeScoreVector velocity; //+2c
    float mouseVelocityX,mouseVelocityY; //+38/+3c
    float horizontalAngle,verticalAngle; //+40/+44
    NativeScoreTransform camera; //+48
};
struct GameFlySceneState {
    NativeGameFlyScene*& fly; //009a1a54
    ScoreNativeTable<NativeReplaySceneActivation*>& scenes; //009a1a58..64
    NativeReplaySceneActivation*& previous; //009a1a6c
    foundation::ModuleRecord*& module; //009a1a70
    float (&movementParameters)[10]; //0092d2e8..0092d30c,live settings
};
class GameFlySceneServices final {
public:
    GameFlySceneServices(GameFlySceneState,GameFoundationBridge&,
        foundation::ModuleRegistry&,input::GuiShortcutCreationContext&,
        console::ConsoleControlsContext&,NativeGameCamera&);
    ~GameFlySceneServices();
    void Activate();
    void Deactivate() noexcept;
    static GameFlySceneServices& Required();
    void RegisterModule(); //006d2444
    void Initialize(); //006d1d98
    void Shutdown(); //006d2140
    void RegisterScene(NativeReplaySceneActivation*); //006d21d4
    NativeReplaySceneActivation* FindScene(const char*); //006d22e0
    void Toggle(); //006d2334
    void MoveOrigin(const NativeScoreVector&); //006d23a8
    void Destroy(NativeGameFlyScene*,std::uint32_t); //006d13fc
    GameFlySceneState state;
    GameFoundationBridge& foundation;
    foundation::ModuleRegistry& modules;
    input::GuiShortcutCreationContext& shortcuts;
    console::ConsoleControlsContext& console;
    NativeGameCamera& camera;
private:
    std::unique_ptr<foundation::InitializationModule> binding_;
};
void ToggleGameFlyScene();
void __fastcall RegisterGameScene(NativeReplaySceneActivation*);
NativeReplaySceneActivation* __fastcall FindGameScene(const char*);
void __fastcall MoveGameFlySceneOrigin(const NativeScoreVector*);
const NativeGameExtendedSceneMethods& GameFlySceneMethods() noexcept;
}
static_assert(sizeof(lrc::game::NativeGameFlyScene)==0x78);
static_assert(offsetof(lrc::game::NativeGameFlyScene,shortcutSet)==0x04);
static_assert(offsetof(lrc::game::NativeGameFlyScene,shortcutClasses)==0x08);
static_assert(offsetof(lrc::game::NativeGameFlyScene,velocity)==0x2c);
static_assert(offsetof(lrc::game::NativeGameFlyScene,camera)==0x48);
