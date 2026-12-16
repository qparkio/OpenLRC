#pragma once
#include "GuiLuaConstants.h"
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lua.h"
}

namespace lrc::gui {
struct GuiStartupClassBinding {
    std::uint32_t nativeRegistrar;
    lua_CFunction registrar;
};
struct GuiStartupFunctionBinding {
    const char* name;
    lua_CFunction function;
};
// Explicit composition for the installed gui.lua startup gate. Only supplied
// recovered classes/functions are registered. Missing exports stay absent;
// they are not replaced with successful no-op callbacks. This is not a complete
// replacement for native 0085DCB4, including its cursor/boot/inline-class paths.
// Arrays, callback contexts and services must remain alive through Lua close.
struct GuiStartupContext {
    GuiLuaDynamicReader constants;
    const GuiStartupClassBinding* classes;
    std::size_t classCount;
    const GuiStartupFunctionBinding* functions;
    std::size_t functionCount;
    void* scaleContext;
    double (*destinationX)(void*); // recovered native endpoint 005CDE40
    double (*destinationY)(void*); // recovered native endpoint 005CDE48
};
void bindGuiStartupContext(lua_State*,GuiStartupContext&);
int registerGuiStartupBindings(lua_State*);
}
