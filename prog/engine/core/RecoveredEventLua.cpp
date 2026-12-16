#include "RecoveredEvents.h"
#include "../recovery/foundation.h"
#include "../ScriptSys/LuaUserdata.h"
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::events {
void* FindHandlerUserdataLua(lua_State* state, int index, const char* typeName, EventLuaContext& context) {
    // Shared getCast family already owns native 00702900; this is an explicit
    // composition adapter to its engine-allocation profile, not another claim.
    return dagor::script::findUserdata(state, index, typeName, context.strings);
}
void* ReadEventHandlerArgumentLua(lua_State* state, int index, EventLuaContext& context) {
    if (lua_type(state, index) == LUA_TNIL) return nullptr;
    void* userdata;
    {
        foundation::StringBuffer expected(*context.strings);
        expected.Assign("EventHandlerNode");
        userdata = luaL_checkudata(state, index, expected.CStr());
    }
    if (!userdata && lua_getmetatable(state, index)) {
        const auto tableIndex = lua_gettop(state);
        lua_pushliteral(state, "__name");
        lua_gettable(state, tableIndex);
        foundation::StringBuffer actual(*context.strings);
        actual.Assign("");
        if (lua_type(state, -1) != LUA_TNIL) actual.Assign(lua_tostring(state, -1));
        lua_settop(state, -3);
        if (actual.Length()) userdata = FindHandlerUserdataLua(state, index, actual.CStr(), context);
    }
    if (!userdata) {
        foundation::StringBuffer expected(*context.strings);
        expected.Assign("EventHandlerNode");
        luaL_argerror(state, index, expected.CStr());
        throw foundation::StreamError("native Event handler argument error unexpectedly returned");
    }
    return *static_cast<void**>(userdata);
}
void ConstructEventFromLua(EventRecord& event, lua_State* state, foundation::GlobalNameMap& classes, EventLuaContext& context) {
    event.virtualTable = 0x009d6218;
    event.handler = nullptr;
    event.propagation = 0;
    event.eventClass = -1;
    const auto count = lua_gettop(state);
    if (count <= 0) return;
    const auto eventClass = ReadEventClassLua(state, 1, classes);
    const auto oldClass = event.eventClass;
    event.eventClass = eventClass;
    classes.AddRef(eventClass);
    if (oldClass != -1) classes.Release(oldClass);
    if (eventClass != -1) classes.Release(eventClass);
    if (count < 2) return;
    event.handler = ReadEventHandlerArgumentLua(state, 2, context);
    if (count >= 3) event.propagation = lua_toboolean(state, 3) != 0;
}
void ConstructDefaultPropagatingEventFromLua(EventRecord& event, lua_State* state, foundation::GlobalNameMap& classes, EventLuaContext& context) {
    ConstructEventFromLua(event, state, classes, context);
    event.virtualTable = 0x009e7a20;
    if (lua_gettop(state) < 3) event.propagation = 1;
}
} // namespace lrc::events
