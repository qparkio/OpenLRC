#pragma once

#include "scoreholder_native.h"
#include <cstring>

// The game's native Tab prefix. This is storage, not a C++ owning container;
// the game owner explicitly initializes and releases it with its allocator.
template<class T>
struct ScoreNativeTable {
    std::int32_t capacity;
    std::int32_t count;
    T* entries;
    NativeScoreAllocator* allocator;

    void initialize(NativeScoreAllocator* memory) noexcept {
        capacity = count = 0;
        entries = nullptr;
        allocator = memory;
    }

    void release() {
        if (entries) allocator->methods->release(allocator, entries);
        entries = nullptr;
        capacity = count = 0;
    }

    std::int32_t append(const T& value) {
        const auto at = count;
        if (capacity < count + 1) {
            const auto requested = ((count + 8) / 8) * 8;
            auto* replacement = static_cast<T*>(allocator->methods->reallocate(
                allocator, entries, requested * sizeof(T)));
            const auto bytes = allocator->methods->blockSize(allocator, replacement);
            if (!replacement) {
                return lrc_score_host::insertArray(reinterpret_cast<void**>(&entries),
                    &capacity, &count, allocator, count, 1, sizeof(T), &value, 8);
            }
            capacity = bytes / sizeof(T);
            entries = replacement;
        }
        entries[at] = value;
        ++count;
        return at;
    }

    // Native bulk insertion reserves storage without initializing new records.
    std::int32_t appendUninitialized(std::int32_t added) {
        const auto at = count;
        if (added <= 0) return at;
        const auto required = count + added;
        if (capacity < required) {
            const auto requested = ((required + 7) / 8) * 8;
            auto* replacement = static_cast<T*>(allocator->methods->reallocate(
                allocator, entries, requested * sizeof(T)));
            const auto bytes = allocator->methods->blockSize(allocator, replacement);
            if (!replacement)
                return lrc_score_host::insertArray(reinterpret_cast<void**>(&entries),
                    &capacity, &count, allocator, at, added, sizeof(T), nullptr, 8);
            capacity = bytes / sizeof(T);
            entries = replacement;
        }
        count = required;
        return at;
    }

    void erase(std::int32_t at) {
        const auto tail = count - at - 1;
        if (tail > 0) std::memmove(entries + at, entries + at + 1, tail * sizeof(T));
        --count;
    }
};

static_assert(sizeof(ScoreNativeTable<float>) == 0x10, "Native score Tab");
