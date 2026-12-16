#pragma once

#include "game/ScoreNativeStorage.h"
#include "game/ScoreReplayServices.h"
#include "integration/GameFoundationBridge.h"
#include "ScriptSys/GameLuaRuntime.h"
#include "ScriptSys/LuaExceptionTransport.h"
#include "core/RecoveredEvents.h"
#include "core/RecoveredEventHandlers.h"
#include "gui/GuiWindowContainer.h"

namespace lrc::game {

struct NativeMenuController;
struct NativeMenuScene;
class GameGuiStartupServices;
struct NativeMenuScriptHandler;
struct NativeMenuFile {
    std::int32_t modified; // legacy _stat st_mtime, low signed32 word
    NativeScoreString filename;
};
struct NativeMenuScriptHandlerMethods {
    void (__thiscall* destroy)(NativeMenuScriptHandler*, std::uint32_t); //00521bcc
    std::int32_t (__thiscall* tick)(NativeMenuScriptHandler*, events::EventRecord*, void*); //0061c428,RET8
    std::int32_t (__thiscall* unused)(NativeMenuScriptHandler*, std::uint32_t); //0048fda8,RET4
    std::uint8_t (__thiscall* isClass)(NativeMenuScriptHandler*, std::int32_t); //00521efc
    std::int32_t (__thiscall* classId)(NativeMenuScriptHandler*); //00521fb8
    const char* (__thiscall* className)(NativeMenuScriptHandler*); //00521fd8
    void (__thiscall* pushLua)(NativeMenuScriptHandler*, lua_State*); //00521fe0
};
struct NativeMenuScriptHandler {
    const NativeMenuScriptHandlerMethods* methods;
    std::uint32_t untouchedLuaWord;
};
struct NativeMenuControllerMethods {
    void (__thiscall* loaded)(NativeMenuController*, lua_State*, const char*); //0061c508
    void (__thiscall* failed)(NativeMenuController*, lua_State*, const char*); //0061c8d0
    void (__thiscall* registerGame)(NativeMenuController*); //0052d3ec
    void (__thiscall* clear)(NativeMenuController*); //00524738
    void (__thiscall* reload)(NativeMenuController*); //0061c270
    void (__thiscall* load)(NativeMenuController*, const char*); //0061c378
    void (__thiscall* reportError)(NativeMenuController*, const LuaException*); //005347e0,RET4
    void (__thiscall* watch)(NativeMenuController*); //0061c3c0
    void (__thiscall* unwatch)(NativeMenuController*); //0061c218
    gui::GuiWindowContainerRecord* (__thiscall* container)(NativeMenuController*); //0061c418
};
// Static native controller009323c0. The primary interface is a Lua load
// observer; its first two slots are NOT deleting destructors. The secondary
// EventHandlerNode is embedded at+04 and keeps its own untouched Lua word.
struct NativeMenuController {
    const NativeMenuControllerMethods* methods; //009d629c
    NativeMenuScriptHandler handler; //+04,009d62c4
    ScoreNativeTable<NativeMenuFile> files; //+0c
    lua_State* lua; //+1c,009323dc
    float pollInterval; //+20,0.5
    std::uint8_t pollEnabled, padding25[3]; //+24,1
    float elapsed; //+28,zero
    std::uint8_t watching, padding2d[3]; //+2c,zero
    gui::WidgetEventFallbackRecord* root; //+30, owned 0x1ac
    NativeScoreString filename; //+34
};
struct NativeMenuRequest {
    NativeScoreString script;
    std::uint8_t enabled;
    std::uint8_t unknown11[3];
    float interval; //+14, milliseconds converted through x87/1000
    float elapsed; //+18
};
struct NativeMenuDialog;
struct NativeMenuDialogMethods {
    std::uintptr_t unknown00[3];
    void (__thiscall* setValue)(NativeMenuDialog*, const std::int32_t*); //+0c, cursor ClassId005c14e4
};
struct NativeMenuDialog { const NativeMenuDialogMethods* methods; };

struct NativeMenuState {
    NativeMenuController& controller; //009323c0
    NativeMenuScene& scene; //00932420, full0x40 owner; activation is currentScene009a1a68
    ScoreNativeTable<NativeMenuRequest>& requests; //009325a0
    NativeMenuDialog*& dialog; //009333f4
    std::int32_t& dialogValue; //00933408, cursor ClassId (00933404 is distinct)
    std::uint8_t& previewColorsChanged; //009324e0
    std::int32_t (&previewColors)[5]; //009324b8
    std::int32_t (&previewGroups)[5]; //009324cc
    gui::GuiWindowContainer*& container; //semantic owner of native006fa724
    std::int32_t& tickClass; //009a1e18
};

class GameMenuServices {
public:
    GameMenuServices(NativeMenuState, GameFoundationBridge&,
        dagor::script::GameLuaRuntime&, const dagor::script::GameLuaRegistrars&,
        events::EventHubRuntime&, events::HandlerClassState&) noexcept;
    GameMenuServices(NativeMenuState, GameFoundationBridge&,
        dagor::script::GameLuaRuntime&, const dagor::script::GameLuaRegistrars&,
        events::EventHubRuntime&, events::HandlerClassState&,
        GameGuiStartupServices&) noexcept;
    ~GameMenuServices();
    void Activate();
    void Deactivate() noexcept;
    static GameMenuServices& Required();
    // Host dependency attachment precedes common.lua and gui.lua. Providers
    // and their binding arrays retain the approved lifetime through Lua close.
    void BindGuiStartup(GameGuiStartupServices&) noexcept;
    void BindLuaAttachment(void (*attach)(lua_State*,void*),
        void (*detach)(lua_State*,void*),void* context) noexcept;
    void InitializeController(); //CRT initializer; register exit separately at startup
    void InitializeRequests(); //CRT initializer uses RequiredScoreAllocator
    void ClearRequests(); //00524760, retain array
    void ClearController(NativeMenuController&); //00524738
    void DestroyControllerBase(NativeMenuController&); //0061c100, excludes filename/root
    void Reload(NativeMenuController&); //0061c270
    void LoadScript(NativeMenuController&, const char*); //0061c378
    void RecordFile(NativeMenuController&, lua_State*, const char*); //0061c508/0061c8d0
    void Watch(NativeMenuController&); //0061c3c0
    void Unwatch(NativeMenuController&); //0061c218
    std::int32_t Tick(NativeMenuController&, const events::EventRecord&); //0061c428
    NativeMenuState state;
    GameFoundationBridge& foundation;
    dagor::script::GameLuaRuntime& lua;
    const dagor::script::GameLuaRegistrars& registrars;
    events::EventHubRuntime& events;
    events::HandlerClassState& handlerClasses;
private:
    GameGuiStartupServices* guiStartup_ = nullptr;
    void (*luaAttachment_)(lua_State*,void*) = nullptr;
    void (*luaDetachment_)(lua_State*,void*) = nullptr;
    void* luaAttachmentContext_ = nullptr;
    class Observer final : public dagor::script::GameLuaLoadObserver {
    public:
        explicit Observer(GameMenuServices& owner) noexcept : owner(owner) {}
        void loaded(lua_State*, const char*) override;
        void failed(lua_State*, const char*) override;
        GameMenuServices& owner;
        NativeMenuController* controller = nullptr;
    } observer_;
};

// Real game-owned derived endpoints. Definitions are separate recovery units;
// they must exist before final application composition and final builds.
void RegisterGameMenuScript(NativeMenuController&); //0052d3ec
void RegisterMenu(NativeMenuController&); //0052d3ec, explicit restored sequence
void ReportGameMenuScriptError(const LuaException*); //005347e0 ->005345e0
void DestroyGameMenuController(NativeMenuController&); //00534240 ->0061c100
void LoadGameMenu(const char* file);
void ClearGameMenu();

static_assert(sizeof(NativeMenuFile) == 0x14);
static_assert(sizeof(NativeMenuRequest) == 0x1c);
static_assert(offsetof(NativeMenuRequest, interval) == 0x14);
static_assert(offsetof(NativeMenuRequest, elapsed) == 0x18);
static_assert(sizeof(NativeMenuScriptHandlerMethods) == 0x1c);
static_assert(sizeof(NativeMenuControllerMethods) == 0x28);
static_assert(sizeof(NativeMenuController) == 0x44);
static_assert(offsetof(NativeMenuController, handler) == 4);
static_assert(offsetof(NativeMenuController, files) == 0x0c);
static_assert(offsetof(NativeMenuController, lua) == 0x1c);
static_assert(offsetof(NativeMenuController, root) == 0x30);
static_assert(offsetof(NativeMenuController, filename) == 0x34);
}
