// Compatibility facade backed by the real Lua 5.0.2 VM. Native contracts and
// their EXE addresses are in ScriptSys/ScriptRuntime.cpp and the recovery audit.
#include "include/dagor_script.h"
#include "ScriptSys/ScriptRuntime.h"
#include <cstdio>
#include <cstring>
#include <exception>

extern "C" {
#include "ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace {
int NativeCallback(lua_State* state) {
    ScriptCFunction function=nullptr;
    std::memcpy(&function,lua_touserdata(state,lua_upvalueindex(1)),sizeof(function));
    // Leave the C++ catch before Lua longjmps. No live std::string or exception
    // object is skipped, and C++ exceptions cannot unwind through the C VM.
    char error[512]{};
    try { return function(state); }
    catch(const std::exception& exception) {
        std::snprintf(error,sizeof(error),"C++ script callback: %s",exception.what());
    }
    catch(...) { std::snprintf(error,sizeof(error),"C++ script callback failed"); }
    lua_pushstring(state,error);
    return lua_error(state);
}

int InvokeGlobal(lua_State* state) {
    const char* name=lua_tostring(state,1);
    if(!lua_toboolean(state,2)) {
        lua_pushboolean(state,dagor::script::callGlobalIfPresent(state,name));
        return 1;
    }
    // The one-string event adapter is this facade's compatibility API. The
    // engine's event subscription graph is a separate, unrecovered subsystem.
    lua_getglobal(state,name);
    if(lua_isnil(state,-1)) { lua_pop(state,1);lua_pushboolean(state,0);return 1; }
    lua_pushvalue(state,3);
    lua_call(state,1,0);
    lua_pushboolean(state,1);
    return 1;
}

int Panic(lua_State* state) {
    ScriptSys::getInstance().handlePanic(lua_tostring(state,-1));
    return 0;
}
}

ScriptSys& ScriptSys::getInstance() { static ScriptSys instance;return instance; }
ScriptSys::ScriptSys() : luaState(nullptr),initialized(false),lastStatus(0) {}
ScriptSys::~ScriptSys() { shutdown(); }

bool ScriptSys::fail(const char* message,int status) {
    lastError=message ? message : "script error";lastStatus=status;return false;
}

bool ScriptSys::init() {
    if(initialized) return true;
    lua_State* state=lua_open();
    if(!state) return fail("not enough memory",LUA_ERRMEM);
    luaState=state;
    lua_atpanic(state,Panic);
    dagor::script::openStandardLibraries(state);
    initialized=true;lastStatus=0;lastError.clear();
    for(const auto& entry:registeredFuncs) bindFunction(entry.first.c_str(),entry.second);
    return true;
}

bool ScriptSys::initGame(const char* directory,ScriptCFunction debug,
    ScriptCFunction system,ScriptCFunction gui) {
    // Native 0061954C requires the actual three host adapters and common.lua.
    // An unavailable adapter must not be represented by a no-op success stub.
    if(!directory || !*directory || !debug || !system || !gui)
        return fail("game scripting requires a script directory and all three native registrars",LUA_ERRRUN);
    shutdown();
    if(!init()) return false;
    registerFunction("__registerDebugFunctions",debug);
    registerFunction("__registerSystemFunctions",system);
    registerFunction("__registerGUIFunctions",gui);
    std::string path=directory;
    if(path.back()!='/' && path.back()!='\\') path+='/';
    path+="common.lua";
    if(runScript(path.c_str())) return true;
    const std::string error=lastError;const int status=lastStatus;
    shutdown();lastError=error;lastStatus=status;
    return false;
}

void ScriptSys::shutdown() {
    if(luaState) lua_close(static_cast<lua_State*>(luaState));
    luaState=nullptr;initialized=false;registeredFuncs.clear();
    lastError.clear();lastStatus=0;
}

bool ScriptSys::finishCall(int status,int previousTop) {
    lua_State* state=static_cast<lua_State*>(luaState);
    lastStatus=status;lastError.clear();
    if(status) {
        const char* message=lua_tostring(state,-1);
        lastError=message ? message : dagor::script::errorDescription(status,nullptr);
    }
    lua_settop(state,previousTop);
    return status==0;
}

bool ScriptSys::runScript(const char* filename) {
    if(!initialized || !filename) return fail("script VM is not initialized or filename is null",LUA_ERRFILE);
    lua_State* state=static_cast<lua_State*>(luaState);
    const int top=lua_gettop(state);
    int status=luaL_loadfile(state,filename);
    if(!status) status=lua_pcall(state,0,0,0);
    return finishCall(status,top);
}

bool ScriptSys::runString(const char* code) {
    if(!initialized || !code) return fail("script VM is not initialized or source is null",LUA_ERRRUN);
    lua_State* state=static_cast<lua_State*>(luaState);
    const int top=lua_gettop(state);
    int status=luaL_loadbuffer(state,code,std::strlen(code),"=string");
    if(!status) status=lua_pcall(state,0,0,0);
    return finishCall(status,top);
}

void ScriptSys::bindFunction(const char* name,ScriptCFunction function) {
    lua_State* state=static_cast<lua_State*>(luaState);
    lua_pushstring(state,name);
    void* storage=lua_newuserdata(state,sizeof(function));
    std::memcpy(storage,&function,sizeof(function));
    lua_pushcclosure(state,NativeCallback,1);
    lua_settable(state,LUA_GLOBALSINDEX);
}

void ScriptSys::registerFunction(const char* name,ScriptCFunction function) {
    if(!name || !*name || !function) return;
    registeredFuncs[name]=function;
    if(initialized) bindFunction(name,function);
}

bool ScriptSys::invokeGlobal(const char* name,const char* argument,bool passArgument) {
    if(!initialized || !name) return fail("script VM is not initialized or function name is null",LUA_ERRRUN);
    lua_State* state=static_cast<lua_State*>(luaState);
    const int top=lua_gettop(state);
    lua_pushcfunction(state,InvokeGlobal);
    lua_pushstring(state,name);
    lua_pushboolean(state,passArgument);
    if(argument) lua_pushstring(state,argument);else lua_pushnil(state);
    const int status=lua_pcall(state,3,1,0);
    const bool called=!status && lua_toboolean(state,-1)!=0;
    return finishCall(status,top) && called;
}

bool ScriptSys::callFunction(const char* name) { return invokeGlobal(name,nullptr,false); }
void ScriptSys::dispatchEvent(const char* name,const char* argument) { invokeGlobal(name,argument,true); }

void ScriptSys::handlePanic(const char* error) {
    std::fprintf(stderr,"Fatal error in C++ program occuried. Script stopped!\n(see scriptlog & debug files for details)\n");
    if(error) std::fprintf(stderr,"Script Error Details: %s\n",error);
}
