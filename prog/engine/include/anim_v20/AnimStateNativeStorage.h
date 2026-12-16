#pragma once

#include "AnimStateLifecycle.h"
#include "../../recovery/foundation_containers.h"
#include "../../recovery/foundation_dobject.h"
#include "../../recovery/foundation.h"
#include <cstddef>

namespace dagor::animation::lifecycle {

template<class T> struct NativeTabStorage {
    std::int32_t capacity;
    std::int32_t count;
    T* data;
    lrc::foundation::ContainerAllocator* allocator;
};

struct NativeSequenceItem {
    lrc::foundation::DObject* node;
    float remaining;
    float overlap;
    std::uint32_t flags;
};
using NativeSequenceStorage = NativeTabStorage<NativeSequenceItem>;

struct NativeStateCell {
    std::uint16_t flags;
    std::int16_t timeScaleParameter;
    NativeSequenceStorage* sequence;
};

struct NativeBaseBinding {
    std::uint32_t dispatchToken;
    void* borrowedGraph;
    lrc::foundation::NameMap32* borrowedNames;
    NativeTabStorage<std::int32_t>* borrowedTypes;
    void* borrowedEventHandler;
};

struct NativeStateStorage {
    NativeBaseBinding base;
    NativeTabStorage<NativeStateCell> cells;
    NativeTabStorage<std::int32_t> array24;
    NativeTabStorage<std::int32_t> array34;
    NativeTabStorage<std::int32_t> array44;
};

// The deleting destructor's heap release is distinct from each Tab's captured
// allocator. Node release uses the canonical recovered DObject::Release body.
struct SequenceObjectAllocator {
    void* context;
    void (*release)(void*, NativeSequenceStorage*);
};

void bindNativeBase(NativeBaseBinding&, void* borrowedGraph);
void destroyNativeSequence(NativeSequenceStorage&, std::uint32_t deletingFlags,
                           SequenceObjectAllocator&);
void destroyNativeState(NativeStateStorage&, SequenceObjectAllocator&);

#if INTPTR_MAX == INT32_MAX
static_assert(sizeof(NativeBaseBinding) == 0x14);
static_assert(sizeof(NativeStateCell) == 8);
static_assert(sizeof(NativeSequenceItem) == 16);
static_assert(sizeof(NativeSequenceStorage) == 16);
static_assert(offsetof(NativeStateStorage, cells) == 0x14);
static_assert(offsetof(NativeStateStorage, array44) == 0x44);
#endif

} // namespace dagor::animation::lifecycle
