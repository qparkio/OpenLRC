#pragma once
#include "ScriptSys/ScriptRuntime.h"
#include <cstdint>
#include "include/NumericConversion.h"
#include <cmath>

namespace lrc::game::lua_numbers {
inline std::int32_t Truncate(lua_State* state, std::int32_t argument) {
    return TruncateToInt(lua_tonumber(state, argument));
}
inline std::int32_t TruncateOneBased(lua_State* state, std::int32_t argument) {
    return TruncateToInt(lua_tonumber(state, argument) - 1.0);
}
inline std::int32_t RoundedFloat(lua_State* state, std::int32_t argument) {
    const float value = static_cast<float>(lua_tonumber(state, argument));
    return TruncateToInt(std::nearbyint(value));
}
inline std::int32_t RoundedFloatOneBased(lua_State* state, std::int32_t argument) {
    // These callbacks round after storing to float, then subtract the index bias.
    const auto index = RoundedFloat(state, argument);
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(index) - 1u);
}
inline std::int32_t OneBased(std::int32_t index) noexcept {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u);
}
}
