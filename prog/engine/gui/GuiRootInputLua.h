#pragma once
#include "GuiNodeLua.h"
#include "WidgetCapture.h"
#include "WidgetFocus.h"
namespace lrc::gui {
// Borrows actual owner bridge and selected-container/registry providers.
// WindowContainer owns roots; these helpers never retain/delete a widget.
struct GuiRootInputLuaContext {
    GuiNodeLuaContext& nodes;
    WidgetCaptureContext& capture;
    WidgetFocusContext& focus;
};
void bindGuiRootInputLuaContext(lua_State*,GuiRootInputLuaContext&);
GuiRootInputLuaContext& guiRootInputLuaContext(lua_State*);
int guiGetMouseCaptureLua(lua_State*); // 0085CD54
int guiSetMouseCaptureLua(lua_State*); // 0085CD78
int guiGetKeyboardFocusLua(lua_State*); // 0085D430
int guiSetKeyboardFocusLua(lua_State*); // 0085D454
// Registers actual gui table endpoints plus existing guiGetMainWindowRootLua.
int registerGuiRootInputLuaBindings(lua_State*,GuiRootInputLuaContext&);
}
