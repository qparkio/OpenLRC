#pragma once

#include "game/ScoreNativeStorage.h"
#include <new>

namespace lrc::game {

// Reserve one uninitialized record for construction. hasCapacity can grow
// a block in place. Its result says whether the old address is still usable.
template<class T>
int AppendActorSlot(ScoreNativeTable<T>& table, int growth) {
    if (table.count < 0 || table.capacity < table.count || growth <= 0 ||
        unsigned(table.count) + unsigned(growth) > INT32_MAX / sizeof(T))
        throw std::bad_alloc();
    if (table.count < table.capacity) return table.count++;

    auto* memory = table.allocator;
    const auto bytes = (table.count + growth) * sizeof(T);
    if (table.entries && memory->methods->hasCapacity(memory, table.entries, bytes)) {
        const auto capacity = memory->methods->blockSize(memory, table.entries) / sizeof(T);
        if (capacity > unsigned(table.count) && capacity <= INT32_MAX) {
            table.capacity = int(capacity);
            return table.count++;
        }
    }
    const int at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
        &table.capacity, &table.count, memory, table.count, 1, sizeof(T), nullptr, growth);
    if (at < 0) throw std::bad_alloc();
    return at;
}

template<class T>
int AppendActorRecord(ScoreNativeTable<T>& table, T value, int growth) {
    const int at = AppendActorSlot(table, growth);
    table.entries[at] = value;
    return at;
}

} // namespace lrc::game
