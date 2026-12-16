#pragma once
#include <cstdint>

namespace lrc::math {

struct FloatSineCosineWords {
    std::uint32_t cosine;
    std::uint32_t sine;
};

std::uint32_t CosFloatBaseline(std::uint32_t);
std::uint32_t CosFloatSimd(std::uint32_t);
std::uint32_t SinFloatBaseline(std::uint32_t);
std::uint32_t SinFloatSimd(std::uint32_t);

// Selection bit 0 writes cosine, bit 1 writes sine. Unselected output words
// remain untouched. Output storage is synchronously borrowed, never retained.
void EvaluateFloatSineCosine(std::uint32_t input, FloatSineCosineWords* output,
    unsigned selection);

// Canonical original reducer: writes a binary64 residual and returns the
// low three octant bits used by all selected large-argument callers.
unsigned ReduceFloatPiOverTwo(std::uint32_t input, std::uint64_t* residual);

} // namespace lrc::math
