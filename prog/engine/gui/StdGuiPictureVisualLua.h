#pragma once
#include "StdGuiPictureVisual.h"
#include "../ScriptSys/GameLuaRuntime.h"
namespace lrc::gui {
// Lifetime extends through all visuals, callbacks and lua_close.
struct GuiPictureLuaContext {
    GuiPictureResources& resources;
    GuiPictureDrawing& drawing;
    dagor::script::GameLuaRuntime& runtime;
};
void bindGuiPictureLuaContext(lua_State*,GuiPictureLuaContext&);
GuiPictureLuaContext& guiPictureLuaContext(lua_State*); // throws when unbound
int registerStdGuiPictureVisualLuaBindings(lua_State*); // 00873D68
StdGuiPictureVisual* readStdGuiPictureVisualLua(lua_State*,int);
}
