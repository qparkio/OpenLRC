#include "ScorePlayerRanking.h"
#include <limits>

namespace lrc_score_players {
namespace {
using Entry = NativeScorePlayer* const*;

int difference(int a, int b) {
    // The game returns the low 32 bits of SUB, even across the signed boundary.
    return static_cast<int>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}
double sum(const float (&points)[3]) {
    return double(points[0]) + points[1] + points[2];
}
double total(const ScoreHolder& score) {
    return sum(score.saved) + sum(score.pending);
}
int descending(double delta) {
    return delta < 0 ? 1 : delta == 0 ? 0 : -1;
}
int compareChannel(Entry left, Entry right, int channel) {
    const auto a = (*left)->score->getPendingScore(channel);
    const auto b = (*right)->score->getPendingScore(channel);
    // The original channel comparison takes the negative branch on unordered.
    const double delta = double(a) - b;
    if (!(delta >= 0)) return 1;
    return static_cast<float>(delta) > 0 ? -1 : 0;
}
} // namespace

int __fastcall CompareTotalRank(Entry left, Entry right) {
    return difference((*left)->totalScoreRank, (*right)->totalScoreRank);
}
int __fastcall ComparePendingRank(Entry left, Entry right) {
    return difference((*left)->pendingScoreRank, (*right)->pendingScoreRank);
}
int __fastcall CompareProgressRank(Entry left, Entry right) {
    return difference((*left)->progressRank, (*right)->progressRank);
}
int __fastcall CompareCounterRank(Entry left, Entry right) {
    return difference((*left)->counterRank, (*right)->counterRank);
}
int __fastcall CompareRaceRank(Entry left, Entry right) {
    return difference((*left)->rankingField, (*right)->rankingField);
}
int __fastcall CompareSportRank(Entry left, Entry right) {
    return difference((*left)->channelRank[0], (*right)->channelRank[0]);
}
int __fastcall CompareAggressiveRank(Entry left, Entry right) {
    return difference((*left)->channelRank[1], (*right)->channelRank[1]);
}
int __fastcall CompareExtremeRank(Entry left, Entry right) {
    return difference((*left)->channelRank[2], (*right)->channelRank[2]);
}
int __fastcall CompareAllScores(Entry left, Entry right) {
    return descending(total(*(*left)->score) - total(*(*right)->score));
}
int __fastcall CompareCounter(Entry left, Entry right) {
    const int delta = difference((*right)->liveCar->rankingCounter, (*left)->liveCar->rankingCounter);
    return delta != 0 ? delta : CompareProgress(left, right);
}
int __fastcall CompareProgress(Entry left, Entry right) {
    const auto& a = **left;
    const auto& b = **right;
    if (a.finished != b.finished) return a.finished > b.finished ? 1 : -1;
    if (a.finished) {
        if (!(b.finishTime >= a.finishTime)) return -1;
        return b.finishTime > a.finishTime ? 1 : 0;
    }
    if (!(a.finishTime <= 0)) {
        if (b.finishTime <= 0) return -1;
        return descending(double(b.finishTime) - a.finishTime);
    }
    if (b.finishTime > 0) return 1;
    if (!a.liveCar || !b.liveCar) return 0;
    return descending(double(a.liveCar->progressc4) - b.liveCar->progressc4);
}
int __fastcall CompareRaceModeScore(Entry left, Entry right) {
    const auto* a = (*left)->liveCar;
    const auto* b = (*right)->liveCar;
    if (!a || !b) return 0;
    const double delta = double(b->raceModeScore) - a->raceModeScore;
    // FISTP with truncation returns the integer indefinite value on overflow.
    if (!(delta >= -2147483648.0 && delta < 2147483648.0))
        return (std::numeric_limits<int>::min)();
    return static_cast<int>(delta);
}
int __fastcall CompareKnockouts(Entry left, Entry right) {
    const auto* a = (*left)->liveCar;
    const auto* b = (*right)->liveCar;
    if (!a || !b) return 0;
    const int delta = difference(b->knockoutCount, a->knockoutCount);
    return delta != 0 ? delta : ComparePendingScores(left, right);
}
int __fastcall ComparePendingScores(Entry left, Entry right) {
    return descending(sum((*left)->score->pending) - sum((*right)->score->pending));
}
int __fastcall CompareSportScore(Entry left, Entry right) { return compareChannel(left, right, 0); }
int __fastcall CompareAggressiveScore(Entry left, Entry right) { return compareChannel(left, right, 1); }
int __fastcall CompareExtremeScore(Entry left, Entry right) { return compareChannel(left, right, 2); }
} // namespace lrc_score_players
