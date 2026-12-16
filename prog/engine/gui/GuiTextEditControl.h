#pragma once
#include "WidgetEventFallback.h"

namespace lrc::gui {
// Native 250-byte storage. Unknown semantics retain offset names; no inferred
// property setters or refcounted widget ownership are exposed.
struct GuiTextEditRecord {
    WidgetEventFallbackRecord node;
    std::int32_t firstVisible1AC; // left/backspace decrement; NOT renderer pointer
    std::uint8_t cursorVisible1B0,flag1B1,padding1B2[2];
    WidgetGeometryExpression borderX,borderY;
    std::uint8_t luaOwned204,padding205[3];
    float blink208;
    foundation::RawStorage text20C;
    foundation::ContainerAllocator* textAllocator218;
    std::int32_t caret21C,font220;
    std::array<std::uint8_t,4> textColor224;
    float width228,height22C;
    std::uint8_t flag230,repeatActive231,padding232[2];
    float repeat234,delay238;
    std::uint8_t repeatStarted23C,padding23D[3];
    float step240;
    std::int32_t button244,value248,maxCount24C;
};
static_assert(sizeof(GuiTextEditRecord)==0x250);
static_assert(offsetof(GuiTextEditRecord,borderX)==0x1b4);
static_assert(offsetof(GuiTextEditRecord,borderY)==0x1dc);
static_assert(offsetof(GuiTextEditRecord,text20C)==0x20c);
static_assert(offsetof(GuiTextEditRecord,repeatActive231)==0x231);
static_assert(offsetof(GuiTextEditRecord,maxCount24C)==0x24c);
struct GuiTextEditControlContext {
    foundation::GlobalNameMap*& names;
    std::int32_t& mouseMove; // 009A1974; name-pointer comparison
    WidgetFocusContext& focus;
    WidgetCaptureContext& capture;
    void* services;
    bool (*hitTest)(void*,void* tester,GuiTextEditRecord&,const std::array<float,2>&,std::int32_t recursive);
};
// Bounded real native mouse/cancel controls. No partial initControlHandlers
// registrar is exposed: full native init installs six separately proven callbacks.
class GuiTextEditControl {
public:
    GuiTextEditControl(GuiTextEditRecord&,GuiTextEditControlContext&);
    std::int32_t Mouse(input::InputEvent&); // 00605EE4
    std::int32_t CancelRepeat(events::EventRecord&); // hide/show 00606020
private:
    GuiTextEditRecord& record_;
    GuiTextEditControlContext& context_;
    void RequireTextEdit() const;
};
}
