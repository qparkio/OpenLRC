#pragma once
#include "WidgetFocus.h"

namespace lrc::gui {
struct GuiFocusContainerContext {
    foundation::GlobalNameMap*& handlerNames; // live 009A1E28
    std::int32_t& guiNodeClass; // acquired CLSID_GuiNode 00933B4C
    std::uint32_t& window; // borrowed native +58, outside focus record prefix
    void* services;
    // Actual +0C consumes the retained class reference; low AL is returned.
    std::uint8_t (*isWidget)(void*,events::EventHandlerNodeRecord&,std::int32_t);
    // Required USER32 SetFocus semantic endpoint. Native ignores its result.
    void (*setFocus)(void*,std::uint32_t);
    std::int32_t (*dispatchRoot)(void*,ConsoleWidgetRecord&,events::EventRecord&,void* sender);
};
// Stable owner of installed callback endpoints; borrows record/context/hub.
// Owner must outlive its registered handler lists. No HWND/root ownership here.
class GuiFocusContainer {
public:
    GuiFocusContainer(WidgetFocusContainer&,GuiFocusContainerContext&);
    GuiFocusContainer(const GuiFocusContainer&)=delete;
    GuiFocusContainer& operator=(const GuiFocusContainer&)=delete;
    std::int32_t Gain(events::EventRecord&); // +28 005EB0AC
    std::int32_t Release(events::EventRecord&); // +2C 005EB110
    void InitializeHandlers(events::EventHubRuntime&,foundation::GlobalNameMap*&,
        std::int32_t& gainedClass,std::int32_t& lostClass);
    WidgetFocusContainer& record() noexcept {return record_;}
private:
    WidgetFocusContainer& record_;
    GuiFocusContainerContext& context_;
    void RequireContainer() const;
    static std::int32_t GainCallback(void*,events::EventRecord&,events::EventHubStorage&);
    static std::int32_t ReleaseCallback(void*,events::EventRecord&,events::EventHubStorage&);
};
}
