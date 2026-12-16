#pragma once
#include "DebugLuaBindings.h"
#include "SystemLuaBindings.h"

namespace dagor::script {

// Host composition facade, not a reconstructed native class layout. Owns one
// Lua state; runtime, host services and GUI dependencies must outlive it.
class ScriptSystem final {
public:
    ScriptSystem(DebugLuaContext&,SystemLuaContext&,lua_CFunction gui,
        void (*attachGui)(lua_State*,void*) = nullptr,void* guiContext = nullptr);
    ~ScriptSystem();
    ScriptSystem(const ScriptSystem&) = delete;
    ScriptSystem& operator=(const ScriptSystem&) = delete;
    bool initialize();
    bool load(const char* filename);
    void shutdown();
    lua_State* state() const noexcept { return state_; }
private:
    static void attach(lua_State*,void*);
    DebugLuaContext& debug_;
    SystemLuaContext& system_;
    lua_CFunction gui_;
    void (*attachGui_)(lua_State*,void*);
    void* guiContext_;
    lua_State* state_ = nullptr;
};
}
