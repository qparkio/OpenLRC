#pragma once
#include <cstdint>

namespace lrc::math {

std::uint32_t AtanFloatBaseline(std::uint32_t);
std::uint32_t AtanFloatSimd(std::uint32_t);
std::uint64_t AtanDoubleBaseline(std::uint64_t);
std::uint64_t AtanDoubleSimd(std::uint64_t);

// The original helper takes its borrowed binary64 input pointer in ECX.
// This host bridge projects the FPATAN result to binary64 under caller FPCW.
std::uint64_t AtanDoubleX87(const std::uint64_t* input);

} // namespace lrc::math
