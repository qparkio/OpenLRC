#include "LuaColorObjectPredicate.h"
extern "C" {
#include "vendor/lua-5.0.2/include/lauxlib.h"
}

namespace dagor::script {
const LuaObjectPredicateNames& gameLuaObjectPredicateNames() noexcept {
    static const LuaObjectPredicateNames names{"Color", "__name", "__parent"};
    return names;
}

namespace {
void assignStackName(lua_State* state, lrc::foundation::StringBuffer& name) {
    name.Assign("");
    if (lua_type(state, -1) != LUA_TNIL) {
        name.Assign(lua_tostring(state, -1));
    }
}

bool liveObject(void* storage) {
    return storage && *static_cast<void**>(storage) != nullptr;
}
void* findColorObjectStorage(lua_State* state, int index,
    lrc::foundation::ContainerAllocator*& currentStrings,
    const LuaObjectPredicateNames& names) {
    if (lua_type(state, index) == LUA_TNIL) return nullptr;

    void* storage;
    {
        lrc::foundation::StringBuffer color(*currentStrings);
        color.Assign(names.color);
        storage = luaL_checkudata(state, index, color.CStr());
    }
    if (storage) return storage;
    if (!lua_getmetatable(state, index)) return nullptr;

    const int metatableIndex = lua_gettop(state);
    lua_pushstring(state, names.actualName);
    lua_gettable(state, metatableIndex);
    lrc::foundation::StringBuffer actualName(*currentStrings);
    assignStackName(state, actualName);
    lua_settop(state, -3);

    if (actualName.Length() == 0) return nullptr;
    storage = luaL_checkudata(state, index, actualName.CStr());
    if (storage) return storage;

    const int before = lua_gettop(state);
    luaL_getmetatable(state, actualName.CStr());
    const int registryMetatableIndex = lua_gettop(state);
    if (registryMetatableIndex == before) return nullptr;
    lua_pushstring(state, names.parentName);
    lua_gettable(state, registryMetatableIndex);
    lrc::foundation::StringBuffer parentName(*currentStrings);
    assignStackName(state, parentName);
    lua_settop(state, -3);
    if (parentName.Length() == 0) return nullptr;
    storage = findUserdata(state, index, parentName.CStr(), currentStrings);
    return storage;
}
}

bool hasLiveColorObject(lua_State* state, int index,
    lrc::foundation::ContainerAllocator*& currentStrings,
    const LuaObjectPredicateNames& names) {
    // Native loads the object pointer only after all temporary Strings release.
    return liveObject(findColorObjectStorage(state, index, currentStrings, names));
}

} // namespace dagor::script
