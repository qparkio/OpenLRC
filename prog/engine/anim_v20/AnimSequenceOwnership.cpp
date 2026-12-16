#include "../include/anim_v20/AnimSequenceOwnership.h"

namespace dagor::animation::lifecycle {
namespace {

void releaseCacheEntries(NativeAnimationCacheStorage& storage,
                         lrc::foundation::ContainerAllocator*& filenameAllocator) {
    std::int32_t index = 0;
    while (index < storage.entries.count) {
        // Keep this iteration's data pointer through both callbacks. Native
        // code reloads the global data pointer only for the next iteration.
        auto* entries = storage.entries.data;
        auto* filename = entries[index].filename;
        if (filename != nullptr) {
            filenameAllocator->release(filenameAllocator->context, filename);
            entries[index].filename = nullptr;
        }
        // This owning resource slot is intentionally not cleared. The original
        // Release is unconditional; a null resource is outside the valid domain.
        entries[index].resource->Release();
        ++index;
    }
    if (storage.entries.data != nullptr) {
        auto* allocator = storage.entries.allocator;
        allocator->release(allocator->context, storage.entries.data);
    }
}

} // namespace

void destroySequenceItems(NativeSequenceStorage& storage) {
    // No heap deletion occurs with flags zero, so no object allocator callback
    // is required. The underlying implementation owns the single node loop.
    SequenceObjectAllocator unusedHeap{nullptr, nullptr};
    destroyNativeSequence(storage, 0, unusedHeap);
}

void initializeAnimationCache(NativeAnimationCacheStorage& storage,
                              AnimationCacheStartupHost& host) {
    storage.control = 0;
    storage.mode = 1;
    auto* allocator = host.temporaryAllocator(host.context);
    storage.entries.data = nullptr;
    storage.entries.count = 0;
    storage.entries.capacity = 0;
    storage.entries.allocator = allocator;
    host.registerExitCleanup(host.context, storage);
}

void destroyAnimationCacheAtExit(NativeAnimationCacheStorage& storage,
                                lrc::foundation::ContainerAllocator*& filenameAllocator) {
    releaseCacheEntries(storage, filenameAllocator);
}

void clearAnimationCacheStorage(NativeAnimationCacheStorage& storage,
                               lrc::foundation::ContainerAllocator*& filenameAllocator) {
    releaseCacheEntries(storage, filenameAllocator);
    storage.entries.data = nullptr;
    storage.entries.count = 0;
    storage.entries.capacity = 0;
}

} // namespace dagor::animation::lifecycle
