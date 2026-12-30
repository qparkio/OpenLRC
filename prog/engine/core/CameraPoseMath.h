#pragma once

#include <array>
#include <cstddef>
#include <cstdint>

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

// Shared by the camera and A2D. A2D rounds the dot product term at
// selected key boundaries before evaluating the same cubic curve.
constexpr double QuaternionDotCoefficient = -0.8227968811988831;
inline double QuaternionCurveWeight(double product, double fraction) {
    const double factor = product + 1.0;
    const double correction = factor * factor * 0.5854921936988831;
    const double t = fraction > 0.5 ? 1.0 - fraction : fraction;
    const double cubic = t * correction * ((t - 3.0) + t);
    const double weight = t * ((cubic + 1.0) + correction);
    return fraction > 0.5 ? 1.0 - weight : weight;
}

inline double QuaternionScaleStep(double value) {
    return (value - 0.9590659737586975) * -0.5325155854225159 + 1.0214351415634155;
}

// Cubic interpolation and normalization shared by keyed poses, weighted
// controllers and the look-at adjustment. Pass the hemisphere-corrected dot.
double CameraQuaternionBlend(double dot, double fraction);
double CameraQuaternionScale(double squaredLength);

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

// Round the projection to float before computing the interior squared distance.
CameraSegmentDistance MeasureCameraSegmentDistance(
    const std::array<float, 3>& point,
    const std::array<float, 3>& start,
    const std::array<float, 3>& end);

} // namespace lrc::core
