#include "WidgetVisibility.h"
namespace lrc::gui {
std::int32_t FilterHiddenWidgetEvent(const events::EventRecord& event,foundation::GlobalNameMap*& names,std::int32_t& coordinateClass){
    const auto actual=names->Name(event.eventClass);
    return actual==names->Name(coordinateClass)?0:2;
}
namespace {
void VisibilityEvent(WidgetVisibilityRecord& widget,std::int32_t id,WidgetVisibilityContext& context){
    events::EventRecord event; // native leaves padding and +10 uninitialized
    event.virtualTable=0x009d6218;event.handler=&widget;event.propagation=0;event.eventClass=id;
    context.names->AddRef(id);
    context.dispatch(context.context,widget,event,nullptr);
    // Native dispatch can alter the temporary event ClassId or name provider.
    if(event.eventClass!=-1)context.names->Release(event.eventClass);
}
}
void SetWidgetVisible(WidgetVisibilityRecord& widget,std::uint32_t visible,WidgetVisibilityContext& context){
    if(static_cast<std::uint8_t>(visible)){
        if(!(widget.flagsF8&1))return;
        events::RemoveEventHandler(widget.before,&widget,context.hiddenHandler);
        widget.flagsF8&=~1u;
        VisibilityEvent(widget,context.shownClass,context);
    }else{
        if(widget.flagsF8&1)return;
        VisibilityEvent(widget,context.hiddenClass,context);
        events::AppendEventHandler(widget.before,&widget,context.hiddenHandler,8,context.handlerBindings);
        widget.flagsF8|=1;
    }
}
}
