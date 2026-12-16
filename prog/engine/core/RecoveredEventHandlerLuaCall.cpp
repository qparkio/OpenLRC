#include "RecoveredEventHandlerLuaCall.h"
#include "../recovery/foundation.h"
#include "../ScriptSys/LuaUserdata.h"
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::events {
namespace {
EventRecord* ReadEventArgument(lua_State* state, EventLuaContext& context) {
    if (lua_type(state, 1) == LUA_TNIL) return nullptr;
    void* userdata;
    {
        foundation::StringBuffer expected(*context.strings);
        expected.Assign("Event");
        userdata = luaL_checkudata(state, 1, expected.CStr());
    }
    if (!userdata && lua_getmetatable(state, 1)) {
        const auto tableIndex = lua_gettop(state);
        lua_pushliteral(state, "__name");
        lua_gettable(state, tableIndex);
        foundation::StringBuffer actual(*context.strings);
        actual.Assign("");
        if (lua_type(state, -1) != LUA_TNIL) actual.Assign(lua_tostring(state, -1));
        lua_settop(state, -3);
        if (actual.Length()) {
            // Canonical getCast family owns 00700D50. The engine String profile
            // preserves its recursive allocator selection and OOM semantics.
            userdata = dagor::script::findUserdata(state, 1, actual.CStr(), context.strings);
        }
    }
    if (!userdata) {
        foundation::StringBuffer expected(*context.strings);
        expected.Assign("Event");
        luaL_argerror(state, 1, expected.CStr());
        throw foundation::StreamError("native Event argument error unexpectedly returned");
    }
    return *static_cast<EventRecord**>(userdata);
}
}
int HandleEventFromLua(lua_State* state, EventHandlerNodeRecord& receiver,
        EventLuaContext& context, HandlerEventLuaBinding binding) {
    auto* event = ReadEventArgument(state, context);
    const auto result = binding.handle(binding.context, receiver, event, nullptr);
    lua_pushnumber(state, result);
    return 1;
}
} // namespace lrc::events
