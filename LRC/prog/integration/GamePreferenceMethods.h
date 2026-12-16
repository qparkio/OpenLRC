#pragma once
#include <cstdint>

struct NativeUserPreferences;
struct lua_State;

using PreferenceLuaMethod = std::int32_t (__thiscall*)(NativeUserPreferences*, lua_State*);
struct PreferenceLuaRecord {
    const char* name;
    PreferenceLuaMethod method; // native closure's borrowed record+04
};
static_assert(sizeof(PreferenceLuaRecord) == 8);
extern "C" const PreferenceLuaRecord racePreferenceMethods[];
