#pragma once
#include "../include/anim_v20/AnimPose.h"
#include "../core/CameraPoseMath.h"
#include <cmath>
#include <stdexcept>

namespace dagor::animation::keys {
namespace core = lrc::core;
using Quaternion = std::array<double, 4>;

struct KeyInterval {
    std::size_t index;
    double fraction;
};

inline KeyInterval findKey(const std::int32_t* ticks, std::size_t count, int tick) {
    if (!count) throw std::invalid_argument("Animation track has no keys");
    if (count == 1) return {0, 0};
    if (!ticks) throw std::invalid_argument("Animation track has no key times");
    std::size_t left = 0, right = count - 1;
    if (tick <= ticks[left]) return {0, 0};
    if (tick >= ticks[right]) return {right, 0};
    while (right - left > 1) {
        const auto middle = left + (right - left) / 2;
        if (tick == ticks[middle]) return {middle, 0};
        if (tick > ticks[middle])
            left = middle;
        else
            right = middle;
    }
    return {left, (double(tick) - ticks[left]) / (double(ticks[right]) - ticks[left])};
}

// Origin velocities retain the polynomial result through speed and weight.
// Pose channels store the three components before blending multiple leaves.
inline std::array<double, 3> cubicVector(const float* data, double t) {
    if (t == 0) return {data[0], data[1], data[2]};
    auto value = [&](int axis) {
        return ((data[9 + axis] * t + data[6 + axis]) * t + data[3 + axis]) * t + data[axis];
    };
    return {value(0), value(1), value(2)};
}

inline Quaternion quaternion(const float* q) {
    return {q[0], q[1], q[2], q[3]};
}

inline double quaternionDot(const Quaternion& a, const Quaternion& b) {
    return a[0] * b[0] + a[1] * b[1] + a[2] * b[2] + a[3] * b[3];
}

// The A2D key reader stores the cubic weights and the first two
// normalizations as floats. Layer blending keeps its intermediate precision.
inline double keyWeight(double dot, double t, bool roundProduct) {
    double product = core::QuaternionDotCoefficient * std::abs(float(dot));
    if (roundProduct) product = float(product);
    return core::QuaternionCurveWeight(product, t);
}

inline double keyScale(double length) {
    float scale = float(core::QuaternionScaleStep(length));
    auto refine = [&] {
        scale = float(scale * core::QuaternionScaleStep(double(scale) * scale * float(length)));
    };
    if (!(length > .91521198)) {
        refine();
        if (!(float(length) > .6521197)) refine();
    }
    return scale;
}

enum class RotationBlend { Layers, Endpoints, Tangents, Curve };

inline Quaternion blendRotation(Quaternion a, Quaternion b, double t, RotationBlend mode) {
    const auto dot = quaternionDot(a, b);
    if (!(dot >= 0))
        for (auto& component : b)
            component = -component;
    const bool key = mode == RotationBlend::Endpoints || mode == RotationBlend::Tangents;
    double weight = mode == RotationBlend::Layers ? core::CameraQuaternionBlend(std::abs(dot), t)
                                                  : keyWeight(dot, t, mode != RotationBlend::Endpoints);
    if (key) weight = float(weight);
    for (int i = 0; i < 4; ++i)
        a[i] += (b[i] - a[i]) * weight;
    const double length = quaternionDot(a, a);
    const double scale = key ? keyScale(length) : core::CameraQuaternionScale(length);
    for (int i = 0; i < 4; ++i) {
        if (mode == RotationBlend::Tangents && i < 3)
            a[i] = float(float(a[i]) * scale);
        else
            a[i] *= scale;
    }
    return a;
}

inline AnimationQuaternion rotation(const float* data, const float* next, double fraction) {
    auto q = quaternion(data + 4);
    if (fraction != 0) {
        const float t = float(fraction);
        const auto end = quaternion(next + 4);
        const auto line = blendRotation(q, end, t, RotationBlend::Endpoints);
        const auto tangent =
            blendRotation(quaternion(data + 8), quaternion(data + 12), t, RotationBlend::Tangents);
        q = blendRotation(line, tangent, 2 * (1.0 - t) * t, RotationBlend::Curve);
    }
    return {float(q[0]), float(q[1]), float(q[2]), float(q[3])};
}

inline void combineVectors(AnimationVectorAccumulator& record) {
    if (record.count < 2) return;
    for (int axis = 0; axis < 3; ++axis) {
        double sum = double(record.values[0][axis]) * record.weights[0] / record.totalWeight;
        for (int i = 1; i < record.count; ++i)
            sum += double(record.values[i][axis]) * record.weights[i] / record.totalWeight;
        record.values[0][axis] = float(sum);
    }
}

inline void combineRotations(AnimationQuaternionAccumulator& record) {
    if (record.count < 2) return;
    auto result = quaternion(record.values[0].data());
    float accumulated = record.weights[0];
    for (int i = 1; i < record.count; ++i) {
        const float weight = record.weights[i];
        const double total = double(accumulated) + weight;
        double fraction = weight / total;
        if (i > 1) fraction = float(fraction);
        result = blendRotation(result, quaternion(record.values[i].data()), fraction, RotationBlend::Layers);
        accumulated = float(total);
    }
    for (int i = 0; i < 4; ++i)
        record.values[0][i] = float(result[i]);
}

inline NodeTransform transform(const AnimationVector& position, const AnimationVector& scale,
                               const AnimationQuaternion& q) {
    const double x = q[0], y = q[1], z = q[2], w = q[3];
    return {{float(2 * (x * x - .5 + w * w) * scale[0]), float(2 * (x * y + z * w) * scale[0]),
             float(2 * (x * z - y * w) * scale[0]), float(2 * (x * y - z * w) * scale[1]),
             float(2 * (y * y - .5 + w * w) * scale[1]), float(2 * (y * z + x * w) * scale[1]),
             float(2 * (x * z + y * w) * scale[2]), float(2 * (y * z - x * w) * scale[2]),
             float(2 * (z * z - .5 + w * w) * scale[2]), position[0], position[1], position[2]}};
}

} // namespace dagor::animation::keys
