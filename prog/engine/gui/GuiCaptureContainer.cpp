#include "GuiCaptureContainer.h"
#include <stdexcept>

namespace lrc::gui {
GuiCaptureContainer::GuiCaptureContainer(WidgetCaptureContainer& record,
    GuiCaptureContainerContext& context):record_(record),context_(context) {
    RequireContainer();
    if(!context_.isWidget||!context_.currentMouseDriver||!context_.dispatchRoot)
        throw std::invalid_argument("capture container needs actual class/driver/root endpoints");
}
void GuiCaptureContainer::RequireContainer() const {
    if(record_.virtualTable!=0x009e9848)
        throw std::invalid_argument("capture endpoints require live native container family");
}
std::int32_t GuiCaptureContainer::Gain(events::EventRecord& event) {
    RequireContainer();
    auto* candidate=event.handler; // native caches before consuming class query
    if(candidate) {
        if(!context_.handlerNames)throw std::logic_error("handler-class names are absent");
        const auto id=context_.guiNodeClass;
        context_.handlerNames->AddRef(id);
        if(!context_.isWidget(context_.services,
            *static_cast<events::EventHandlerNodeRecord*>(candidate),id))candidate=nullptr;
    }
    record_.captured=static_cast<ConsoleWidgetRecord*>(candidate);
    auto driver=context_.currentMouseDriver(context_.services);
    if(!driver.driver||!driver.capture)
        throw std::logic_error("current mouse driver capture endpoint is absent");
    driver.capture(driver.driver,context_.window);
    // Driver can reenter and replace the root. Native rereads +4C here.
    auto* root=record_.root;
    return root?context_.dispatchRoot(context_.services,*root,event,nullptr):0;
}
std::int32_t GuiCaptureContainer::Release(events::EventRecord& event) {
    RequireContainer();
    auto* root=record_.root;
    if(!root)return 0; // native skips BOTH captured clear and driver release
    const auto result=context_.dispatchRoot(context_.services,*root,event,nullptr);
    record_.captured=nullptr; // native keeps old capture throughout root dispatch
    auto driver=context_.currentMouseDriver(context_.services);
    if(!driver.driver||!driver.release)
        throw std::logic_error("current mouse driver release endpoint is absent");
    driver.release(driver.driver);
    return result;
}
std::int32_t GuiCaptureContainer::GainCallback(void* owner,events::EventRecord& event,
    events::EventHubStorage&) {
    return static_cast<GuiCaptureContainer*>(owner)->Gain(event);
}
std::int32_t GuiCaptureContainer::ReleaseCallback(void* owner,events::EventRecord& event,
    events::EventHubStorage&) {
    return static_cast<GuiCaptureContainer*>(owner)->Release(event);
}
void GuiCaptureContainer::InitializeHandlers(events::EventHubRuntime& runtime,
    foundation::GlobalNameMap*& names,std::int32_t& gained,std::int32_t& lost) {
    RequireContainer();
    auto& hub=reinterpret_cast<events::EventHubStorage&>(record_);
    auto append=[&](std::int32_t id,events::EventCallback callback) {
        if(!names||names!=&runtime.names)
            throw std::invalid_argument("container registration requires actual shared event map");
        names->AddRef(id);
        auto& list=events::EnsureEventHandlers(hub,id,runtime);
        events::AppendEventHandler(list,this,callback,8,runtime.bindings);
    };
    append(gained,GainCallback);append(lost,ReleaseCallback);
}
}
