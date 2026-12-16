#pragma once
#include "GuiCaptureContainer.h"
#include "GuiFocusContainer.h"
#include "GuiContainerInputRouting.h"
#include "WidgetEventFallback.h"
#include <memory>

namespace lrc::gui {
struct GuiWindowContainerRecord {
    events::EventHubStorage hub; // +00..37
    std::uint32_t untouched38;
    WidgetGeometryMetrics metrics; // +3C
    ConsoleWidgetRecord* root; // +4C, owned node allocation 1AC
    ConsoleWidgetRecord* captured; // +50 raw
    ConsoleWidgetRecord* focused; // +54 raw
    std::uint32_t window; // +58 borrowed HWND
};
static_assert(sizeof(GuiWindowContainerRecord)==0x5c);
static_assert(offsetof(GuiWindowContainerRecord,metrics)==0x3c);
static_assert(offsetof(GuiWindowContainerRecord,root)==0x4c);
static_assert(offsetof(GuiWindowContainerRecord,captured)==0x50);
static_assert(offsetof(GuiWindowContainerRecord,focused)==0x54);
static_assert(offsetof(GuiWindowContainerRecord,window)==0x58);
struct GuiWindowContainerContext {
    events::EventHubRuntime& events;
    foundation::GlobalNameMap*& eventNames;
    foundation::GlobalNameMap*& handlerNames;
    std::int32_t& guiNodeClass;
    GuiContainerInputClasses classes;
    WidgetCaptureContainer*& selectedCapture; // 00933BB8
    WidgetFocusContainer*& selectedFocus; // 00933B98
    foundation::RawStorage& registry; // borrowed native raw pointer array
    void* services;
    // Required actual root allocation + ConstructBaseWidget005DA4D0(0,0,5).
    // Factory must allocate exactly 1AC via the current root allocator.
    WidgetEventFallbackRecord* (*createRoot)(void*,std::uint32_t bytes,float,float,std::uint32_t);
    void (*propagateMetrics)(void*,WidgetEventFallbackRecord&,WidgetGeometryMetrics*); // root +30
    void (*deleteRoot)(void*,WidgetEventFallbackRecord&,std::uint32_t flags); // +00(1)
    std::uint8_t (*isWidget)(void*,events::EventHandlerNodeRecord&,std::int32_t consumedClass);
    GuiCaptureMouseDriver (*currentMouseDriver)(void*);
    void (*setFocus)(void*,std::uint32_t);
    std::int32_t (*dispatchWidget)(void*,ConsoleWidgetRecord&,events::EventRecord&,void* sender);
};
// Owns full semantic container record, root lifetime and stable six callbacks.
// Does not create HWND or insert registry aliases (005EAB34 is separate).
class GuiWindowContainer {
public:
    GuiWindowContainer(std::uint32_t window,GuiWindowContainerContext&);
    ~GuiWindowContainer() noexcept(false);
    GuiWindowContainer(const GuiWindowContainer&)=delete;
    GuiWindowContainer& operator=(const GuiWindowContainer&)=delete;
    GuiWindowContainerRecord& record() noexcept {return record_;}
    WidgetCaptureContainer& captureRecord() noexcept;
    WidgetFocusContainer& focusRecord() noexcept;
    std::int32_t Dispatch(events::EventRecord&);
    void Destroy(); // native ordinary teardown ordering, idempotent host owner
private:
    GuiWindowContainerContext& context_;
    GuiWindowContainerRecord record_; // preserve native untouched bytes
    GuiCaptureContainerContext captureContext_;
    GuiFocusContainerContext focusContext_;
    GuiContainerInputContext inputContext_;
    std::unique_ptr<GuiCaptureContainer> capture_;
    std::unique_ptr<GuiFocusContainer> focus_;
    std::unique_ptr<GuiContainerInputRouting> input_;
    bool hubLive_=false,live_=false;
    events::EventHubRuntime Runtime();
    static bool Capacity(void*,void*,std::uint32_t);
    static std::int32_t Fallback(void*,events::EventHubStorage&,events::EventRecord&);
};
}
