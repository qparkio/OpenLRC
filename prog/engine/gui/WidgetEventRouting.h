#pragma once

#include "WidgetHierarchy.h"

namespace lrc::gui {

struct WidgetRouteHub {
    events::EventHubStorage hub;
    std::uint32_t opaque38;
    WidgetHierarchyRecord* owner; // +3C; widget+14C or widget+18C
};

static_assert(offsetof(WidgetRouteHub, owner) == 0x3c);
static_assert(sizeof(WidgetRouteHub) == 0x40);

struct WidgetRoutingBindings {
    void* context;
    std::int32_t (*dispatch)(void*, WidgetHierarchyRecord&, events::EventRecord&,
        events::EventHubStorage* sender); // widget virtual +04
};

// Constructor005DA4D0 installs table9E7C40 on widget+150 and table9E7C20
// on widget+110. These are their respective +1C fallback operations.
std::int32_t ForwardWidgetChildren(WidgetRouteHub&, events::EventRecord&,
    const WidgetRoutingBindings&); // 005E17A4
std::int32_t ForwardWidgetParent(WidgetRouteHub&, events::EventRecord&,
    const WidgetRoutingBindings&); // 005E17F4

} // namespace lrc::gui
