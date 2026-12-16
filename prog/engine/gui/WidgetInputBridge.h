#pragma once
#include "WidgetVisibility.h"
namespace lrc::gui {
struct WidgetInputBridgeContext {
    foundation::GlobalNameMap*& names;
    std::int32_t& firstInputClass; // 009A1DEC
    std::int32_t& secondInputClass; // 009A1DFC
    void* context;
    std::int32_t (*embeddedHandler)(void*,WidgetVisibilityRecord&,events::EventRecord&,void* sender); // widget+150 virtual+04
};
std::int32_t ForwardWidgetInput(WidgetVisibilityRecord&,events::EventRecord&,WidgetInputBridgeContext&); // 005DA670
}
