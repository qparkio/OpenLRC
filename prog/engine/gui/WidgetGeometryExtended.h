#pragma once
#include "WidgetGeometry.h"
#include "GuiTextArithmetic.h"

namespace lrc::gui {
// 005D90D0: retain the x87 result until a caller's native float store.
// The existing double-return adapter remains a separate portability boundary.
inline text_arithmetic::Extended EvaluateWidgetVerticalExtended(
    const WidgetGeometryExpression& expression,
    const WidgetGeometryMetrics* metrics,
    const WidgetGeometryRectangle* parent) {
    using namespace text_arithmetic;
    auto result = Load(expression.constant);
    const auto hundred = Load(100.0f); // image float at 00901AC4
    auto percent = [&](float value) { return Divide(Load(value), hundred); };
    if (metrics) {
        auto font = Add(Multiply(FromInteger(metrics->values[2]), Load(expression.metric2)),
                        Multiply(FromInteger(metrics->values[3]), Load(expression.metric3)));
        font = Add(font, Multiply(FromInteger(metrics->values[0]), percent(expression.metric0Percent)));
        font = Add(font, Multiply(FromInteger(metrics->values[1]), percent(expression.metric1Percent)));
        result = Add(result, font);
    }
    if (parent) {
        auto relative = Add(Multiply(percent(expression.parentWidthPercent), Load(parent->width)),
                            Multiply(percent(expression.parentHeightPercent), Load(parent->height)));
        result = Add(result, relative);
    } else if (metrics) {
        auto relative = Add(Multiply(FromInteger(metrics->values[0]), percent(expression.parentWidthPercent)),
                            Multiply(FromInteger(metrics->values[1]), percent(expression.parentHeightPercent)));
        result = Add(result, relative);
    }
    return result;
}
} // namespace lrc::gui
