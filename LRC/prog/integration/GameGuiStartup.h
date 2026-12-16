#pragma once

#include "GameGuiControlNodes.h"
#include "GameGuiRuntime.h"
#include "ScriptSys/GameLuaRuntime.h"
#include "gui/GuiStartupBindings.h"
#include <memory>

namespace lrc::game {

// Only a host attachment boundary. The caller binds the remaining recovered
// visual, property, renderer and script contexts on this same Lua state.
using GameGuiStartupAttachment = void (*)(lua_State*, void*);

//0085dcb4. Native registrar addresses in GuiStartupClassBinding remain keys;
// the Engine action table calls typed callbacks directly in original order.
int RegisterGUI(lua_State*);

class GameGuiStartupServices {
public:
    GameGuiStartupServices(GameGuiControlNodeServices&, gui::GuiEventLuaContext&,
        GameGuiRuntimeServices&, gui::GuiStartupContext& callerBindings,
        GameGuiStartupAttachment attachOtherContexts, void* attachmentContext);
    ~GameGuiStartupServices();
    GameGuiStartupServices(const GameGuiStartupServices&) = delete;
    GameGuiStartupServices& operator=(const GameGuiStartupServices&) = delete;

    dagor::script::GameLuaRegistrars WithGuiRegistrar(
        const dagor::script::GameLuaRegistrars&) const noexcept;
    void AttachLuaState(lua_State*);
    // Called after Lua close: restores borrowed C++ endpoint fields only.
    // The pointer is an identity here and is never dereferenced or passed to Lua.
    void DetachLuaState(lua_State*) noexcept;
    lua_State* AttachedLuaState() const noexcept { return attached_; }

private:
    struct Bindings;
    GameGuiControlNodeServices& controls_;
    gui::GuiEventLuaContext& events_;
    GameGuiRuntimeServices& runtime_;
    GameGuiStartupAttachment attachOtherContexts_;
    void* attachmentContext_;
    std::unique_ptr<Bindings> bindings_;
    lua_State* attached_ = nullptr;
    gui::WidgetLuaHookConfigurationContext* previousHooks_ = nullptr;
};

// For createGameLuaState(..., AttachGameGuiStartupLua, &startup).
void AttachGameGuiStartupLua(lua_State*, void* startup);

// Bindings copy only the callback arrays. Function-name strings, provider
// contexts, name maps, services and destination readers are borrowed and must
// outlive Lua close. DetachLuaState follows close before services are destroyed.
// If state creation closes Lua before failing, the caller detaches the identity
// returned by AttachedLuaState() after that close, before trying a new state.
}
