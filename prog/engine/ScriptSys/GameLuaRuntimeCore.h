#pragma once
#include "GameLuaRuntime.h"

namespace dagor::script::detail {

// Internal loader routes, not another Lua runtime. Host loads retain their
// existing fallback/reader contract; include reads exactly the VFS-selected
// candidate through CRT without a second path search or reader override.
enum class GameLuaFileMode { SearchWithFallback, ResolvedCrt };

lua_State* createGameLuaStateCore(GameLuaRuntime&,const GameLuaRegistrars&,
    void (*attach)(lua_State*,void*),void* context);

// loadGameLuaFileCore and raiseGameLuaErrorCore are declared beside the runtime
// to grant access to its shared String state. They retain GameLuaError until
// either the public engine adapter or the Lua include callback handles it.

} // namespace dagor::script::detail
