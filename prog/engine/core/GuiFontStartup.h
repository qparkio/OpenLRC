#pragma once
#include "GuiFontGlyphs.h"
#include "../recovery/foundation_lifecycle.h"
#include <array>

namespace lrc::fonts {
// Ordered native records at 009A1370/1390/13B0/13D0/13F0. The first
// record's stopped byte is the shared start gate used by GuiFontGlyphContext.
using GuiFontProfileCounters=std::array<GuiFontCycleCounter,5>;
struct GuiFontStartupContext {
    void* context;
    ContainerAllocator& (*fontAllocator)(void*); // composition boundary to 007A7E38
    foundation::LifecycleExitRegistration atExit; // CRT registration, return ignored
};
void InitializeGuiFontGlobals(GuiFontState&,GuiFontDrawState&,
    GuiFontProfileCounters&,GuiFontStartupContext); // 00696058
void ReleaseGuiFontStorageAtExit(GuiFontState&); // 00696130

// Unlike ShutdownGuiFonts, this native atexit routine leaves the array's
// words, selected pointer and vertex buffer untouched after releasing storage.
}
