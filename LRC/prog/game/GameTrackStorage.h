#pragma once
#include "ScoreNativeStorage.h"
#include <cstring>
#include <new>

namespace lrc::game::track_storage {
inline const char* Text(const NativeScoreString& text) noexcept {
    return text.characters && text.count > 0 ? text.characters : "";
}
// Resource names can use ':' for a mount as well as either directory separator.
// The directory excludes its last separator, even for "C:" and a leading '/'.
inline void __fastcall splitResourcePath(const char* path, NativeScoreString* directory,
                                        NativeScoreString* file) {
    if (!path) path = "";
    const char* leaf = path;
    for (const char* p = path; *p; ++p)
        if (*p == '/' || *p == '\\' || *p == ':') leaf = p + 1;
    const auto length = static_cast<std::int32_t>(leaf == path ? 0 : leaf - path - 1);
    auto* allocator = directory->allocator;
    if (length + 1 > directory->capacity) {
        auto* buffer = static_cast<char*>(allocator->methods->reallocate(
            allocator, directory->characters, length + 1));
        if (!buffer) throw std::bad_alloc();
        directory->characters = buffer;
        directory->capacity = allocator->methods->blockSize(allocator, buffer);
    }
    directory->count = length + 1;
    std::memcpy(directory->characters, path, length);
    directory->characters[length] = '\0';
    lrc_score_host::assignString(file, leaf);
}

inline void Initialize(NativeScoreString& text, bool requireAllocator) {
    text = {0, 0, nullptr, lrc_score_host::stringAllocator};
    if (requireAllocator && !text.allocator)
        text.allocator = lrc_score_host::requiredStringAllocator();
}
inline void Release(const NativeScoreString& text) {
    if (text.characters) text.allocator->methods->release(text.allocator, text.characters);
}
// Native String copy constructor copies count bytes, including NUL, through
// the source's captured allocator. A failed allocation retains count0.
inline void CopyConstruct(NativeScoreString& result, const NativeScoreString& source) {
    result = {0, 0, nullptr, source.allocator};
    std::uint32_t capacity = 0;
    if (source.count != 0) {
        result.characters = static_cast<char*>(
            source.allocator->methods->allocate(source.allocator, source.count));
        capacity = source.allocator->methods->blockSize(source.allocator, result.characters);
        if (!result.characters) return;
    }
    result.count = source.count;
    result.capacity = capacity;
    if (source.count) std::memcpy(result.characters, source.characters, source.count);
}
// Allocator+1c returns only a boolean (007a8814), so a successful capacity
// check keeps the existing allocation. The original Tab's AL-to-data branch
// is unreachable while capacity agrees with blockSize/stride; keep the block
// valid if a host table's recorded capacity is smaller than its allocation.
inline void AppendCopy(ScoreNativeTable<NativeScoreString>& table, const NativeScoreString& source) {
    auto at = table.count;
    const auto required = at + 1;
    if (table.capacity >= required) {
        table.count = required;
    } else {
        const auto requested = required > table.capacity + 8 ? required : table.capacity + 8;
        auto* previous = table.entries;
        const auto fits = table.allocator->methods->hasCapacity(table.allocator, previous, requested * 16);
        const auto bytes = table.allocator->methods->blockSize(table.allocator, previous);
        if (fits) {
            at = table.count;
            table.capacity = bytes >> 4;
            table.entries = previous;
            ++table.count;
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, table.allocator, table.count, 1, 16, &source, 8);
            if (at < 0) return;
        }
    }
    auto* entry = table.entries + at;
    if (entry) CopyConstruct(*entry, source);
}
inline void ClearStrings(ScoreNativeTable<NativeScoreString>& table) {
    for (std::int32_t i = 0; i < table.count; ++i) Release(table.entries[i]);
    table.release();
}
//00795cc4 constructs the result using the LEFT string's captured allocator,
// then inserts right.count-1 bytes before the copied terminator. Even an
// empty right operand reaches insertArray; failed empty-string growth returns
// before insertion.
inline void ConcatConstruct(NativeScoreString& result, const NativeScoreString& left,
                            const NativeScoreString& right) {
    CopyConstruct(result, left);
    try {
        if (result.count == 0) {
            lrc_score_host::assignString(&result, nullptr);
            if (result.count == 0) return;
        }
        const auto added = right.count > 0 ? right.count - 1 : 0;
        lrc_score_host::insertArray(reinterpret_cast<void**>(&result.characters),
            &result.capacity, &result.count, result.allocator, result.count - 1,
            added, 1, right.characters, 8);
    } catch (...) { Release(result); throw; }
}
}
