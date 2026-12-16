// ============================================================================
// Lada Racing Club engine (Gaijin Entertainment)
// Lua 5.0.2 execution facade and recovered native bootstrap.
// ============================================================================

#pragma once

#include <string>
#include <map>

typedef int (*ScriptCFunction)(void* L);

class ScriptSys {
public:
    static ScriptSys& getInstance();

    // init creates the real VM and six native standard libraries. Game
    // environments additionally require real host registrars and common.lua.
    bool init();
    bool initGame(const char* scriptDirectory,ScriptCFunction registerDebug,
        ScriptCFunction registerSystem,ScriptCFunction registerGUI);
    void shutdown();

    bool runScript(const char* filename);
    bool runString(const char* scriptCode);

    void registerFunction(const char* name, ScriptCFunction func);
    bool callFunction(const char* funcName);

    void dispatchEvent(const char* eventName, const char* argString = nullptr);
    void handlePanic(const char* errorMsg);

    void* getLuaState() const { return luaState; }
    bool  isInitialized() const { return initialized; }
    const std::string& getLastError() const { return lastError; }
    int getLastStatus() const { return lastStatus; }

private:
    ScriptSys();
    ~ScriptSys();

    void* luaState;
    bool initialized;
    std::map<std::string, ScriptCFunction> registeredFuncs;
    std::string lastError;
    int lastStatus;
    void bindFunction(const char* name,ScriptCFunction function);
    bool finishCall(int status,int previousTop);
    bool invokeGlobal(const char* name,const char* argument,bool passArgument);
    bool fail(const char* message,int status);
};
