#include "GuiContainerInputRouting.h"
#include <stdexcept>

namespace lrc::gui {
GuiContainerInputRouting::GuiContainerInputRouting(GuiContainerInputState state,
    GuiContainerInputContext& context):state_(state),context_(context) {
    RequireContainer();
    if(!context_.dispatchWidget)throw std::invalid_argument("container input needs actual widget dispatch");
}
void GuiContainerInputRouting::RequireContainer() const {
    if(state_.hub.virtualTable!=0x009e9848)
        throw std::invalid_argument("input routing requires native GUI container family");
    if(!context_.names)throw std::logic_error("current GUI event names are absent");
}
void GuiContainerInputRouting::DestroyTemporary(input::InputEvent& event) {
    event.virtualTable=0x009e5500;
    if(event.ownsStates) {
        if(event.data.pc.mouse)event.data.pc.mouse->Destroy();
        if(event.data.pc.keyboard)event.data.pc.keyboard->Destroy();
    }
    if(event.action!=-1)context_.names->Release(event.action);
    event.virtualTable=0x009d6218;
    if(event.eventClass!=-1)context_.names->Release(event.eventClass);
}
std::int32_t GuiContainerInputRouting::Route(input::InputEvent& incoming,bool keyboard) {
    RequireContainer();
    auto* root=state_.root;
    if(!root)return 0; // precedes capture/focus slot read and payload access
    auto* target=keyboard?state_.focused:state_.captured;
    if(target) {
        // Native leaves padding/+10/script lifetime bytes uninitialized.
        input::InputEvent temporary;
        temporary.virtualTable=0x009d6218;
        temporary.handler=&state_.hub;
        temporary.propagation=0;
        temporary.eventClass=keyboard?context_.classes.processKeyboard:context_.classes.processMouse;
        context_.names->AddRef(temporary.eventClass);
        temporary.virtualTable=0x009e5500;
        temporary.data.pc=incoming.data.pc;
        temporary.action=incoming.action;
        context_.names->AddRef(temporary.action);
        temporary.ownsStates=0;
        std::int32_t result;
        try {result=context_.dispatchWidget(context_.services,*target,temporary,nullptr);}
        catch(...) {DestroyTemporary(temporary);throw;}
        DestroyTemporary(temporary);
        if(result)return result;
        root=state_.root;
        if(!root)throw std::logic_error("native container reread dereferences root destroyed during input dispatch");
    }
    return context_.dispatchWidget(context_.services,*root,incoming,nullptr);
}
std::int32_t GuiContainerInputRouting::Mouse(input::InputEvent& event) {return Route(event,false);}
std::int32_t GuiContainerInputRouting::Keyboard(input::InputEvent& event) {return Route(event,true);}
std::int32_t GuiContainerInputRouting::Fallback(events::EventRecord& event) {
    RequireContainer();
    if(!state_.root)return 0;
    // Compare interned pointers, including the shared empty name for dead IDs.
    auto matches=[&](std::int32_t id) {
        const char* name=context_.names->Name(event.eventClass);
        return name==context_.names->Name(id);
    };
    if(matches(context_.classes.mouse)||matches(context_.classes.captureGain)
        ||matches(context_.classes.captureLoss)||matches(context_.classes.keyboard)
        ||matches(context_.classes.focusGain)||matches(context_.classes.focusLoss))return 0;
    return context_.dispatchWidget(context_.services,*state_.root,event,nullptr);
}
std::int32_t GuiContainerInputRouting::MouseCallback(void* p,events::EventRecord& event,events::EventHubStorage&) {
    return static_cast<GuiContainerInputRouting*>(p)->Mouse(static_cast<input::InputEvent&>(event));
}
std::int32_t GuiContainerInputRouting::KeyboardCallback(void* p,events::EventRecord& event,events::EventHubStorage&) {
    return static_cast<GuiContainerInputRouting*>(p)->Keyboard(static_cast<input::InputEvent&>(event));
}
std::int32_t GuiContainerInputRouting::FallbackCallback(void* p,events::EventHubStorage& hub,events::EventRecord& event) {
    auto& owner=*static_cast<GuiContainerInputRouting*>(p);
    if(&hub!=&owner.state_.hub)throw std::invalid_argument("input fallback bound to different container");
    return owner.Fallback(event);
}
void GuiContainerInputRouting::InitializeHandlers(events::EventHubRuntime& runtime) {
    RequireContainer();
    if(context_.names!=&runtime.names)throw std::invalid_argument("input registration needs shared event map");
    auto append=[&](std::int32_t id,events::EventCallback callback) {
        context_.names->AddRef(id);
        auto& list=events::EnsureEventHandlers(state_.hub,id,runtime);
        events::AppendEventHandler(list,this,callback,8,runtime.bindings);
    };
    append(context_.classes.mouse,MouseCallback);
    append(context_.classes.keyboard,KeyboardCallback);
}
}
