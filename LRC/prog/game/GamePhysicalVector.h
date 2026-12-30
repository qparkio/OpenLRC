#pragma once

#include "ScoreGameplayNative.h"
#include "memory/MathSquareRoot.h"
#include <cmath>

namespace lrc::game::vehicle_math {

// Keep intermediate values in the precision used by the physics step.
// store() marks a write to a single-precision point in the native buffers.
struct Vector {
    double x, y, z;

    constexpr Vector() : x(0), y(0), z(0) {}
    constexpr Vector(double x, double y, double z) : x(x), y(y), z(z) {}
    constexpr Vector(const NativeScoreVector& v) : Vector(v.x, v.y, v.z) {}

    NativeScoreVector store() const { return {float(x), float(y), float(z)}; }
    Vector operator+(Vector b) const { return {x + b.x, y + b.y, z + b.z}; }
    Vector operator-(Vector b) const { return {x - b.x, y - b.y, z - b.z}; }
    Vector operator-() const { return {-x, -y, -z}; }
    Vector operator*(double k) const { return {x * k, y * k, z * k}; }
    Vector operator/(double k) const { return {x / k, y / k, z / k}; }
    double dot(Vector b) const { return x * b.x + y * b.y + z * b.z; }
    Vector cross(Vector b) const {
        return {y * b.z - z * b.y, z * b.x - x * b.z, x * b.y - y * b.x};
    }
    double squared() const { return dot(*this); }
    double length() const { return math::SquareRoot(squared()); }
    Vector unit() const {
        const double size = length();
        return size == 0 ? Vector{} : *this / size;
    }
};

inline Vector axis(const NativeScoreTransform& matrix, int index) {
    const auto* v = matrix.columns + 3 * index;
    return {v[0], v[1], v[2]};
}

inline Vector rotate(const NativeScoreTransform& matrix, Vector v) {
    return axis(matrix, 0) * v.x + axis(matrix, 1) * v.y + axis(matrix, 2) * v.z;
}

} // namespace lrc::game::vehicle_math
