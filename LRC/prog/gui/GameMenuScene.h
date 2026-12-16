#pragma once
#include "game/ScoreReplayServices.h"
#include "game/ScoreNativeStorage.h"
#include "gui/GuiRendererParameters.h"
#include "gui/ScreenLogRenderer.h"

namespace lrc::game {
class GameMenuServices;
struct NativeMenuScene;
struct NativeMenuSceneMethods {
    void (__thiscall* destroy)(NativeMenuScene*, std::uint32_t); //00521c84
    const char* (__thiscall* className)(NativeMenuScene*); //00524874
    void (__thiscall* activate)(NativeReplaySceneActivation*); //00524e70
    void (__thiscall* deactivate)(NativeReplaySceneActivation*); //0052520c
    std::int32_t (__thiscall* input5)(NativeMenuScene*, std::uint32_t,
        std::uint32_t, std::uint32_t, std::uint32_t, std::uint32_t); //00525290,RET14
    std::int32_t (__thiscall* input3)(NativeMenuScene*, std::uint32_t,
        std::uint32_t, std::uint32_t); //0052529c,RETc
    std::int32_t (__thiscall* unused)(NativeMenuScene*, std::uint32_t); //0048fda8,RET4
    void (__thiscall* tick)(NativeMenuScene*, std::uint32_t, std::uint32_t); //0052489c,RET8
    void (__thiscall* update)(NativeMenuScene*); //+20,00453994,literalRET
    void (__thiscall* render)(NativeMenuScene*); //+24,00524c80,actual fade/flash overlay
    std::uint32_t (__thiscall* getCamera)(NativeMenuScene*,NativeScoreTransform*); //+28,0052487c,RET4
    void (__thiscall* setCamera)(NativeMenuScene*,const NativeScoreTransform*); //+2c,004010c4,literalRET4
    std::uint32_t (__thiscall* showCursor)(NativeMenuScene*); //+30,00525288,EAX1
    std::uint32_t (__thiscall* reserved34)(NativeMenuScene*); //+34,007ef7e8,EAX0
};
// Static scene00932420. Constructor initializes only its table and strings;
// its arithmetic and flag words retain the enclosing native storage contents.
struct NativeMenuScene {
    NativeReplaySceneActivation activation;
    NativeScoreString requestedMenu; //+04
    NativeScoreString displayedMenu; //+14
    float fadeOut, fadeIn, flash; //+24,+28,+2c
    std::uint8_t flashEnabled, padding31[3];
    NativeScoreVector statisticsOffset; //+34
};
struct NativeMenuSceneState {
    NativeMenuScene& scene; //00932420, also NativeMenuState::scene
    float& fadeTime; //0092ad38
    float& flashMinimum; //0092ad3c
    float& flashMaximum; //0092ad40
    float& flashDuration; //0092ad44
    std::uint8_t& inputEnabled; //0092abd0
    std::uint8_t& pending; //009325b8
    std::int32_t& firstInputClass; //009a1dfc
    std::int32_t& secondInputClass; //009a1dec
    NativeScoreVector& trackPlacement; //00931d40
    NativeScoreVector& trackAngles; //00931d64
    NativeScoreVector& advertisementPlacement; //00931d4c
    NativeScoreVector& advertisementAngles; //00931d70
};
struct MenuSceneQuadBindings {
    void* context;
    // Actual renderer005ce0cc: ECX/EDX point arguments and four stack floats.
    void (*fillQuad)(void*, const gui::GuiTextPoint&, const gui::GuiTextPoint&,
        float, float, float, float);
};
const MenuSceneQuadBindings& GameMenuSceneQuadBindings() noexcept;
class GameMenuSceneServices {
public:
    GameMenuSceneServices(NativeMenuSceneState, GameMenuServices&,
        const gui::ScreenLogDrawBindings&, gui::GuiRendererParameters,
        gui::GuiDrawState, const gui::GuiTextureSelectionBindings&,
        const MenuSceneQuadBindings&, gui::GuiTextPoint&, gui::GuiTextPoint&);
    ~GameMenuSceneServices();
    void Activate();
    void Deactivate() noexcept;
    static GameMenuSceneServices& Required();
    void InitializeScene(); //00533da0..00533e42, register exit separately
    void ActivateScene(NativeMenuScene&); //00524e70
    void DeactivateScene(NativeMenuScene&); //0052520c
    void Tick(NativeMenuScene&); //0052489c, native fixed0.01 tick, no delta argument use
    void DrawOverlay(NativeMenuScene&); //00524c80
    NativeMenuSceneState state;
    GameMenuServices& menu;
    const gui::ScreenLogDrawBindings& renderer;
    gui::GuiRendererParameters rendererParameters;
    gui::GuiDrawState draw;
    const gui::GuiTextureSelectionBindings& textures;
    const MenuSceneQuadBindings& quads;
    gui::GuiTextPoint& firstTextureCoordinate; //00933af0
    gui::GuiTextPoint& lastTextureCoordinate; //00933af8
};
void DestroyGameMenuScene(NativeMenuScene&, std::uint32_t); //00521c84
void LoadGameMenuAction(const char*); //005249ec
void SelectPilotMenuPlacement(const char*); //004dd128
void CheckMenuScenePending(); //00524c58
void SetNewGamePreviewMenu(const char*); //00537390, new-game preview owner
void SetGamePlayerInputSuspended(std::uint8_t); //00516b18, AI/controller owner
static_assert(sizeof(NativeMenuSceneMethods) == 0x38);
static_assert(offsetof(NativeMenuSceneMethods,update) == 0x20);
static_assert(offsetof(NativeMenuSceneMethods,render) == 0x24);
static_assert(offsetof(NativeMenuSceneMethods,getCamera) == 0x28);
static_assert(offsetof(NativeMenuSceneMethods,setCamera) == 0x2c);
static_assert(offsetof(NativeMenuSceneMethods,showCursor) == 0x30);
static_assert(offsetof(NativeMenuSceneMethods,reserved34) == 0x34);
static_assert(sizeof(NativeMenuScene) == 0x40);
static_assert(offsetof(NativeMenuScene, requestedMenu) == 4);
static_assert(offsetof(NativeMenuScene, displayedMenu) == 0x14);
static_assert(offsetof(NativeMenuScene, fadeOut) == 0x24);
static_assert(offsetof(NativeMenuScene, statisticsOffset) == 0x34);
}
