#pragma once

#include "WidgetEventFallback.h"
#include "../recovery/foundation_containers.h"

struct lua_State;

namespace lrc::gui {

struct WidgetLuaDistanceContext {
    foundation::ContainerAllocator*& strings; // current 009B6A34
};

// Both native methods consume argument 1 and push one Lua number. A GuiDistance
// userdata stores a pointer to the actual forty-byte geometry expression.
int EvaluateWidgetLuaHorizontal(WidgetEventFallbackRecord&, lua_State*,
    WidgetLuaDistanceContext&); // 005DB018
int EvaluateWidgetLuaVertical(WidgetEventFallbackRecord&, lua_State*,
    WidgetLuaDistanceContext&); // 005DB720

} // namespace lrc::gui
