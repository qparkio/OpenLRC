#include "ScriptRuntime.h"

extern "C" {
#include "vendor/lua-5.0.2/include/lualib.h"
}

namespace dagor::script {

void openStandardLibraries(lua_State* state) {
    // 0061954C opens exactly these six libraries, with a stack reset after
    // each. Lua 5.0.2 has no luaL_openlibs; native does not open loadlib here.
    const lua_CFunction libraries[]={luaopen_base,luaopen_table,luaopen_io,
        luaopen_string,luaopen_math,luaopen_debug};
    for(lua_CFunction open:libraries) { open(state);lua_settop(state,0); }
}

void registerGlobal(lua_State* state,const char* name,lua_CFunction function) {
    lua_pushstring(state,name);
    lua_pushcclosure(state,function,0);
    lua_settable(state,LUA_GLOBALSINDEX);
}

void ensureGlobalTable(lua_State* state,const char* name,bool replace) {
    if(!replace) {
        lua_pushstring(state,name);
        lua_rawget(state,LUA_GLOBALSINDEX);
        const bool exists=lua_type(state,-1)!=LUA_TNIL;
        lua_pop(state,1);
        if(exists) return;
    }
    lua_pushstring(state,name);
    lua_newtable(state);
    lua_settable(state,LUA_GLOBALSINDEX);
}

void registerTableFunction(lua_State* state,const char* table,
    const char* name,lua_CFunction function) {
    lua_pushstring(state,table);
    lua_gettable(state,LUA_GLOBALSINDEX);
    lua_pushstring(state,name);
    lua_pushcclosure(state,function,0);
    lua_settable(state,-3);
    lua_pop(state,1);
}

bool callGlobalIfPresent(lua_State* state,const char* name) {
    lua_pushstring(state,name);
    lua_rawget(state,LUA_GLOBALSINDEX);
    if(lua_type(state,-1)==LUA_TNIL) { lua_pop(state,1);return false; }
    // Native tests nil, not isfunction. A present non-callable value raises
    // the ordinary Lua call error; a recovering caller must use pcall.
    lua_call(state,0,0);
    return true;
}

bool callTableFunctionIfPresent(lua_State* state,const char* table,const char* function) {
    lua_pushstring(state,table);
    lua_rawget(state,LUA_GLOBALSINDEX);
    bool called=false;
    if(lua_type(state,-1)!=LUA_TNIL) {
        lua_pushstring(state,function);
        lua_rawget(state,-2);
        if(lua_type(state,-1)!=LUA_TNIL) {
            lua_call(state,0,0); // no implicit table/self argument in original
            called=true;
        } else lua_pop(state,1);
    }
    lua_pop(state,1);
    return called;
}

void setGlobalNumber(lua_State* state,const char* name,lua_Number value) {
    // Native 00619744 deliberately leaves settable's metamethod handling on.
    lua_pushnumber(state,value);
    lua_pushstring(state,name);
    lua_insert(state,-2);
    lua_settable(state,LUA_GLOBALSINDEX);
}

const char* errorDescription(int status,const char* stackMessage) {
    switch(status) {
        case LUA_ERRRUN: return stackMessage ? stackMessage : "(Lua run-time error)";
        case LUA_ERRSYNTAX: return stackMessage ? stackMessage : "(Lua syntax error)";
        case LUA_ERRMEM: return "not enough memory";
        case LUA_ERRERR: return "error in Lua error handling";
        default: return "(unknown error)";
    }
}

} // namespace dagor::script
