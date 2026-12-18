#pragma once
// Keep the Win32 register/stack conventions at the edge of the race code.
// All stack operations, allocation, GC, error handling and bytecode execution
// belong to the same Lua 5.0.2 state used by the engine and game bindings.
#include "ScriptSys/ScriptRuntime.h"
#include "ScriptSys/LuaMathValues.h"
#include "ScriptSys/LuaUserdata.h"
#include "RaceConstants.h"
extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
void* __cdecl lrcLuaStub(void* callback);
}

namespace {
void __fastcall removeLuaValue(lua_State* state, int index) {
    lua_remove(state, index);
}
int __fastcall luaValueType(lua_State* state, int index) {
    return lua_type(state, index);
}
double __fastcall luaNumberAt(lua_State* state, int index) {
    return lua_tonumber(state, index);
}
int __fastcall luaBooleanAt(lua_State* state, int index) {
    return lua_toboolean(state, index);
}
const char* __fastcall luaStringAt(lua_State* state, int index) {
    return lua_tostring(state, index);
}
void* __fastcall luaUserdataAt(lua_State* state, int index) {
    return lua_touserdata(state, index);
}
void __fastcall pushLuaNumber(lua_State* state, double value) {
    lua_pushnumber(state, value);
}
void __fastcall pushLuaBoolean(lua_State* state, int value) {
    lua_pushboolean(state, value);
}
int __fastcall getLuaMetatable(lua_State* state, int index) {
    return lua_getmetatable(state, index);
}
void* __fastcall allocateLuaUserdata(lua_State* state, std::size_t size) {
    return lua_newuserdata(state, size);
}
void* __fastcall checkLuaUserdata(lua_State* state, int index, const char* type) {
    return luaL_checkudata(state, index, type);
}
void* __fastcall findLuaUserdata(lua_State* state, int index, const char* type) {
    return dagor::script::findUserdata(state, index, type);
}
int __fastcall luaTypeError(lua_State* state, int index, const char* expected) {
    return luaL_typerror(state, index, expected);
}
void __fastcall ensureLuaTable(lua_State* state, const char* table, std::uint8_t replace) {
    dagor::script::ensureGlobalTable(state, table, replace != 0);
}
void __fastcall registerLuaMethod(lua_State* state, const char* table, const char* name, void* method) {
    // The remaining callbacks receive the state in ECX. Use the same adapter
    // as GameLiftedHostLibrary's lua_pushcclosure entry.
    auto callback = reinterpret_cast<lua_CFunction>(lrcLuaStub(method));
    dagor::script::registerTableFunction(state, table, name, callback);
}

using LuaVector = dagor::script::PropertyVector;
LuaVector* __fastcall readLuaVector(LuaVector* out, lua_State* state, int index) {
    *out = dagor::script::readVector3(state, index);
    return out;
}
std::uint32_t* __fastcall readLuaColor(std::uint32_t* out, lua_State* state, int index) {
    *out = dagor::script::readColor(state, index);
    return out;
}
void __fastcall pushLuaVector(lua_State* state, const LuaVector* value) {
    dagor::script::pushVector3(state, *value);
}

// A borrowed object is a pointer-sized userdata. Only clear the wrapper
// flag after assigning its metatable. A null object pushes a single nil.
template<const char* Type, std::size_t FlagOffset>
void __fastcall pushRaceObject(void* object, void*, lua_State* state) {
    if (!object) {
        lua_pushnil(state);
        return;
    }
    auto** storage = static_cast<void**>(lua_newuserdata(state, sizeof(object)));
    *storage = object;
    luaL_getmetatable(state, Type);
    lua_setmetatable(state, -2);
    static_cast<std::uint8_t*>(object)[FlagOffset] = 0;
}
} // namespace
