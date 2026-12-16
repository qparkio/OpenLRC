#pragma once
#include "ScreenLog.h"

namespace lrc::gui {
struct ScreenLogLifecycleState {
    ScreenLogState queue;
    foundation::ContainerAllocator*& startupAllocator; // 009B6A30
    // These adjacent initializer words are preserved without inferring an
    // undocumented semantic meaning from their default values zero and one.
    std::uint32_t& word9333D4;
    std::uint32_t& word9333D8;
};
struct ScreenLogExitRegistration {
    void* context;
    std::int32_t (*registerExit)(void*, void (*)(void*), void*); // 007BE280 adapter
};

// This object and its referenced globals must outlive the registered callback.
class ScreenLogLifecycle {
public:
    ScreenLogLifecycle(ScreenLogLifecycleState state, ScreenLogExitRegistration exits)
        : state_(state), exits_(exits) {}
    void Initialize(); // 005C0F0C
    void Destroy(); // 005C0F54; intentionally retains stale global metadata
private:
    static void AtExit(void* context);
    ScreenLogLifecycleState state_;
    ScreenLogExitRegistration exits_;
};
}
