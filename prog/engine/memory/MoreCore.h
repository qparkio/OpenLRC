#pragma once
#include <cstddef>
#include <cstdint>

namespace lrc::memory {

// Native global arrays at009B6A60. Addresses remain unsigned x86 words so
// comparisons and wrapping match the original virtual-memory bookkeeping.
struct MoreCoreState {
    std::uint32_t reservedBases[64]{};
    std::uint32_t committedEnds[64]{};
    std::uint32_t uncommittedBytes[64]{};
    std::int32_t regionCount = 0;
    std::uint32_t committedBytes = 0;
    std::uint32_t lastBreak = 0;
    std::uint32_t peakCommittedBytes = 0;
};
static_assert(sizeof(MoreCoreState) == 0x310);
static_assert(offsetof(MoreCoreState, regionCount) == 0x300);

enum class MoreCoreFailure { InitialReservation, AdditionalReservation, Commit };
class MoreCorePlatform {
public:
    virtual ~MoreCorePlatform() = default;
    virtual std::uint32_t Allocate(std::uint32_t address, std::uint32_t bytes,
        std::uint32_t allocationType, std::uint32_t protection) = 0;
    virtual bool Free(std::uint32_t address, std::uint32_t bytes,
        std::uint32_t freeType) = 0;
    // Native diagnostic functions and ExitProcess are explicit host boundaries.
    virtual void Report(MoreCoreFailure, std::uint32_t bytes,
        std::uint32_t committedBytes, std::int32_t regions) = 0;
    [[noreturn]] virtual void Terminate(std::uint32_t exitCode) = 0;
};

// 007A8170. A zero increment queries the break, still performing lazy reserve.
// Positive increments round up to64KiB; negative increments are not rounded.
std::uint32_t MoreCore(MoreCoreState&, MoreCorePlatform&, std::int32_t increment);
std::uint32_t CommittedMemory(const MoreCoreState&) noexcept; // 007A85C4
std::uint32_t PeakCommittedMemory(const MoreCoreState&) noexcept; // 007A85CC

} // namespace lrc::memory
