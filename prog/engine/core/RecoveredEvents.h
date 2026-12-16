#pragma once
#include "../recovery/foundation_global_names.h"
#include "../ScriptSys/ScriptRuntime.h"
#include <cstddef>

namespace lrc::events {
// Native Event prefix. Constructors leave all padding and the +10 word alone;
// PushEventLua writes only its low byte. This is also the PC/joystick prefix.
struct EventRecord {
    std::uint32_t virtualTable;
    void* handler;
    std::uint8_t propagation, basePadding[3];
    std::int32_t eventClass;
    union {
        std::uint32_t untouchedBaseWord;
        struct {std::uint8_t lifetimeFlag, padding[3];} lua;
    };
};
static_assert(sizeof(EventRecord) == 20);
static_assert(offsetof(EventRecord, eventClass) == 12);
static_assert(offsetof(EventRecord, lua) == 16);

// PassUpEvent has its own Lua wrapper marker at +14, after the base +10 word.
// Stack events dispatched to Lua must retain the complete native 24-byte extent.
struct PassUpEventRecord : EventRecord {
    union {
        std::uint32_t untouchedPassUpWord;
        struct { std::uint8_t lifetimeFlag, padding[3]; } script;
    };
};
static_assert(sizeof(PassUpEventRecord) == 24);

// Only the external handler object's virtual +18 endpoint is bound here.
// Event property lookup, class lookup and all Lua stack operations are real.
struct EventHandlerLuaBinding {
    void* context = nullptr;
    void (*push)(void*, lua_State*, void* handler) = nullptr;
};
struct EventLuaContext {foundation::ContainerAllocator* strings;};
void InitializeEvent(EventRecord&, std::int32_t eventClass, foundation::GlobalNameMap&); // inlined native base ctor
void DestroyEvent(EventRecord&, std::uint32_t flags, foundation::GlobalNameMap&, foundation::ContainerAllocator& globalDelete); // 00521B1C
void PushEventLua(lua_State*, EventRecord*, EventLuaContext&); // 00521DB4
int IndexEventLua(lua_State*, const EventRecord&, foundation::GlobalNameMap&, EventHandlerLuaBinding); // 006FF110; key at stack index 1
std::int32_t ReadEventClassLua(lua_State*, int index, foundation::GlobalNameMap&); // 006FE560
std::int32_t ReadHandlerClassLua(lua_State*, int index, foundation::GlobalNameMap&); // 006FE65C
void* FindHandlerUserdataLua(lua_State*, int index, const char* typeName, EventLuaContext&); // 00702900; returns userdata storage
void* ReadEventHandlerArgumentLua(lua_State*, int index, EventLuaContext&); // shared inlined constructor argument conversion
void ConstructEventFromLua(EventRecord&, lua_State*, foundation::GlobalNameMap& eventClasses, EventLuaContext&); // 006FE7C4
void ConstructDefaultPropagatingEventFromLua(EventRecord&, lua_State*, foundation::GlobalNameMap&, EventLuaContext&); // 006FE758

struct EventHandlerNodeRecord {
    std::uint32_t virtualTable;
    union {std::uint32_t untouchedLuaWord; struct {std::uint8_t lifetimeFlag, padding[3];} lua;};
};
void DestroyHandlerNode(EventHandlerNodeRecord&, std::uint32_t flags, foundation::ContainerAllocator&); // 00521B94
bool IsHandlerNodeClass(std::int32_t consumedClass, std::int32_t ownClass, foundation::GlobalNameMap&); // 00521EFC
std::int32_t AcquireHandlerNodeClass(std::int32_t ownClass, foundation::GlobalNameMap&); // 00521FB8
const char* HandlerNodeClassName(); // 00521FD8
void PushHandlerNodeLua(lua_State*, EventHandlerNodeRecord*, EventLuaContext&); // 00521FE0

struct EventHubStorage;
// Native member-function pointers have the same 4-byte size here. The callable
// is an explicit host binding, not an assertion that cdecl is native thiscall.
using EventCallback = std::int32_t (*)(void*, EventRecord&, EventHubStorage&);
struct EventHandlerRecord {
    std::uint32_t virtualTable;
    void* object;
    EventCallback callback;
};
struct EventHandlerList {foundation::RawStorage storage; foundation::ContainerAllocator* allocator;};
struct EventClassHandlers {std::int32_t eventClass; EventHandlerList handlers;};
struct EventHubStorage {
    std::uint32_t virtualTable, untouchedLuaWord;
    EventHandlerList before, other;
    foundation::RawStorage classes;
    foundation::ContainerAllocator* classAllocator;
};
static_assert(sizeof(EventHandlerRecord) == 12);
static_assert(sizeof(EventClassHandlers) == 20);
static_assert(sizeof(EventHubStorage) == 56);
static_assert(offsetof(EventHubStorage, classes) == 40);
struct EventHubBindings {
    void* context = nullptr;
    bool (*allocationHasCapacity)(void*, void*, std::uint32_t) = nullptr; // allocator virtual +1C
    std::int32_t (*fallback)(void*, EventHubStorage&, EventRecord&) = nullptr; // hub virtual +1C
};
struct EventHubRuntime {
    foundation::GlobalNameMap& names;
    foundation::ContainerAllocator* defaultRecords; // current 009B6A28
    foundation::ContainerAllocator& globalDelete;
    EventHubBindings bindings;
    // Optional live native 009A1E24 slot. Callback dispatch can replace the
    // provider; snapshot cleanup must reread it, including exceptional exits.
    foundation::GlobalNameMap** currentNames = nullptr;
};
void ConstructEventHub(EventHubStorage&, EventHubRuntime&); // 007015AC
void DestroyEventHub(EventHubStorage&, std::uint32_t flags, EventHubRuntime&); // 006FE0B8
std::int32_t InvokeEventHandler(EventHandlerRecord&, EventRecord&, EventHubStorage&); // 006FE53C
std::int32_t AppendEventHandler(EventHandlerList&, void*, EventCallback, std::int32_t growth, const EventHubBindings&); // 00700FE8
void PrependEventHandler(EventHandlerList&, void*, EventCallback, std::int32_t growth); // 007010EC
void RemoveEventHandler(EventHandlerList&, void*, EventCallback); // 00701160; removes every match
// Both functions consume one reference to their by-value class argument.
EventHandlerList* FindEventHandlers(EventHubStorage&, std::int32_t consumedClass, EventHubRuntime&); // 00701218
EventHandlerList& EnsureEventHandlers(EventHubStorage&, std::int32_t consumedClass, EventHubRuntime&); // 00701900
std::int32_t DispatchEvent(EventHubStorage&, EventRecord&, EventHubRuntime&); // 00701304
} // namespace lrc::events
