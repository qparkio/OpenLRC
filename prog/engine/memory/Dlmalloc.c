/* Public-domain dlmalloc2.8.2 configured from the original LRC instructions.
 * The pristine author source and hash are in recovery/reference_sources.
 * Native parity remains subject to the memory_dlmalloc oracle; see its audit.
 */
#include "Dlmalloc.h"
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <string.h>
#include <stdlib.h>

static LegacyHeapPlatform heapPlatform;
static LPVOID HeapVirtualAlloc(LPVOID base, SIZE_T bytes, DWORD type, DWORD protection) {
    return heapPlatform.allocate(heapPlatform.context, base, bytes, type, protection);
}
static BOOL HeapVirtualFree(LPVOID base, SIZE_T bytes, DWORD type) {
    return heapPlatform.release(heapPlatform.context, base, bytes, type);
}
static SIZE_T HeapVirtualQuery(LPCVOID base, PMEMORY_BASIC_INFORMATION destination, SIZE_T bytes) {
    LegacyMemoryRegion region;
    size_t result = heapPlatform.query(heapPlatform.context, base, &region);
    if (result && bytes >= sizeof(*destination)) {
        destination->BaseAddress = region.base;
        destination->AllocationBase = region.allocationBase;
        destination->AllocationProtect = region.allocationProtection;
        destination->RegionSize = region.bytes;
        destination->State = region.state;
        destination->Protect = region.protection;
        destination->Type = region.type;
    }
    return result;
}
static void HeapSystemInformation(LPSYSTEM_INFO info) {
    uint32_t page, granularity;
    heapPlatform.systemInformation(heapPlatform.context, &page, &granularity);
    memset(info, 0, sizeof(*info));
    info->dwPageSize = page;
    info->dwAllocationGranularity = granularity;
}
static void* HeapMoreCore(intptr_t increment) {
    return heapPlatform.moreCore(heapPlatform.context, (int32_t)increment);
}

#define VirtualAlloc HeapVirtualAlloc
#define VirtualFree HeapVirtualFree
#define VirtualQuery HeapVirtualQuery
#define GetSystemInfo HeapSystemInformation
#define HAVE_MORECORE 1
#define MORECORE HeapMoreCore
#define USE_DL_PREFIX 1
#define MSPACES 1
#define USE_LOCKS 0
#define FOOTERS 0
#define INSECURE 1
#define DEFAULT_MMAP_THRESHOLD MAX_SIZE_T
#include "dlmalloc_282.inc"

typedef char VerifyHeapLayout[(sizeof(struct malloc_state) == 0x1c8 &&
    offsetof(struct malloc_state, footprint) == 0x1ac &&
    offsetof(struct malloc_state, seg) == 0x1b8) ? 1 : -1];
typedef char VerifyParametersLayout[(sizeof(struct malloc_params) == 24) ? 1 : -1];

void ResetLegacyHeap(const LegacyHeapPlatform* platform) {
    heapPlatform = *platform;
    memset(gm, 0, sizeof(*gm));
    memset(&mparams, 0, sizeof(mparams));
}
void* AllocateLegacyMemory(size_t bytes) {return dlmalloc(bytes);}
void InitializeLegacyHeap(void) {init_mparams();}
void ReleaseLegacyMemory(void* memory) {dlfree(memory);}
void* ReallocateLegacyMemory(void* memory, size_t bytes) {return dlrealloc(memory, bytes);}
void* AllocateAlignedLegacyMemory(size_t alignment, size_t bytes) {return dlmemalign(alignment, bytes);}
void* AllocatePageAlignedLegacyMemory(size_t bytes) {return dlvalloc(bytes);}
size_t LegacyAllocationSize(const void* memory) {return dlmalloc_usable_size((void*)memory);}
uint32_t LegacyAllocationFlag(const void* memory) {
    if (memory && cinuse(mem2chunk(memory))) return mem2chunk(memory)->head & 4;
    return 0;
}
void SetLegacyAllocationFlag(void* memory, int enabled) {
    if (memory && cinuse(mem2chunk(memory))) {
        if (enabled) mem2chunk(memory)->head |= 4;
        else mem2chunk(memory)->head &= ~(size_t)4;
    }
}
void* CreateLegacyMemorySpace(size_t capacity) {return create_mspace(capacity, 0);}
size_t DestroyLegacyMemorySpace(void* space) {return destroy_mspace(space);}
void* AllocateLegacySpaceMemory(void* space, size_t bytes) {return mspace_malloc(space, bytes);}
void ReleaseLegacySpaceMemory(void* space, void* memory) {mspace_free(space, memory);}
void* ReallocateLegacySpaceMemory(void* space, void* memory, size_t bytes) {return mspace_realloc(space, memory, bytes);}
void* AllocateAlignedLegacySpaceMemory(void* space, size_t alignment, size_t bytes) {return mspace_memalign(space, alignment, bytes);}
const void* LegacyGlobalHeapState(void) {return gm;}
const void* LegacyHeapParameters(void) {return &mparams;}
size_t LegacyHeapStateSize(void) {return sizeof(*gm);}
size_t LegacyHeapParameterSize(void) {return sizeof(mparams);}
