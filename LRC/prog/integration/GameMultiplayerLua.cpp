#include "GameMultiplayerLua.h"
#include "ScriptSys/ScriptRuntime.h"

namespace lrc::game {
void RegisterMultiplayerLua(lua_State* state) {
    dagor::script::ensureGlobalTable(state, "multi", false);
#define LRC_GAME_MULTIPLAYER_LUA(table, name, symbol, address) \
    dagor::script::registerTableFunction(state, #table, #name, &GameMultiplayerLua::symbol);
#include "GameMultiplayerLuaCallbacks.inc"
#undef LRC_GAME_MULTIPLAYER_LUA
}
}
