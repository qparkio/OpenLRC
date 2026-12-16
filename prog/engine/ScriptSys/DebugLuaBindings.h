#pragma once
#include "GameLuaRuntime.h"
#include "../recovery/foundation_diagnostics.h"
#include <cstdint>

namespace dagor::script {
// 005C06AC remains an explicit dependency. The arguments preserve the native
// text, raw EDX/first stack words and packed Color call. EDX is stored as
// a callable pointer at entry+14; no duration/flag meaning is inferred.
struct DebugScreenLog {
    virtual ~DebugScreenLog() = default;
    virtual void append(const char* text, std::uint32_t callbackWord, std::uint32_t argumentWord,
        std::uint32_t color) = 0;
};
struct DebugLuaContext {
    GameLuaRuntime& runtime;
    lrc::foundation::EngineDiagnostics& diagnostics;
    DebugScreenLog& screen;
};
// Composition attachment only; shared Lua registry also covers coroutines.
// Dependencies must outlive the state. Bind before invoking either callback.
void bindDebugLuaContext(lua_State*, DebugLuaContext&);
int registerDebugLuaBindings(lua_State*); // 0061A260
int debugLuaPanic(lua_State*); // 00619B30
}
