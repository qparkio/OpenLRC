#include "GuiWindowContainer.h"
#include <stdexcept>

namespace lrc::gui {
WidgetCaptureContainer& GuiWindowContainer::captureRecord() noexcept {
    return reinterpret_cast<WidgetCaptureContainer&>(record_);
}
WidgetFocusContainer& GuiWindowContainer::focusRecord() noexcept {
    return reinterpret_cast<WidgetFocusContainer&>(record_);
}
events::EventHubRuntime GuiWindowContainer::Runtime() {
    if(!context_.eventNames)throw std::logic_error("window event names are absent");
    return {*context_.eventNames,context_.events.defaultRecords,context_.events.globalDelete,
        {this,Capacity,Fallback},&context_.eventNames};
}
bool GuiWindowContainer::Capacity(void* p,void* block,std::uint32_t bytes) {
    auto& owner=*static_cast<GuiWindowContainer*>(p);
    auto& binding=owner.context_.events.bindings;
    return binding.allocationHasCapacity(binding.context,block,bytes);
}
std::int32_t GuiWindowContainer::Fallback(void* p,events::EventHubStorage& hub,events::EventRecord& event) {
    auto& owner=*static_cast<GuiWindowContainer*>(p);
    return GuiContainerInputRouting::FallbackCallback(owner.input_.get(),hub,event);
}
GuiWindowContainer::GuiWindowContainer(std::uint32_t window,GuiWindowContainerContext& context)
    :context_(context),
    captureContext_{context.handlerNames,context.guiNodeClass,record_.window,context.services,
        context.isWidget,context.currentMouseDriver,context.dispatchWidget},
    focusContext_{context.handlerNames,context.guiNodeClass,record_.window,context.services,
        context.isWidget,context.setFocus,context.dispatchWidget},
    inputContext_{context.eventNames,context.classes,context.services,context.dispatchWidget} {
    if(!context.createRoot||!context.propagateMetrics||!context.deleteRoot
        ||!context.isWidget||!context.currentMouseDriver||!context.setFocus
        ||!context.dispatchWidget||!context.events.bindings.allocationHasCapacity
        ||!context.eventNames||!context.handlerNames||context.eventNames!=&context.events.names)
        throw std::invalid_argument("window container needs coherent live providers and actual root/services");
    auto runtime=Runtime();
    events::ConstructEventHub(record_.hub,runtime);hubLive_=true;
    record_.hub.virtualTable=0x009e9848;
    record_.root=nullptr;record_.captured=nullptr;record_.focused=nullptr;
    record_.window=window;record_.metrics.values={640,480,8,15};
    try {
        auto* root=context.createRoot(context.services,0x1ac,0.0f,0.0f,5);
        record_.root=reinterpret_cast<ConsoleWidgetRecord*>(root);
        if(!root)throw std::bad_alloc(); // native dereferences null on OOM
        root->geometry.width.metric0Percent=100.0f; // +B8
        root->geometry.height.metric1Percent=100.0f; // +E4
        context.propagateMetrics(context.services,*root,&record_.metrics);
        capture_=std::make_unique<GuiCaptureContainer>(captureRecord(),captureContext_);
        focus_=std::make_unique<GuiFocusContainer>(focusRecord(),focusContext_);
        input_=std::make_unique<GuiContainerInputRouting>(
            GuiContainerInputState{record_.hub,record_.root,record_.captured,record_.focused},inputContext_);
        capture_->InitializeHandlers(runtime,context.eventNames,context.classes.captureGain,context.classes.captureLoss);
        focus_->InitializeHandlers(runtime,context.eventNames,context.classes.focusGain,context.classes.focusLoss);
        input_->InitializeHandlers(runtime);
        live_=true;
    } catch(...) {
        // Host construction failure policy, not native OOM/CRT parity.
        if(record_.root)context.deleteRoot(context.services,
            *reinterpret_cast<WidgetEventFallbackRecord*>(record_.root),1);
        events::DestroyEventHub(record_.hub,0,runtime);hubLive_=false;
        throw;
    }
}
GuiWindowContainer::~GuiWindowContainer() noexcept(false) {Destroy();}
std::int32_t GuiWindowContainer::Dispatch(events::EventRecord& event) {
    if(!live_)throw std::logic_error("window container is destroyed");
    auto runtime=Runtime();return events::DispatchEvent(record_.hub,event,runtime);
}
void GuiWindowContainer::Destroy() {
    if(!hubLive_)return;
    record_.hub.virtualTable=0x009e9848;
    if(context_.selectedCapture==&captureRecord())context_.selectedCapture=nullptr;
    if(context_.selectedFocus==&focusRecord())context_.selectedFocus=nullptr;
    auto** aliases=reinterpret_cast<GuiWindowContainerRecord**>(context_.registry.data);
    for(std::int32_t index=0;index<context_.registry.count;++index)
        if(aliases[index]==&record_){aliases[index]=nullptr;break;}
    // Preserve native root slot throughout deletion; selected providers and
    // first registry alias are already cleared, other aliases intentionally stay.
    if(record_.root)context_.deleteRoot(context_.services,
        *reinterpret_cast<WidgetEventFallbackRecord*>(record_.root),1);
    auto runtime=Runtime();events::DestroyEventHub(record_.hub,0,runtime);
    hubLive_=false;live_=false;
    input_.reset();focus_.reset();capture_.reset();
}
}
