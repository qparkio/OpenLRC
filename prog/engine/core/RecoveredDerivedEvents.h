#pragma once
#include "RecoveredEvents.h"

namespace lrc::events {
struct TimeStepEventRecord : EventRecord {
    float dt;
    union {std::uint32_t untouchedScriptWord; struct {std::uint8_t lifetimeFlag, padding[3];} script;};
};
static_assert(sizeof(TimeStepEventRecord) == 28);
// The native methods explicitly construct and destroy the String member. The
// host record's empty ctor/dtor leave those operations to the recovered entry.
struct EventWithTextRecord : EventRecord {
    union {foundation::StringBuffer text;};
    union {std::uint32_t untouchedScriptWord; struct {std::uint8_t lifetimeFlag, padding[3];} script;};
    EventWithTextRecord() noexcept {}
    ~EventWithTextRecord() noexcept {}
};
static_assert(sizeof(foundation::StringBuffer) == 16);
static_assert(sizeof(EventWithTextRecord) == 40);
struct EventTextAllocatorFallback {
    void* context;
    foundation::ContainerAllocator& (*manager4)(void*); // 007A7E50, used only when current strings is null
};
void ConstructTimeStepEventLua(TimeStepEventRecord&, lua_State*, std::int32_t timeStepClass,
    foundation::GlobalNameMap&, EventLuaContext&); // 006FF29C
void DestroyTimeStepEvent(TimeStepEventRecord&, std::uint32_t flags, foundation::GlobalNameMap&, foundation::ContainerAllocator&); // 006FDF80
void PushTimeStepEventLua(lua_State*, TimeStepEventRecord*, EventLuaContext&); // 006FE28C
int IndexTimeStepEventLua(lua_State*, const TimeStepEventRecord&, foundation::GlobalNameMap&, EventHandlerLuaBinding); // 006FF098
int NewIndexTimeStepEventLua(lua_State*, TimeStepEventRecord&); // 006FF230
void ConstructEventWithTextLua(EventWithTextRecord&, lua_State*, foundation::GlobalNameMap&, EventLuaContext&, EventTextAllocatorFallback); // 006FFB84
void DestroyEventWithText(EventWithTextRecord&, std::uint32_t flags, foundation::GlobalNameMap&, foundation::ContainerAllocator&); // 006FE004
void PushEventWithTextLua(lua_State*, EventWithTextRecord*, EventLuaContext&); // 006FE3E4
int IndexEventWithTextLua(lua_State*, const EventWithTextRecord&, foundation::GlobalNameMap&, EventHandlerLuaBinding); // 006FF9F0
int NewIndexEventWithTextLua(lua_State*, EventWithTextRecord&); // 006FFA70
} // namespace lrc::events
