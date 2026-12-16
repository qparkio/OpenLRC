#include "ScreenLogLifecycle.h"

namespace lrc::gui {
void ScreenLogLifecycle::Initialize() {
    state_.word9333D4 = 0;
    auto* allocator = state_.startupAllocator;
    state_.word9333D8 = 1;
    state_.queue.entries = {};
    state_.queue.entryAllocator = allocator;
    // The original ignores the CRT registration return value and sets the
    // origin afterward, even when registration fails.
    exits_.registerExit(exits_.context, AtExit, this);
    state_.queue.originX = state_.queue.originY = 20.0f;
}

void ScreenLogLifecycle::Destroy() {
    auto& entries = state_.queue.entries;
    for (std::int32_t index = 0; index < entries.count; ++index) {
        auto& entry = reinterpret_cast<ScreenLogEntry*>(entries.data)[index];
        if (entry.text.data) entry.textAllocator->release(entry.textAllocator->context, entry.text.data);
    }
    if (entries.data) {
        auto* allocator = state_.queue.entryAllocator;
        allocator->release(allocator->context, entries.data);
    }
    // This destructor is distinct from Clear: it neither resets the table
    // nor changes the origin, font or accumulated time.
}

void ScreenLogLifecycle::AtExit(void* context) {
    static_cast<ScreenLogLifecycle*>(context)->Destroy();
}
}
