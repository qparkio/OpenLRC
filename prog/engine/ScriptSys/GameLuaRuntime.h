#pragma once
#include "ScriptRuntime.h"
#include "../recovery/foundation_string_format.h"
#include <exception>

namespace lrc::foundation { class FileSystemRegistry; }

namespace dagor::script {

class GameLuaRuntime;
namespace detail {
enum class GameLuaFileMode;
bool loadGameLuaFileCore(GameLuaRuntime&,lua_State*,const char*,GameLuaFileMode);
void raiseGameLuaErrorCore(GameLuaRuntime&,lua_State*,const char*,const char*);
}

// The VM uses the recovered state-tagged LuaException transport. This separate
// internal host error describes a failed load/execute operation after pcall.
// The public engine adapter translates it to LuaException after core cleanup.
class GameLuaError final : public std::exception {
public:
    GameLuaError(lua_State* state,int status) noexcept : state_(state),status_(status) {}
    lua_State* state() const noexcept { return state_; }
    int status() const noexcept { return status_; }
    const char* what() const noexcept override;
private:
    lua_State* state_;
    int status_;
};

struct GameLuaLoadObserver {
    virtual ~GameLuaLoadObserver() = default;
    virtual void loaded(lua_State*,const char* resolvedName) = 0; // native +00
    virtual void failed(lua_State*,const char* resolvedName) = 0; // native +04
};

// Default host loading is the installed game's CRT/luaL_loadfile route. An explicit
// reader adapter permits another host or an oracle to supply that dependency;
// it must have luaL_loadfile's status and Lua-stack contract. dagor.include uses
// the resolved CRT path directly, independently of this optional host adapter.
struct GameLuaFileReader {
    void* context = nullptr;
    int (*load)(void*,lua_State*,const char*) = nullptr;
};

struct GameLuaRegistrars {
    lua_CFunction panic;
    lua_CFunction debug;
    lua_CFunction system;
    lua_CFunction gui;
};

// One instance represents the process globals shared by separate Lua states.
// It is not the singleton ScriptSys compatibility facade. The allocator and
// formatting workspace, and every closure's host dependencies, must outlive it.
class GameLuaRuntime {
public:
    GameLuaRuntime(lrc::foundation::ContainerAllocator*& currentStrings,
        lrc::foundation::FormatWorkspace&);
    ~GameLuaRuntime();
    GameLuaRuntime(const GameLuaRuntime&) = delete;
    GameLuaRuntime& operator=(const GameLuaRuntime&) = delete;
    void setFallbackPrefix(const char*);
    void setCurrentDirectory(const char*);
    const char* fallbackPrefix() const noexcept;
    const char* currentDirectory() const noexcept;
    void setObserver(GameLuaLoadObserver* value) noexcept { observer_ = value; } // 0061953C
    GameLuaLoadObserver* observer() const noexcept { return observer_; } // 00619544
    GameLuaFileReader reader;
private:
    friend bool detail::loadGameLuaFileCore(GameLuaRuntime&,lua_State*,const char*,detail::GameLuaFileMode);
    friend void inspectGameLuaStack(GameLuaRuntime&,lua_State*);
    friend void detail::raiseGameLuaErrorCore(GameLuaRuntime&,lua_State*,const char*,const char*);
    friend int includeGameLuaFile(GameLuaRuntime&,lrc::foundation::FileSystemRegistry&,lua_State*);
    lrc::foundation::ContainerAllocator*& currentStrings_;
    lrc::foundation::FormatWorkspace& formatting_;
    lrc::foundation::RawStorage prefix_,directory_;
    lrc::foundation::ContainerAllocator* prefixAllocator_;
    lrc::foundation::ContainerAllocator* directoryAllocator_;
    GameLuaLoadObserver* observer_ = nullptr;
};

// 0061954C: open six standard libraries, install the three registrar functions,
// then run common.lua. Registrars/panic are explicit unresolved dependencies.
// Both public creation overloads translate core GameLuaError to LuaException.
lua_State* createGameLuaState(GameLuaRuntime&,const GameLuaRegistrars&);
// Host composition only: attach dependencies before panic/common.lua can call
// them. A null attachment preserves the original bootstrap sequence.
lua_State* createGameLuaState(GameLuaRuntime&,const GameLuaRegistrars&,
    void (*attach)(lua_State*,void*),void* context);
// 00618714: returns false for a null state. Core GameLuaError failures cross this
// public engine boundary as LuaException with the same state/status/message.
// Successful execution clears the entire stack, including previous entries.
bool loadGameLuaFile(GameLuaRuntime&,lua_State*,const char* filename);
// Existing prog error entry; formatting remains in the core, translation in
// the engine adapter. Does not clear the stack or close the state.
void raiseGameLuaError(GameLuaRuntime&,lua_State*,const char* format,const char* message);
// 0061BFF0: Lua5.0.2 closes the owning main state even when passed a coroutine.
// As in native, a null pointer is outside the valid-input contract.
void closeGameLuaState(lua_State*);
// 00619B54 builds and discards the stack description; no log sink is called.
void inspectGameLuaStack(GameLuaRuntime&,lua_State*);

} // namespace dagor::script
