#pragma once

#include <array>
#include <cstdint>

namespace lrc::gui {

struct WidgetGeometryMetrics {
    std::array<std::int32_t, 4> values;
};

struct WidgetGeometryRectangle {
    float x, y, width, height;
};

struct WidgetGeometryExpression {
    std::uint32_t opaque00;
    float constant;
    float metric2, metric3;
    float metric0Percent, metric1Percent;
    float parentWidthPercent, parentHeightPercent;
    std::array<std::uint8_t, 8> opaque20;
};

static_assert(sizeof(WidgetGeometryExpression) == 0x28);

// Native returns an x87 value. Wider arithmetic retains the original float
// store boundaries at callers; MSVC double versus x87 extended is an explicit
// numerical portability boundary tested by the differential corpus.
double EvaluateWidgetHorizontal(const WidgetGeometryExpression&,
    const WidgetGeometryMetrics*, const WidgetGeometryRectangle*); // 005D904C
double EvaluateWidgetVertical(const WidgetGeometryExpression&,
    const WidgetGeometryMetrics*, const WidgetGeometryRectangle*); // 005D90D0

} // namespace lrc::gui
