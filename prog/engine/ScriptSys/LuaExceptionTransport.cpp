#include "LuaExceptionTransport.h"
#include "LuaExceptionBridge.h"

static_assert(sizeof(LuaException) == 8, "Original Lua exception is two x86 words");

namespace dagor::script {
[[noreturn]] void throwLuaException(lua_State* state, int status) {
    throw LuaException{state, status};
}

int runLuaProtected(lua_State* state, ProtectedLuaFunction function, void* context) {
    try {
        function(state, context);
        return 0;
    } catch (const LuaException& exception) {
        if (exception.state != state)
            throw;
        return exception.status;
    }
}
}

extern "C" void lrcLuaThrow(lua_State* state, int status) {
    dagor::script::throwLuaException(state, status);
}

extern "C" int lrcLuaRunProtected(lua_State* state, void (*function)(lua_State*, void*), void* context) {
    return dagor::script::runLuaProtected(state, function, context);
}
