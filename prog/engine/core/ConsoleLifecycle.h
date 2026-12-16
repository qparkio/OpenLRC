#pragma once
#include "ConsoleDisplay.h"
#include "../recovery/foundation_containers.h"

namespace lrc::console {
struct ConsoleStoredString {
    foundation::RawStorage bytes;
    foundation::ContainerAllocator* allocator;
};
struct ConsoleStringArray {
    foundation::RawStorage strings;
    foundation::ContainerAllocator* allocator;
};
#if INTPTR_MAX==INT32_MAX
static_assert(sizeof(ConsoleStoredString)==16 && sizeof(ConsoleStringArray)==16);
#endif
// Complete operations required by 0067CF4C. Callbacks expose the actual slot
// contracts without assigning an invented C++ vtable to ConsoleDisplayTarget.
struct ConsoleRendererApi {
    void* context;
    void (*initialize)(void*,ConsoleDisplayTarget*,const char* configurationFile); // +04
    void (*shutdown)(void*,ConsoleDisplayTarget*); // +08
    void (*applyParameter)(void*,ConsoleDisplayTarget*,std::uint32_t floatBits); // +20
    void (*exportStrings)(void*,ConsoleDisplayTarget*,ConsoleStringArray&); // +28
    void (*importStrings)(void*,ConsoleDisplayTarget*,ConsoleStringArray&); // +2C
};
struct ConsoleLifecycleContext {
    ConsoleDisplayState& display;
    std::uint32_t& displayParameterBits; // 0092CFE4, passed without x87 conversion
    ConsoleRendererApi renderer;
    void* allocatorContext;
    foundation::ContainerAllocator& (*temporaryAllocator)(void*); // 007A7E2C
};
void SwitchConsoleDisplay(ConsoleLifecycleContext&,ConsoleDisplayTarget* next,
    const char* configurationFile); // 0067CF4C
ConsoleDisplayTarget* GetConsoleDisplay(const ConsoleDisplayState&); // 0067D06C

// Shared destruction of the temporary Tab<String>; this is the inlined tail
// of 0067CF4C, not an additional original function claim. Stored words remain.
void ReleaseConsoleStrings(ConsoleStringArray&);
}
