#pragma once
#include <cstdint>

namespace lrc {
// The Win32 conversions use the integer indefinite value on NaN and overflow.
// A C++ cast outside the representable range would be undefined.
inline std::int32_t TruncateToInt(double value) noexcept {
    return value >= -2147483648.0 && value < 2147483648.0
        ? static_cast<std::int32_t>(value) : INT32_MIN;
}
}
