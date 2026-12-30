#pragma once
#include "ScoreRoadGeometry.h"
#include <algorithm>
#include <cmath>

namespace lrc::game {
struct RoadSplinePoint {
    const NativeScoreSplineSegment* segment;
    double t;

    double coordinate(float NativeScoreVector::* field) const noexcept {
        const auto* c = segment->coefficients;
        return ((c[3].*field * t + c[2].*field) * t + c[1].*field) * t + c[0].*field;
    }
    NativeScoreVector position() const noexcept {
        return {float(coordinate(&NativeScoreVector::x)), float(coordinate(&NativeScoreVector::y)),
                float(coordinate(&NativeScoreVector::z))};
    }
    double squaredDistance(const NativeScoreVector& p) const noexcept {
        const double x = coordinate(&NativeScoreVector::x) - p.x;
        const double y = coordinate(&NativeScoreVector::y) - p.y;
        const double z = coordinate(&NativeScoreVector::z) - p.z;
        return x*x + y*y + z*z;
    }
    double derivative(float NativeScoreVector::* field) const noexcept {
        const auto* c = segment->coefficients;
        return (3.0 * c[3].*field * t + 2.0 * c[2].*field) * t + c[1].*field;
    }
    NativeScoreVector tangent() const noexcept {
        return {float(derivative(&NativeScoreVector::x)), float(derivative(&NativeScoreVector::y)),
                float(derivative(&NativeScoreVector::z))};
    }
    double projectedCurvature() const noexcept {
        const auto& c = segment->coefficients;
        const auto v = tangent();
        const double x = v.x, z = v.z;
        const double ax = float(6.0*c[3].x*t + 2.0*c[2].x);
        const double az = float(6.0*c[3].z*t + 2.0*c[2].z);
        const double speed2 = x*x + z*z;
        const double cross = z*ax - x*az;
        return speed2 > 0 ? std::sqrt(cross*cross) / (speed2*std::sqrt(speed2)) : 0;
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

inline double RoadSampleDistance(double distance, double length, bool closed) noexcept {
    if (!(length > 0) || !std::isfinite(distance)) return 0;
    if (closed) {
        // A positive exact lap belongs to the last segment, a negative one to the first.
        // Reduce exceptional inputs first so rounding cannot stall the lap loop.
        if (std::abs(distance) > length * 4096) {
            const bool positive = distance > 0;
            distance = std::fmod(distance, length);
            if (positive && distance == 0) distance = length;
        }
        while (distance > length) distance -= length;
        while (distance < 0) distance += length;
    } else if (distance > length) distance = length - .0001f;
    else if (distance < 0) distance = 0;
    return distance;
}

// Keep the binary search's tie-break at shared knots. Adjacent segments
// can have different tangents even if both endpoints occupy the same point.
inline RoadSplinePoint LocateRoadSplinePoint(const NativeScoreSpline& spline, double distance) noexcept {
    const auto* segments = spline.segments;
    int lo = 0, hi = spline.segmentCount - 1;
    if (!segments || hi < 0) return {nullptr, 0};
    const auto at = [&](int index, double offset, double base) -> RoadSplinePoint {
        const auto& segment = segments[index];
        return {&segment, segment.length > 0 ? base + offset / segment.length : 0};
    };
    if (hi == 0 || !(distance > segments[0].endDistance)) return at(0, distance, 0);
    if (distance >= segments[hi - 1].endDistance)
        return at(hi, distance - segments[hi - 1].endDistance, 0);
    for (;;) {
        const int mid = lo + (hi - lo) / 2;
        if (mid == lo) return at(mid, distance - segments[mid].endDistance, 1);
        if (distance > segments[mid].endDistance) lo = mid;
        else if (distance < segments[mid - 1].endDistance) hi = mid;
        else return at(mid, distance - segments[mid].endDistance, 1);
    }
}
inline double SampleRoadCurvature(const NativeScoreSpline& spline, double distance) noexcept {
    distance = RoadSampleDistance(distance, spline.length, spline.closed != 0);
    auto point = LocateRoadSplinePoint(spline, distance);
    if (!point.segment) return 0;
    point.t = float(point.t);
    return point.projectedCurvature();
}
} // namespace lrc::game
