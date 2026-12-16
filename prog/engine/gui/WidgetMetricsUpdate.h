#pragma once

#include "WidgetEventFallback.h"
#include "GuiTextFonts.h"

namespace lrc::gui {

struct WidgetMetricsUpdateContext {
    foundation::ContainerAllocator*& temporary; // current 009B6A30
    foundation::ContainerAllocator& globalDelete;
    foundation::GlobalNameMap*& eventNames; // current 009A1E24
    std::int32_t& coordinateClass; // current 009A1DDC
    GuiTextFontState fonts;
    void* context;
    void (*propagate)(void*, WidgetEventFallbackRecord&, WidgetGeometryMetrics*); // child +30
    std::int32_t (*dispatch)(void*, WidgetEventFallbackRecord&, events::EventRecord&,
        WidgetEventFallbackRecord* sender); // widget +04
};

// Creates an owned copy; existing metrics accept positive width/height changes
// only, while the initially absent branch stores both supplied integers.
void UpdateWidgetMetrics(WidgetEventFallbackRecord& widget, std::int32_t width,
    std::int32_t height, WidgetMetricsUpdateContext& context); // 005E0F78

} // namespace lrc::gui
