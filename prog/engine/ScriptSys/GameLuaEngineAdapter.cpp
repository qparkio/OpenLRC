#include "GameLuaEngineAdapter.h"
#include "GameLuaRuntimeCore.h"
#include <cstdio>
#include <cstdlib>

namespace dagor::script {

[[noreturn]] void translateGameLuaError(const GameLuaError& error) {
    throwLuaException(error.state(),error.status());
}

lua_State* createGameLuaState(GameLuaRuntime& runtime,const GameLuaRegistrars& registrars) {
    return createGameLuaState(runtime,registrars,nullptr,nullptr);
}

lua_State* createGameLuaState(GameLuaRuntime& runtime,const GameLuaRegistrars& registrars,
    void (*attach)(lua_State*,void*),void* context) {
    try {
        return detail::createGameLuaStateCore(runtime,registrars,attach,context);
    } catch(const GameLuaError& error) {
        translateGameLuaError(error);
    }
}

bool loadGameLuaFile(GameLuaRuntime& runtime,lua_State* state,const char* filename) {
    try {
        return detail::loadGameLuaFileCore(runtime,state,filename,
            detail::GameLuaFileMode::SearchWithFallback);
    } catch(const GameLuaError& error) {
        translateGameLuaError(error);
    }
}

void raiseGameLuaError(GameLuaRuntime& runtime,lua_State* state,const char* format,const char* message) {
    try {
        detail::raiseGameLuaErrorCore(runtime,state,format,message);
    } catch(const GameLuaError& error) {
        translateGameLuaError(error);
    }
}

} // namespace dagor::script
