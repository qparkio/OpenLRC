#pragma once
#include "RecoveredEventHandlers.h"

namespace lrc::events {
struct HandlerQueryBindings {
    void* context;
    bool (*isClass)(void*, EventHandlerNodeRecord&, std::int32_t consumedClass); // virtual +0C consumes its reference
    bool (*matches)(void*, EventHandlerNodeRecord&, const ScriptHandlerKey&); // virtual +08
};
struct EventHubLuaRuntime {
    EventHubRuntime& hub;
    foundation::GlobalNameMap& handlerClasses;
    const std::int32_t& preClass; // 009A1E1C
    const std::int32_t& otherClass; // 009A1E20
    const std::int32_t& scriptClass; // 009A2254
    foundation::ContainerAllocator*& scriptObjects; // current 009B6A38
    EventCallback forwardHandlerEvent; // typed binding of 005CC094 -> object virtual +04
    HandlerQueryBindings queries;
};
int PrependEventHandlerLua(EventHubStorage&, lua_State*, EventHubLuaRuntime&); // 007015F0
int AppendEventHandlerLua(EventHubStorage&, lua_State*, EventHubLuaRuntime&); // 00701B1C
int RemoveEventHandlerLua(EventHubStorage&, lua_State*, EventHubLuaRuntime&); // 00701FEC
void DestroyScriptHandlerKey(ScriptHandlerKey&, foundation::GlobalNameMap& handlerClasses); // 0070264C
} // namespace lrc::events
