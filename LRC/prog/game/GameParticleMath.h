#pragma once
#include <cstdint>
#include <cstring>

namespace lrc::game {
inline std::uint32_t NextGameRandom(std::uint32_t& seed) noexcept {
    seed = seed * 0x41c64e6du + 0x3039u;
    return (seed >> 16) & 0x7fffu;
}

inline double ParticleRandom(std::uint32_t& seed) noexcept {
    return NextGameRandom(seed) / 32768.0;
}

inline std::uint32_t PhysicalColorByte(double component) noexcept {
    const float shifted = float(1.0 + component);
    std::uint32_t bits;
    std::memcpy(&bits, &shifted, sizeof(bits));
    return bits >= 0x40000000u ? 255u : bits <= 0x3f800000u ? 0u : (bits >> 15) & 255u;
}
} // namespace lrc::game
