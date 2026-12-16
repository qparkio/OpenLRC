#include "LuaProperties.h"
#include "LuaObjectBinding.h"
#include "LuaUserdata.h"
#include "ScriptRuntime.h"
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>
extern "C" {
#include "vendor/lua-5.0.2/include/lauxlib.h"
}

namespace dagor::script {
namespace {
constexpr const char* className = "PropertiesAccess";
constexpr LuaObjectBinding propertyBinding(className, false);
struct PropertyUserdata { PropertyAccess* pointer; };
int integerResult(double rounded) {
    return std::isfinite(rounded) && rounded >= -2147483648.0 && rounded <= 2147483647.0
        ? static_cast<int>(rounded) : std::numeric_limits<int>::min();
}
int previousIndex(int oneBased) {
    const std::uint32_t word = static_cast<std::uint32_t>(oneBased) - 1;
    std::int32_t result; std::memcpy(&result, &word, sizeof(result)); return result;
}
int propertyIndex(lua_State* state, PropertyAccess& properties) {
    if (!properties.isArray()) {
        const char* text = lua_tostring(state, 1);
        const std::string name = text ? text : "";
        return properties.find(name.c_str());
    }
    // Unlike cutsceneLuaIndex, conversion occurs BEFORE subtracting one.
    const int oneBased = integerResult(std::trunc(lua_tonumber(state, 1)));
    const int index = previousIndex(oneBased);
    if (properties.count() <= 0)
        return luaL_error(state, "array index '%d' out of bounds <empty array>!", oneBased);
    if (index < 0 || index >= properties.count())
        return luaL_error(state, "array index '%d' out of bounds [1..%d]!", oneBased, properties.count());
    return index;
}
int metadataIndex(lua_State* state, PropertyAccess& properties) {
    // 00707108/00707164: FST32 then FISTP with the active rounding mode,
    // rather than the truncation used for an array's direct element access.
    const float single = static_cast<float>(lua_tonumber(state, 2));
    const int oneBased = integerResult(std::nearbyint(double(single)));
    if (oneBased > 0) properties.count(); // The native result is deliberately unused.
    return previousIndex(oneBased);
}
PropertyAccess& checkedProperties(lua_State* state) {
    auto* properties = propertyArgument(state, 1);
    if (!properties) luaL_error(state, "null PropertiesAccess"); // native invalid dereference
    return *properties;
}
int isArray(lua_State* state) { // 00706940
    lua_pushboolean(state, checkedProperties(state).isArray()); return 1;
}
int subpropIsArray(lua_State* state) { // 0070706C
    auto& properties = checkedProperties(state);
    auto* child = properties.getObject(metadataIndex(state, properties));
    if (!child) return luaL_error(state, "null child PropertiesAccess"); // native invalid dereference
    lua_pushboolean(state, child->isArray()); return 1;
}
int getPropCount(lua_State* state) { // 007070D0
    lua_pushnumber(state, checkedProperties(state).count()); return 1;
}
int getPropName(lua_State* state) { // 00707108
    auto& properties = checkedProperties(state);
    lua_pushstring(state, properties.name(metadataIndex(state, properties))); return 1;
}
int getPropType(lua_State* state) { // 00707164
    auto& properties = checkedProperties(state);
    lua_pushnumber(state, static_cast<int>(properties.type(metadataIndex(state, properties)))); return 1;
}
LuaPropertyCodec& mathCodec(LuaPropertyCodec* codec) {
    if (!codec) throw std::logic_error("native Vector3/Color Lua codec is required for this property");
    return *codec;
}
PropertyAccess* directArgument(lua_State* state) {
    auto* storage = static_cast<PropertyUserdata*>(objectUserdata(state, 1, className));
    if (!storage) luaL_typerror(state, 1, className);
    if (!storage->pointer) luaL_error(state, "null PropertiesAccess"); // native invalid dereference
    return storage->pointer;
}
int index(lua_State* state) { // 0087BCF0
    auto* properties = directArgument(state);
    auto* codec = static_cast<LuaPropertyCodec*>(lua_touserdata(state, lua_upvalueindex(1)));
    lua_remove(state, 1);
    char failure[512]{};
    try {
        return propertyBinding.dispatch(state, *properties, codec, false);
    } catch (const std::exception& exception) { std::snprintf(failure, sizeof(failure), "%s", exception.what()); }
    lua_pushstring(state, failure); return lua_error(state);
}
int newIndex(lua_State* state) { // 0087B360
    auto* properties = directArgument(state);
    auto* codec = static_cast<LuaPropertyCodec*>(lua_touserdata(state, lua_upvalueindex(1)));
    lua_remove(state, 1);
    char failure[512]{};
    try {
        return propertyBinding.dispatch(state, *properties, codec, true);
    } catch (const std::exception& exception) { std::snprintf(failure, sizeof(failure), "%s", exception.what()); }
    lua_pushstring(state, failure); return lua_error(state);
}
int equal(lua_State* state) { // shared 00615ABC
    const auto* first = static_cast<PropertyUserdata*>(lua_touserdata(state, 1));
    const auto* second = static_cast<PropertyUserdata*>(lua_touserdata(state, 2));
    lua_pushboolean(state, first == second || (first && second && first->pointer == second->pointer)); return 1;
}
int toString(lua_State* state) { // 0087C854
    const auto* value = static_cast<PropertyUserdata*>(lua_touserdata(state, 1));
    if (value && value->pointer) {
        char text[96];
        std::snprintf(text, sizeof(text), "<PropertiesAccess (%llX)>",
            static_cast<unsigned long long>(reinterpret_cast<std::uintptr_t>(value->pointer)));
        lua_pushstring(state, text);
    }
    else lua_pushliteral(state, "<PropertiesAccess (NULL)>");
    return 1;
}
}

void PropertyAccess::pushLua(lua_State* state) { pushPropertyAccess(state, this); }
void PropertyAccess::pushObjectLua(lua_State* state) { pushLua(state); }
bool PropertyAccess::readLua(lua_State* state, LuaPropertyCodec* codec) { return readProperty(state, *this, codec); }
bool PropertyAccess::writeLua(lua_State* state, LuaPropertyCodec* codec) { return writeProperty(state, *this, codec); }
void pushPropertyAccess(lua_State* state, PropertyAccess* pointer) {
    if (!pointer) { lua_pushnil(state); return; }
    auto* value = static_cast<PropertyUserdata*>(lua_newuserdata(state, sizeof(PropertyUserdata)));
    value->pointer = pointer;
    luaL_getmetatable(state, className); lua_setmetatable(state, -2);
    pointer->noteLuaWrapper(); // 005D35A0 clears descriptor+0C after wrapping.
}
PropertyAccess* propertyArgument(lua_State* state, int argument) {
    lua_pushliteral(state, "__properties"); lua_gettable(state, argument);
    if (lua_isnil(state, -1)) { lua_pop(state, 1); return nullptr; }
    auto* value = static_cast<PropertyUserdata*>(objectUserdata(state, -1, className));
    if (!value) { luaL_typerror(state, -1, className); return nullptr; }
    auto* result = value->pointer; lua_remove(state, -1); return result;
}
bool readProperty(lua_State* state, PropertyAccess& properties, LuaPropertyCodec* codec) {
    const int index = propertyIndex(state, properties);
    if (index >= 0) {
        switch (properties.type(index)) {
        case PropertyType::Missing: break;
        case PropertyType::Boolean: lua_pushboolean(state, properties.getBoolean(index)); return true;
        case PropertyType::Integer: lua_pushnumber(state, properties.getInteger(index)); return true;
        case PropertyType::Real: lua_pushnumber(state, properties.getReal(index)); return true;
        case PropertyType::Vector: mathCodec(codec).pushVector(state, properties.getVector(index)); return true;
        case PropertyType::Color: mathCodec(codec).pushColor(state, properties.getColor(index)); return true;
        case PropertyType::String: lua_pushstring(state, properties.getString(index)); return true;
        case PropertyType::Object:
            if (auto* child = properties.getObject(index)) child->pushObjectLua(state); else lua_pushnil(state);
            return true;
        default: return true; // Native unknown nonzero type reports success without a push.
        }
    }
    const char* key = lua_tostring(state, 1);
    if (!key) key = "";
    if (std::strcmp(key, "__properties") == 0) { properties.pushLua(state); return true; }
    const struct { const char* name; lua_CFunction function; } methods[] = {
        {"isArray", isArray}, {"subpropIsArray", subpropIsArray}, {"getPropCount", getPropCount},
        {"getPropName", getPropName}, {"getPropType", getPropType}
    };
    for (const auto& method : methods) if (std::strcmp(key, method.name) == 0) {
        lua_pushcfunction(state, method.function); return true;
    }
    return false;
}
bool writeProperty(lua_State* state, PropertyAccess& properties, LuaPropertyCodec* codec) {
    const int index = propertyIndex(state, properties);
    if (index < 0) return false;
    bool assigned = false;
    switch (properties.type(index)) {
    case PropertyType::Missing: return false;
    case PropertyType::Boolean: assigned = properties.setBoolean(index, lua_toboolean(state, 2) != 0); break;
    case PropertyType::Integer: assigned = properties.setInteger(index, integerResult(std::trunc(lua_tonumber(state, 2)))); break;
    case PropertyType::Real: assigned = properties.setReal(index, static_cast<float>(lua_tonumber(state, 2))); break;
    case PropertyType::Vector: assigned = properties.setVector(index, mathCodec(codec).readVector(state, 2)); break;
    case PropertyType::Color: assigned = properties.setColor(index, mathCodec(codec).readColor(state, 2)); break;
    case PropertyType::String: assigned = properties.setString(index, lua_tostring(state, 2)); break;
    case PropertyType::Object: break; // The native interface has no object setter.
    default: return true;
    }
    if (!assigned) luaL_error(state, "cannot assign read-only property '%s'", lua_tostring(state, 1));
    return true;
}
bool readArrayProperty(lua_State* state, PropertyAccess& properties, LuaPropertyCodec* codec) {
    const char* key = lua_tostring(state, 1);
    if (key && std::strcmp(key, "count") == 0) { lua_pushnumber(state, properties.count()); return true; }
    return readProperty(state, properties, codec);
}
bool writeArrayProperty(lua_State* state, PropertyAccess& properties, LuaPropertyCodec* codec) {
    const char* key = lua_tostring(state, 1);
    if (key && std::strcmp(key, "count") == 0) { luaL_error(state, "cannot assign to this field!"); return false; }
    return writeProperty(state, properties, codec);
}
void registerPropertyBindings(lua_State* state, LuaPropertyCodec* codec) {
    ensureGlobalTable(state, className, false);
    luaL_newmetatable(state, className);
    lua_pushliteral(state, "__metatable"); lua_getglobal(state, className); lua_settable(state, -3);
    lua_pushliteral(state, "__name"); lua_pushstring(state, className); lua_settable(state, -3);
    lua_pushliteral(state, "__parent"); lua_pushliteral(state, ""); lua_settable(state, -3);
    lua_pushliteral(state, "__eq"); lua_pushcfunction(state, equal); lua_settable(state, -3);
    lua_pushliteral(state, "__tostring"); lua_pushcfunction(state, toString); lua_settable(state, -3);
    lua_pushliteral(state, "__index"); lua_pushlightuserdata(state, codec); lua_pushcclosure(state, index, 1); lua_settable(state, -3);
    lua_pushliteral(state, "__newindex"); lua_pushlightuserdata(state, codec); lua_pushcclosure(state, newIndex, 1); lua_settable(state, -3);
    lua_pop(state, 1); // No __gc: descriptor ownership belongs to its native holder.
}
}
