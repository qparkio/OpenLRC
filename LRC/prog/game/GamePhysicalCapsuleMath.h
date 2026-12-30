#pragma once

#include "GamePhysicalCapsule.h"
#include "GamePhysicalVector.h"
#include "ScoreAffineTransform.h"
#include <algorithm>
#include <cfloat>

namespace lrc::game::vehicle_math {
inline bool invalidBounds(const NativeScoreVector& lo, const NativeScoreVector& hi) {
    return lo.x > hi.x || lo.y > hi.y || lo.z > hi.z;
}

inline bool intersects(const NativeScoreVector& lo, const NativeScoreVector& hi,
                const NativeScoreVector& otherLo, const NativeScoreVector& otherHi) {
    return !invalidBounds(otherLo, otherHi) && otherLo.x <= hi.x && otherHi.x >= lo.x
        && otherLo.y <= hi.y && otherHi.y >= lo.y && otherLo.z <= hi.z && otherHi.z >= lo.z;
}

// Local endpoints and planes are built once. updateCapsule fills the world
// coordinates later, after the owning segment gets its first live transform.
inline NativePhysicalSegmentElement makeCapsule(NativeScoreVector first,
        NativeScoreVector second, double radius, bool wheelSpoke = false) {
    NativePhysicalSegmentElement result{};
    result.first = first;
    result.second = second;
    const Vector delta = Vector(second) - first;
    const double squared = (std::max)(double(1.e-10f), delta.squared());
    const double length = std::sqrt(squared);
    // Wheel spokes store dx after squaring it and reload the rounded
    // value for normalization. Body capsules keep all three components.
    const Vector direction = Vector{wheelSpoke ? float(delta.x) : delta.x, delta.y, delta.z} / length;
    result.radius = float(radius);
    result.radiusSquared = float(radius * radius);
    result.length = float(length);
    result.lengthSquared = float(squared);
    result.direction = direction.store();
    result.localStartPlane = float((-direction).dot(first));
    result.localEndPlane = float(direction.dot(second));
    result.minimum = {FLT_MAX, FLT_MAX, FLT_MAX};
    result.maximum = {-FLT_MAX, -FLT_MAX, -FLT_MAX};
    return result;
}

inline void updateCapsule(NativePhysicalSegmentElement& segment, const NativeScoreTransform& matrix) {
    const auto translation = axis(matrix, 3);
    segment.firstCopy = TransformLocalPoint(matrix, segment.first);
    const auto end = segment.second;
    const Vector point = axis(matrix, 0) * end.x + translation
        + axis(matrix, 1) * end.y + axis(matrix, 2) * end.z;
    segment.secondCopy = point.store();
    const auto& a = segment.firstCopy;
    const auto& b = segment.secondCopy;
    segment.displacement = (Vector{point.x, b.y, b.z} - a).store();
    const Vector direction = rotate(matrix, segment.direction);
    segment.normalizedDisplacement = direction.store();
    segment.inverseLengthDisplacement = (Vector(segment.displacement) / segment.lengthSquared).store();

    const float r = segment.radius;
    segment.minimum = {(std::min)(a.x, b.x) - r, (std::min)(a.y, b.y) - r, (std::min)(a.z, b.z) - r};
    segment.maximum = {(std::max)(a.x, b.x) + r, (std::max)(a.y, b.y) + r, (std::max)(a.z, b.z) + r};
    const Vector normal{direction.x, segment.normalizedDisplacement.y, segment.normalizedDisplacement.z};
    const double shift = normal.dot(translation);
    segment.startPlane = float(segment.localStartPlane - shift);
    segment.endPlane = float(segment.localEndPlane + shift);
}

inline bool capsulesOverlap(const NativePhysicalSegmentElement& a, const NativePhysicalSegmentElement& b) {
    if (!intersects(a.minimum, a.maximum, b.minimum, b.maximum)) return false;
    const Vector u = a.normalizedDisplacement, v = b.normalizedDisplacement;
    const Vector first = a.firstCopy, second = b.firstCopy;
    const Vector gap = second - first;
    const double cosine = u.dot(v);
    const double determinant = 1 - cosine * cosine;
    // Parallel segments use the same fixed starting distance as the point solver.
    // Reproject on each finite segment after clamping the other one's endpoint.
    const Vector offset{float(gap.x), float(gap.y), gap.z};
    const double start = determinant == 0 ? 0.5 : offset.dot(u - v * cosine) / float(determinant);
    const auto along = [](double d, float length) { return std::clamp(d, 0.0, double(length)); };
    const Vector seed = first + u * along(start, a.length);
    const Vector q = second + v * along(float((seed - second).dot(v)), b.length);
    const Vector p = first + u * along(float((q - first).dot(u)), a.length);
    return (p - Vector{q.x, float(q.y), float(q.z)}).length() <
        double(a.radius) + b.radius;
}

} // namespace lrc::game::vehicle_math
