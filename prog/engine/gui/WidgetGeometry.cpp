#include "WidgetGeometry.h"

namespace lrc::gui {
namespace {

double Evaluate(const WidgetGeometryExpression& expression,
    const WidgetGeometryMetrics* metrics, const WidgetGeometryRectangle* parent) {
    double result = expression.constant;
    if (metrics) {
        double metricValue = double(metrics->values[2]) * expression.metric2
            + double(metrics->values[3]) * expression.metric3;
        metricValue += double(metrics->values[0]) * (double(expression.metric0Percent) / 100.0);
        metricValue += double(metrics->values[1]) * (double(expression.metric1Percent) / 100.0);
        result += metricValue;
    }

    if (parent) {
        double parentValue = (double(expression.parentWidthPercent) / 100.0) * parent->width;
        parentValue += (double(expression.parentHeightPercent) / 100.0) * parent->height;
        result += parentValue;
    } else if (metrics) {
        double parentValue = double(metrics->values[0]) * (double(expression.parentWidthPercent) / 100.0);
        parentValue += double(metrics->values[1]) * (double(expression.parentHeightPercent) / 100.0);
        result += parentValue;
    }
    return result;
}

} // namespace

double EvaluateWidgetHorizontal(const WidgetGeometryExpression& expression,
    const WidgetGeometryMetrics* metrics, const WidgetGeometryRectangle* parent) {
    return Evaluate(expression, metrics, parent);
}

double EvaluateWidgetVertical(const WidgetGeometryExpression& expression,
    const WidgetGeometryMetrics* metrics, const WidgetGeometryRectangle* parent) {
    return Evaluate(expression, metrics, parent);
}

} // namespace lrc::gui
