#pragma once

#include "../recovery/foundation.h"
#include "../recovery/foundation_containers.h"
#include <cstddef>

namespace lrc::foundation {

// Typed owning view of the established NameMap32 layout. Host allocator
// callbacks are deliberately separate from the original native vtable ABI.
struct NativeNameMapStorage {
    std::uint32_t dispatchToken;
    std::int32_t references;
    std::uint32_t flags;
    std::int32_t capacity;
    std::int32_t count;
    char** names;
    ContainerAllocator* allocator;
};

struct NameMapLifetimeHost {
    ContainerAllocator*& currentStringAllocator;
    void* context;
    // Composition with the already recovered DObject base destructor. The
    // semantic NameMap vector API does not export its native registry prefix.
    void (*destroyDObjectBase)(void*, NativeNameMapStorage&);
    void (*releaseObjectStorage)(void*, void*);
};

void ClearNativeNameMap(NativeNameMapStorage&, NameMapLifetimeHost&); // 00698A7C
void DestroyNativeNameMap(NativeNameMapStorage&, NameMapLifetimeHost&); // 00698988

#if INTPTR_MAX == INT32_MAX
static_assert(sizeof(NativeNameMapStorage) == sizeof(NameMap32));
static_assert(offsetof(NativeNameMapStorage, names) == 0x14);
static_assert(offsetof(NativeNameMapStorage, allocator) == 0x18);
#endif

} // namespace lrc::foundation
