#include "WidgetFocus.h"
namespace lrc::gui {
namespace {
void FocusEvent(WidgetFocusContainer& container,ConsoleWidgetRecord* requested,std::int32_t eventClass,WidgetFocusContext& context){
    events::EventRecord event;event.virtualTable=0x9d6218;event.handler=requested;event.propagation=0;event.eventClass=eventClass;
    context.names->AddRef(eventClass);context.dispatch(context.context,container,event,nullptr);
    if(event.eventClass!=-1)context.names->Release(event.eventClass);
}
}
void SetFocusedWidget(ConsoleWidgetRecord* requested,WidgetFocusContext& context){
    auto* previous=context.selected;
    if(previous)FocusEvent(*previous,requested,context.lostClass,context);
    WidgetFocusContainer* selected=nullptr;
    if(requested){
        auto* top=requested;
        while(top->parentFC)top=top->parentFC;
        const auto count=context.containers.count;
        auto** containers=reinterpret_cast<WidgetFocusContainer**>(context.containers.data);
        for(std::int32_t i=0;i<count;++i)if(containers[i]&&containers[i]->root==top){selected=containers[i];break;}
    }
    context.selected=selected;
    if(selected)FocusEvent(*selected,requested,context.gainedClass,context);
}
ConsoleWidgetRecord* FocusedWidget(const WidgetFocusContext& context){return context.selected?context.selected->focused:nullptr;}
}
