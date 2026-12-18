#pragma once
#include "game/ScorePlayerRanking.h"
#include "recovery/foundation_sort.h"
#include <limits>

namespace {
// Distance buckets use truncation toward zero, so nearby values can tie.
// Out-of-range values produce the same integer as the Win32 FISTP conversion.
int __fastcall compareDistanceBuckets(const void* left, const void* right) {
    const double delta = static_cast<double>(readMember<float>(left, 0)) - readMember<float>(right, 0);
    return delta > -2147483649.0 && delta < 2147483648.0
        ? static_cast<int>(delta) : (std::numeric_limits<int>::min)();
}

int __fastcall compareRoadPosition(const void* left, const void* right) {
    const auto a = readMember<float>(left, 0), b = readMember<float>(right, 0);
    return a < b ? -1 : a == b ? 0 : 1;
}

template<std::size_t Offset>
int __fastcall compareDescendingField(const void* left, const void* right) {
    const auto a = readMember<float>(left, Offset), b = readMember<float>(right, Offset);
    // Unlike compareRoadPosition, an unordered comparison returns -1.
    return a < b ? 1 : a == b ? 0 : -1;
}

int __fastcall compareObjectPriority(const void* left, const void* right) {
    const auto priority = [](const void* entry) {
        using GetPriority = std::uint32_t (__thiscall*)(void*);
        auto* object = readMember<void*>(entry, 0);
        auto* methods = readMember<const void*>(object, 0);
        return readMember<GetPriority>(methods, 3 * sizeof(void*))(object);
    };
    const auto second = priority(right);
    return static_cast<int>(second - priority(left));
}

using NativeRecordComparison = int (__fastcall*)(const void*, const void*);
void __fastcall sortRaceRecords(void* records, int count, unsigned stride, NativeRecordComparison compare) {
    const auto adapter = [](void* context, const void* left, const void* right) {
        return (*static_cast<NativeRecordComparison*>(context))(left, right);
    };
    lrc::foundation::SortRecords(records, count, stride, adapter, &compare);
}

// The offline vehicle rebuild always entered the first branch of its
// ranking table. Replays skip this step and network games sort by network ID.
int __fastcall rankStartingGrid(ScoreNativeTable<NativeScorePlayer*>* players) {
    lrc_score_players::RankPlayerTable(0, players, nullptr);
    return players->count;
}
} // namespace
