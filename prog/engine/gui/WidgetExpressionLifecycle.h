#pragma once

#include "WidgetDestruction.h"

namespace lrc::gui {

struct WidgetExpressionLifecycleContext {
    void* context = nullptr;
    void (*releaseResource)(void*, void*) = ReleaseSemanticWidgetResource;
};

// Only the pointer word at +20 is cleared. Numeric fields, the opaque vtable
// word, and trailing +24 storage remain exactly as supplied by the caller.
void DestroyWidgetExpression(WidgetGeometryExpression& expression,
    WidgetExpressionLifecycleContext& context); // 005D225C

} // namespace lrc::gui
