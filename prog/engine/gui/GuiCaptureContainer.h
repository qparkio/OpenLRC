#pragma once
#include "WidgetCapture.h"

namespace lrc::gui {
// Explicit native driver +24/+28 operations. The current-provider callback
// returns the real driver and endpoints; no C++ vtable is a native overlay.
struct GuiCaptureMouseDriver {
    void* driver;
    void (*capture)(void*,std::uint32_t window); // native mouse driver +24
    void (*release)(void*); // native mouse driver +28
};
struct GuiCaptureContainerContext {
    foundation::GlobalNameMap*& handlerNames; // live 009A1E28, not event names
    std::int32_t& guiNodeClass; // acquired CLSID_GuiNode, live 00933B4C
    std::uint32_t& window; // native container+58; explicit outside +50 prefix
    void* services;
    // Actual handler virtual +0C, CONSUMES the retained candidate class.
    std::uint8_t (*isWidget)(void*,events::EventHandlerNodeRecord&,std::int32_t consumedClass);
    GuiCaptureMouseDriver (*currentMouseDriver)(void*); // 006DF44C
    std::int32_t (*dispatchRoot)(void*,ConsoleWidgetRecord&,events::EventRecord&,void* sender);
};
// Borrows existing container+hub storage and context; must outlive installed
// callbacks. Native container has EventHub prefix at zero and vtable009E9848.
// No root allocation/window creation/OS capture is silently provided here.
class GuiCaptureContainer {
public:
    GuiCaptureContainer(WidgetCaptureContainer&,GuiCaptureContainerContext&);
    GuiCaptureContainer(const GuiCaptureContainer&)=delete;
    GuiCaptureContainer& operator=(const GuiCaptureContainer&)=delete;
    std::int32_t Gain(events::EventRecord&); // +20 005EB008
    std::int32_t Release(events::EventRecord&); // +24 005EB070
    // Hub MUST already be constructed. Adds native gain/release handlers in
    // order via genuine consumed-class lookup and append growth eight.
    void InitializeHandlers(events::EventHubRuntime&,foundation::GlobalNameMap*& eventNames,
        std::int32_t& gainedClass,std::int32_t& lostClass);
    WidgetCaptureContainer& record() noexcept {return record_;}
private:
    WidgetCaptureContainer& record_;
    GuiCaptureContainerContext& context_;
    void RequireContainer() const;
    static std::int32_t GainCallback(void*,events::EventRecord&,events::EventHubStorage&);
    static std::int32_t ReleaseCallback(void*,events::EventRecord&,events::EventHubStorage&);
};
}
