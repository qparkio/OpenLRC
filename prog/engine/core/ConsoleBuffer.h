#pragma once
#include "ConsoleLifecycle.h"
#include "../recovery/foundation_lifecycle.h"

namespace lrc::console {
// The only direct references to this native Tab<String> are the lazy import
// and its exit destructor. The concrete renderer owns its interpretation.
struct ConsoleTextCache {
    std::uint8_t initialized=0; // 00978840, bit 0 only
    ConsoleStringArray values{{},nullptr}; // 00979974
};
struct ConsoleBufferContext {
    ConsoleDisplayState& display;
    ConsoleTextCache& cache;
    ConsoleRendererApi renderer;
    void* allocatorContext;
    foundation::ContainerAllocator& (*cacheAllocator)(void*); // 007A7E44
    foundation::LifecycleExitRegistration atExit;
};
void ImportConsoleTextCache(ConsoleBufferContext&); // 0067C9FC
void ReleaseConsoleTextCache(ConsoleTextCache&); // 0067CCD0, leaves stored words
}
