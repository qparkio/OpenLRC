#pragma once
#include <cstdint>

namespace lrc::math {

// The original extended argument occupies a 16-byte cdecl stack slot. Only
// the 64-bit significand and 16-bit sign/exponent are numerical payload.
struct ExtendedMathArgument {
    std::uint64_t significand;
    std::uint16_t signExponent;
    std::uint16_t reserved[3];
};
static_assert(sizeof(ExtendedMathArgument) == 16);

struct DoubleSineCosineWords {
    std::uint64_t cosine;
    std::uint64_t sine;
};

struct DoubleReductionWords {
    std::uint64_t high;
    std::uint64_t low;
};

std::uint64_t SinDoubleSimd(std::uint64_t input);
std::uint64_t SinDoubleBaseline(std::uint64_t input);
std::uint64_t CosDoubleSimd(std::uint64_t input);
std::uint64_t CosDoubleBaseline(std::uint64_t input);

// Synchronously borrows output. Bit 0 selects cosine, bit 1 selects sine;
// unselected words remain untouched. A zero low-bit selector retains the
// temporary x87 64-bit precision, as the original cleanup branch does.
void EvaluateDoubleSineCosine(std::uint64_t input, DoubleSineCosineWords* output,
    unsigned selection);

// Canonical compensated reducer. Mode is the original integer parity input;
// the returned integer is the original quantum, before caller adjustment.
unsigned ReduceExtendedPiOverTwo(ExtendedMathArgument input, unsigned mode,
    DoubleReductionWords* output);

} // namespace lrc::math
