#pragma once
#include "Dlmalloc.h"
#include "MoreCore.h"
#include "../recovery/foundation_containers.h"
#include "../recovery/foundation_string_format.h"
#include <array>
#include <cstddef>
#include <cstdint>

namespace lrc::memory {

struct GlobalAllocatorRecord {
    std::uint32_t virtualTable;
};
struct RegionalAllocator {
    std::uint32_t virtualTable;
    void* space;
    std::uint32_t initialCapacity;
};
static_assert(sizeof(GlobalAllocatorRecord) == 4);
static_assert(sizeof(RegionalAllocator) == 12);

struct MemoryStatistics {
    std::uint32_t peakBytes = 0, liveBytes = 0;
    std::uint32_t allocationCalls = 0, releaseCalls = 0, reallocationCalls = 0;
    std::uint32_t liveBlocks = 0, peakBlocks = 0;
};
// Exact x86 globals at 009B6A00. Slot names stay neutral where the executable
// has not established a public allocator name. All eight use the same policy.
struct MemoryManagerState {
    std::uint8_t locking = 0;
    std::uint8_t padding[3]{};
    void* lock = nullptr;
    MemoryStatistics statistics;
    GlobalAllocatorRecord* bootstrap = nullptr; // 009B6A24
    GlobalAllocatorRecord* manager1 = nullptr;
    GlobalAllocatorRecord* manager2 = nullptr;
    GlobalAllocatorRecord* manager3 = nullptr;
    GlobalAllocatorRecord* manager4 = nullptr;
    GlobalAllocatorRecord* current = nullptr;   // aliases manager1 on init
    GlobalAllocatorRecord* manager5 = nullptr;
    GlobalAllocatorRecord* manager6 = nullptr;
    GlobalAllocatorRecord* auxiliary = nullptr;
};
static_assert(sizeof(MemoryManagerState) == 0x48);
static_assert(offsetof(MemoryManagerState, statistics) == 8);
static_assert(offsetof(MemoryManagerState, current) == 0x38);

enum class MemoryDiagnostic {
    GlobalAlignedAllocation, GlobalAllocation, RegionalAllocation,
    RegionalReallocation, NonRegionalBlock, CommitBeyondReservation
};
class MemoryManagerPlatform {
public:
    virtual ~MemoryManagerPlatform() = default;
    virtual void* CreateLock() = 0;
    virtual void EnterLock(void*) = 0;
    virtual void LeaveLock(void*) = 0;
    virtual void SetFileSynchronization(std::uint32_t enabled) = 0;
    // 007BFB10 uses the CRT's Windows heap, independently of the engine heap.
    virtual void* AllocateBootstrapRecord(std::uint32_t bytes) = 0;
    // The original diagnostic handler may terminate or return. Preserve the
    // continuation after a returning handler instead of throwing implicitly.
    virtual void Report(MemoryDiagnostic, std::uint32_t sourceLine,
        std::uint32_t requested = 0, std::uint32_t reserved = 0) = 0;
};

void ReleaseAnyMemory(MemoryManagerState&, MemoryManagerPlatform&, void*); // 007A792C
void DeleteGlobalAllocator(MemoryManagerState&, MemoryManagerPlatform&, GlobalAllocatorRecord*, std::uint32_t flags); // 007A7998
void DestroyGlobalAllocator(MemoryManagerState&, MemoryManagerPlatform&, GlobalAllocatorRecord*); // 007A79B0
void* AllocateGlobalAligned(MemoryManagerState&, MemoryManagerPlatform&, std::uint32_t bytes, std::uint32_t alignment); // 007A79BC
void* AllocateGlobal(MemoryManagerState&, MemoryManagerPlatform&, std::uint32_t bytes); // 007A7A90
void* TryAllocateGlobal(MemoryManagerState&, MemoryManagerPlatform&, std::uint32_t bytes); // 007A7B50
void ReleaseGlobal(MemoryManagerState&, MemoryManagerPlatform&, void*); // 007A7BE8
std::uint32_t GlobalAllocationSize(void*); // 007A7C4C
void ShrinkGlobal(MemoryManagerState&, MemoryManagerPlatform&, void*, std::uint32_t bytes); // 007A7C64
void* ReallocateGlobal(MemoryManagerState&, MemoryManagerPlatform&, void*, std::uint32_t bytes); // 007A7D34
void SetMemorySynchronization(MemoryManagerState&, MemoryManagerPlatform&, std::uint32_t enabled); // 007A7DF0
void InitializeMemoryManagers(MemoryManagerState&, std::uint8_t& initialized, MemoryManagerPlatform&); // 007A8054
GlobalAllocatorRecord* GetMemoryManager(MemoryManagerState&, std::uint8_t& initialized,
    MemoryManagerPlatform&, unsigned index); // 007A7E2C/38/44/50/5C/68, indices 1..6
char* DuplicateString(const char*, foundation::ContainerAllocator&); // 007A7E74
void FormatMemoryStatistics(const MemoryManagerState&, const MoreCoreState&,
    foundation::StringBuffer&, foundation::FormatWorkspace&); // 007A7EBC
struct GlobalAllocatorContext { MemoryManagerState* state; MemoryManagerPlatform* platform; };
foundation::ContainerAllocator GlobalContainerAllocator(MemoryManagerState&, MemoryManagerPlatform&,
    GlobalAllocatorContext&); // host composition helper, context must outlive adapter

void InitializeRegionalAllocator(RegionalAllocator&, std::uint32_t capacity, std::uint32_t ignoredLimit); // 007A8648
void ReleaseRegionalAllocator(RegionalAllocator&); // 007A85F4
void DeleteRegionalAllocator(MemoryManagerState&, MemoryManagerPlatform&, RegionalAllocator*, std::uint32_t flags); // 007A85D4
void DestroyRegionalAllocator(MemoryManagerState&, MemoryManagerPlatform&, RegionalAllocator*); // 007A8668
RegionalAllocator* CreateRegionalAllocator(foundation::ContainerAllocator&, std::uint32_t capacity, std::uint32_t limit); // 007A8614
void* AllocateRegionalAligned(RegionalAllocator&, MemoryManagerPlatform&, std::uint32_t bytes, std::uint32_t alignment); // 007A8674
void* AllocateRegional(RegionalAllocator&, MemoryManagerPlatform&, std::uint32_t bytes); // 007A86C8
void* TryAllocateRegional(RegionalAllocator&, std::uint32_t bytes); // 007A8710
void ReleaseRegional(MemoryManagerPlatform&, void*); // 007A8734: ownership check, no free
std::uint32_t RegionalAllocationSize(MemoryManagerPlatform&, void*); // 007A8768
void ShrinkRegional(RegionalAllocator&, MemoryManagerPlatform&, void*, std::uint32_t bytes); // 007A87AC
bool AllocationHasCapacity(void*, std::uint32_t bytes); // 007A8814, shared by both vtables
void* ReallocateRegional(RegionalAllocator&, MemoryManagerPlatform&, void*, std::uint32_t bytes); // 007A882C

} // namespace lrc::memory
