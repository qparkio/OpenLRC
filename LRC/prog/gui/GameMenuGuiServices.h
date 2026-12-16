#pragma once

#include "GameMenuController.h"
#include "gui/GuiNodeLua.h"
#include "gui/StdGuiSimpleTextVisualLua.h"

namespace lrc::game {
// Native game code uses a 1AC widget record. The existing Engine keeps its
// polymorphic C++ owner beside that record; raw native vtable identity tokens
// are never invoked as addresses in the restored process.
class GameMenuGuiServices {
public:
    GameMenuGuiServices(GameFoundationBridge&, gui::GuiNodeLuaContext&,
        gui::GuiVisualLuaContext&, gui::GuiSimpleTextLuaContext&,
        gui::WidgetLuaHookConfigurationContext&, gui::GuiWindowContainer*&) noexcept;
    ~GameMenuGuiServices();
    void Activate();
    void Deactivate() noexcept;
    static GameMenuGuiServices& Required();
    gui::WidgetEventFallbackRecord* CreateRoot(); //game calls005da4d0(0,0,5)
    void DeleteRoot(gui::WidgetEventFallbackRecord&); //actual deleting widget owner
    void AttachRoot(gui::WidgetEventFallbackRecord&); //main root virtual+28
    void PushRoot(lua_State*, gui::WidgetEventFallbackRecord*); //0052d4b6..0052d620, borrowed4-byte pointer
    gui::WidgetEventFallbackRecord* CreateScriptErrorRoot(const char*,gui::WidgetEventFallbackRecord* parent=nullptr);
    void ShowScriptError(const char*); //005345e0, game-owned sequence
    GameFoundationBridge& foundation;
    gui::GuiNodeLuaContext& nodes;
    gui::GuiVisualLuaContext& visuals;
    gui::GuiSimpleTextLuaContext& text;
    gui::WidgetLuaHookConfigurationContext& hooks;
    gui::GuiWindowContainer*& container;
};
}
