#pragma once
#include <cstdint>

namespace lrc::foundation {
// Host comparator adapter for the native ECX/EDX callback convention.
using RecordCompare = int (*)(void* context, const void* left, const void* right);

// 00795360 / 007955C0. Records must be trivially byte-relocatable. Preserves
// the original permutation of equal elements, including its middle pivot.
void SortRecords(void* records, std::int32_t count, std::uint32_t stride,
                 RecordCompare compare, void* context = nullptr);

// 00795218. With a comparator: original endpoint-first binary search and
// duplicate selection. Without one: linear exact-byte search, even unsorted.
const void* FindRecord(const void* key, const void* records, std::int32_t count,
                      std::uint32_t stride, RecordCompare compare = nullptr,
                      void* context = nullptr);
}
