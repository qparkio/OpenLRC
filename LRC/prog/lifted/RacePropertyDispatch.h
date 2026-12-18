#pragma once
#include "RacePropertyViews.h"
#include "recovery/foundation_datablock.h"
#include <cmath>
#include <cstdlib>
#include <limits>

namespace {
// The race objects use a 32-slot Win32 interface. It has eight DObject
// methods before the property API and cannot be cast to script::PropertyAccess.
struct RaceProperties;
using PropertyKind = dagor::script::PropertyType;
using PropertyBlock = lrc::foundation::DataBlock;
struct RacePropertyMethods {
    void* objectMethods[8];
    Byte (__thiscall* isArray)(RaceProperties*);
    int (__thiscall* count)(RaceProperties*);
    PropertyKind (__thiscall* type)(RaceProperties*, int);
    const char* (__thiscall* name)(RaceProperties*, int);
    int (__thiscall* find)(RaceProperties*, const char*);
    Byte (__thiscall* boolean)(RaceProperties*, int);
    int (__thiscall* integer)(RaceProperties*, int);
    float (__thiscall* real)(RaceProperties*, int);
    LuaVector* (__thiscall* vector)(RaceProperties*, LuaVector*, int);
    Word* (__thiscall* color)(RaceProperties*, Word*, int);
    const char* (__thiscall* string)(RaceProperties*, int);
    RaceProperties* (__thiscall* child)(RaceProperties*, int);
    Byte (__thiscall* setBoolean)(RaceProperties*, int, Byte);
    Byte (__thiscall* setInteger)(RaceProperties*, int, int);
    Byte (__thiscall* setReal)(RaceProperties*, int, float);
    Byte (__thiscall* setVector)(RaceProperties*, int, const LuaVector*);
    Byte (__thiscall* setColor)(RaceProperties*, int, Word);
    Byte (__thiscall* setString)(RaceProperties*, int, const char*);
    void (__thiscall* load)(RaceProperties*, const PropertyBlock*);
    Byte (__thiscall* loadChild)(RaceProperties*, const PropertyBlock*);
    void (__thiscall* push)(RaceProperties*, lua_State*);
    Byte (__thiscall* read)(RaceProperties*, lua_State*);
    Byte (__thiscall* write)(RaceProperties*, lua_State*);
    void (__thiscall* pushObject)(RaceProperties*, lua_State*);
};
struct RaceProperties { const RacePropertyMethods* methods; };
static_assert(sizeof(RacePropertyMethods) == 0x80);
static_assert(offsetof(RacePropertyMethods, load) == 0x68);

int __fastcall findRaceProperty(RaceProperties* self, void*, const char* key) {
    if (!key) return -1;
    const int count = self->methods->count(self);
    for (int i = 0; i < count; ++i) {
        const char* name = self->methods->name(self, i);
        if (name && std::strcmp(name, key) == 0) return i;
    }
    return -1;
}
int __fastcall findRaceArrayIndex(RaceProperties*, void*, const char* key) {
    if (!key || !*key) return -1;
    char* end = nullptr;
    const auto index = std::strtol(key, &end, 10);
    return *end ? -1 : index;
}
int __fastcall loadRacePropertyChild(RaceProperties* self, void*, const PropertyBlock* block) {
    const int id = self->methods->find(self, block->BlockName());
    if (id < 0 || self->methods->type(self, id) != PropertyKind::Object) return 0;
    auto* child = self->methods->child(self, id);
    if (!child) return 0;
    child->methods->load(child, block);
    return 1;
}
void __fastcall loadRaceProperties(RaceProperties* self, void*, const PropertyBlock* block) {
    using lrc::foundation::ParamType;
    const int count = block->ParamCount();
    for (int i = 0; i < count; ++i) {
        const auto* methods = self->methods;
        const int id = methods->find(self, block->ParamName(i));
        if (id < 0) continue;
        // Loading uses the stored type, even if the property rejects it.
        switch (block->GetParamType(i)) {
        case ParamType::String: methods->setString(self, id, block->GetStr(i)); break;
        case ParamType::Int: methods->setInteger(self, id, block->GetInt(i)); break;
        case ParamType::Real: methods->setReal(self, id, block->GetReal(i)); break;
        case ParamType::Bool: methods->setBoolean(self, id, block->GetBool(i) != 0); break;
        case ParamType::Point3: {
            const auto v = block->GetPoint3(i);
            const LuaVector value{v.x, v.y, v.z};
            methods->setVector(self, id, &value);
            break;
        }
        case ParamType::Color: {
            const auto c = block->GetColor(i);
            methods->setColor(self, id, Word(c.b) | Word(c.g) << 8 | Word(c.r) << 16 | Word(c.a) << 24);
            break;
        }
        default: break;
        }
    }
    const int children = block->BlockCount();
    for (int i = 0; i < children; ++i)
        if (auto* child = block->GetBlock(i)) self->methods->loadChild(self, child);
}

void __fastcall pushRacePropertyObject(RaceProperties* self, void*, lua_State* state) {
    self->methods->push(self, state);
}
RaceProperties* luaPropertiesArgument(lua_State* state) {
    lua_pushliteral(state, "__properties");
    lua_gettable(state, 1);
    auto** storage = static_cast<RaceProperties**>(
        dagor::script::objectUserdata(state, -1, "PropertiesAccess"));
    if (!storage) luaL_typerror(state, -1, "PropertiesAccess");
    auto* self = *storage;
    lua_pop(state, 1);
    if (!self) luaL_error(state, "null PropertiesAccess");
    return self;
}
int propertyInteger(double n) {
    // FISTP returns the integer indefinite value on overflow or NaN.
    if (!(n >= -2147483648. && n <= 2147483647.)) return (std::numeric_limits<int>::min)();
    return static_cast<int>(n);
}
int metadataId(lua_State* state, RaceProperties* self) {
    const float number = static_cast<float>(lua_tonumber(state, 2));
    const int index = propertyInteger(std::nearbyint(double(number)));
    if (index > 0) self->methods->count(self);
    return static_cast<int>(static_cast<unsigned>(index) - 1);
}
int luaPropertiesIsArray(lua_State* state) {
    auto* self = luaPropertiesArgument(state);
    lua_pushboolean(state, self->methods->isArray(self));
    return 1;
}
int luaChildIsArray(lua_State* state) {
    auto* self = luaPropertiesArgument(state);
    auto* child = self->methods->child(self, metadataId(state, self));
    if (!child) return luaL_error(state, "null child PropertiesAccess");
    lua_pushboolean(state, child->methods->isArray(child));
    return 1;
}
int luaPropertyCount(lua_State* state) {
    auto* self = luaPropertiesArgument(state);
    lua_pushnumber(state, self->methods->count(self));
    return 1;
}
int luaPropertyName(lua_State* state) {
    auto* self = luaPropertiesArgument(state);
    lua_pushstring(state, self->methods->name(self, metadataId(state, self)));
    return 1;
}
int luaPropertyType(lua_State* state) {
    auto* self = luaPropertiesArgument(state);
    lua_pushnumber(state, static_cast<int>(self->methods->type(self, metadataId(state, self))));
    return 1;
}
int racePropertyId(RaceProperties* self, lua_State* state) {
    if (!self->methods->isArray(self)) {
        const char* name = lua_tostring(state, 1);
        return self->methods->find(self, name ? name : "");
    }
    const int index = propertyInteger(std::trunc(lua_tonumber(state, 1)));
    const int count = self->methods->count(self);
    if (count <= 0) return luaL_error(state, "array index '%d' out of bounds <empty array>!", index);
    if (index <= 0 || index > count)
        return luaL_error(state, "array index '%d' out of bounds [1..%d]!", index, count);
    return index - 1;
}
int __fastcall readRaceProperty(RaceProperties* self, void*, lua_State* state) {
    const int id = racePropertyId(self, state);
    const auto* methods = self->methods;
    if (id >= 0) {
        switch (methods->type(self, id)) {
        case PropertyKind::Missing: break;
        case PropertyKind::Boolean: lua_pushboolean(state, methods->boolean(self, id)); return 1;
        case PropertyKind::Integer: lua_pushnumber(state, methods->integer(self, id)); return 1;
        case PropertyKind::Real: lua_pushnumber(state, methods->real(self, id)); return 1;
        case PropertyKind::Vector: {
            LuaVector result;
            methods->vector(self, &result, id);
            dagor::script::pushVector3(state, result);
            return 1;
        }
        case PropertyKind::Color: {
            Word result;
            methods->color(self, &result, id);
            dagor::script::pushColor(state, result);
            return 1;
        }
        case PropertyKind::String: lua_pushstring(state, methods->string(self, id)); return 1;
        case PropertyKind::Object:
            if (auto* child = methods->child(self, id)) child->methods->pushObject(child, state);
            else lua_pushnil(state);
            return 1;
        default: return 1;
        }
    }
    const char* key = lua_tostring(state, 1);
    if (!key) return 0;
    if (std::strcmp(key, "__properties") == 0) {
        methods->push(self, state);
        return 1;
    }
    const struct { const char* key; lua_CFunction function; } metadata[] = {
        {"isArray", luaPropertiesIsArray}, {"subpropIsArray", luaChildIsArray},
        {"getPropCount", luaPropertyCount}, {"getPropName", luaPropertyName},
        {"getPropType", luaPropertyType}
    };
    for (const auto& entry : metadata) {
        if (std::strcmp(key, entry.key) != 0) continue;
        lua_pushcfunction(state, entry.function);
        return 1;
    }
    return 0;
}
int __fastcall writeRaceProperty(RaceProperties* self, void*, lua_State* state) {
    const int id = racePropertyId(self, state);
    if (id < 0) return 0;
    const auto* methods = self->methods;
    Byte ok = 0;
    switch (methods->type(self, id)) {
    case PropertyKind::Missing: return 0;
    case PropertyKind::Boolean: ok = methods->setBoolean(self, id, lua_toboolean(state, 2) != 0); break;
    case PropertyKind::Integer:
        ok = methods->setInteger(self, id, propertyInteger(std::trunc(lua_tonumber(state, 2))));
        break;
    case PropertyKind::Real: ok = methods->setReal(self, id, static_cast<float>(lua_tonumber(state, 2))); break;
    case PropertyKind::Vector: {
        const auto v = dagor::script::readVector3(state, 2);
        ok = methods->setVector(self, id, &v);
        break;
    }
    case PropertyKind::Color: ok = methods->setColor(self, id, dagor::script::readColor(state, 2)); break;
    case PropertyKind::String: ok = methods->setString(self, id, lua_tostring(state, 2)); break;
    case PropertyKind::Object: break;
    default: return 1;
    }
    if (!ok) luaL_error(state, "cannot assign read-only property '%s'", lua_tostring(state, 1));
    return 1;
}
int __fastcall readRaceArray(RaceProperties* self, void*, lua_State* state) {
    const char* key = lua_tostring(state, 1);
    if (key && std::strcmp(key, "count") == 0) {
        lua_pushnumber(state, self->methods->count(self));
        return 1;
    }
    return readRaceProperty(self, nullptr, state);
}
int __fastcall writeRaceArray(RaceProperties* self, void*, lua_State* state) {
    const char* key = lua_tostring(state, 1);
    if (key && std::strcmp(key, "count") == 0)
        return luaL_error(state, "cannot assign to this field!");
    return writeRaceProperty(self, nullptr, state);
}
} // namespace
