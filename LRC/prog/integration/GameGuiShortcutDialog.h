#pragma once
#include "GameGuiHotkeys.h"
#include "GameFoundationBridge.h"
#include "game/ScoreNativeStorage.h"
#include "game/ScoreReplayServices.h"
#include "gui/WidgetEventFallback.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
struct NativeGameGuiShortcutFile {
    std::int32_t modified; //007bf0c5 _stat32 st_mtime,+1c
    NativeScoreString filename;
};
struct GameGuiShortcutDialogState {
    lua_State*& lua; //0093343c,owning VM; not the menu VM009323dc
    ScoreNativeTable<NativeGameGuiShortcutFile>& files; //00933440..4c
    gui::WidgetEventFallbackRecord*& root; //00933450,allocation1ac
    std::uint8_t& stopped; //00933454,written one by005c86d8
    std::uint32_t (&metadata)[27]; //00933458..c0
    NativeScoreString& script; //009334c4..d0
    NativeReplaySceneActivation*& previousScene; //009334d4
};
//The dialog uses the same ScriptSys process services and GuiNode owner as the
//game menu. Its VM, watch list and saved current-scene pointer are independent.
class GameGuiShortcutDialogServices {
public:
    GameGuiShortcutDialogServices(GameGuiShortcutDialogState,GameGuiHotkeyServices&,
        GameFoundationBridge&,foundation::LifecycleExitRegistration);
    ~GameGuiShortcutDialogServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiShortcutDialogServices& Required();
    void InitializeGlobals(); //005c8f08,three separate CRT exit registrations
    void ReleaseHotkeyFilename(); //005c9200,leaves raw String words unchanged
    void ReleaseScript(); //005c9260,leaves raw String words unchanged
    void ReleaseFiles(); //005c92c0,leaves raw Tab words unchanged
    void ShowScriptError(const char*); //host error presentation owned by this actual modal
    void ClearScriptError();
    GameGuiShortcutDialogState state;
    GameGuiHotkeyServices& hotkeys;
    GameFoundationBridge& foundation;
private:
    foundation::LifecycleExitRegistration exits_;
    gui::WidgetEventFallbackRecord* errorRoot_=nullptr; //host ownership; no invented original data cell
};
bool ReportGameGuiShortcutDialogError(lua_State*,const char*);
void ClearGameGuiShortcutDialog(); //005c86d8,restore scene before root/VM release
void ReloadGameGuiShortcutDialog(); //005c8aac
void __fastcall AddGameGuiShortcutFile(ScoreNativeTable<NativeGameGuiShortcutFile>*,void*,const char*); //005c8720,RET4
void RegisterGameGuiShortcutDialogLua(lua_State*); //005c8dc4
int GameGuiShortcutDialogQuit(lua_State*); //005c938c,deferred action
int GameGuiShortcutDialogHotkeyFilename(lua_State*); //005c7d68
}
static_assert(sizeof(lrc::game::NativeGameGuiShortcutFile)==0x14);
static_assert(offsetof(lrc::game::NativeGameGuiShortcutFile,filename)==4);
