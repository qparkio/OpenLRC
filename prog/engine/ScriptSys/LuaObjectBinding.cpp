#include "LuaObjectBinding.h"
#include <cstring>
#include <cstdio>
extern "C" {
#include "vendor/lua-5.0.2/include/lauxlib.h"
}

namespace dagor::script {
int LuaObjectBinding::dispatch(lua_State* state, PropertyAccess& properties,
    LuaPropertyCodec* codec, bool assigning) const {
    if (assigning) {
        if (properties.writeLua(state, codec)) return 1;
        const char* key = lua_tostring(state, 1);
        return luaL_error(state, "can't set '%s' in class '%s'!", key ? key : "", className_);
    }
    // Native object families differ in whether __properties precedes the
    // descriptor's own lookup. Preserve that precedence explicitly.
    if (descriptorBeforeProperties_) {
        const char* key = lua_tostring(state, 1);
        if (key && std::strcmp(key, "__properties") == 0) {
            properties.pushLua(state);
            return 1;
        }
    }
    if (properties.readLua(state, codec)) return 1;
    const char* key = lua_tostring(state, 1);
    if (!key) key = "";
    lua_getglobal(state, className_);
    lua_pushstring(state, key);
    lua_gettable(state, -2);
    if (!lua_isnil(state, -1)) return 1;
    return luaL_error(state, "field or method '%s' in class '%s' does not exist!", key, className_);
}
}
