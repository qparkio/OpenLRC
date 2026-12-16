#pragma once

#include "WidgetGeometryCompute.h"
#include "WidgetEventRouting.h"
#include "WidgetFocus.h"
#include "WidgetCapture.h"
#include "../core/UserInputEvents.h"

namespace lrc::gui {

struct WidgetEventFallbackRecord {
    std::uint32_t virtualTable;
    std::array<std::uint8_t, 0x38> opaque04;
    void* drawDelegate; // +3C, virtual +1C
    void* hitTester; // +40, virtual +1C
    WidgetGeometryRecord geometry;
    std::uint32_t flagsF8;
    WidgetEventFallbackRecord* parent;
    foundation::RawStorage children;
    foundation::ContainerAllocator* childAllocator;
    WidgetRouteHub upward;
    WidgetRouteHub downward;
    std::uint32_t opaque190;
    void* firstVisual;
    void* secondVisual;
    std::array<std::uint8_t, 8> opaque19C;
    WidgetGeometryMetrics* metrics;
    std::uint8_t inhibit1A8;
    std::array<std::uint8_t, 3> padding1A9;
};

static_assert(offsetof(WidgetEventFallbackRecord, geometry) == 0x44);
static_assert(offsetof(WidgetEventFallbackRecord, flagsF8) == 0xf8);
static_assert(offsetof(WidgetEventFallbackRecord, upward) == 0x110);
static_assert(offsetof(WidgetEventFallbackRecord, downward) == 0x150);
static_assert(offsetof(WidgetEventFallbackRecord, firstVisual) == 0x194);
static_assert(offsetof(WidgetEventFallbackRecord, metrics) == 0x1a4);

struct WidgetFallbackClasses {
    std::int32_t& coordinate; // 009A1DDC
    std::int32_t& draw; // 009A1DE0
    std::int32_t& hidden; // 009A1DE4
    std::int32_t& input; // 009A1DEC
    std::int32_t& rootPc; // 009A1DF0
    std::int32_t& wheelUp; // 009A1990
    std::int32_t& wheelDown; // 009A1994
};

struct WidgetEventFallbackContext {
    foundation::GlobalNameMap*& names;
    WidgetFallbackClasses classes;
    WidgetFocusContext& focus;
    WidgetCaptureContext& capture;
    void* context;
    std::int32_t (*dispatchHub)(void*, WidgetRouteHub&, events::EventRecord&);
    std::int32_t (*dispatchWidget)(void*, WidgetEventFallbackRecord&,
        events::EventRecord&, void* sender); // widget virtual +04
    void (*updateVisual)(void*, void* visual, WidgetGeometryMetrics*,
        WidgetGeometryRecord&); // visual virtual +10
    void (*drawVisual)(void*, void* visual, events::EventRecord&); // visual +14
    void (*drawDelegate)(void*, void* delegate, WidgetEventFallbackRecord&,
        events::EventRecord&); // delegate +1C
    bool (*hitTest)(void*, void* tester, WidgetEventFallbackRecord&,
        const std::array<float, 2>&, std::int32_t recursive); // tester +1C
};

std::int32_t HandleWidgetFallback(WidgetEventFallbackRecord&, events::EventRecord&,
    WidgetEventFallbackContext&); // 005E111C

} // namespace lrc::gui
