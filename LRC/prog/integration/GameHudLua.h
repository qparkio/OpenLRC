#pragma once
struct lua_State;
namespace lrc::game {
void RegisterHudLua(lua_State*); //0052017c, including its LifeBarVisual class
namespace GameHudLua {
#define LRC_GAME_HUD_LUA(table, name, symbol, address) int symbol(lua_State*);
#include "GameHudLuaCallbacks.inc"
#undef LRC_GAME_HUD_LUA
}
}
