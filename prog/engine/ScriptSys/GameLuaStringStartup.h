#pragma once
#include "GameLuaStringCleanup.h"
#include <cstdint>

namespace dagor::script {

// Semantic owning records corresponding to the original process globals.
// Unknown scalar meaning remains deliberately unattributed.
struct GameLuaStringGlobals {
    lrc::foundation::RawStorage fallbackPrefix;
    lrc::foundation::ContainerAllocator* fallbackAllocator = nullptr;
    lrc::foundation::RawStorage currentDirectory;
    lrc::foundation::ContainerAllocator* directoryAllocator = nullptr;
    std::uint32_t unattributedWord009344F4 = 0;
    std::uint32_t unattributedWord0093450C = 0;
    std::uint32_t unattributedWord00934510 = 0;
};

// Explicit counterpart of CRT registration 007BE280. The native entry address
// identifies the callback; the function/context pair is a semantic host bridge.
// This is not an overlay of a native no-argument callback's calling convention.
struct GameLuaLifetimeRegistration {
    void* context;
    void (*registerCallback)(void*, std::uint32_t nativeEntry,
        void (*callback)(void*), void* callbackContext);
};

// 006198B8..00619A6D. One-time static initialization; existing pointer fields
// are overwritten without releasing old data, exactly as in the native body.
// Captured allocators and globals must outlive the registered callbacks.
void initializeGameLuaStringGlobals(GameLuaStringGlobals&,
    lrc::foundation::ContainerAllocator*& currentStrings,
    GameLuaLifetimeRegistration);

} // namespace dagor::script
