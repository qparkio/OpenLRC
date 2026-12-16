#include "RecoveredDerivedEvents.h"
#include "../recovery/foundation.h"
#include <cstring>
#include <new>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::events {
namespace {
float NarrowLuaNumber(lua_Number number) {
#if defined(_MSC_VER) && defined(_M_IX86)
    float single;
    __asm {fld number}
    __asm {fstp single}
    return single;
#else
    return static_cast<float>(number);
#endif
}
void PushDerived(lua_State* state, void* object, const char* type, EventLuaContext& context) {
    if (!object) {lua_pushnil(state);return;}
    *static_cast<void**>(lua_newuserdata(state, 4)) = object;
    {
        foundation::StringBuffer name(*context.strings);
        name.Assign(type);
        luaL_getmetatable(state, name.CStr());
    }
    lua_setmetatable(state, -2);
}
}
void ConstructTimeStepEventLua(TimeStepEventRecord& event, lua_State* state, std::int32_t timeStepClass,
        foundation::GlobalNameMap& names, EventLuaContext& context) {
    InitializeEvent(event, timeStepClass, names);
    event.virtualTable = 0x00a02db8;
    event.dt = 0;
    const auto count = lua_gettop(state);
    if (count <= 0) return;
    event.dt = NarrowLuaNumber(lua_tonumber(state, 1));
    if (count < 2) return;
    event.handler = ReadEventHandlerArgumentLua(state, 2, context);
    // TimeStep's constructor consumes only dt/from. Extra arguments do not
    // override the false propagation byte written by its fixed-class base.
}
void DestroyTimeStepEvent(TimeStepEventRecord& event, std::uint32_t flags, foundation::GlobalNameMap& names, foundation::ContainerAllocator& allocator) {
    DestroyEvent(event, flags, names, allocator);
}
void PushTimeStepEventLua(lua_State* state, TimeStepEventRecord* event, EventLuaContext& context) {
    PushDerived(state, event, "TimeStepEvent", context);
    if (event) event->script.lifetimeFlag = 0;
}
int IndexTimeStepEventLua(lua_State* state, const TimeStepEventRecord& event, foundation::GlobalNameMap& names, EventHandlerLuaBinding binding) {
    const auto* key = lua_tostring(state, 1);
    if (key && !std::strcmp(key, "dt")) {lua_pushnumber(state, event.dt);return 1;}
    return IndexEventLua(state, event, names, binding);
}
int NewIndexTimeStepEventLua(lua_State* state, TimeStepEventRecord& event) {
    const auto* key = lua_tostring(state, 1);
    if (!key || std::strcmp(key, "dt")) return 0;
    event.dt = NarrowLuaNumber(lua_tonumber(state, 2));
    return 1;
}
void ConstructEventWithTextLua(EventWithTextRecord& event, lua_State* state, foundation::GlobalNameMap& names,
        EventLuaContext& context, EventTextAllocatorFallback fallback) {
    InitializeEvent(event, -1, names);
    event.propagation = 1;
    event.virtualTable = 0x00a02dc8;
    // Original String constructor writes all16 bytes before the fallback call.
    // This inactive union storage is initialized in place, then given its
    // actual StringBuffer lifetime after selecting the captured allocator.
    std::memset(static_cast<void*>(&event.text), 0, sizeof(event.text));
    auto* strings = context.strings;
    if (!strings) {
        if (!fallback.manager4) throw foundation::StreamError("native text Event requires allocator provider 007A7E50");
        strings = &fallback.manager4(fallback.context);
    }
    new (&event.text) foundation::StringBuffer(*strings);
    const auto count = lua_gettop(state);
    if (count <= 0) return;
    const auto id = ReadEventClassLua(state, 1, names);
    const auto old = event.eventClass;
    event.eventClass = id;
    names.AddRef(id);
    if (old != -1) names.Release(old);
    if (id != -1) names.Release(id);
    if (count < 2) return;
    event.text.Assign(lua_tostring(state, 2));
    if (count < 3) return;
    event.handler = ReadEventHandlerArgumentLua(state, 3, context);
    if (count >= 4) event.propagation = lua_toboolean(state, 4) != 0;
}
void DestroyEventWithText(EventWithTextRecord& event, std::uint32_t flags, foundation::GlobalNameMap& names, foundation::ContainerAllocator& allocator) {
    event.text.~StringBuffer();
    DestroyEvent(event, flags, names, allocator);
}
void PushEventWithTextLua(lua_State* state, EventWithTextRecord* event, EventLuaContext& context) {
    PushDerived(state, event, "EventWithText", context);
    if (event) event->script.lifetimeFlag = 0;
}
int IndexEventWithTextLua(lua_State* state, const EventWithTextRecord& event, foundation::GlobalNameMap& names, EventHandlerLuaBinding binding) {
    const auto* key = lua_tostring(state, 1);
    if (key && !std::strcmp(key, "text")) {lua_pushstring(state, event.text.CStr());return 1;}
    return IndexEventLua(state, event, names, binding);
}
int NewIndexEventWithTextLua(lua_State* state, EventWithTextRecord& event) {
    const auto* key = lua_tostring(state, 1);
    if (!key || std::strcmp(key, "text")) return 0;
    event.text.Assign(lua_tostring(state, 2));
    return 1;
}
} // namespace lrc::events
