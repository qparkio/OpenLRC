#pragma once
#include "RecoveredEvents.h"

namespace lrc::events {
// The receiver's virtual +04 is supplied by its dynamic native type. The Lua
// argument conversion and return-value push are recovered independently.
struct HandlerEventLuaBinding {
    void* context;
    std::int32_t (*handle)(void*, EventHandlerNodeRecord&, EventRecord* event,
        EventHandlerNodeRecord* sender);
};
int HandleEventFromLua(lua_State*, EventHandlerNodeRecord&, EventLuaContext&,
    HandlerEventLuaBinding); // 00700628
} // namespace lrc::events
