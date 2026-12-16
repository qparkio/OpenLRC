#pragma once

#ifdef __cplusplus
extern "C" {
#endif
#include "vendor/lua-5.0.2/include/lua.h"

// C-compiled Lua calls the recovered C++ transport across this narrow bridge.
#if defined(_MSC_VER)
__declspec(noreturn)
#endif
void lrcLuaThrow(lua_State* state, int status);
int lrcLuaRunProtected(lua_State* state, void (*function)(lua_State*, void*), void* context);

#ifdef __cplusplus
}
#endif
