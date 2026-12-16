#include "LuaUserdata.h"
#include "../recovery/foundation_containers.h"
#include <string>
extern "C" {
#include "vendor/lua-5.0.2/include/lauxlib.h"
}
namespace dagor::script {
namespace {
struct HostParentName {
    std::string text;
    HostParentName(lua_State* state, lrc::foundation::ContainerAllocator**) {
        const char* value = lua_tostring(state, -1);
        text = value ? value : "";
    }
    const char* c_str() const {return text.c_str();}
    bool empty() const {return text.empty();}
};
struct EngineParentName {
    lrc::foundation::StringBuffer text;
    EngineParentName(lua_State* state, lrc::foundation::ContainerAllocator** currentStrings)
        : text(**currentStrings) {
        text.Assign("");
        if (lua_type(state, -1) != LUA_TNIL) text.Assign(lua_tostring(state, -1));
    }
    const char* c_str() const {return text.CStr();}
    bool empty() const {return text.Length() == 0;}
};
template<class ParentName>
void* findUserdataImpl(lua_State* state, int index, const char* typeName,
        lrc::foundation::ContainerAllocator** currentStrings) {
    if (!typeName || !*typeName) return nullptr;
    if (void* object = luaL_checkudata(state, index, typeName)) return object;
    const int top = lua_gettop(state);
    luaL_getmetatable(state, typeName);
    if (lua_gettop(state) == top) return nullptr;
    lua_pushliteral(state, "__parent"); lua_gettable(state, -2);
    ParentName parent(state, currentStrings);
    lua_settop(state, top);
    return parent.empty() ? nullptr : findUserdataImpl<ParentName>(state, index, parent.c_str(), currentStrings);
}
}
void* findUserdata(lua_State* state, int index, const char* typeName) {
    return findUserdataImpl<HostParentName>(state, index, typeName, nullptr);
}
void* findUserdata(lua_State* state, int index, const char* typeName,
        lrc::foundation::ContainerAllocator*& currentStrings) {
    return findUserdataImpl<EngineParentName>(state, index, typeName, &currentStrings);
}
void* objectUserdata(lua_State* state, int index, const char* expected) {
    if (lua_isnil(state, index)) return nullptr;
    if (void* object = luaL_checkudata(state, index, expected)) return object;
    if (!lua_getmetatable(state, index)) return nullptr;
    lua_pushliteral(state, "__name"); lua_gettable(state, -2);
    const char* text = lua_tostring(state, -1);
    const std::string name = text ? text : "";
    lua_pop(state, 2);
    return name.empty() ? nullptr : findUserdata(state, index, name.c_str());
}
}
