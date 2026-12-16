#include "WidgetMetricsUpdate.h"

#include <cmath>
#include <limits>
#include <new>

namespace lrc::gui {
namespace {

std::int32_t TruncateMetric(float value) {
    // Native uses FISTP under temporary truncate rounding. The out-of-range
    // signed height -> float conversion produces the x87 indefinite integer.
    const auto number = static_cast<double>(value);
    if (!std::isfinite(number) || number < -2147483648.0 || number >= 2147483648.0) {
        return std::numeric_limits<std::int32_t>::min();
    }
    return static_cast<std::int32_t>(number);
}

} // namespace

void UpdateWidgetMetrics(WidgetEventFallbackRecord& widget, std::int32_t width,
    std::int32_t height, WidgetMetricsUpdateContext& context) {
    auto* allocator = context.temporary;
    auto* replacement = static_cast<WidgetGeometryMetrics*>(
        allocator->allocate(allocator->context, sizeof(WidgetGeometryMetrics)));
    if (!replacement) {
        // Original dereferences allocation failure. The host allocation-failure
        // exception is an explicit boundary outside the successful-body claim.
        throw std::bad_alloc();
    }

    if (widget.metrics) {
        *replacement = *widget.metrics;
        if (width > 0) replacement->values[0] = width;
        if (height > 0) replacement->values[1] = height;
    } else {
        GuiTextPoint fontMetrics;
        GetGuiTextFontMetrics(context.fonts, fontMetrics, 0);
        replacement->values = {width, height,
            TruncateMetric(fontMetrics.x), TruncateMetric(fontMetrics.y)};
    }

    if (widget.inhibit1A8 && widget.metrics) {
        context.globalDelete.release(context.globalDelete.context, widget.metrics);
    }
    widget.metrics = replacement;
    widget.inhibit1A8 = 1;

    auto count = widget.children.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto** children = reinterpret_cast<WidgetEventFallbackRecord**>(widget.children.data);
        if (auto* child = children[index]) {
            // A prior callback can replace the current metrics pointer.
            context.propagate(context.context, *child, widget.metrics);
            count = widget.children.count;
        }
    }

    events::EventRecord event;
    event.virtualTable = 0x9d6218;
    event.handler = &widget;
    event.propagation = 0;
    event.eventClass = context.coordinateClass;
    context.eventNames->AddRef(event.eventClass);
    context.dispatch(context.context, widget, event, &widget);
    // Both the class and the global provider can change inside dispatch.
    if (event.eventClass != -1) context.eventNames->Release(event.eventClass);
}

} // namespace lrc::gui
