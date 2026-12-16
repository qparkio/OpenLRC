#include "ConsoleEvents.h"
#include <cstring>

namespace lrc::gui {
namespace {
float LoadFloat(std::uint32_t bits){float value;std::memcpy(&value,&bits,4);return value;}
std::uint32_t FloatBits(float value){std::uint32_t bits;std::memcpy(&bits,&value,4);return bits;}
float FloatStore(float value){
#if defined(_MSC_VER) && defined(_M_IX86)
    float result;__asm{fld value} __asm{fstp result} return result;
#else
    volatile float result=value;return result;
#endif
}
float PercentHeight(float value){
#if defined(_MSC_VER) && defined(_M_IX86)
    const float scale=100.0f;float result;
    __asm{fld scale} __asm{fmul value} __asm{fstp result} return result;
#else
    return float(100.0L*value);
#endif
}
struct SlideStep {float value;bool finished;};
SlideStep Step(std::int32_t direction,float speed,float dt,float position,float height){
    // Native compares the unrounded extended result, then stores a float.
    // In particular, directed rounding must not clamp an already-rounded zero.
#if defined(_MSC_VER) && defined(_M_IX86)
    float value;std::uint32_t finished=0;
    const float zero=0.0f;
    __asm {
        fld speed
        fild direction
        fmulp st(1),st(0)
        fmul dt
        fadd position
        cmp direction,0
        jle closing
        fcom zero
        fnstsw ax
        sahf
        jb storeValue
        fstp st(0)
        fld zero
        mov finished,1
        jmp storeValue
    closing:
        jl testBottom
        jmp storeValue
    testBottom:
        fld height
        fchs
        fcom st(1)
        fnstsw ax
        fstp height
        sahf
        jb storeValue
        fstp st(0)
        fld height
        mov finished,1
    storeValue:
        fstp value
    }
    return {value,finished!=0};
#else
    auto value=static_cast<long double>(speed)*direction*dt+position;
    bool finished=false;
    if(direction>0 && value>=0){value=0;finished=true;}
    else if(direction<0 && -static_cast<long double>(height)>=value){value=-static_cast<long double>(height);finished=true;}
    return {float(value),finished};
#endif
}
void CoordinateChanged(ConsoleWidgetRecord* widget,ConsoleEventContext& context){
    events::EventRecord event;
    event.virtualTable=0x009d6218;event.handler=widget;event.propagation=0;event.eventClass=context.coordinateEvent;
    context.names->AddRef(event.eventClass);
    context.bindings.dispatchWidgetEvent(context.bindings.context,widget,event,widget);
    event.virtualTable=0x009d6218;
    if(event.eventClass!=-1)context.names->Release(event.eventClass);
}
}
void SetConsoleRendererHeight(ConsoleRendererRecord& state,float value,ConsoleEventContext& context){
    if(!state.root)return;
    state.root->fieldE4=PercentHeight(value);
    CoordinateChanged(state.root,context);
}
std::int32_t HandleConsoleInput(ConsoleRendererRecord& state,const input::InputEvent& event,ConsoleEventContext& context){
    auto& api=context.bindings;
    const auto temporary=api.shortcutClass(api.context,event);
    const char* actual=context.names->Name(temporary);
    const bool matches=actual==context.names->Name(state.toggleEventClass);
    if(temporary!=-1)context.names->Release(temporary);
    if(!matches)return event.data.pc.button==0x29?1:0;
    if(state.slideDirection>0)api.hideConsole(api.context);
    else if(state.slideDirection==0 && static_cast<std::uint8_t>(api.consoleVisible(api.context)))api.hideConsole(api.context);
    else api.showConsole(api.context);
    return 1;
}
std::int32_t AdvanceConsoleSlide(ConsoleRendererRecord& state,const events::TimeStepEventRecord& event,ConsoleEventContext& context){
    auto& api=context.bindings;
    if(!static_cast<std::uint8_t>(api.rendererVisible(api.context,state)) || !state.slideDirection)return 0;
    const float height=FloatStore(state.root->field50);
    const float speed=api.slideSpeed(api.context);
    const auto direction=state.slideDirection;
    const auto step=Step(direction,speed,event.dt,LoadFloat(state.slidePositionBits),height);
    if(step.finished)state.slideDirection=0;
    state.slidePositionBits=FloatBits(step.value);
    if(step.finished && direction<0)
        api.widgetVisible(api.context,state.root,0);
    state.root->field84=FloatStore(LoadFloat(state.slidePositionBits));
    CoordinateChanged(state.root,context);
    return 0;
}
}
