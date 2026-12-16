#include "RecoveredEvents.h"
#include "../recovery/foundation.h"
#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::events {
namespace {
constexpr std::uint32_t kEventVtable = 0x009d6218, kNodeVtable = 0x009d6228;
constexpr std::uint32_t kHandlerVtable = 0x00a02dd8, kHubVtable = 0x00a02ddc;
void ReleaseClass(foundation::GlobalNameMap& names, std::int32_t id) {if (id != -1) names.Release(id);}
void PushObject(lua_State* state, void* object, const char* type, EventLuaContext& context) {
    if (!object) {lua_pushnil(state); return;}
    *static_cast<void**>(lua_newuserdata(state, sizeof(void*))) = object;
    {
        foundation::StringBuffer typeName(*context.strings);
        typeName.Assign(type);
        luaL_getmetatable(state, typeName.CStr());
    }
    lua_setmetatable(state, -2);
}
std::int32_t ReadClass(lua_State* state, int index, foundation::GlobalNameMap& names) {
    switch (lua_type(state, index)) {
    case LUA_TNUMBER: {
        const double number = lua_tonumber(state, index);
        // x87 FISTP with round-toward-zero returns INT_MIN on invalid input.
        const double truncated = std::trunc(number);
        const auto id = std::isfinite(truncated) && truncated >= -2147483648.0 && truncated <= 2147483647.0
            ? static_cast<std::int32_t>(truncated) : std::numeric_limits<std::int32_t>::min();
        if (names.ReferenceCount(id) <= 0) return -1;
        names.AddRef(id);
        return id;
    }
    case LUA_TSTRING: return names.Acquire(lua_tostring(state, index));
    default: return -1;
    }
}
EventHandlerRecord& Handler(EventHandlerList& list, std::int32_t index) {
    return reinterpret_cast<EventHandlerRecord*>(list.storage.data)[index];
}
EventClassHandlers& Class(EventHubStorage& hub, std::int32_t index) {
    return reinterpret_cast<EventClassHandlers*>(hub.classes.data)[index];
}
void ReleaseList(EventHandlerList& list) {
    if (list.storage.data) list.allocator->release(list.allocator->context, list.storage.data);
}
// Native append first queries +1C (a bool), then getSize even when it fails.
// The true branch writes bool 1 as the array pointer. Normal consistent arrays
// cannot reach it. Stop at this invalid-memory boundary instead of fabricating
// a successful resize or deliberately dereferencing address 1.
void CheckGrowth(foundation::RawStorage& storage, foundation::ContainerAllocator& allocator,
        std::int32_t required, std::int32_t growth, std::uint32_t stride, const EventHubBindings& bindings) {
    const auto requested = std::uint32_t(std::max(required, storage.capacity + growth)) * stride;
    const bool hasCapacity = bindings.allocationHasCapacity
        ? bindings.allocationHasCapacity(bindings.context, storage.data, requested) : false;
    allocator.getSize(allocator.context, storage.data);
    if (hasCapacity) throw foundation::InvalidGlobalNameCapacity();
}
}
void InitializeEvent(EventRecord& event, std::int32_t eventClass, foundation::GlobalNameMap& names) {
    event.virtualTable = kEventVtable;
    event.handler = nullptr;
    event.propagation = 0;
    event.eventClass = eventClass;
    names.AddRef(eventClass);
}
void DestroyEvent(EventRecord& event, std::uint32_t flags, foundation::GlobalNameMap& names, foundation::ContainerAllocator& allocator) {
    event.virtualTable = kEventVtable;
    ReleaseClass(names, event.eventClass);
    if (flags & 1) allocator.release(allocator.context, &event);
}
void PushEventLua(lua_State* state, EventRecord* event, EventLuaContext& context) {
    PushObject(state, event, "Event", context);
    if (event) event->lua.lifetimeFlag = 0;
}
int IndexEventLua(lua_State* state, const EventRecord& event, foundation::GlobalNameMap& names, EventHandlerLuaBinding handler) {
    const char* key = lua_tostring(state, 1);
    if (!key) return 0;
    if (!std::strcmp(key, "classId")) lua_pushnumber(state, event.eventClass);
    else if (!std::strcmp(key, "className")) lua_pushstring(state, names.Name(event.eventClass));
    else if (!std::strcmp(key, "from")) {
        if (!event.handler) lua_pushnil(state);
        else {
            if (!handler.push) throw foundation::StreamError("Event.from requires handler virtual +18");
            handler.push(handler.context, state, event.handler);
        }
    } else return 0;
    return 1;
}
std::int32_t ReadEventClassLua(lua_State* state, int index, foundation::GlobalNameMap& names) {return ReadClass(state, index, names);}
std::int32_t ReadHandlerClassLua(lua_State* state, int index, foundation::GlobalNameMap& names) {return ReadClass(state, index, names);}
void DestroyHandlerNode(EventHandlerNodeRecord& node, std::uint32_t flags, foundation::ContainerAllocator& allocator) {
    node.virtualTable = kNodeVtable;
    if (flags & 1) allocator.release(allocator.context, &node);
}
bool IsHandlerNodeClass(std::int32_t consumedClass, std::int32_t ownClass, foundation::GlobalNameMap& names) {
    const char* left = names.Name(consumedClass);
    names.AddRef(ownClass);
    const bool matches = left == names.Name(ownClass);
    ReleaseClass(names, ownClass);
    ReleaseClass(names, consumedClass);
    return matches;
}
std::int32_t AcquireHandlerNodeClass(std::int32_t ownClass, foundation::GlobalNameMap& names) {names.AddRef(ownClass); return ownClass;}
const char* HandlerNodeClassName() {return "EventHandlerNode";}
void PushHandlerNodeLua(lua_State* state, EventHandlerNodeRecord* node, EventLuaContext& context) {
    PushObject(state, node, HandlerNodeClassName(), context);
    if (node) node->lua.lifetimeFlag = 0; // native +04, versus Event's +10
}
void ConstructEventHub(EventHubStorage& hub, EventHubRuntime& runtime) {
    hub.virtualTable = kHubVtable;
    hub.before.storage = {}; hub.before.allocator = runtime.defaultRecords;
    hub.other.storage = {}; hub.other.allocator = runtime.defaultRecords;
    hub.classes = {}; hub.classAllocator = runtime.defaultRecords;
}
void DestroyEventHub(EventHubStorage& hub, std::uint32_t flags, EventHubRuntime& runtime) {
    for (std::int32_t index = 0; index < hub.classes.count; ++index) {
        auto& entry = Class(hub, index);
        ReleaseList(entry.handlers);
        ReleaseClass(runtime.names, entry.eventClass);
    }
    if (hub.classes.data) hub.classAllocator->release(hub.classAllocator->context, hub.classes.data);
    ReleaseList(hub.other);
    ReleaseList(hub.before);
    hub.virtualTable = kNodeVtable;
    if (flags & 1) runtime.globalDelete.release(runtime.globalDelete.context, &hub);
}
std::int32_t InvokeEventHandler(EventHandlerRecord& handler, EventRecord& event, EventHubStorage& hub) {
    return handler.object && handler.callback ? handler.callback(handler.object, event, hub) : 0;
}
std::int32_t AppendEventHandler(EventHandlerList& list, void* object, EventCallback callback, std::int32_t growth, const EventHubBindings& bindings) {
    const EventHandlerRecord record{kHandlerVtable, object, callback};
    auto index = list.storage.count;
    if (index + 1 <= list.storage.capacity) ++list.storage.count;
    else {
        CheckGrowth(list.storage, *list.allocator, index + 1, growth, sizeof(record), bindings);
        index = foundation::InsertRecords(list.storage, *list.allocator, index, 1, sizeof(record), &record, growth);
        if (index < 0) return index;
    }
    Handler(list, index) = record;
    return index;
}
void PrependEventHandler(EventHandlerList& list, void* object, EventCallback callback, std::int32_t growth) {
    const EventHandlerRecord record{kHandlerVtable, object, callback};
    const auto index = foundation::InsertRecords(list.storage, *list.allocator, 0, 1, sizeof(record), &record, growth);
    if (index >= 0) Handler(list, index) = record;
}
void RemoveEventHandler(EventHandlerList& list, void* object, EventCallback callback) {
    if (!object) return;
    for (std::int32_t index = list.storage.count - 1; index >= 0; --index) {
        const auto& record = Handler(list, index);
        if (record.object == object && record.callback == callback) {
            const auto tail = list.storage.count - index - 1;
            if (tail > 0) std::memmove(&Handler(list, index), &Handler(list, index + 1), std::size_t(tail) * sizeof(record));
            --list.storage.count;
        }
    }
}
EventHandlerList* FindEventHandlers(EventHubStorage& hub, std::int32_t consumedClass, EventHubRuntime& runtime) {
    EventHandlerList* result = nullptr;
    for (std::int32_t index = 0; index < hub.classes.count; ++index) {
        auto& entry = Class(hub, index);
        if (runtime.names.Name(entry.eventClass) == runtime.names.Name(consumedClass)) {result = &entry.handlers; break;}
    }
    ReleaseClass(runtime.names, consumedClass);
    return result;
}
EventHandlerList& EnsureEventHandlers(EventHubStorage& hub, std::int32_t consumedClass, EventHubRuntime& runtime) {
    for (std::int32_t index = 0; index < hub.classes.count; ++index) {
        auto& entry = Class(hub, index);
        if (runtime.names.Name(entry.eventClass) == runtime.names.Name(consumedClass)) {
            ReleaseClass(runtime.names, consumedClass);
            return entry.handlers;
        }
    }
    auto index = hub.classes.count;
    if (index + 1 <= hub.classes.capacity) ++hub.classes.count;
    else {
        CheckGrowth(hub.classes, *hub.classAllocator, index + 1, 8, sizeof(EventClassHandlers), runtime.bindings);
        index = foundation::InsertRecords(hub.classes, *hub.classAllocator, index, 1, sizeof(EventClassHandlers), nullptr, 8);
        if (index < 0) throw foundation::StreamError("native EventHub class insertion writes at failed index -1");
    }
    auto& entry = Class(hub, index);
    entry.eventClass = -1;
    entry.handlers.storage = {};
    entry.handlers.allocator = runtime.defaultRecords;
    entry.eventClass = consumedClass;
    runtime.names.AddRef(consumedClass);
    ReleaseClass(runtime.names, consumedClass);
    return entry.handlers;
}
std::int32_t DispatchEvent(EventHubStorage& hub, EventRecord& event, EventHubRuntime& runtime) {
    auto invokeList = [&](EventHandlerList& list) {
        // The initial index is fixed; the data pointer is reread after every
        // callback, so appending/reallocating the same list remains observable.
        for (std::int32_t index = list.storage.count - 1; index >= 0; --index) {
            const auto result = InvokeEventHandler(Handler(list, index), event, hub);
            if (result) return result;
        }
        return std::int32_t(0);
    };
    auto result = invokeList(hub.before);
    if (result) return result == 2 ? 0 : result;
    // Pre-list callbacks may change the class before this reference is taken.
    const auto eventClass = event.eventClass;
    const auto names = [&]() -> foundation::GlobalNameMap& {
        return runtime.currentNames ? **runtime.currentNames : runtime.names;
    };
    names().AddRef(eventClass);
    bool armed = true; // 0070137A; native unwind action 008DB774 -> 00490F38
    try {
        for (std::int32_t index = 0; index < hub.classes.count; ++index) {
            auto& entry = Class(hub, index);
            const auto* registeredName = names().Name(entry.eventClass);
            const auto* snapshotName = names().Name(eventClass);
            if (registeredName == snapshotName) {
                result = invokeList(entry.handlers);
                break;
            }
        }
        if (!result) result = invokeList(hub.other);
        if (result) {
            armed = false; // native disarms before the explicit Release
            ReleaseClass(names(), eventClass);
            return result == 2 ? 0 : result;
        }
        const auto fallback = runtime.bindings.fallback ? runtime.bindings.fallback(runtime.bindings.context, hub, event) : 0;
        armed = false;
        ReleaseClass(names(), eventClass);
        return fallback; // Native fallback result 2 is intentionally not normalized.
    } catch (...) {
        if (armed) ReleaseClass(names(), eventClass);
        throw;
    }
}
} // namespace lrc::events
