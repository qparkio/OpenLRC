#include "RecoveredEventHandlers.h"
#include "../recovery/foundation.h"
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
#include <cmath>
#include <limits>

namespace lrc::events {
namespace {
constexpr const char* kHandlerNames[] = {"CLSID_EventHandlerNode", "CLSID_ScriptEventHandler", "CLSID_EventHandlerHub"};
void ReleaseAtExit(void* value) {
    auto& binding = *static_cast<HandlerClassState::ExitBinding*>(value);
    ReleaseHandlerClass(*binding.state, binding.type);
}
bool IsDerivedHandlerClass(std::int32_t consumed, std::int32_t own, std::int32_t node, foundation::GlobalNameMap& names) {
    const auto* candidate = names.Name(consumed);
    names.AddRef(own);
    bool result = candidate == names.Name(own);
    if (!result) {
        names.AddRef(consumed);
        result = IsHandlerNodeClass(consumed, node, names);
    }
    if (own != -1) names.Release(own);
    if (consumed != -1) names.Release(consumed);
    return result;
}
std::int32_t RoundLuaResult(lua_Number value) {
    // 0085A053..0085A059 first stores a float under the current x87 rounding
    // mode, then FISTP under that same mode. It is not integer truncation.
#if defined(_MSC_VER) && defined(_M_IX86)
    float single;
    std::int32_t integer;
    __asm {fld value}
    __asm {fstp single}
    __asm {fld single}
    __asm {fistp integer}
    return integer;
#else
    const auto rounded = std::nearbyint(static_cast<double>(static_cast<float>(value)));
    if (!std::isfinite(rounded) || rounded < -2147483648.0 || rounded > 2147483647.0)
        return std::numeric_limits<std::int32_t>::min();
    return static_cast<std::int32_t>(rounded);
#endif
}
}
HandlerClassState::~HandlerClassState() {
    names.reset();
    if (storage) recordOwner->release(recordOwner->context, storage);
}
foundation::GlobalNameMap& RequireHandlerClasses(HandlerClassState& state) {
    if (!state.storage) {
        auto& allocator = state.allocators.objectAllocator(state.allocators.context);
        auto* record = static_cast<foundation::GlobalNameStorage*>(allocator.allocate(allocator.context, sizeof(foundation::GlobalNameStorage)));
        if (record) {
            auto& records = state.allocators.objectAllocator(state.allocators.context);
            foundation::ConstructGlobalNameStorage(*record, "EventHandlerClassGlobalNameMap", records);
        }
        state.storage = record;
        state.recordOwner = &allocator;
        if (!record) throw foundation::StreamError("native handler-name singleton allocation failed before Acquire");
        state.names = std::make_unique<foundation::GlobalNameMap>(*record,
            state.allocators.stringAllocator(state.allocators.context), state.diagnostics);
    }
    state.names->SetStringAllocator(state.allocators.stringAllocator(state.allocators.context));
    return *state.names;
}
void InitializeHandlerClasses(HandlerClassState& state) {
    state.initializationWords[0] = 0;
    state.initializationWords[1] = 1;
    for (unsigned i = 0; i != 3; ++i) {
        state.ids[i] = RequireHandlerClasses(state).Acquire(kHandlerNames[i]);
        auto& binding = state.exits[i];
        binding = {&state, static_cast<HandlerClass>(i)};
        if (state.exitRegistration.add) state.exitRegistration.add(state.exitRegistration.context, ReleaseAtExit, &binding);
    }
}
void ReleaseHandlerClass(HandlerClassState& state, HandlerClass type) {
    const auto id = state.ids[static_cast<unsigned>(type)];
    if (id == -1) return;
    if (!state.names) throw foundation::StreamError("native handler-class exit requires the name singleton");
    state.names->Release(id);
}
void ResetHandlerNodeVtable(EventHandlerNodeRecord& object) {object.virtualTable = 0x009d6228;}
void ConstructScriptEventHandler(ScriptEventHandlerRecord& object, lua_State* state, int index) {
    object.virtualTable = 0x00a1f080;
    object.state = state;
    lua_pushlightuserdata(state, &object);
    lua_pushvalue(state, index); // negative indices intentionally observe the pushed key
    lua_settable(state, LUA_REGISTRYINDEX);
    object.functionIdentity = lua_topointer(state, index);
}
void DestroyScriptEventHandler(ScriptEventHandlerRecord& object, std::uint32_t flags, foundation::ContainerAllocator& globalDelete) {
    ResetHandlerNodeVtable(object);
    if (flags & 1) globalDelete.release(globalDelete.context, &object);
    // The original destructor does not remove registry[lightuserdata(this)].
}
bool ScriptHandlerMatches(const ScriptEventHandlerRecord& object, const ScriptHandlerKey& key) {
    return object.functionIdentity == key.functionIdentity;
}
bool IsScriptHandlerClass(std::int32_t consumed, std::int32_t own, std::int32_t node, foundation::GlobalNameMap& names) {
    return IsDerivedHandlerClass(consumed, own, node, names);
}
std::int32_t AcquireScriptHandlerClass(std::int32_t own, foundation::GlobalNameMap& names) {names.AddRef(own);return own;}
const char* ScriptHandlerClassName() {return "ScriptEventHandler";}
bool IsEventHubClass(std::int32_t consumed, std::int32_t own, std::int32_t node, foundation::GlobalNameMap& names) {
    return IsDerivedHandlerClass(consumed, own, node, names);
}
std::int32_t AcquireEventHubClass(std::int32_t own, foundation::GlobalNameMap& names) {names.AddRef(own);return own;}
const char* EventHubClassName() {return "EventHandlerHub";}
void PushEventHubLua(lua_State* state, EventHubRecord* object, EventLuaContext& context) {
    if (!object) {lua_pushnil(state);return;}
    *static_cast<EventHubRecord**>(lua_newuserdata(state, 4)) = object;
    {
        foundation::StringBuffer name(*context.strings);
        name.Assign("EventHandlerHub");
        luaL_getmetatable(state, name.CStr());
    }
    lua_setmetatable(state, -2);
    object->script.lifetimeFlag = 0;
}
std::int32_t CallScriptEventHandler(ScriptEventHandlerRecord& object, EventRecord& event, EventHandlerNodeRecord& sender, ScriptEventCallBindings binding) {
    if (!object.state) return 0;
    try {
        lua_pushlightuserdata(object.state, &object);
        lua_gettable(object.state, LUA_REGISTRYINDEX);
        binding.pushEvent(binding.context, object.state, event);
        binding.pushSender(binding.context, object.state, sender);
        lua_call(object.state, 2, 1);
        const auto result = RoundLuaResult(lua_tonumber(object.state, -1));
        lua_settop(object.state, -2);
        return result;
    } catch (...) {
        if (binding.reportException) binding.reportException(binding.context, object.state);
        throw;
    }
}
} // namespace lrc::events
