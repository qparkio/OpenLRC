#include "WidgetGeometryCompute.h"
#include <cmath>

namespace lrc::gui {

void ComputeWidgetGeometry(WidgetGeometryRecord& geometry,
    const WidgetGeometryMetrics* metrics, const WidgetGeometryRectangle* parent) {
    float x = static_cast<float>(EvaluateWidgetHorizontal(geometry.x, metrics, parent));
    float y = static_cast<float>(EvaluateWidgetVertical(geometry.y, metrics, parent));
    float width = static_cast<float>(EvaluateWidgetHorizontal(geometry.width, metrics, parent));
    double height = EvaluateWidgetVertical(geometry.height, metrics, parent);
    if (!(width >= 0.0f)) width = 0.0f;
    if (height < 0.0) height = 0.0;

    const double parentX = parent ? parent->x : 0.0;
    const double parentY = parent ? parent->y : 0.0;
    const double parentWidth = parent ? parent->width : metrics ? metrics->values[0] : width;
    const double parentHeight = parent ? parent->height : metrics ? metrics->values[1] : height;

    // Right/bottom anchors subtract the offset and size before adding the
    // parent extent. Regrouping can round half-pixel positions differently.
    switch (geometry.anchorFlags & 3) {
    case 0: x = static_cast<float>(parentX + x); break;
    case 1: x = static_cast<float>(parentX + x + (parentWidth - width) * 0.5); break;
    case 2: x = static_cast<float>(parentX - (double(x) + width) + parentWidth); break;
    case 3: x = geometry.rectangle.x; break;
    }
    switch (geometry.anchorFlags & 12) {
    case 0: y = static_cast<float>(parentY + y); break;
    case 4: y = static_cast<float>(parentY + y + (parentHeight - height) * 0.5); break;
    case 8: y = static_cast<float>(parentY - (double(y) + height) + parentHeight); break;
    case 12: y = geometry.rectangle.y; break;
    }

    // The original forces downward FRNDINT after adding 0.5, then restores CW
    // before each float store. Negative half ties consequently round upward.
    geometry.rectangle.x = static_cast<float>(std::floor(double(x) + 0.5));
    geometry.rectangle.y = static_cast<float>(std::floor(double(y) + 0.5));
    geometry.rectangle.width = static_cast<float>(std::floor(double(width) + 0.5));
    geometry.rectangle.height = static_cast<float>(std::floor(height + 0.5));
}

} // namespace lrc::gui
