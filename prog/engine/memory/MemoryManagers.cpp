#include "MemoryManagers.h"
#include "../recovery/foundation.h"
#include <cstring>
#include <stdexcept>

namespace lrc::memory {
namespace {
constexpr std::uint32_t GlobalVirtualTable = 0x00a0ffb8;
constexpr std::uint32_t RegionalVirtualTable = 0x00a10260;

std::uint32_t SignedMaximum(std::uint32_t first, std::uint32_t second) {
    return static_cast<std::int32_t>(first) > static_cast<std::int32_t>(second) ? first : second;
}
void Enter(MemoryManagerState& state, MemoryManagerPlatform& platform) {
    if (state.locking) platform.EnterLock(state.lock);
}
void Leave(MemoryManagerState& state, MemoryManagerPlatform& platform) {
    if (state.locking) platform.LeaveLock(state.lock);
}
void AddBlock(MemoryStatistics& statistics, void* memory) {
    statistics.liveBytes += GlobalAllocationSize(memory);
    statistics.peakBytes = SignedMaximum(statistics.liveBytes, statistics.peakBytes);
    if (memory) ++statistics.liveBlocks;
    statistics.peakBlocks = SignedMaximum(statistics.liveBlocks, statistics.peakBlocks);
}
void RemoveBlock(MemoryStatistics& statistics, void* memory) {
    statistics.liveBytes -= GlobalAllocationSize(memory);
    if (memory) --statistics.liveBlocks;
}
}

void ReleaseAnyMemory(MemoryManagerState& state, MemoryManagerPlatform& platform, void* memory) {
    if (LegacyAllocationFlag(memory)) return;
    ReleaseGlobal(state, platform, memory);
}
void DeleteGlobalAllocator(MemoryManagerState& state, MemoryManagerPlatform& platform,
    GlobalAllocatorRecord* allocator, std::uint32_t flags) {
    allocator->virtualTable = GlobalVirtualTable;
    if (flags & 1) ReleaseAnyMemory(state, platform, allocator);
}
void DestroyGlobalAllocator(MemoryManagerState& state, MemoryManagerPlatform& platform, GlobalAllocatorRecord* allocator) {
    if (allocator) DeleteGlobalAllocator(state, platform, allocator, 1);
}
void* AllocateGlobalAligned(MemoryManagerState& state, MemoryManagerPlatform& platform,
    std::uint32_t bytes, std::uint32_t alignment) {
    Enter(state, platform);
    void* memory = alignment ? AllocateAlignedLegacyMemory(alignment, bytes) : AllocatePageAlignedLegacyMemory(bytes);
    AddBlock(state.statistics, memory);
    ++state.statistics.allocationCalls;
    Leave(state, platform);
    if (!memory) platform.Report(MemoryDiagnostic::GlobalAlignedAllocation, 221, bytes);
    return memory;
}
void* TryAllocateGlobal(MemoryManagerState& state, MemoryManagerPlatform& platform, std::uint32_t bytes) {
    Enter(state, platform);
    void* memory = AllocateLegacyMemory(bytes);
    AddBlock(state.statistics, memory);
    ++state.statistics.allocationCalls;
    Leave(state, platform);
    return memory;
}
void* AllocateGlobal(MemoryManagerState& state, MemoryManagerPlatform& platform, std::uint32_t bytes) {
    void* memory = TryAllocateGlobal(state, platform, bytes);
    if (!memory) platform.Report(MemoryDiagnostic::GlobalAllocation, 228, bytes);
    return memory;
}
void ReleaseGlobal(MemoryManagerState& state, MemoryManagerPlatform& platform, void* memory) {
    Enter(state, platform);
    RemoveBlock(state.statistics, memory);
    ++state.statistics.releaseCalls;
    ReleaseLegacyMemory(memory);
    Leave(state, platform);
}
std::uint32_t GlobalAllocationSize(void* memory) {
    return memory ? static_cast<std::uint32_t>(LegacyAllocationSize(memory)) : 0;
}
void* ReallocateGlobal(MemoryManagerState& state, MemoryManagerPlatform& platform, void* memory, std::uint32_t bytes) {
    Enter(state, platform);
    ++state.statistics.reallocationCalls;
    RemoveBlock(state.statistics, memory);
    memory = ReallocateLegacyMemory(memory, bytes);
    AddBlock(state.statistics, memory);
    Leave(state, platform);
    return memory;
}
void ShrinkGlobal(MemoryManagerState& state, MemoryManagerPlatform& platform, void* memory, std::uint32_t bytes) {
    if (bytes < LegacyAllocationSize(memory)) ReallocateGlobal(state, platform, memory, bytes);
}
void SetMemorySynchronization(MemoryManagerState& state, MemoryManagerPlatform& platform, std::uint32_t enabled) {
    const auto lowByte = static_cast<std::uint8_t>(enabled);
    if (lowByte == state.locking) return;
    if (lowByte && !state.lock) state.lock = platform.CreateLock();
    state.locking = lowByte;
    platform.SetFileSynchronization(enabled);
}
void InitializeMemoryManagers(MemoryManagerState& state, std::uint8_t& initialized, MemoryManagerPlatform& platform) {
    if (initialized) return;
    // The auxiliary record precedes manager6 in the native allocation order.
    GlobalAllocatorRecord** slots[] = {&state.bootstrap, &state.manager1, &state.manager2,
        &state.manager3, &state.manager4, &state.manager5, &state.auxiliary, &state.manager6};
    for (auto** slot : slots) {
        auto* record = static_cast<GlobalAllocatorRecord*>(platform.AllocateBootstrapRecord(4));
        if (record) record->virtualTable = GlobalVirtualTable;
        *slot = record;
    }
    state.current = state.manager1;
    initialized = 1;
}
GlobalAllocatorRecord* GetMemoryManager(MemoryManagerState& state, std::uint8_t& initialized,
    MemoryManagerPlatform& platform, unsigned index) {
    InitializeMemoryManagers(state, initialized, platform);
    GlobalAllocatorRecord* slots[] = {state.manager1, state.manager2, state.manager3,
        state.manager4, state.manager5, state.manager6};
    if (index < 1 || index > 6) throw std::out_of_range("memory manager index");
    return slots[index - 1];
}
char* DuplicateString(const char* text, foundation::ContainerAllocator& allocator) {
    return foundation::DuplicateString(text, {allocator.context, allocator.allocate});
}
void FormatMemoryStatistics(const MemoryManagerState& state, const MoreCoreState& moreCore,
    foundation::StringBuffer& text, foundation::FormatWorkspace& workspace) {
    const auto statistics = state.statistics; // snapshot before String allocation
    text.Assign("--- Mem stats ---\n");
    foundation::StringAppendPrintf(text, workspace, 128,
        "  calls(malloc/realloc/free):  %9d/%9d/%9d\n",
        statistics.allocationCalls, statistics.reallocationCalls, statistics.releaseCalls);
    foundation::StringAppendPrintf(text, workspace, 128,
        "  memory(max/now):             %9d/%9d  (%6d/%6d K)\n",
        statistics.peakBytes, statistics.liveBytes,
        static_cast<std::int32_t>(statistics.peakBytes) >> 10,
        static_cast<std::int32_t>(statistics.liveBytes) >> 10);
    foundation::StringAppendPrintf(text, workspace, 128,
        "  pointers(max/now):           %9d/%9d\n", statistics.peakBlocks, statistics.liveBlocks);
    const auto peak = PeakCommittedMemory(moreCore);
    const auto current = CommittedMemory(moreCore);
    foundation::StringAppendPrintf(text, workspace, 128,
        "  commited(max/now):           %6d/%6d K\n", peak >> 10, current >> 10);
}
foundation::ContainerAllocator GlobalContainerAllocator(MemoryManagerState& state,
    MemoryManagerPlatform& platform, GlobalAllocatorContext& context) {
    context = {&state, &platform};
    return {&context,
        [](void* c, std::uint32_t n) {auto& a = *static_cast<GlobalAllocatorContext*>(c); return AllocateGlobal(*a.state, *a.platform, n);},
        [](void*, void* p) {return GlobalAllocationSize(p);},
        [](void* c, void* p, std::uint32_t n) {auto& a = *static_cast<GlobalAllocatorContext*>(c); return ReallocateGlobal(*a.state, *a.platform, p, n);},
        [](void* c, void* p) {auto& a = *static_cast<GlobalAllocatorContext*>(c); ReleaseGlobal(*a.state, *a.platform, p);}};
}

void InitializeRegionalAllocator(RegionalAllocator& allocator, std::uint32_t capacity, std::uint32_t) {
    allocator.virtualTable = RegionalVirtualTable;
    allocator.initialCapacity = capacity;
    allocator.space = CreateLegacyMemorySpace(capacity);
}
void ReleaseRegionalAllocator(RegionalAllocator& allocator) {
    allocator.virtualTable = RegionalVirtualTable;
    if (allocator.space) {
        DestroyLegacyMemorySpace(allocator.space);
        allocator.space = nullptr;
    }
}
void DeleteRegionalAllocator(MemoryManagerState& state, MemoryManagerPlatform& platform,
    RegionalAllocator* allocator, std::uint32_t flags) {
    ReleaseRegionalAllocator(*allocator);
    if (flags & 1) ReleaseAnyMemory(state, platform, allocator);
}
void DestroyRegionalAllocator(MemoryManagerState& state, MemoryManagerPlatform& platform, RegionalAllocator* allocator) {
    if (allocator) DeleteRegionalAllocator(state, platform, allocator, 1);
}
RegionalAllocator* CreateRegionalAllocator(foundation::ContainerAllocator& objects,
    std::uint32_t capacity, std::uint32_t limit) {
    auto* allocator = static_cast<RegionalAllocator*>(objects.allocate(objects.context, sizeof(RegionalAllocator)));
    if (allocator) InitializeRegionalAllocator(*allocator, capacity, limit ? limit : capacity);
    return allocator;
}
void* AllocateRegionalAligned(RegionalAllocator& allocator, MemoryManagerPlatform& platform,
    std::uint32_t bytes, std::uint32_t alignment) {
    void* memory = AllocateAlignedLegacySpaceMemory(allocator.space, alignment ? alignment : 65536, bytes);
    if (!memory) platform.Report(MemoryDiagnostic::RegionalAllocation, 49, bytes);
    SetLegacyAllocationFlag(memory, 1);
    return memory;
}
void* AllocateRegional(RegionalAllocator& allocator, MemoryManagerPlatform& platform, std::uint32_t bytes) {
    void* memory = AllocateLegacySpaceMemory(allocator.space, bytes);
    if (!memory) platform.Report(MemoryDiagnostic::RegionalAllocation, 58, bytes);
    SetLegacyAllocationFlag(memory, 1);
    return memory;
}
void* TryAllocateRegional(RegionalAllocator& allocator, std::uint32_t bytes) {
    void* memory = AllocateLegacySpaceMemory(allocator.space, bytes);
    SetLegacyAllocationFlag(memory, 1);
    return memory;
}
void ReleaseRegional(MemoryManagerPlatform& platform, void* memory) {
    if (memory && !LegacyAllocationFlag(memory)) platform.Report(MemoryDiagnostic::NonRegionalBlock, 71);
}
std::uint32_t RegionalAllocationSize(MemoryManagerPlatform& platform, void* memory) {
    if (!memory) return 0;
    if (!LegacyAllocationFlag(memory)) platform.Report(MemoryDiagnostic::NonRegionalBlock, 77);
    return static_cast<std::uint32_t>(LegacyAllocationSize(memory));
}
void ShrinkRegional(RegionalAllocator& allocator, MemoryManagerPlatform& platform, void* memory, std::uint32_t bytes) {
    if (!LegacyAllocationFlag(memory)) platform.Report(MemoryDiagnostic::NonRegionalBlock, 82);
    if (LegacyAllocationSize(memory) > bytes) {
        SetLegacyAllocationFlag(memory, 0);
        ReallocateLegacySpaceMemory(allocator.space, memory, bytes);
        SetLegacyAllocationFlag(memory, 1); // native restores the original pointer's flag
    }
}
bool AllocationHasCapacity(void* memory, std::uint32_t bytes) {
    return LegacyAllocationSize(memory) >= bytes;
}
void* ReallocateRegional(RegionalAllocator& allocator, MemoryManagerPlatform& platform, void* memory, std::uint32_t bytes) {
    SetLegacyAllocationFlag(memory, 0);
    memory = ReallocateLegacySpaceMemory(allocator.space, memory, bytes);
    SetLegacyAllocationFlag(memory, 1);
    if (!memory) platform.Report(MemoryDiagnostic::RegionalReallocation, 100, bytes);
    return memory;
}

} // namespace lrc::memory
