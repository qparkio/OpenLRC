#pragma once

#include "AnimStateNativeStorage.h"

namespace dagor::animation::lifecycle {

// 005B92BC is the nondeleting sequence Tab destructor used by local unwind
// actions. Its owning loop is the same canonical lifecycle algorithm.
void destroySequenceItems(NativeSequenceStorage&);

// Original process-global animation resource cache: 009332D8..009332EF.
// These are semantic host pointers and captured allocator callbacks, rather
// than an exported replacement for the original native allocator vtables.
struct NativeAnimationCacheEntry {
    char* filename;
    lrc::foundation::DObject* resource;
};

struct NativeAnimationCacheStorage {
    std::uint32_t control;
    std::uint32_t mode;
    NativeTabStorage<NativeAnimationCacheEntry> entries;
};

struct AnimationCacheStartupHost {
    void* context;
    lrc::foundation::ContainerAllocator* (*temporaryAllocator)(void*);
    void (*registerExitCleanup)(void*, NativeAnimationCacheStorage&);
};

void initializeAnimationCache(NativeAnimationCacheStorage&, AnimationCacheStartupHost&);
void destroyAnimationCacheAtExit(NativeAnimationCacheStorage&,
                                lrc::foundation::ContainerAllocator*& filenameAllocator);

// Already claimed 005B90C8 is a reference/composition dependency, not a new
// recovered entry claim. Unlike atexit teardown it resets the Tab descriptor.
void clearAnimationCacheStorage(NativeAnimationCacheStorage&,
                               lrc::foundation::ContainerAllocator*& filenameAllocator);

#if INTPTR_MAX == INT32_MAX
static_assert(sizeof(NativeAnimationCacheEntry) == 8);
static_assert(offsetof(NativeAnimationCacheStorage, entries) == 8);
static_assert(sizeof(NativeAnimationCacheStorage) == 24);
#endif

} // namespace dagor::animation::lifecycle
