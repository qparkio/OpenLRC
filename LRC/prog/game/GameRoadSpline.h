#pragma once
#include "ScoreRoadGeometry.h"
#include <algorithm>
#include <cmath>

namespace lrc::game {
struct RoadSplinePoint {
    const NativeScoreSplineSegment* segment;
    double t;

    NativeScoreVector tangent() const noexcept {
        const auto* c = segment->coefficients;
        const auto derivative = [this](double a, double b, double d) {
            return static_cast<float>((3*d*t + 2*b)*t + a);
        };
        return {derivative(c[1].x, c[2].x, c[3].x), derivative(c[1].y, c[2].y, c[3].y),
                derivative(c[1].z, c[2].z, c[3].z)};
    }
    float horizontalCurvature() const noexcept {
        const auto& c = segment->coefficients;
        const auto v = tangent();
        const double x = v.x, z = v.z;
        const double ax = 6*c[3].x*t + 2*c[2].x;
        const double az = 6*c[3].z*t + 2*c[2].z;
        const auto speed2 = x*x + z*z;
        if (speed2 == 0) return 0;
        return static_cast<float>(std::abs(x*az - z*ax) / (speed2 * std::sqrt(speed2)));
    }
};

inline RoadSplinePoint LocateRoadSplinePoint(const NativeScoreSpline& spline, float distance) noexcept {
    auto* first = spline.segments;
    if (!first || spline.segmentCount < 1) return {nullptr, 0};
    auto* last = first + spline.segmentCount - 1;
    const auto local = [](double offset, const NativeScoreSplineSegment& s) {
        return s.length > 0 ? offset / s.length : 0.0;
    };
    if (first == last || distance <= first->endDistance)
        return {first, local(distance, *first)};
    if (distance >= last[-1].endDistance)
        return {last, local(double(distance) - last[-1].endDistance, *last)};
    auto* s = std::lower_bound(first + 1, last, distance,
        [](const NativeScoreSplineSegment& segment, float d) { return segment.endDistance < d; });
    return {s, 1.0 + local(double(distance) - s->endDistance, *s)};
}
}
