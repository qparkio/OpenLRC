#include "GuiFocusContainer.h"
#include <stdexcept>

namespace lrc::gui {
GuiFocusContainer::GuiFocusContainer(WidgetFocusContainer& record,
    GuiFocusContainerContext& context):record_(record),context_(context) {
    RequireContainer();
    if(!context_.isWidget||!context_.setFocus||!context_.dispatchRoot)
        throw std::invalid_argument("focus container needs actual class/SetFocus/root endpoints");
}
void GuiFocusContainer::RequireContainer() const {
    if(record_.virtualTable!=0x009e9848)
        throw std::invalid_argument("focus endpoints require live native container family");
}
std::int32_t GuiFocusContainer::Gain(events::EventRecord& event) {
    RequireContainer();
    auto* candidate=event.handler;
    if(candidate) {
        if(!context_.handlerNames)throw std::logic_error("handler-class names are absent");
        const auto id=context_.guiNodeClass;
        context_.handlerNames->AddRef(id);
        if(!context_.isWidget(context_.services,
            *static_cast<events::EventHandlerNodeRecord*>(candidate),id))candidate=nullptr;
    }
    record_.focused=static_cast<ConsoleWidgetRecord*>(candidate);
    if(!context_.setFocus)throw std::logic_error("SetFocus endpoint is absent");
    context_.setFocus(context_.services,context_.window);
    auto* root=record_.root; // native reread after potentially reentrant SetFocus
    return root?context_.dispatchRoot(context_.services,*root,event,nullptr):0;
}
std::int32_t GuiFocusContainer::Release(events::EventRecord& event) {
    RequireContainer();
    auto* root=record_.root;
    if(!root)return 0;
    const auto result=context_.dispatchRoot(context_.services,*root,event,nullptr);
    record_.focused=nullptr;
    return result;
}
std::int32_t GuiFocusContainer::GainCallback(void* owner,events::EventRecord& event,
    events::EventHubStorage&) {return static_cast<GuiFocusContainer*>(owner)->Gain(event);}
std::int32_t GuiFocusContainer::ReleaseCallback(void* owner,events::EventRecord& event,
    events::EventHubStorage&) {return static_cast<GuiFocusContainer*>(owner)->Release(event);}
void GuiFocusContainer::InitializeHandlers(events::EventHubRuntime& runtime,
    foundation::GlobalNameMap*& names,std::int32_t& gained,std::int32_t& lost) {
    RequireContainer();
    auto& hub=reinterpret_cast<events::EventHubStorage&>(record_);
    auto append=[&](std::int32_t id,events::EventCallback callback) {
        if(!names||names!=&runtime.names)
            throw std::invalid_argument("focus registration requires actual shared event map");
        names->AddRef(id);
        auto& list=events::EnsureEventHandlers(hub,id,runtime);
        events::AppendEventHandler(list,this,callback,8,runtime.bindings);
    };
    append(gained,GainCallback);append(lost,ReleaseCallback);
}
}
