#include "RecoveredEventHubLua.h"
#include "../recovery/foundation.h"
#include <cstring>

namespace lrc::events {
namespace {
void Release(foundation::GlobalNameMap& names, std::int32_t id) {if (id != -1) names.Release(id);}
EventHandlerList* SelectList(EventHubStorage& hub, std::int32_t id, EventHubLuaRuntime& runtime, bool create) {
    auto& names = runtime.hub.names;
    if (names.Name(id) == names.Name(runtime.preClass)) return &hub.before;
    if (names.Name(id) == names.Name(runtime.otherClass)) return &hub.other;
    names.AddRef(id);
    return create ? &EnsureEventHandlers(hub, id, runtime.hub) : FindEventHandlers(hub, id, runtime.hub);
}
int AddScriptHandler(EventHubStorage& hub, lua_State* state, EventHubLuaRuntime& runtime, bool prepend) {
    (void)lua_tonumber(state, 0); // present in all three native Lua methods
    auto& names = runtime.hub.names;
    const auto id = ReadEventClassLua(state, 1, names);
    auto& allocator = *runtime.scriptObjects;
    auto* object = static_cast<ScriptEventHandlerRecord*>(allocator.allocate(allocator.context, sizeof(ScriptEventHandlerRecord)));
    if (object) ConstructScriptEventHandler(*object, state, 2);
    auto& list = *SelectList(hub, id, runtime, true);
    if (prepend) PrependEventHandler(list, object, runtime.forwardHandlerEvent, 8);
    else AppendEventHandler(list, object, runtime.forwardHandlerEvent, 8, runtime.hub.bindings);
    Release(names, id);
    // Neither object-allocation nor list-insertion failure frees the callback.
    // Insertion of an object=null record is genuine native behavior.
    return 0;
}
}
int PrependEventHandlerLua(EventHubStorage& hub, lua_State* state, EventHubLuaRuntime& runtime) {
    return AddScriptHandler(hub, state, runtime, true);
}
int AppendEventHandlerLua(EventHubStorage& hub, lua_State* state, EventHubLuaRuntime& runtime) {
    return AddScriptHandler(hub, state, runtime, false);
}
int RemoveEventHandlerLua(EventHubStorage& hub, lua_State* state, EventHubLuaRuntime& runtime) {
    (void)lua_tonumber(state, 0);
    auto& names = runtime.hub.names;
    const auto id = ReadEventClassLua(state, 1, names);
    const auto* function = lua_topointer(state, 2);
    auto* list = SelectList(hub, id, runtime, false);
    if (list) {
        auto& classes = runtime.handlerClasses;
        const auto scriptClass = runtime.scriptClass;
        classes.AddRef(scriptClass);
        const ScriptHandlerKey key{scriptClass, function};
        classes.AddRef(key.handlerClass);
        Release(classes, scriptClass);
        for (auto index = list->storage.count - 1; index >= 0; --index) {
            auto* object = static_cast<EventHandlerNodeRecord*>(reinterpret_cast<EventHandlerRecord*>(list->storage.data)[index].object);
            classes.AddRef(key.handlerClass);
            if (!object) throw foundation::StreamError("native EventHub Lua removal dereferences a null handler from failed allocation");
            if (runtime.queries.isClass(runtime.queries.context, *object, key.handlerClass) &&
                runtime.queries.matches(runtime.queries.context, *object, key)) {
                const auto tail = list->storage.count - index - 1;
                if (tail > 0) {
                    auto* records = reinterpret_cast<EventHandlerRecord*>(list->storage.data);
                    std::memmove(records + index, records + index + 1, std::size_t(tail) * sizeof(EventHandlerRecord));
                }
                --list->storage.count;
            }
        }
        auto ownedKey = key;
        DestroyScriptHandlerKey(ownedKey, classes);
    }
    Release(names, id);
    return 0;
}
void DestroyScriptHandlerKey(ScriptHandlerKey& key, foundation::GlobalNameMap& classes) {
    Release(classes, key.handlerClass);
}
} // namespace lrc::events
