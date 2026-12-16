#pragma once
#include "game/scoreholder_native.h"
#include <cstring>

namespace lrc::game {
// Generated native Lua wrappers construct these local Strings directly from
//009b6a34. Capture that allocator once; a failed realloc preserves the old
// header, and blockSize is called even when realloc returned null.
class GameLuaString {
public:
    explicit GameLuaString(const char* text = nullptr)
        : value{0, 0, nullptr, lrc_score_host::stringAllocator} {
        if (text) Assign(text);
    }
    ~GameLuaString() noexcept(false) {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    GameLuaString(const GameLuaString&) = delete;
    GameLuaString& operator=(const GameLuaString&) = delete;
    void Assign(const char* text) {
        const auto bytes = text ? static_cast<std::int32_t>(std::strlen(text)) + 1 : 1;
        if (value.capacity < bytes) {
            auto* replacement = static_cast<char*>(
                value.allocator->methods->reallocate(value.allocator, value.characters, bytes));
            const auto capacity = value.allocator->methods->blockSize(value.allocator, replacement);
            if (!replacement) return;
            value.characters = replacement;
            value.capacity = capacity;
        }
        value.count = bytes;
        if (text) std::memcpy(value.characters, text, bytes);
        else value.characters[0] = 0;
    }
    const char* CStr() const noexcept {
        return value.characters && value.count > 0 ? value.characters : "";
    }
    bool Empty() const noexcept { return value.count <= 1; }
    NativeScoreString value;
};
}
