#pragma once
#include "GameGuiStandardStyles.h"
#include "GameGuiManager.h"
#include "GameGuiWindows.h"
#include "recovery/foundation_lifecycle.h"
#include <memory>

namespace lrc::game {
struct GameGuiFactoryTable {
    foundation::RawStorage& entries;
    NativeScoreAllocator*& allocator;
};
struct GameGuiRuntimeState {
    foundation::ModuleRecord*& module; //009334d8
    GameGuiFactoryTable renderers; //00933b20..2c
    GameGuiFactoryTable hittesters; //00933b30..3c
};
// Native tables are the sole factory storage. Stable host tokens adapt the
// existing semantic DObjects; they neither own another registry nor overlay
// the host C++ owner with a native virtual-table prefix.
class GameGuiRuntimeServices {
public:
    GameGuiRuntimeServices(GameGuiRuntimeState,GameFoundationBridge&,
        foundation::GlobalNameMap*& objectNames,foundation::ModuleRegistry&,
        GameGuiStandardStyleServices&,GameGuiInputHubServices&,
        GameGuiManagerServices&,GameGuiWindowServices&,GameMenuServices&);
    ~GameGuiRuntimeServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiRuntimeServices& Required();
    gui::WidgetLuaHookConfigurationContext& Hooks() noexcept;
    gui::WidgetHookFactoryRecord* Token(foundation::DObject*);
    foundation::DObject* Factory(gui::WidgetHookFactoryRecord*) const;
    foundation::DObject* CreateHook(gui::WidgetHookFactoryRecord&,
        gui::WidgetEventFallbackRecord&);
    void Add(GameGuiFactoryTable,const std::int32_t*,foundation::DObject*);
    void Remove(GameGuiFactoryTable,const std::int32_t*);
    void Clear(GameGuiFactoryTable);
    GameGuiRuntimeState state;
    GameFoundationBridge& foundation;
    foundation::GlobalNameMap*& names; //009a1e2c
    foundation::ModuleRegistry& modules;
    GameGuiStandardStyleServices& styles;
    GameGuiInputHubServices& input;
    GameGuiManagerServices& cursors;
    GameGuiWindowServices& windows;
    GameMenuServices& menu;
private:
    struct Bindings;
    std::unique_ptr<Bindings> bindings_;
    friend void RegisterGameGuiRuntimeModule();
};
void __fastcall AddGameGuiRenderer(const std::int32_t*,gui::GuiRendererFactory*); //005d3f78
void __fastcall RemoveGameGuiRenderer(const std::int32_t*); //005d42f4
void __fastcall AddGameGuiHittester(const std::int32_t*,foundation::DObject*); //005d459c
void ClearGameGuiRenderers(); //005d444c
void ClearGameGuiHittesters(); //005d4918
void InitializeGameGuiRuntime(); //005ca520
void ShutdownGameGuiRuntime(); //005cb254
void RegisterGameGuiRuntimeModule(); //005cb2da..005cb320
void DestroyGameGuiRuntimeModule(foundation::ModuleRecord*,std::uint32_t); //005c9c2c
int AddGameGuiRendererLua(lua_State*); //0085a7e0, same-stack lua_CFunction
int RemoveGameGuiRendererLua(lua_State*); //0085aedc, same-stack lua_CFunction
// Functions only. Class registrations belong to the original0085dcb4 order.
void RegisterGameGuiRuntimeLua(lua_State*); //actual gui.addRenderer/removeRenderer
}
