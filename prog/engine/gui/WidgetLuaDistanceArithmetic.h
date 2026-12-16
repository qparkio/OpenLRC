#pragma once

#include "GuiTextArithmetic.h"
#include "WidgetGeometry.h"

namespace lrc::gui::distance_arithmetic {

// Lua consumes a double. Original geometry keeps intermediate x87 values and
// stores a single qword immediately before lua_pushnumber. The older geometry
// API returns a C++ double and is used at independently proven float consumers.
__declspec(noinline) inline double StoreNumber(text_arithmetic::Extended value) {
    double result;
    __asm fld tbyte ptr value
    __asm fstp result
    return result;
}

inline double Evaluate(const WidgetGeometryExpression& expression,
    const WidgetGeometryMetrics* metrics, const WidgetGeometryRectangle* parent) {
    using namespace text_arithmetic;
    auto result = Load(expression.constant);
    const auto hundred = Load(100.0f);
    if (metrics) {
        auto metricValue = Add(Multiply(FromInteger(metrics->values[2]), Load(expression.metric2)),
            Multiply(FromInteger(metrics->values[3]), Load(expression.metric3)));
        metricValue = Add(metricValue, Multiply(FromInteger(metrics->values[0]),
            Divide(Load(expression.metric0Percent), hundred)));
        metricValue = Add(metricValue, Multiply(FromInteger(metrics->values[1]),
            Divide(Load(expression.metric1Percent), hundred)));
        result = Add(result, metricValue);
    }
    if (parent) {
        auto parentValue = Multiply(Divide(Load(expression.parentWidthPercent), hundred),
            Load(parent->width));
        parentValue = Add(parentValue, Multiply(Divide(Load(expression.parentHeightPercent), hundred),
            Load(parent->height)));
        result = Add(result, parentValue);
    } else if (metrics) {
        auto parentValue = Multiply(FromInteger(metrics->values[0]),
            Divide(Load(expression.parentWidthPercent), hundred));
        parentValue = Add(parentValue, Multiply(FromInteger(metrics->values[1]),
            Divide(Load(expression.parentHeightPercent), hundred)));
        result = Add(result, parentValue);
    }
    return StoreNumber(result);
}

} // namespace lrc::gui::distance_arithmetic
