#pragma once

#include "AnimStateNativeStorage.h"
#include "../../memory/NameMapLifetime.h"

namespace dagor::animation::lifecycle {

struct NativeGraphRecordBuffer {
    void* allocation;
    std::uint32_t word04;
    std::uint32_t word08;
};

struct NativeGraphContextStorage {
    NativeTabStorage<lrc::foundation::DObject*> owners00;
    NativeTabStorage<NativeGraphRecordBuffer> records10;
    void* allocation20;
    std::uint32_t allocation20Size;
    std::uint32_t preserved28, preserved2c;
    std::uint32_t preserved30[4];
    void* allocation40;
    void* allocation44;
    void* allocation48;
    lrc::foundation::NativeNameMapStorage names4c;
    NativeTabStorage<std::uint32_t> array68;
    NativeTabStorage<lrc::foundation::DObject*> owners78;
    void* allocation88;
    std::uint32_t allocation88Size;
    std::uint32_t preserved90;
};

struct NativeGraphStorage {
    lrc::foundation::DObject32 object;
    NativeGraphContextStorage context;
    lrc::foundation::DObject* root;
    std::uint32_t preservedA4;
    lrc::foundation::NativeNameMapStorage parameterNames;
    NativeTabStorage<std::int32_t> parameterTypes;
    lrc::foundation::NativeNameMapStorage tagNames;
    NativeTabStorage<lrc::foundation::DObject*> nodes;
    lrc::foundation::NativeNameMapStorage nodeNames;
};

struct GraphOwnershipHost {
    lrc::foundation::NameMapLifetimeHost& nameMaps;
    lrc::foundation::ContainerAllocator*& currentTemporaryAllocator;
    void* context;
    void (*releaseGlobalHeap)(void*, void*);
    void (*destroyGraphDObjectBase)(void*, NativeGraphStorage&);
};

void DestroyNativeGraphContext(NativeGraphContextStorage&, GraphOwnershipHost&); // 005A9548
void DestroyNativeGraph(NativeGraphStorage&, GraphOwnershipHost&); // 005A9318
void DeleteNativeGraph(NativeGraphStorage&, std::uint32_t flags, GraphOwnershipHost&); // 005A92F8
void DeleteNativeNameMap(lrc::foundation::NativeNameMapStorage&, std::uint32_t flags,
                         lrc::foundation::NameMapLifetimeHost&); // 005A9298
void DestroyGraphNameMap(lrc::foundation::NativeNameMapStorage&,
                         lrc::foundation::NameMapLifetimeHost&); // 005A94F8

#if INTPTR_MAX == INT32_MAX
static_assert(sizeof(NativeGraphRecordBuffer) == 12);
static_assert(sizeof(NativeGraphContextStorage) == 0x94);
static_assert(offsetof(NativeGraphContextStorage, names4c) == 0x4c);
static_assert(offsetof(NativeGraphContextStorage, owners78) == 0x78);
static_assert(offsetof(NativeGraphStorage, root) == 0xa0);
static_assert(offsetof(NativeGraphStorage, nodes) == 0xf0);
static_assert(offsetof(NativeGraphStorage, nodeNames) == 0x100);
static_assert(sizeof(NativeGraphStorage) == 0x11c);
#endif

} // namespace dagor::animation::lifecycle

