#pragma once

extern "C" {
#include "vendor/lua-5.0.2/include/lua.h"
}

// Global class identity and two-field layout recovered from original MSVC RTTI.
// This is a typed transport contract, not binary compatibility with the old CRT.
class LuaException {
public:
    lua_State* state;
    int status;
};

namespace dagor::script {
using ProtectedLuaFunction = void (*)(lua_State*, void*);
[[noreturn]] void throwLuaException(lua_State* state, int status); // 0061AAEC
int runLuaProtected(lua_State* state, ProtectedLuaFunction function, void* context); // 0061B9D8
}
