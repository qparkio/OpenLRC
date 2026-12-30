#pragma once
#include "GameHardwareInput.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>
#include <mutex>

namespace lrc::game::joystick {
inline bool lost(HRESULT result) noexcept {
    return result == DIERR_INPUTLOST || result == DIERR_NOTACQUIRED;
}
inline void* allocate(NativeScoreAllocator* memory, std::size_t bytes) {
    if (memory) {
        if (auto* object = memory->methods->allocate(memory, bytes)) return object;
    }
    throw std::bad_alloc();
}

// The acquisition thread can reload effects during game-thread updates.
// SetParameters may itself request acquisition on a lost device.
inline std::recursive_mutex effectsMutex;
using EffectLock = std::lock_guard<std::recursive_mutex>;
inline std::mutex sampleMutex;
}
