#pragma once
#include "ConsoleRenderer.h"
#include "../core/RecoveredEvents.h"
namespace lrc::gui {
struct WidgetFocusContainer {
    std::uint32_t virtualTable;
    std::array<std::uint8_t,0x48> opaque04;
    ConsoleWidgetRecord* root; // +4C
    std::uint32_t opaque50;
    ConsoleWidgetRecord* focused; // +54, maintained by container event handling
};
static_assert(offsetof(WidgetFocusContainer,root)==0x4c&&offsetof(WidgetFocusContainer,focused)==0x54);
struct WidgetFocusContext {
    WidgetFocusContainer*& selected; // 00933B98
    foundation::RawStorage& containers; // 00933BA8/BAC/BB0
    foundation::GlobalNameMap*& names;
    std::int32_t& lostClass; // 009A1E0C
    std::int32_t& gainedClass; // 009A1E08
    void* context;
    void (*dispatch)(void*,WidgetFocusContainer&,events::EventRecord&,void* sender); // container virtual +04
};
void SetFocusedWidget(ConsoleWidgetRecord*,WidgetFocusContext&); // 005EA90C
ConsoleWidgetRecord* FocusedWidget(const WidgetFocusContext&); // 005EAB24
}
