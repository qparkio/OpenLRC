#pragma once
#include "ScriptRuntime.h"
#include <cstddef>
#include <cstdint>

namespace dagor::script {
// Real host services are required; no default success/no-op implementations.
// The host and random state must outlive Lua closures registered with them.
struct ConsoleHost {
    virtual ~ConsoleHost()=default;
    virtual void show()=0;
    virtual void hide()=0;
    virtual bool isVisible()=0;
    virtual void puts(const char* text)=0;
    virtual void command(const char* text)=0;
    virtual void addHistoryCommand(const char* text)=0;
    virtual const char* previousCommand()=0;
    virtual const char* nextCommand()=0;
};
struct LocalizationHost {
    virtual ~LocalizationHost()=default;
    virtual const char* getLocalizedText(const char* key)=0;
};
struct GameRandom {
    explicit GameRandom(std::uint32_t seed):state(seed) {}
    std::uint32_t state;
    double generate(const double* arguments,std::size_t count); // 00619360
private:
    std::uint32_t next();
};
void registerConsoleBindings(lua_State* state,ConsoleHost& host);
void registerLocalizationBinding(lua_State* state,LocalizationHost& host);
void registerGameRandomBinding(lua_State* state,GameRandom& random);
} // namespace dagor::script
