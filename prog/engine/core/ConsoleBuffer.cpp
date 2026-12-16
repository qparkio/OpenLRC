#include "ConsoleBuffer.h"

namespace lrc::console {
namespace {
void ReleaseAtExit(void* value){ReleaseConsoleTextCache(*static_cast<ConsoleTextCache*>(value));}
}
void ImportConsoleTextCache(ConsoleBufferContext& c){
    if(!(c.cache.initialized&1)){
        c.cache.initialized|=1;
        auto& allocator=c.cacheAllocator(c.allocatorContext);
        c.cache.values.strings.data=nullptr;
        c.cache.values.strings.count=0;
        c.cache.values.strings.capacity=0;
        c.cache.values.allocator=&allocator;
        c.atExit.add(c.atExit.context,ReleaseAtExit,&c.cache);
    }
    // The original dereferences active without a null check at 0067CA40.
    c.renderer.importStrings(c.renderer.context,c.display.active,c.cache.values);
}
void ReleaseConsoleTextCache(ConsoleTextCache& cache){ReleaseConsoleStrings(cache.values);}
}
