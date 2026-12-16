#include "GuiFontStartup.h"
namespace lrc::fonts {
namespace {
void ReleaseAtExit(void* state){ReleaseGuiFontStorageAtExit(*static_cast<GuiFontState*>(state));}
}
void InitializeGuiFontGlobals(GuiFontState& state,GuiFontDrawState& draw,
        GuiFontProfileCounters& counters,GuiFontStartupContext context){
    for(auto& counter:counters){
        counter.accumulated=0;
        counter.reset=1;
        counter.stopped=0;
        counter.divisor=50;
    }
    auto& allocator=context.fontAllocator(context.context);
    state.fonts={};
    state.fontAllocator=&allocator;
    context.atExit.add(context.atExit.context,ReleaseAtExit,&state);
    draw.color=0xffffffff;
    draw.vertexColor=0xffffffff;
}
void ReleaseGuiFontStorageAtExit(GuiFontState& state){
    for(std::int32_t i=0;i<state.fonts.count;++i)
        DestroyTexturedFont(reinterpret_cast<GuiFontEntry*>(state.fonts.data)[i].font);
    if(state.fonts.data)state.fontAllocator->release(state.fontAllocator->context,state.fonts.data);
}
}
