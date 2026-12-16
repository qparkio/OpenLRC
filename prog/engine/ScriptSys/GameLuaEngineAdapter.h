#pragma once
#include "GameLuaRuntime.h"
#include "LuaExceptionTransport.h"

namespace dagor::script {

// Engine-facing create/load/raise entries declared in GameLuaRuntime.h use
// this translation after internal loader temporaries have been destroyed.
// Keep the Lua state, status and existing stack message intact for prog.
[[noreturn]] void translateGameLuaError(const GameLuaError&);

} // namespace dagor::script
