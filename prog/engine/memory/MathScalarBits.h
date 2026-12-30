#pragma once
#include <cstdint>
#include <cstring>

namespace lrc::math::scalar {
template<typename To, typename From>
inline To bitCopy(From source) noexcept {
    static_assert(sizeof(To) == sizeof(From));
    To result;
    std::memcpy(&result, &source, sizeof(result));
    return result;
}

inline double from64(std::uint64_t bits) noexcept { return bitCopy<double>(bits); }
inline float from32(std::uint32_t bits) noexcept { return bitCopy<float>(bits); }
inline std::uint64_t bits64(double value) noexcept { return bitCopy<std::uint64_t>(value); }
inline std::uint32_t bits32(float value) noexcept { return bitCopy<std::uint32_t>(value); }

// A floating-point load quiets a signaling NaN and records exceptional inputs
// even when the caller ignores the converted value.
double load(double value) noexcept;
float load(float value) noexcept;
}
