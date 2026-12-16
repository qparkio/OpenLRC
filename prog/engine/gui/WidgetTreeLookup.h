#pragma once

#include "WidgetEventFallback.h"

namespace lrc::gui {

struct WidgetTreeLookupContext {
    foundation::GlobalNameMap*& objectNames; // current 009A1E2C
    void* context;
    void* (*findVisual)(void*, void* visual, std::int32_t& requested); // visual +18
    void* (*findWidgetVisual)(void*, WidgetEventFallbackRecord&, std::int32_t&); // widget +34
    WidgetEventFallbackRecord* (*findWidget)(void*, WidgetEventFallbackRecord&,
        std::int32_t&); // widget +48
    void (*diagnosticContext)(void*, const char* file, std::int32_t line); // 0079455C
    void (*missingObject)(void*, const char* format, const char* requested,
        const char* owner); // 0079429C
};

void* FindWidgetVisual(WidgetEventFallbackRecord& widget, std::int32_t& requested,
    WidgetTreeLookupContext& context); // 005DA938
WidgetEventFallbackRecord* FindNamedWidget(WidgetEventFallbackRecord& widget,
    std::int32_t& requested, WidgetTreeLookupContext& context); // 005DABE8

// Original fatal diagnostics may throw. If the host endpoint returns, these
// wrappers return the saved null result, just as the native normal body does.
void* RequireWidgetVisual(WidgetEventFallbackRecord& widget, std::int32_t& requested,
    WidgetTreeLookupContext& context); // 005DA9CC
WidgetEventFallbackRecord* RequireNamedWidget(WidgetEventFallbackRecord& widget,
    std::int32_t& requested, WidgetTreeLookupContext& context); // 005DAC5C

} // namespace lrc::gui
