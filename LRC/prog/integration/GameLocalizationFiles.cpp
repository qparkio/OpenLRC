#include "GameLocalizationBridge.h"
#include "GameFoundationBridge.h"
#include "GameLuaStrings.h"
#include "recovery/foundation_ini.h"
#include <cstring>

namespace lrc::game {
namespace {
std::int32_t add(std::int32_t first, std::int32_t second) noexcept {
    const auto bits = static_cast<std::uint32_t>(first) + static_cast<std::uint32_t>(second);
    std::int32_t result;
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}
// Each field is scanned twice in0069901c. Quotes, doubled quotes and only the
// three recognized backslash escapes affect the allocated byte count.
std::int32_t fieldSize(const char* input) {
    const bool quoted = *input == '"';
    if (quoted) ++input;
    std::int32_t bytes = 0;
    for (;;) {
        char character = *input;
        if (quoted) {
            if (character == '"') {
                ++input;
                character = *input;
                if (character != '"') break;
            }
        } else if (character == ';' || character == '\r' || character == '\n') break;
        if (character == '\\') {
            const auto following = input[1];
            input += following == 'r' || following == 'n' || following == 't' ? 2 : 1;
        } else ++input;
        bytes = add(bytes, 1);
    }
    return bytes;
}
void copyField(const char*& input, char* output) {
    const bool quoted = *input == '"';
    if (quoted) ++input;
    for (;;) {
        char character = *input;
        if (quoted) {
            if (character == '"') {
                ++input;
                character = *input;
                if (character != '"') break;
            }
        } else if (character == ';' || character == '\r' || character == '\n') break;
        if (character == '\\') {
            const auto following = input[1];
            if (following == 'r' || following == 'n' || following == 't') {
                character = following == 'r' ? '\r' : following == 'n' ? '\n' : '\t';
                input += 2;
            } else ++input;
        } else ++input;
        if (output) *output++ = character;
    }
    if (output) *output = 0;
}
std::int32_t reserveEntries(NativeGameLocalizationTable& table, std::int32_t added) {
    auto at = table.count;
    const auto count = add(at, added);
    if (table.capacity >= count) table.count = count;
    else {
        auto requested = add(table.capacity, 8);
        if (count > requested) requested = count;
        auto* previous = table.entries;
        const auto fits = table.allocator->methods->hasCapacity(
            table.allocator, previous, static_cast<std::uint32_t>(requested) * 8u);
        const auto bytes = table.allocator->methods->blockSize(table.allocator, previous);
        if (fits) {
            at = table.count;
            table.capacity = bytes >> 3;
            table.entries = reinterpret_cast<NativeGameLocalizationEntry*>(std::uintptr_t{1});
            table.count = add(table.count, added);
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
                &table.capacity, &table.count, table.allocator, table.count, added, 8, nullptr, 8);
            if (at < 0) return at;
        }
    }
    for (auto i = at; i < add(at, added); i = add(i, 1)) {
        const auto address = reinterpret_cast<std::uintptr_t>(table.entries) +
            static_cast<std::uint32_t>(i) * 8u;
        if (address) *reinterpret_cast<NativeGameLocalizationEntry*>(address) = {nullptr, nullptr};
    }
    return at;
}
bool loadTableFile(GameFoundationBridge& foundation, NativeGameLocalizationTable& table,
    const char* filename) {
    auto& files = foundation.Files();
    auto* file = files.Open(filename, 1);
    if (!file) return false;
    const auto size = files.GetSize(*file);
    if (size == -1) { files.Close(file); return false; }
    auto* temporary = lrc_score_host::defaultAllocator;
    auto* bytes = static_cast<char*>(temporary->methods->allocate(temporary, size));
    if (!bytes) { files.Close(file); return false; }
    if (foundation::ReadFile(*file, bytes, size) != size) {
        auto* current = lrc_score_host::defaultAllocator;
        current->methods->release(current, bytes);
        files.Close(file);
        return false;
    }
    files.Close(file);
    std::int32_t rows = 0;
    for (std::int32_t i = 0; i < size;) {
        const auto character = bytes[i];
        if (character == '\r' || character == '\n') {
            i = add(i, 1);
            if (character == '\r' && i < size && bytes[i] == '\n') i = add(i, 1);
            rows = add(rows, 1);
        } else i = add(i, 1);
    }
    const auto previousCount = table.count;
    reserveEntries(table, rows);
    const auto endIndex = add(previousCount, rows);
    const char* cursor = bytes;
    const char* end = bytes + size;
    for (auto i = previousCount; i < endIndex; i = add(i, 1)) {
        if (cursor >= end) break;
        auto* memory = lrc_score_host::manager2Allocator;
        auto* key = static_cast<char*>(memory->methods->allocate(memory, add(fieldSize(cursor), 1)));
        table.entries[i].key = key;
        copyField(cursor, key);
        // Native duplicate checking dereferences the allocated key even when
        // allocation failed; an empty key or '@' prefix bypasses the search.
        if (*key && *key != '@') {
            for (std::int32_t earlier = 0; earlier < i; ++earlier) {
                if (std::strcmp(table.entries[earlier].key, key) == 0) {
                    auto& diagnostics = foundation.Diagnostics();
                    diagnostics.SetContext("../..\\prog/engine/core\\localization.cpp", 174);
                    diagnostics.FatalWithShutdown("Duplicate localization table entry '%s'", key);
                }
            }
        }
        if (*cursor == ';') ++cursor;
        memory = lrc_score_host::manager2Allocator;
        auto* text = static_cast<char*>(memory->methods->allocate(memory, add(fieldSize(cursor), 1)));
        table.entries[i].text = text;
        copyField(cursor, text);
        while (*cursor != '\r' && *cursor != '\n') ++cursor;
        //00699550 advances CR (and an optional LF). A standalone LF remains
        // at the cursor for the next reserved row, as in the original body.
        if (*cursor == '\r') {
            ++cursor;
            if (cursor < end && *cursor == '\n') ++cursor;
        }
    }
    auto* current = lrc_score_host::defaultAllocator;
    current->methods->release(current, bytes);
    return true;
}
}
std::uint32_t GameLocalizationBridge::Load(const foundation::IniReader& reader,
    GameFoundationBridge& foundation) {
    if (!table_) {
        auto* memory = lrc_score_host::manager2Allocator;
        auto* table = static_cast<NativeGameLocalizationTable*>(memory->methods->allocate(memory, 0x10));
        if (table) table->initialize(foundation.RequiredManager2Allocator());
        table_ = table;
    }
    std::uint32_t result = 1;
    for (std::int32_t index = 1;; index = add(index, 1)) {
        const char* filename;
        {
            GameLuaString key("");
            if (key.value.characters && key.value.count > 0)
                lrc_score_host::formatString(&key.value, 8, "%d", &index);
            filename = reader.GetString(key.CStr(), nullptr);
        }
        if (!filename) return result;
        if (!loadTableFile(foundation, *table_, filename)) result = 0;
    }
}
}
