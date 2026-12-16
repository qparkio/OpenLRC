#pragma once
#include "LuaProperties.h"

namespace dagor::script {

// Shared generated property-backed object protocol. The caller validates and
// removes self first, leaving key/value arguments at the native indices.
// Class-specific userdata, inheritance, ownership and method bodies stay in
// their descriptors rather than being guessed by this common dispatch layer.
class LuaObjectBinding {
public:
    constexpr LuaObjectBinding(const char* className, bool descriptorBeforeProperties)
        : className_(className), descriptorBeforeProperties_(descriptorBeforeProperties) {}
    int dispatch(lua_State*, PropertyAccess&, LuaPropertyCodec*, bool assigning) const;
private:
    const char* className_;
    bool descriptorBeforeProperties_;
};

}
