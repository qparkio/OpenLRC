#pragma once
#include "scoreholder_native.h"

// Explicit owner for local native String headers. Game fields/tokens remain
// borrowed; only this local buffer is released through its captured allocator.
struct ScoreLocalString {
    NativeScoreString value;
    explicit ScoreLocalString(NativeScoreAllocator* allocator = lrc_score_host::stringAllocator)
        : value{0, 0, nullptr, allocator ? allocator : lrc_score_host::requiredStringAllocator()} {}
    ~ScoreLocalString() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    ScoreLocalString(const ScoreLocalString&) = delete;
    ScoreLocalString& operator=(const ScoreLocalString&) = delete;
    const char* text() const noexcept { return value.characters && value.count > 0 ? value.characters : ""; }
    void assign(const char* text) { lrc_score_host::assignString(&value, text); }
    void format(std::int32_t maximum, const char* text, const std::int32_t* args) {
        lrc_score_host::formatString(&value, maximum, text, args);
    }
};
