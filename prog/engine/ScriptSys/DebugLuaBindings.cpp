#include "DebugLuaBindings.h"
#include "LuaMathValues.h"
#include <stdexcept>

namespace dagor::script {
namespace {
char contextKey;
constexpr const char* source = "../..\\prog/engine/ScriptSys\\ScriptSys.cpp";
DebugLuaContext& context(lua_State* state) {
    lua_pushlightuserdata(state, &contextKey);
    lua_rawget(state, LUA_REGISTRYINDEX);
    auto* result = static_cast<DebugLuaContext*>(lua_touserdata(state, -1));
    lua_pop(state, 1);
    if (!result) throw std::logic_error("DebugLuaContext must be bound before debug callbacks");
    return *result;
}
int debug(lua_State* state) { // 00617CB4
    if (lua_gettop(state) == 1) (void)lua_tostring(state, 1);
    return 0;
}
int log(lua_State* state) { // 00617CD4
    if (lua_gettop(state) == 2) {
        (void)lua_tonumber(state, 1);
        (void)lua_tostring(state, 2);
    }
    return 0;
}
int scriptLog(lua_State* state) { // 00617D04
    const int count = lua_gettop(state);
    if (count == 1) (void)lua_tostring(state, 1);
    else if (count == 2) {
        (void)lua_tonumber(state, 1);
        (void)lua_tostring(state, 2);
    }
    return 0;
}
int fatal(lua_State* state) { // 0061A470
    if (lua_gettop(state) == 1) {
        auto& host = context(state);
        host.diagnostics.SetContext(source, 186);
        // Native passes the Lua text as a FORMAT, without variadic arguments.
        // Do not replace it with "%s": that would change original behavior.
        host.diagnostics.FatalWithShutdown(lua_tostring(state, 1));
    }
    return 0;
}
int screenLog(lua_State* state) { // 00617DA0
    if (lua_gettop(state) == 1) {
        const char* text = lua_tostring(state, 1);
        context(state).screen.append(text, 0, 0, 0xffffffffu);
    }
    return 0;
}
int screenLogColor(lua_State* state) { // 00617D4C
    if (lua_gettop(state) == 2) {
        const std::uint32_t color = readColor(state, 1);
        const char* text = lua_tostring(state, 2);
        context(state).screen.append(text, 0, 0, color);
    }
    return 0;
}
int flush(lua_State*) { return 0; } // 007EF7E8, actual release no-op
}
void bindDebugLuaContext(lua_State* state, DebugLuaContext& host) {
    lua_pushlightuserdata(state, &contextKey);
    lua_pushlightuserdata(state, &host);
    lua_rawset(state, LUA_REGISTRYINDEX);
}
int registerDebugLuaBindings(lua_State* state) {
    // Native looks up dagor anew for every field and uses zero-upvalue closures.
    const char* names[] = {"__DEBUG", "__LOG", "__SCRIPTLOG", "__FATAL",
        "__SCREENLOG", "__SCREENLOGC", "debugFlush"};
    const lua_CFunction functions[] = {debug, log, scriptLog, fatal,
        screenLog, screenLogColor, flush};
    for (int i = 0; i != 7; ++i) {
        lua_getglobal(state, "dagor");
        lua_pushstring(state, names[i]);
        lua_pushcfunction(state, functions[i]);
        lua_settable(state, -3);
        lua_pop(state, 1);
    }
    return 0;
}
int debugLuaPanic(lua_State* state) {
    auto& host = context(state);
    inspectGameLuaStack(host.runtime, state);
    host.diagnostics.SetContext(source, 596);
    host.diagnostics.FatalWithShutdown("Fatal error in C++ program occuried. Script stopped!\n"
        "(see scriptlog & debug files for details)");
    return 0;
}
}
