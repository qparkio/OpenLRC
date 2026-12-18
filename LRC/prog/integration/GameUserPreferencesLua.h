#pragma once
#include "UserPrefs.h"
namespace lrc::game {
//0052fe38 repeats only the generated class registration. Its callbacks and
// descriptor0092a550 match00513548; it does not publish user_prefs again.
void RegisterUserPreferencesLuaClass(lua_State*);
void RegisterUserPreferencesObject(lua_State*, const char* globalName);
//00513548 registers the class and publishes the shared process object.
void RegisterUserPreferencesLua(lua_State*);
NativeUserPreferences* UserPreferencesLuaArgument(lua_State*, std::int32_t);
}
