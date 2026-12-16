#pragma once
#include "PropertyAccess.h"
struct lua_State;
namespace dagor::script {
// Four independent math-binding calls in the original property dispatcher.
// The codec must use actual Vector3/Color value userdata, not Lua tables.
// Its lifetime exceeds every Lua closure registered with it.
class LuaPropertyCodec {
public:
    virtual ~LuaPropertyCodec() = default;
    virtual void pushVector(lua_State*, PropertyVector) = 0; // 00619784
    virtual PropertyVector readVector(lua_State*, int index) = 0; // 00616150
    virtual void pushColor(lua_State*, std::uint32_t) = 0; // 00616934
    virtual std::uint32_t readColor(lua_State*, int index) = 0; // 00616F24
};
void registerPropertyBindings(lua_State*, LuaPropertyCodec* = nullptr); // 0085FF74
void pushPropertyAccess(lua_State*, PropertyAccess*); // 005D35A0, borrowed
PropertyAccess* propertyArgument(lua_State*, int index); // 0070696C, self.__properties
bool readProperty(lua_State*, PropertyAccess&, LuaPropertyCodec*); // 007073E0
bool writeProperty(lua_State*, PropertyAccess&, LuaPropertyCodec*); // 00707C54
bool readArrayProperty(lua_State*, PropertyAccess&, LuaPropertyCodec*); // 00707210
bool writeArrayProperty(lua_State*, PropertyAccess&, LuaPropertyCodec*); // 00707A8C
}
