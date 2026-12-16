#pragma once
#include <stddef.h>
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif

typedef struct LegacyMemoryRegion {
    void* base;
    void* allocationBase;
    uint32_t allocationProtection;
    size_t bytes;
    uint32_t state, protection, type;
} LegacyMemoryRegion;
typedef struct LegacyHeapPlatform {
    void* context;
    void* (*allocate)(void*, void* base, size_t bytes, uint32_t type, uint32_t protection);
    int (*release)(void*, void* base, size_t bytes, uint32_t type);
    size_t (*query)(void*, const void* base, LegacyMemoryRegion*);
    void (*systemInformation)(void*, uint32_t* pageSize, uint32_t* allocationGranularity);
    void* (*moreCore)(void*, int32_t increment);
} LegacyHeapPlatform;

// Native heap state is process-global and externally synchronized. Reset is a
// host lifecycle operation and requires all previous allocations to be gone.
void ResetLegacyHeap(const LegacyHeapPlatform*);
void InitializeLegacyHeap(void);                               // 007ABBA8
void* AllocateLegacyMemory(size_t bytes);                       // 007AB0E0
void ReleaseLegacyMemory(void* memory);                        // 007A96A0
void* ReallocateLegacyMemory(void* memory, size_t bytes);       // 007A894C
void* AllocateAlignedLegacyMemory(size_t alignment, size_t bytes); // 007AB400
void* AllocatePageAlignedLegacyMemory(size_t bytes);            // 007AB3E8
size_t LegacyAllocationSize(const void* memory);                // 007AB628
uint32_t LegacyAllocationFlag(const void* memory);              // 007AB658
void SetLegacyAllocationFlag(void* memory, int enabled);        // 007AB66C
void* CreateLegacyMemorySpace(size_t capacity);                 // 007AB68C
size_t DestroyLegacyMemorySpace(void* space);                   // 007AB6F4
void* AllocateLegacySpaceMemory(void* space, size_t bytes);      // 007A9C40
void ReleaseLegacySpaceMemory(void* space, void* memory);       // 007A8B1C
void* ReallocateLegacySpaceMemory(void* space, void* memory, size_t bytes); // 007AB8C8
void* AllocateAlignedLegacySpaceMemory(void* space, size_t alignment, size_t bytes); // 007AB8E8

// Inspection helpers expose native structures to byte-comparison probes;
// they are composition utilities, not additional recovered native addresses.
const void* LegacyGlobalHeapState(void);
const void* LegacyHeapParameters(void);
size_t LegacyHeapStateSize(void);
size_t LegacyHeapParameterSize(void);

#ifdef __cplusplus
}
#endif
