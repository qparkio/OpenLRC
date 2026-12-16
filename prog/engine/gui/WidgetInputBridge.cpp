#include "WidgetInputBridge.h"
namespace lrc::gui {
std::int32_t ForwardWidgetInput(WidgetVisibilityRecord& widget,events::EventRecord& event,WidgetInputBridgeContext& context){
    if(widget.flagsF8&8)return 0;
    const auto firstActual=context.names->Name(event.eventClass);
    if(firstActual!=context.names->Name(context.firstInputClass)){
        const auto secondActual=context.names->Name(event.eventClass);
        if(secondActual!=context.names->Name(context.secondInputClass))return 0;
    }
    const auto result=context.embeddedHandler(context.context,widget,event,nullptr);
    return result?result:1;
}
}
