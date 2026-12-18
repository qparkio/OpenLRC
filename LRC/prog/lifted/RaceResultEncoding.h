#pragma once
#include "game/ScoreNativeStorage.h"
#include "integration/GameState.h"
#include <cstdint>
#include <cstring>
#include <stdexcept>

namespace {
namespace race_results {
constexpr char raceBase64Alphabet[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
using U32 = std::uint32_t;

// The legacy mixer reads little-endian words from the original string.
// Its temporary punctuation replacement never changed the bytes being hashed.
inline void mix(U32& a, U32& b, U32& c) {
    a -= b + c; a ^= c >> 13;
    b -= c + a; b ^= a << 8;
    c -= a + b; c ^= b >> 13;
    a -= b + c; a ^= c >> 12;
    b -= c + a; b ^= a << 16;
    c -= a + b; c ^= b >> 5;
    a -= b + c; a ^= c >> 3;
    b -= c + a; b ^= a << 10;
    c -= a + b; c ^= b >> 15;
}
inline U32 checksum(const unsigned char* text, U32 length) {
    U32 a = 0x9e3779b9, b = a, c = 0;
    auto remaining = length;
    while (remaining >= 12) {
        U32 words[3];
        std::memcpy(words, text, sizeof(words));
        a += words[0];
        b += words[1];
        c += words[2];
        mix(a, b, c);
        text += 12;
        remaining -= 12;
    }
    c += length;
    for (unsigned i = 0; i < remaining; ++i) {
        if (i < 4) a += U32(text[i]) << (i * 8);
        else if (i < 8) b += U32(text[i]) << ((i - 4) * 8);
        else c += U32(text[i]) << ((i - 7) * 8);
    }
    mix(a, b, c);
    return c;
}
inline char symbol(U32 index) {
    const char c = raceBase64Alphabet[index & 63];
    return c == '0' ? '#' : c == 'O' ? '&' : c;
}

// Encode directly into the native string. The count includes the terminator
// and every '=' slot, even though each padding byte is written as a NUL.
inline void encode(char* out, const unsigned char* text, U32 length) {
    const auto hash = checksum(text, length);
    const auto size = length + 4;
    auto byteAt = [&](U32 i) -> U32 {
        if (i >= size) return 0;
        const auto value = i < 4 ? hash >> (8 * i) : U32(text[i - 4]);
        return (value + 3) & 0xff;
    };
    for (U32 i = 0; i < size; i += 3) {
        const U32 bits = (byteAt(i) << 16) | (byteAt(i + 1) << 8) | byteAt(i + 2);
        *out++ = symbol(bits >> 18);
        *out++ = symbol(bits >> 12);
        *out++ = i + 1 < size ? symbol(bits >> 6) : '\0';
        *out++ = i + 2 < size ? symbol(bits) : '\0';
    }
    *out = '\0';
}
} // namespace race_results

NativeScoreString* __fastcall encodeRaceResult(NativeScoreString* out, const char* value) {
    const auto length = std::strlen(value);
    const auto bytes = ((std::uint64_t(length) + 6) / 3) * 4 + 1;
    if (bytes > INT32_MAX) throw std::length_error("Race result string too long");
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4434>();
    *out = {0, 0, nullptr, heap};
    auto* text = static_cast<char*>(heap->methods->reallocate(heap, nullptr, static_cast<unsigned>(bytes)));
    if (text) {
        race_results::encode(text, reinterpret_cast<const unsigned char*>(value), length);
        out->capacity = static_cast<int>(heap->methods->blockSize(heap, text));
        out->count = static_cast<int>(bytes);
        out->characters = text;
    }
    return out;
}
} // namespace
