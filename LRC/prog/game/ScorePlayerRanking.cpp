#include "ScorePlayerRanking.h"
#include "ScoreGameplayContext.h"
#include "TrackInfo.h"
#include "recovery/foundation_sort.h"
#include <cstring>

namespace lrc_score_players {
namespace {
std::int32_t compareAdapter(void* context, const void* left, const void* right) {
    const auto function = *static_cast<PlayerCompare*>(context);
    return function(static_cast<NativeScorePlayer* const*>(left), static_cast<NativeScorePlayer* const*>(right));
}

// Unlike per-element append, the native copy reserves once for the whole
// active table and supplies its source to fallback insertion on realloc failure.
void copyActive(ScoreNativeTable<NativeScorePlayer*>& output) {
    output.count = 0;
    const auto count = activePlayers.count;
    auto** source = activePlayers.entries;
    if (count <= 0) return;
    if (output.capacity < count) {
        const auto requested = ((count + 7) / 8) * 8;
        auto* allocator = output.allocator;
        auto** replacement = static_cast<NativeScorePlayer**>(allocator->methods->reallocate(
            allocator, output.entries, static_cast<std::uint32_t>(requested) * 4));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&output.entries), &output.capacity,
                &output.count, allocator, output.count, count, 4, source, 8);
            return;
        }
        output.capacity = static_cast<std::int32_t>(bytes >> 2);
        output.entries = replacement;
    }
    if (source) std::memmove(output.entries + output.count, source, static_cast<std::uint32_t>(count) * 4);
    output.count += count;
}
}

void __fastcall SortActivePlayers(std::int32_t mode, ScoreNativeTable<NativeScorePlayer*>* output) {
    copyActive(*output);
    PlayerCompare comparison = nullptr;
    std::int32_t NativeScorePlayer::* rank = nullptr;
    switch (mode) {
    case 0: comparison = CompareAllScores; rank = &NativeScorePlayer::totalScoreRank; break;
    case 1: comparison = ComparePendingScores; rank = &NativeScorePlayer::pendingScoreRank; break;
    case 2: comparison = CompareProgress; rank = &NativeScorePlayer::progressRank; break;
    case 3: comparison = CompareCounter; rank = &NativeScorePlayer::counterRank; break;
    case 4: {
        const auto* race = lrc::game::ScoreGameplayContext::Required().races.getCurrentRace();
        comparison = CompareProgress;
        if (race) {
            if (race->mode == 3 || race->mode == 6) comparison = CompareRaceModeScore;
            else if (race->mode == 4) comparison = ComparePendingScores;
            else if (race->mode == 1) comparison = CompareKnockouts;
            else if (race->mode == 7) comparison = CompareCounter;
        }
        rank = &NativeScorePlayer::rankingField;
        break;
    }
    case 5: comparison = CompareSportScore; rank = &NativeScorePlayer::pendingScoreRank; break;
    case 6: comparison = CompareAggressiveScore; rank = &NativeScorePlayer::pendingScoreRank; break;
    case 7: comparison = CompareExtremeScore; rank = &NativeScorePlayer::pendingScoreRank; break;
    case 8: comparison = CompareTotalRank; break;
    case 9: comparison = ComparePendingRank; break;
    case 10: comparison = CompareProgressRank; break;
    case 11: comparison = CompareCounterRank; break;
    case 12: comparison = CompareRaceRank; break;
    case 13: comparison = CompareSportRank; break;
    case 14: comparison = CompareAggressiveRank; break;
    case 15: comparison = CompareExtremeRank; break;
    default:
        lrc_score_host::setDiagnosticLocation("../..\\LRC/prog/game\\PlayerTab.cpp", 0x315);
        lrc_score_host::reportDiagnostic("unknown sortmode %d", mode);
        return;
    }
    lrc::foundation::SortRecords(output->entries, output->count, 4, compareAdapter, &comparison);
    if (rank) {
        for (std::int32_t index = 0; index < output->count; ++index)
            output->entries[index]->*rank = index + 1;
    }
}

void __fastcall RefreshRanking(std::int32_t mode) {
    ScoreNativeTable<NativeScorePlayer*> players;
    players.initialize(lrc_score_host::defaultAllocator);
    try {
        SortActivePlayers(mode, &players);
    } catch (...) {
        players.release();
        throw;
    }
    players.release();
}
void __fastcall SortRegisteredPlayers(std::int32_t mode,
                                     ScoreNativeTable<NativeScorePlayer*>* output) {
    output->count = 0;
    if (allPlayers.count > 0 && output->capacity < allPlayers.count) {
        auto* memory = output->allocator;
        auto** replacement = static_cast<NativeScorePlayer**>(memory->methods->reallocate(
            memory, output->entries, static_cast<std::uint32_t>(allPlayers.count) * 4));
        const auto bytes = memory->methods->blockSize(memory, replacement);
        if (replacement) { output->capacity = bytes >> 2; output->entries = replacement; }
    }
    for (std::int32_t i = 0; i < allPlayers.count; ++i)
        if (allPlayers.entries[i]) output->append(allPlayers.entries[i]);
    PlayerCompare comparison = nullptr;
    std::int32_t NativeScorePlayer::* rank = nullptr;
    switch (mode) {
    case 0: comparison = CompareAllScores; rank = &NativeScorePlayer::totalScoreRank; break;
    case 1: comparison = ComparePendingScores; rank = &NativeScorePlayer::pendingScoreRank; break;
    case 2: comparison = CompareProgress; rank = &NativeScorePlayer::progressRank; break;
    case 3: comparison = CompareCounter; rank = &NativeScorePlayer::counterRank; break;
    case 4: {
        const auto* race = lrc::game::NativeTrackCatalog().getCurrentRace();
        comparison = CompareProgress;
        if (race) {
            if (race->mode == 3 || race->mode == 6) comparison = CompareRaceModeScore;
            else if (race->mode == 4) comparison = ComparePendingScores;
            else if (race->mode == 1) comparison = CompareKnockouts;
            else if (race->mode == 7) comparison = CompareCounter;
        }
        rank = &NativeScorePlayer::rankingField;
        break;
    }
    case 5: comparison = CompareSportScore; rank = &NativeScorePlayer::pendingScoreRank; break;
    case 6: comparison = CompareAggressiveScore; rank = &NativeScorePlayer::pendingScoreRank; break;
    case 7: comparison = CompareExtremeScore; rank = &NativeScorePlayer::pendingScoreRank; break;
    case 8: comparison = CompareTotalRank; break;
    case 9: comparison = ComparePendingRank; break;
    case 10: comparison = CompareProgressRank; break;
    case 11: comparison = CompareCounterRank; break;
    case 12: comparison = CompareRaceRank; break;
    case 13: comparison = CompareSportRank; break;
    case 14: comparison = CompareAggressiveRank; break;
    case 15: comparison = CompareExtremeRank; break;
    default:
        lrc_score_host::setDiagnosticLocation("../..\\LRC/prog/game\\PlayerTab.cpp", 0x315);
        lrc_score_host::reportDiagnostic("unknown sortmode %d", mode);
        return;
    }
    lrc::foundation::SortRecords(output->entries, output->count, 4, compareAdapter, &comparison);
    if (rank) for (std::int32_t i = 0; i < output->count; ++i) output->entries[i]->*rank = i + 1;
}
void __fastcall RefreshRegisteredRanking(std::int32_t mode) {
    ScoreNativeTable<NativeScorePlayer*> players;
    players.initialize(lrc_score_host::defaultAllocator);
    try { SortRegisteredPlayers(mode, &players); }
    catch (...) { players.release(); throw; }
    players.release();
}
}
