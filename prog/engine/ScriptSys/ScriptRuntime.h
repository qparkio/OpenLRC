#pragma once

extern "C" {
#include "vendor/lua-5.0.2/include/lua.h"
}

#include <type_traits>

// lrc_lua502 is the sole C API provider. Keep the game-facing ABI explicit.
static_assert(sizeof(void*) == 4, "Game Lua requires the existing x86 ABI");
static_assert(std::is_same<lua_Number, double>::value,
    "Game Lua requires the vendor Lua 5.0.2 double C API");

namespace dagor::script {

// Recovered contracts; these execute in the original-version Lua VM.
void openStandardLibraries(lua_State* state); // 00619568..006195C3
void registerGlobal(lua_State* state,const char* name,lua_CFunction function); // 0061965C
void ensureGlobalTable(lua_State* state,const char* name,bool replace); // 00619684
void registerTableFunction(lua_State* state,const char* table,
    const char* name,lua_CFunction function); // 006196F8
bool callGlobalIfPresent(lua_State* state,const char* name); // 006197E8
bool callTableFunctionIfPresent(lua_State* state,const char* table,
    const char* function); // 00619834
void setGlobalNumber(lua_State* state,const char* name,lua_Number value); // 00619744
const char* errorDescription(int status,const char* stackMessage); // 0061BBF0

} // namespace dagor::script
