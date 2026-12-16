#include "ConsoleLifecycle.h"
namespace lrc::console {
void ReleaseConsoleStrings(ConsoleStringArray& values){
    for(std::int32_t i=0;i<values.strings.count;++i){
        auto& text=reinterpret_cast<ConsoleStoredString*>(values.strings.data)[i];
        if(text.bytes.data)text.allocator->release(text.allocator->context,text.bytes.data);
    }
    if(values.strings.data)values.allocator->release(values.allocator->context,values.strings.data);
}
namespace {
struct TemporaryStrings {
    ConsoleStringArray value;
    explicit TemporaryStrings(foundation::ContainerAllocator& allocator):value{{},&allocator}{}
    ~TemporaryStrings(){ReleaseConsoleStrings(value);}
};
}
void SwitchConsoleDisplay(ConsoleLifecycleContext& c,ConsoleDisplayTarget* next,
        const char* configurationFile){
    TemporaryStrings strings(c.temporaryAllocator(c.allocatorContext));
    if(c.display.active){
        if(next)c.renderer.exportStrings(c.renderer.context,c.display.active,strings.value);
        c.renderer.shutdown(c.renderer.context,c.display.active);
    }
    c.display.active=next;
    if(next){
        c.renderer.initialize(c.renderer.context,c.display.active,configurationFile);
        c.renderer.importStrings(c.renderer.context,c.display.active,strings.value);
        c.renderer.applyParameter(c.renderer.context,c.display.active,c.displayParameterBits);
    }
}
ConsoleDisplayTarget* GetConsoleDisplay(const ConsoleDisplayState& state){return state.active;}
}
