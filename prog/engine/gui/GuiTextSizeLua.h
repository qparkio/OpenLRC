#pragma once
#include "GuiTextMeasurement.h"
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lua.h"
}

namespace lrc::gui {
// Borrowed live GUI font/measurement state, not a callback returning fake bounds.
// Context and catalog/glyph storage outlive the VM and all calls.
struct GuiTextSizeLuaContext {
    GuiTextMeasurementState measurement;
    GuiTextNameComparison comparison;
};
void bindGuiTextSizeLuaContext(lua_State*,GuiTextSizeLuaContext&);
GuiTextSizeLuaContext& guiTextSizeLuaContext(lua_State*);
int guiGetTextSizeLua(lua_State*); // 0085DB94 (fontName,text,kern) -> width,height
int registerGuiTextSizeLuaBindings(lua_State*,GuiTextSizeLuaContext&);
}
