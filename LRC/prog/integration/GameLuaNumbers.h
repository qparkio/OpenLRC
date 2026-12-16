#pragma once
#include "ScriptSys/ScriptRuntime.h"
#include <cstdint>
namespace lrc::game::lua_numbers {
inline std::int32_t Truncate(lua_State* state, std::int32_t argument) {
    std::uint16_t saved, truncating;
    std::int32_t result;
    __asm {
        push argument
        push state
        call lua_tonumber
        add esp, 8
        fnstcw saved
    }
    truncating = saved | 0x0c00;
    __asm {
        fldcw truncating
        fistp result
        fldcw saved
    }
    return result;
}
// Generated one-based index callbacks which add qword -1.0 to live ST0, then
// truncate. Other native conversions must not silently reuse this operation.
inline std::int32_t TruncateOneBased(lua_State* state, std::int32_t argument) {
    const double minusOne = -1.0;
    std::uint16_t saved, truncating;
    std::int32_t result;
    __asm {
        push argument
        push state
        call lua_tonumber
        add esp, 8
        fadd minusOne
        fnstcw saved
    }
    truncating = saved | 0x0c00;
    __asm {
        fldcw truncating
        fistp result
        fldcw saved
    }
    return result;
}
inline std::int32_t RoundedFloatOneBased(lua_State* state, std::int32_t argument) {
    float stored;
    std::int32_t result;
    __asm {
        push argument
        push state
        call lua_tonumber
        add esp, 8
        fstp stored
        fld stored
        fistp result
    }
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(result) - 1u);
}
inline std::int32_t OneBased(std::int32_t index) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u);
}
}
