#pragma once

#include "WidgetEventFallback.h"

namespace lrc::gui {

// These initializers preserve every byte left untouched by the native bodies.
// Constructor unwinding and the incidental register return are ABI boundaries.
void ConstructWidgetGeometry(WidgetGeometryRecord& geometry,
    float widthMetric2, float heightMetric3, std::uint32_t anchorFlags); // 005D8D94

void ConstructBaseWidget(WidgetEventFallbackRecord& widget,
    float widthMetric2, float heightMetric3, std::uint32_t anchorFlags,
    events::EventHubRuntime& runtime); // 005DA4D0

void ConstructDefaultBaseWidget(WidgetEventFallbackRecord& widget,
    events::EventHubRuntime& runtime); // 005DAECC

} // namespace lrc::gui
