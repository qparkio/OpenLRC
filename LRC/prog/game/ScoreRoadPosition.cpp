#include "ScoreRoadGeometry.h"
#include <limits>

namespace lrc::game {
namespace {
double sampleCoordinate(double t, float a, float b, float c, float d) {
    return ((d * t + c) * t + b) * t + a;
}
}

// The lower bound selects the first overlapping segment. The sampling grid
// always starts at the segment's origin, even for a partial overlap.
float __fastcall RoadClosestParameter(const NativeScoreVector* point, const NativeScoreSpline* spline,
    float lower, float upper, float step, NativeScoreVector* result) {
    NativeScoreVector nearest{};
    float bestSquared = std::numeric_limits<float>::max();
    int parameter = -1;
    if (lower < 0) lower = 0;
    if (upper > spline->length) upper = spline->length;
    double start = 0;
    for (int i = 0; i < spline->segmentCount && step > 0; ++i) {
        const auto& segment = spline->segments[i];
        const double end = start + segment.length;
        if (end < lower) {
            start = end;
            continue;
        }
        // The original search stores the segment endpoints and best
        // distance as floats, but keeps samples in x87 precision.
        const float origin = float(start);
        const auto& c = segment.coefficients;
        if (segment.length > 0) {
            for (double offset = 0; offset <= segment.length; ) {
                const double distance = origin + offset;
                if (distance > upper) break;
                const double t = offset / segment.length;
                const auto x = sampleCoordinate(t, c[0].x, c[1].x, c[2].x, c[3].x);
                const auto y = sampleCoordinate(t, c[0].y, c[1].y, c[2].y, c[3].y);
                const auto z = sampleCoordinate(t, c[0].z, c[1].z, c[2].z, c[3].z);
                const double dx = x - point->x, dy = y - point->y, dz = z - point->z;
                const double squared = (dx * dx + dy * dy) + dz * dz;
                if (squared < bestSquared) {
                    bestSquared = float(squared);
                    nearest = {float(x), float(y), float(z)};
                    parameter = static_cast<int>(distance);
                }
                const double next = offset + step;
                if (next <= offset) break;
                offset = next;
            }
        }
        start = float(end);
        if (start > upper) break;
    }
    if (result) *result = nearest;
    return float(parameter);
}

float __fastcall ClosestPointOnRoad(const NativeScoreVector* point,
    const NativeScoreSpline* spline, NativeScoreVector* result) {
    const double scale = double(spline->length) * 0.0001f;
    const float step = scale < 1 ? 1.0f : float(scale);
    return RoadClosestParameter(point, spline, 0, spline->length, step, result);
}
} // namespace lrc::game

float __thiscall NativeScoreRoadRegistry::PositionParameter(
    const NativeScoreVector& point, std::int32_t roadId) const {
    const auto* spline = findSpline(roadId);
    return spline ? lrc::game::ClosestPointOnRoad(&point, spline, nullptr) : -1.0f;
}
