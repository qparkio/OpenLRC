#pragma once

#include "GameSceneFlareServices.h"
#include <cstring>

namespace lrc::game::flares {
using Owner = NativeGameSceneFlares;
using Flare = NativeGameSceneFlare;
inline GameSceneFlareServices& host() {
    return GameSceneFlareServices::Required();
}
inline std::uint32_t colorByte(double intensity) {
    // Match the engine's saturating conversion, including the rounding at 1.
    const float biased = float(intensity + 1);
    std::uint32_t bits;
    std::memcpy(&bits, &biased, sizeof(bits));
    if (bits >= 0x40000000) return 255;
    if (bits <= 0x3f800000) return 0;
    return (bits >> 15) & 255;
}
void releaseBuffers(Owner& owner);
} // namespace lrc::game::flares
