#pragma once
#include <cstdint>

namespace lrc::math {
struct FloatTangentCotangentWords {
    std::uint32_t tangent;
    std::uint32_t cotangent;
};
struct DoubleTangentCotangentWords {
    std::uint64_t tangent;
    std::uint64_t cotangent;
};

std::uint32_t TanFloatBaseline(std::uint32_t input);
std::uint32_t TanFloatSimd(std::uint32_t input);
std::uint64_t TanDoubleSimd(std::uint64_t input);
std::uint64_t TanDoubleBaseline(std::uint64_t input);
// Bit 1 writes tangent, bit 0 writes cotangent. Other bits are ignored.
void EvaluateFloatTangentCotangent(std::uint32_t input,
    FloatTangentCotangentWords* output, unsigned selection);
void EvaluateDoubleTangentCotangent(std::uint64_t input,
    DoubleTangentCotangentWords* output, unsigned selection);
} // namespace lrc::math
