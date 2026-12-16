#pragma once
#include <cstdint>
struct lua_State;
namespace lrc::game {
void RegisterMultiplayerLua(lua_State*); //0052e6ac
std::uint8_t SaveNetworkGarageCars(std::int32_t first, std::int32_t second); //0053f2ec, ECX/EDX, raw AL
namespace GameMultiplayerLua {
#define LRC_GAME_MULTIPLAYER_LUA(table, name, symbol, address) int symbol(lua_State*);
#include "GameMultiplayerLuaCallbacks.inc"
#undef LRC_GAME_MULTIPLAYER_LUA
}
}
