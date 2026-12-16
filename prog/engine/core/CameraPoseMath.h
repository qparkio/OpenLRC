#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include "../gui/GuiTextArithmetic.h"

namespace lrc::core {

// Original 52-byte camera key. Names describe proven uses rather than an
// assumed camera class hierarchy. Both interpolation entries leave +1C..28
// untouched in the output.
struct CameraPoseKey {
    std::array<float, 4> orientation;
    std::array<float, 3> position;
    std::array<float, 3> distancePosition;
    std::uint32_t unspecified28;
    float lens2C;
    float lens30;
};

static_assert(sizeof(CameraPoseKey) == 0x34);
static_assert(offsetof(CameraPoseKey, distancePosition) == 0x1C);
static_assert(offsetof(CameraPoseKey, unspecified28) == 0x28);

// 006EAC28: clamps distance / separation of distancePosition to [0, 1]
// using the original x87 unordered branch rules.
void InterpolateCameraPoseByDistance(const CameraPoseKey& first,
    const CameraPoseKey& second, float distance, CameraPoseKey& output);

// 006EAFF8: accepts the supplied fraction directly, including extrapolation.
void InterpolateCameraPoseByFraction(const CameraPoseKey& first,
    const CameraPoseKey& second, float fraction, CameraPoseKey& output);

struct CameraSegmentDistance {
    double squaredDistance;
    float projection;
    std::uint8_t inside;
};

// Canonical numerical result preserves native ST0 until its caller chooses
// the original float or double store. This adapter has no separate entry claim.
struct CameraSegmentDistanceExtended {
    lrc::gui::text_arithmetic::Extended squaredDistance;
    float projection;
    std::uint8_t inside;
};

CameraSegmentDistanceExtended MeasureCameraSegmentDistanceExtended(
    const std::array<float, 3>& point,
    const std::array<float, 3>& start,
    const std::array<float, 3>& end);

// 006EB384 returns ST0; the semantic API stores that result explicitly in a
// double. The original projection output is separately rounded before the
// interior distance subtraction. The endpoint arguments are start/end.
CameraSegmentDistance MeasureCameraSegmentDistance(
    const std::array<float, 3>& point,
    const std::array<float, 3>& start,
    const std::array<float, 3>& end);

} // namespace lrc::core
