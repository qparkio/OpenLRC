#pragma once
struct lua_State;
namespace lrc::game {
void RegisterJoystickLua(lua_State*); //0040a050: JoyDevWrapper(0040aacc), JoystickParams, then joystick
namespace GameJoystickLua {
#define LRC_GAME_JOYSTICK_LUA(table, name, symbol, address) int symbol(lua_State*);
#include "GameJoystickLuaCallbacks.inc"
#undef LRC_GAME_JOYSTICK_LUA
}
}
