#include "WidgetLayoutLuaBridge.h"
#include "../ScriptSys/GameLuaRuntime.h"
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::gui {
namespace {
struct TemporaryName {
    foundation::GlobalNameMap*& names;
    std::int32_t value;
    bool armed = true;
    ~TemporaryName() {
        if (armed && value != -1) names->Release(value);
    }
    void Release() {
        armed = false;
        if (value != -1) names->Release(value);
    }
};
std::int32_t ReadName(lua_State* state, WidgetLayoutLuaContext& bindings) {
    const int type = lua_type(state, 1);
    if (type == LUA_TNUMBER) {
        const auto id = static_cast<std::int32_t>(lua_tonumber(state, 1));
        if (bindings.names->ReferenceCount(id) <= 0) return -1;
        bindings.names->AddRef(id);
        return id;
    }
    if (type == LUA_TSTRING) {
        const char* text = lua_tostring(state, 1);
        return bindings.names->Acquire(text);
    }
    return -1;
}
void MissingChild(WidgetLayoutNode& node, lua_State* state,
    std::int32_t id, WidgetLayoutLuaContext& bindings) {
    const char* requested = bindings.names->Name(id);
    const char* owner = bindings.names->Name(node.properties.nameId);
    constexpr const char* format = "Can't find GuiVisual '%s' in sub-tree of '%s'";
    {
        foundation::StringBuffer diagnostic(*bindings.currentStrings);
        foundation::StringPrintf(diagnostic, bindings.formatting, 200,
            format, requested, owner);
    }
    luaL_where(state, 1);
    lua_pushfstring(state, format, requested, owner);
    lua_concat(state, 2);
    throw dagor::script::GameLuaError(state, LUA_ERRRUN);
}
}
int SetWidgetLuaVisible(WidgetLayoutNode& node, lua_State* state) {
    if (lua_gettop(state) <= 0) node.properties.flags &= ~1u;
    else SetWidgetGeometryVisible(node.properties, lua_toboolean(state, 1) != 0);
    return 0;
}
int SetWidgetLuaHidden(WidgetLayoutNode& node, lua_State* state) {
    const bool hidden = lua_gettop(state) <= 0 || lua_toboolean(state, 1) != 0;
    SetWidgetGeometryVisible(node.properties, !hidden);
    return 0;
}
int FindWidgetLuaChild(WidgetLayoutNode& node, lua_State* state,
    WidgetLayoutLuaContext& bindings) {
    TemporaryName name{bindings.names, ReadName(state, bindings)};
    auto* child = bindings.find(bindings.context, node, name.value);
    if (child) bindings.apply(bindings.context, *child, state);
    else lua_pushnil(state);
    name.Release();
    return 1;
}
int RequireWidgetLuaChild(WidgetLayoutNode& node, lua_State* state,
    WidgetLayoutLuaContext& bindings) {
    TemporaryName name{bindings.names, ReadName(state, bindings)};
    auto* child = bindings.find(bindings.context, node, name.value);
    if (!child) MissingChild(node, state, name.value, bindings);
    bindings.apply(bindings.context, *child, state);
    name.Release();
    return 1;
}
}
