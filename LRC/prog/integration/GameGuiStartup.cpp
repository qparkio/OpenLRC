#include "GameGuiStartup.h"
#include "GameGuiShortcutLua.h"
#include "gui/GuiEventHandlerLua.h"
#include "gui/GuiNodeLua.h"
#include <cstring>
#include <stdexcept>
#include <vector>

namespace lrc::game {

struct GameGuiStartupServices::Bindings {
    gui::GuiStartupContext context;
    std::vector<gui::GuiStartupClassBinding> classes;
    std::vector<gui::GuiStartupFunctionBinding> functions;

    explicit Bindings(const gui::GuiStartupContext& supplied) : context(supplied) {
        if (!supplied.constants.read || !supplied.destinationX ||
            !supplied.destinationY || (supplied.classCount && !supplied.classes) ||
            (supplied.functionCount && !supplied.functions))
            throw std::invalid_argument("GUI startup requires supplied providers and bindings");

        if (supplied.classCount)
            classes.assign(supplied.classes, supplied.classes + supplied.classCount);
        if (supplied.functionCount)
            functions.assign(supplied.functions, supplied.functions + supplied.functionCount);

        // These are original registration tokens, never callable native addresses.
        // Execution order comes from the Engine's recovered0085dcb4 action table.
        Class(0x008645bc, RegisterGameGuiEventHandlerNodeLua);
        Class(0x00864f7c, RegisterGameGuiEventHandlerHubLua);
        Class(0x00880f1c, RegisterGameGuiSliderRendererLua);
        Class(0x008683b8, RegisterGameGuiNodeListRendererLua);
        Class(0x0086cc3c, RegisterGameGuiSliderLua);
        Class(0x0086d644, RegisterGameGuiNodeListLua);
        Class(0x0086ad24, RegisterGameGuiVisualListExtLua);
        Function("addRenderer", AddGameGuiRendererLua);
        Function("removeRenderer", RemoveGameGuiRendererLua);
        for(std::size_t i=0;i<GameGuiShortcutLuaBindingCount;++i)
            Function(GameGuiShortcutLuaBindings[i].name,GameGuiShortcutLuaBindings[i].function);

        context.classes = classes.data();
        context.classCount = classes.size();
        context.functions = functions.data();
        context.functionCount = functions.size();
    }

    void Class(std::uint32_t token, lua_CFunction callback) {
        for (auto& binding : classes) {
            if (binding.nativeRegistrar == token) {
                binding.registrar = callback;
                return;
            }
        }
        classes.push_back({token, callback});
    }

    void Function(const char* name, lua_CFunction callback) {
        for (auto& binding : functions) {
            if (binding.name && !std::strcmp(binding.name, name)) {
                binding.function = callback;
                return;
            }
        }
        functions.push_back({name, callback});
    }
};

GameGuiStartupServices::GameGuiStartupServices(GameGuiControlNodeServices& controls,
    gui::GuiEventLuaContext& events, GameGuiRuntimeServices& runtime,
    gui::GuiStartupContext& callerBindings, GameGuiStartupAttachment attachOtherContexts,
    void* attachmentContext)
    : controls_(controls), events_(events), runtime_(runtime),
      attachOtherContexts_(attachOtherContexts), attachmentContext_(attachmentContext),
      bindings_(std::make_unique<Bindings>(callerBindings)) {
    if (!attachOtherContexts_)
        throw std::invalid_argument("GUI startup requires the remaining Lua context attachment");
    if (&runtime_.styles.nodes != &controls_.nodes)
        throw std::invalid_argument("GUI startup requires the same control and style node owner");
}

GameGuiStartupServices::~GameGuiStartupServices() = default;

dagor::script::GameLuaRegistrars GameGuiStartupServices::WithGuiRegistrar(
    const dagor::script::GameLuaRegistrars& supplied) const noexcept {
    auto registrars = supplied;
    registrars.gui = RegisterGUI;
    return registrars;
}

void GameGuiStartupServices::AttachLuaState(lua_State* state) {
    if (!state)
        throw std::invalid_argument("GUI startup attachment requires a Lua state");
    if (attached_ && attached_ != state)
        throw std::logic_error("GUI startup providers are still attached to another Lua state");
    if (attached_ == state)
        return;

    // Publish the identity before callbacks: attachment failure is followed by
    // Engine Lua close, then the caller restores endpoints through DetachLuaState.
    attached_ = state;
    previousHooks_ = controls_.nodes.hooks;
    attachOtherContexts_(state, attachmentContext_);
    if (!controls_.nodes.handlerContext)
        throw std::invalid_argument("GUI startup requires the supplied handler Lua context");

    controls_.nodes.hooks = &runtime_.Hooks();
    gui::bindGuiNodeLuaContext(state, controls_.nodes);
    gui::bindGuiEventLuaContext(state, events_);
    gui::bindGuiEventHandlerLuaContext(state, *controls_.nodes.handlerContext);
    controls_.BindLuaEventEndpoints(state, events_);
    gui::bindGuiStartupContext(state, bindings_->context);
}

void GameGuiStartupServices::DetachLuaState(lua_State* closedState) noexcept {
    if (!attached_ || attached_ != closedState)
        return;
    controls_.DetachLuaEventEndpoints(closedState);
    if (controls_.nodes.hooks == &runtime_.Hooks())
        controls_.nodes.hooks = previousHooks_;
    previousHooks_ = nullptr;
    attached_ = nullptr;
}

int RegisterGUI(lua_State* state) {
    // Constants are read at publication from the borrowed dynamic reader.
    // Each bound registrar executes directly on this stack. The recovered
    // tail invokes scale.setDest(destinationX, destinationY), two args/zero results.
    return gui::registerGuiStartupBindings(state);
}

void AttachGameGuiStartupLua(lua_State* state, void* startup) {
    if (!startup)
        throw std::invalid_argument("GUI startup attachment context is missing");
    static_cast<GameGuiStartupServices*>(startup)->AttachLuaState(state);
}

}
