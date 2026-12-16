#include "WidgetExpressionLifecycle.h"

#include <cstring>

namespace lrc::gui {

void DestroyWidgetExpression(WidgetGeometryExpression& expression,
    WidgetExpressionLifecycleContext& context) {
    void* previous;
    static_assert(sizeof(previous) == 4);
    std::memcpy(&previous, expression.opaque20.data(), sizeof(previous));
    std::memset(expression.opaque20.data(), 0, sizeof(previous));
    if (previous) {
        context.releaseResource(context.context, previous);
    }
}

} // namespace lrc::gui
