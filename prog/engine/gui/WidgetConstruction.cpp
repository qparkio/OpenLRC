#include "WidgetConstruction.h"

#include <algorithm>

namespace lrc::gui {
namespace {

void InitializeExpression(WidgetGeometryExpression& expression) {
    expression.opaque00 = 0x9e7ac0;
    expression.constant = 0.0f;
    expression.metric2 = 0.0f;
    expression.metric3 = 0.0f;
    expression.metric0Percent = 0.0f;
    expression.metric1Percent = 0.0f;
    expression.parentWidthPercent = 0.0f;
    expression.parentHeightPercent = 0.0f;
    // +24 is deliberately preserved; only the first word at +20 is cleared.
    std::fill_n(expression.opaque20.begin(), 4, std::uint8_t{0});
}

} // namespace

void ConstructWidgetGeometry(WidgetGeometryRecord& geometry,
    float widthMetric2, float heightMetric3, std::uint32_t anchorFlags) {
    geometry.anchorFlags = anchorFlags;
    InitializeExpression(geometry.x);
    InitializeExpression(geometry.y);
    InitializeExpression(geometry.width);
    geometry.width.metric2 = widthMetric2;
    InitializeExpression(geometry.height);
    geometry.height.metric3 = heightMetric3;

    // The constructor inlines this same evaluation with both inputs null.
    // Reserved anchor modes retain the caller's previous x/y before rounding.
    ComputeWidgetGeometry(geometry, nullptr, nullptr);
}

void ConstructBaseWidget(WidgetEventFallbackRecord& widget,
    float widthMetric2, float heightMetric3, std::uint32_t anchorFlags,
    events::EventHubRuntime& runtime) {
    auto& baseHub = reinterpret_cast<events::EventHubStorage&>(widget);
    events::ConstructEventHub(baseHub, runtime);
    widget.virtualTable = 0x9e7b00;
    widget.drawDelegate = nullptr;
    widget.hitTester = nullptr;
    ConstructWidgetGeometry(widget.geometry, widthMetric2, heightMetric3, anchorFlags);

    widget.flagsF8 = 0;
    widget.parent = nullptr;
    widget.children = {};
    widget.childAllocator = runtime.defaultRecords;

    events::ConstructEventHub(widget.upward.hub, runtime);
    widget.upward.hub.virtualTable = 0x9e7c20;
    widget.upward.owner = reinterpret_cast<WidgetHierarchyRecord*>(&widget);
    events::ConstructEventHub(widget.downward.hub, runtime);
    widget.downward.hub.virtualTable = 0x9e7c40;
    widget.downward.owner = reinterpret_cast<WidgetHierarchyRecord*>(&widget);

    widget.opaque190 = 0xffffffff;
    widget.firstVisual = nullptr;
    widget.secondVisual = nullptr;
    std::fill_n(widget.opaque19C.begin(), 4, std::uint8_t{0});
    widget.metrics = nullptr;
    widget.inhibit1A8 = 0;
}

void ConstructDefaultBaseWidget(WidgetEventFallbackRecord& widget,
    events::EventHubRuntime& runtime) {
    ConstructBaseWidget(widget, 0.0f, 0.0f, 5, runtime);
}

} // namespace lrc::gui
