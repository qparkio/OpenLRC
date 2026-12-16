#pragma once

#include "ConsoleRenderer.h"
#include "../core/RecoveredEvents.h"

namespace lrc::gui {

struct WidgetHierarchyRecord {
    ConsoleWidgetRecord widget;
    foundation::RawStorage children; // +100/+104/+108
    foundation::ContainerAllocator* childAllocator; // +10C
    std::array<std::uint8_t, 0x94> opaque110;
    std::uint32_t value1A4;
    std::uint8_t inhibit1A8;
    std::array<std::uint8_t, 3> padding1A9;
};

static_assert(offsetof(WidgetHierarchyRecord, children) == 0x100);
static_assert(offsetof(WidgetHierarchyRecord, value1A4) == 0x1a4);
static_assert(offsetof(WidgetHierarchyRecord, inhibit1A8) == 0x1a8);

struct WidgetHierarchyContext {
    foundation::GlobalNameMap*& names;
    std::int32_t& coordinateClass; // 009A1DDC
    void* context;
    void* virtualContext;
    void (*detach)(void*, WidgetHierarchyRecord&); // child virtual +24
    void (*remove)(void*, WidgetHierarchyRecord&, WidgetHierarchyRecord*); // parent +5C
    void (*propagate)(void*, WidgetHierarchyRecord&, std::uint32_t); // child +30
    void (*dispatch)(void*, WidgetHierarchyRecord&, events::EventRecord&, ConsoleWidgetRecord* sender); // child +04
};

// Base widget constructor 005DA4D0/005DAECC installs 009E7B00. Its slots
// +24/+28/+30/+5C point to the four functions recovered below. Polymorphic
// dispatch remains explicit when a host installs a derived widget vtable.
void AppendWidgetChild(WidgetHierarchyRecord&, WidgetHierarchyRecord*, WidgetHierarchyContext&); // 005DA704
void DetachWidgetFromParent(WidgetHierarchyRecord&, WidgetHierarchyContext&); // 005D2754
void RemoveWidgetChild(WidgetHierarchyRecord&, WidgetHierarchyRecord*); // 005DAE48
void PropagateWidgetValue(WidgetHierarchyRecord&, std::uint32_t, WidgetHierarchyContext&); // 005DA8C8

// Bind only the three proven base-class virtual operations; keep the host's
// event-dispatch endpoint and provider references explicit.
void BindBaseWidgetHierarchy(WidgetHierarchyContext&);

} // namespace lrc::gui
