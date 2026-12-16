#include "MoreCore.h"

namespace lrc::memory {
namespace {
constexpr std::uint32_t InitialReserve = 0x20000000;
constexpr std::uint32_t AdditionalReserve = 0x08000000;
constexpr std::uint32_t RetryStep = 0x00100000;
constexpr std::uint32_t Reserve = 0x2000, Commit = 0x1000;
constexpr std::uint32_t Decommit = 0x4000, Release = 0x8000, ReadWrite = 4;
std::int32_t Signed(std::uint32_t value) { return static_cast<std::int32_t>(value); }

std::uint32_t CommitRegion(MoreCoreState& state, std::int32_t region,
    std::uint32_t bytes) {
    const auto previous = state.committedEnds[region];
    state.lastBreak = previous + bytes;
    state.committedEnds[region] = state.lastBreak;
    state.uncommittedBytes[region] -= bytes;
    state.committedBytes += bytes;
    if (state.peakCommittedBytes < state.committedBytes)
        state.peakCommittedBytes = state.committedBytes;
    return previous;
}
}

std::uint32_t MoreCore(MoreCoreState& state, MoreCorePlatform& platform,
    std::int32_t increment) {
    if (state.regionCount < 1) {
        state.reservedBases[0] = platform.Allocate(0, InitialReserve, Reserve, ReadWrite);
        if (!state.reservedBases[0]) {
            platform.Report(MoreCoreFailure::InitialReservation, 0, 0, 0);
            platform.Terminate(13);
        }
        state.committedEnds[0] = state.reservedBases[0];
        state.uncommittedBytes[0] = InitialReserve;
        state.committedBytes = 0;
        state.regionCount = 1;
    }
    if (increment == 0)
        return state.lastBreak;
    if (increment > 0) {
        const auto bytes = (static_cast<std::uint32_t>(increment) + 0xffffu) & 0xffff0000u;
        for (auto region = state.regionCount - 1; region >= 0; --region) {
            // The strict signed comparison is deliberate: an exactly full
            // reservation is skipped by the original.
            if (Signed(bytes) < Signed(state.uncommittedBytes[region]) &&
                platform.Allocate(state.committedEnds[region], bytes, Commit, ReadWrite))
                return CommitRegion(state, region, bytes);
        }
        if (state.regionCount < 64) {
            auto region = state.regionCount;
            state.uncommittedBytes[region] = Signed(bytes) > Signed(AdditionalReserve) ? bytes : AdditionalReserve;
            auto base = platform.Allocate(0, state.uncommittedBytes[region], Reserve, ReadWrite);
            state.reservedBases[region] = base;
            while (!base && Signed(bytes) < Signed(state.uncommittedBytes[region])) {
                const auto remaining = state.uncommittedBytes[region];
                const auto size = Signed(bytes + RetryStep) < Signed(remaining) ? remaining - RetryStep : bytes;
                state.uncommittedBytes[region] = size;
                base = platform.Allocate(0, size, Reserve, ReadWrite);
                region = state.regionCount;
                state.reservedBases[region] = base;
            }
            if (!base) {
                platform.Report(MoreCoreFailure::AdditionalReservation,
                    state.uncommittedBytes[state.regionCount], state.committedBytes, state.regionCount);
                return 0;
            }
            state.committedEnds[region] = base;
            state.regionCount = region + 1;
            if (platform.Allocate(base, bytes, Commit, ReadWrite))
                return CommitRegion(state, region, bytes);
        }
        platform.Report(MoreCoreFailure::Commit, bytes, state.committedBytes, state.regionCount);
        return 0;
    }

    const auto oldBreak = state.lastBreak;
    const auto newBreak = oldBreak + static_cast<std::uint32_t>(increment);
    state.lastBreak = 0;
    for (auto region = state.regionCount - 1; region >= 0; --region) {
        const auto base = state.reservedBases[region];
        const auto end = state.committedEnds[region];
        if (base >= oldBreak || newBreak >= end)
            continue;
        if (base >= newBreak && oldBreak >= end) {
            const auto remaining = state.uncommittedBytes[region];
            platform.Free(base, 0, Release);
            // Native subtracts the entire reservation here, even though the
            // positive path counts committed bytes. Preserve the wrap/quirk.
            state.committedBytes -= end + remaining - base;
            --state.regionCount;
            for (auto next = region; next < state.regionCount; ++next) {
                state.reservedBases[next] = state.reservedBases[next + 1];
                state.committedEnds[next] = state.committedEnds[next + 1];
                state.uncommittedBytes[next] = state.uncommittedBytes[next + 1];
            }
        } else if (base < newBreak) {
            platform.Free(newBreak, end - newBreak, Decommit);
            const auto bytes = state.committedEnds[region] - newBreak;
            state.committedBytes -= bytes;
            state.uncommittedBytes[region] += bytes;
            state.committedEnds[region] = newBreak;
            state.lastBreak = newBreak;
        }
    }
    if (!state.lastBreak) {
        // ends[-1] in native global memory aliases reservedBases[63].
        state.lastBreak = state.regionCount ? state.committedEnds[state.regionCount - 1] : state.reservedBases[63];
    }
    return state.lastBreak;
}
std::uint32_t CommittedMemory(const MoreCoreState& state) noexcept { return state.committedBytes; }
std::uint32_t PeakCommittedMemory(const MoreCoreState& state) noexcept { return state.peakCommittedBytes; }
} // namespace lrc::memory
