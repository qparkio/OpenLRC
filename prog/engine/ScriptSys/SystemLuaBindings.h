#pragma once
#include "GameLuaRuntime.h"
#include "ScriptBindings.h"
#include "../recovery/foundation_vfs.h"

namespace dagor::script {
struct SystemLuaContext {
    GameLuaRuntime& runtime;
    lrc::foundation::FileSystemRegistry& files;
    ConsoleHost& console;
    LocalizationHost& localization;
    GameRandom& random;
};
// Host composition storage, shared by coroutines. All dependencies outlive VM.
void bindSystemLuaContext(lua_State*,SystemLuaContext&);
int registerSystemLuaBindings(lua_State*); // 00619E00
// 00617DE8. VFS existence resolution precedes the real CRT Lua loader.
// Lua failure is represented by GameLuaError until the Lua callback translates
// it after all C++ String destructors have run.
int includeGameLuaFile(GameLuaRuntime&,lrc::foundation::FileSystemRegistry&,lua_State*);
}
