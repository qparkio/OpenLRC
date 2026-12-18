#pragma once
#include "ScoreGameplayNative.h"

namespace lrc_score_players {
using PlayerCompare = std::int32_t (__fastcall*)(NativeScorePlayer* const*, NativeScorePlayer* const*);

// Shared comparators for the active roster, registered players and starting grid.
std::int32_t __fastcall CompareTotalRank(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall ComparePendingRank(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareProgressRank(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareCounterRank(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareRaceRank(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareSportRank(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareAggressiveRank(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareExtremeRank(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareAllScores(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareCounter(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareProgress(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareRaceModeScore(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareKnockouts(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall ComparePendingScores(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareSportScore(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareAggressiveScore(NativeScorePlayer* const*, NativeScorePlayer* const*);
std::int32_t __fastcall CompareExtremeScore(NativeScorePlayer* const*, NativeScorePlayer* const*);

// Sort an already populated table without copying the active roster.
void RankPlayerTable(std::int32_t mode, ScoreNativeTable<NativeScorePlayer*>* output,
                     const NativeScoreRace* race);
void __fastcall SortActivePlayers(std::int32_t mode, ScoreNativeTable<NativeScorePlayer*>* output); // 004de2dc
void __fastcall RefreshRanking(std::int32_t mode); // 004de268
void __fastcall SortRegisteredPlayers(std::int32_t mode,
    ScoreNativeTable<NativeScorePlayer*>* output); //004dcc88, skips vacant registry slots
void __fastcall RefreshRegisteredRanking(std::int32_t mode); //004dcc14
}

static_assert(offsetof(NativeScorePlayer, progressRank) == 0x04);
static_assert(offsetof(NativeScorePlayer, pendingScoreRank) == 0x0c);
static_assert(offsetof(NativeScorePlayer, totalScoreRank) == 0x1c);
static_assert(offsetof(NativeScorePlayer, counterRank) == 0x20);
static_assert(offsetof(NativeScorePlayer, finishTime) == 0x24);
static_assert(offsetof(NativeScorePlayer, finished) == 0x7c);
