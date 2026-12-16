#pragma once
#include "../core/RecoveredEvents.h"
#include <array>
namespace lrc::gui {
struct WidgetVisibilityRecord {
    std::uint32_t virtualTable,opaque04;
    events::EventHandlerList before;
    std::array<std::uint8_t,0xe0> opaque18;
    std::uint32_t flagsF8;
    void* parentFC;
};
static_assert(offsetof(WidgetVisibilityRecord,before)==8&&offsetof(WidgetVisibilityRecord,flagsF8)==0xf8&&sizeof(WidgetVisibilityRecord)==0x100);
struct WidgetVisibilityContext {
    foundation::GlobalNameMap*& names;
    std::int32_t& shownClass; // 009A1DE8
    std::int32_t& hiddenClass; // 009A1DE4
    events::EventHubBindings handlerBindings;
    events::EventCallback hiddenHandler; // 005DA634
    void* context;
    void (*dispatch)(void*,WidgetVisibilityRecord&,events::EventRecord&,void* sender); // widget virtual +04
};
void SetWidgetVisible(WidgetVisibilityRecord&,std::uint32_t visible,WidgetVisibilityContext&); // 005DD9CC
// Hidden widgets suppress all events except the coordinate event. Object and
// hub arguments are unread; the host supplies mutable global providers.
std::int32_t FilterHiddenWidgetEvent(const events::EventRecord&,foundation::GlobalNameMap*&,std::int32_t& coordinateClass); // 005DA634
}
