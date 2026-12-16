#include "ScriptSystem.h"
#include <stdexcept>

namespace dagor::script {
ScriptSystem::ScriptSystem(DebugLuaContext& debug,SystemLuaContext& system,
    lua_CFunction gui,void (*attachGui)(lua_State*,void*),void* guiContext)
    : debug_(debug),system_(system),gui_(gui),attachGui_(attachGui),guiContext_(guiContext) {
    if(&debug.runtime != &system.runtime)
        throw std::invalid_argument("ScriptSystem contexts require the same GameLuaRuntime");
    if(!gui_) throw std::invalid_argument("ScriptSystem requires a GUI registrar");
}
ScriptSystem::~ScriptSystem() { shutdown(); }
void ScriptSystem::attach(lua_State* state,void* context) {
    auto& self=*static_cast<ScriptSystem*>(context);
    bindDebugLuaContext(state,self.debug_);
    bindSystemLuaContext(state,self.system_);
    if(self.attachGui_) self.attachGui_(state,self.guiContext_);
    // Keep the allocated VM reachable for cleanup if common.lua fails.
    self.state_=state;
}
bool ScriptSystem::initialize() {
    if(state_) return true;
    try {
        state_=createGameLuaState(system_.runtime,
            {debugLuaPanic,registerDebugLuaBindings,registerSystemLuaBindings,gui_},attach,this);
        return state_ != nullptr;
    } catch(...) {
        shutdown();
        throw;
    }
}
bool ScriptSystem::load(const char* filename) {
    return loadGameLuaFile(system_.runtime,state_,filename);
}
void ScriptSystem::shutdown() {
    auto* state=state_;
    state_=nullptr;
    if(state) closeGameLuaState(state);
}
}
