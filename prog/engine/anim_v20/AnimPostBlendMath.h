#pragma once

#include "../core/CameraPoseMath.h"
#include <algorithm>
#include <array>
#include <cmath>
#include <limits>

namespace dagor::animation::postblend {
using Matrix3 = std::array<float, 9>;
using IntermediateMatrix3 = std::array<double, 9>;
using Quaternion = std::array<double, 4>; // x,y,z,w
constexpr float pi = 3.1415927410125732421875f;
constexpr Matrix3 exchangeXZ{{0, 0, 1, 0, 1, 0, 1, 0, 0}};

// The two controllers exchange local X and Z, preserving the original
// translation and the length of the first column through interpolation.
// Round to float only at the intermediate matrix and residual boundaries.
inline Matrix3 multiply(const Matrix3& left, const Matrix3& right) {
    Matrix3 out{};
    for (int column = 0; column < 3; ++column)
        for (int row = 0; row < 3; ++row)
            out[column * 3 + row] =
                static_cast<float>(static_cast<double>(left[row]) * right[column * 3] +
                                   static_cast<double>(left[3 + row]) * right[column * 3 + 1] +
                                   static_cast<double>(left[6 + row]) * right[column * 3 + 2]);
    return out;
}
inline Matrix3 rotation(const float* matrix) {
    Matrix3 result;
    std::copy_n(matrix, 9, result.begin());
    return result;
}
inline std::array<double, 2> sineCosine(double angle) {
    // A missing (NaN) or zero angle leaves the basis unchanged.
    if (angle == 0 || std::isnan(angle)) return {{0, 1}};
    return {{std::sin(angle), std::cos(angle)}};
}
inline Matrix3 multiply(const IntermediateMatrix3& left, const Matrix3& right) {
    Matrix3 out{};
    for (int column = 0; column < 3; ++column)
        for (int row = 0; row < 3; ++row)
            out[column * 3 + row] =
                static_cast<float>((left[row] * right[column * 3] + left[3 + row] * right[column * 3 + 1]) +
                                   left[6 + row] * right[column * 3 + 2]);
    return out;
}
inline Matrix3 eulerOffset(const std::array<float, 3>& degrees) {
    const auto stored = [](double value) -> double { return static_cast<float>(value); };
    const auto z = sineCosine(double(degrees[2]) * pi / 180.0);
    const double sz = stored(z[0]), cz = stored(z[1]);
    const auto y = sineCosine(double(degrees[1]) * pi / 180.0);
    const double sy = stored(y[0]), negativeSy = stored(-y[0]), cy = y[1];
    // Rz(-z) * Ry(-y) * Rx(-x). Only the x angle is rounded to
    // float before taking sine and cosine. Keep cos(y) through the product.
    const Matrix3 first{{float(cy * cz), float(-cy * sz), float(sy), float(sz), float(cz), 0.0f,
                         float(negativeSy * cz), float(-negativeSy * sz), float(cy)}};
    const auto x = sineCosine(stored(double(degrees[0]) * pi / 180.0));
    const double sx = stored(x[0]), cx = stored(x[1]);
    Matrix3 result{{first[0], first[1], first[2], float(first[3] * cx - first[6] * sx),
                    float(first[4] * cx - first[7] * sx), float(-first[8] * sx),
                    float(first[6] * x[1] + first[3] * x[0]), float(first[7] * x[1] + first[4] * sx),
                    float(cx * first[8])}};
    for (auto& value : result)
        if (value == 0) value = 0.0f;
    return result;
}

inline double determinant(const Matrix3& m) {
    return ((static_cast<double>(m[0]) * m[4] * m[8] + static_cast<double>(m[1]) * m[5] * m[6] +
             static_cast<double>(m[3]) * m[7] * m[2]) -
            static_cast<double>(m[2]) * m[4] * m[6]) -
           static_cast<double>(m[1]) * m[3] * m[8] - static_cast<double>(m[5]) * m[7] * m[0];
}
enum class QuaternionInput { Desired, Current };
inline Quaternion matrixQuaternion(Matrix3 m, QuaternionInput input) {
    if (determinant(m) < 0)
        for (int row = 0; row < 3; ++row)
            m[6 + row] = -m[6 + row];
    auto magnitude = [](double value) {
        return value >= 0 ? static_cast<float>(std::sqrt(value) * .5) : 0.0f;
    };
    const float x = magnitude(((1.0 + m[0]) - m[4]) - m[8]);
    const float y = magnitude((1.0 - m[0] + m[4]) - m[8]);
    const float z = magnitude(((1.0 - m[0]) - m[4]) + m[8]);
    const float w = magnitude(1.0 + m[0] + m[4] + m[8]);
    Quaternion best{};
    float bestError = std::numeric_limits<float>::max();
    // Enumerate the 16 signs and keep strict improvements to the rounded cost.
    // Replacing this with a trace-based quaternion conversion changes ties,
    // reflected matrices and scaled/singular inputs.
    for (int sx = 0; sx < 2; ++sx)
        for (int sy = 0; sy < 2; ++sy)
            for (int sz = 0; sz < 2; ++sz) {
                const double qx = sx ? -x : x, qy = sy ? -y : y, qz = sz ? -z : z;
                for (int sw = 0; sw < 2; ++sw) {
                    const double qw = sw ? -w : w;
                    const double xy = qx * qy * 2, xz = qx * qz * 2, yz = qy * qz * 2;
                    const auto stored = [](double value) -> double { return static_cast<float>(value); };
                    const double e01 = stored(xy - m[3]) - 2 * qw * qz, e10 = stored(xy - m[1]) + 2 * qw * qz;
                    double e02, e12, e20, e21, error;
                    if (sw) {
                        e02 = (input == QuaternionInput::Desired ? stored(xz - m[6]) : stored(xz) - m[6]) +
                              stored(2 * qw * qy);
                        e12 = (input == QuaternionInput::Desired ? stored(yz - m[7]) : stored(yz) - m[7]) +
                              stored(-2 * qw * qx);
                        e20 = (xz - m[2]) + stored(-2 * qw * qy);
                        e21 = (yz - m[5]) + stored(2 * qw * qx);
                        error = ((((e01 * e01 + e02 * e02) + e10 * e10) + e12 * e12) + e20 * e20) + e21 * e21;
                    } else if (input == QuaternionInput::Desired) {
                        e02 = (xz - m[6]) + stored(2 * qw * qy);
                        e12 = (yz - m[7]) + stored(-2 * qw * qx);
                        e20 = (xz - m[2]) + stored(-2 * qw * qy);
                        e21 = (yz - m[5]) + stored(2 * qw * qx);
                        error = ((e12 * e12 + ((e01 * e01 + e02 * e02) + stored(e10 * e10))) + e20 * e20) +
                                e21 * e21;
                    } else {
                        e02 = xz + stored(2 * qw * qy - m[6]);
                        e12 = yz + stored(-2 * qw * qx - m[7]);
                        e20 = xz + stored(-2 * qw * qy - m[2]);
                        e21 = yz + stored(2 * qw * qx - m[5]);
                        error = e21 * e21 +
                                ((e12 * e12 + ((e01 * e01 + e02 * e02) + stored(e10 * e10))) + e20 * e20);
                    }
                    // The two expanded native searches spill different residual
                    // pieces to float. These stores affect which equal-cost sign wins,
                    // especially when a scaled matrix produces a zero quaternion W.
                    // Compare the full candidate against the rounded winning cost.
                    if (error < bestError) {
                        bestError = static_cast<float>(error);
                        best = {{qx, qy, qz, qw}};
                    }
                }
            }
    return best;
}
inline Quaternion blendQuaternion(const Quaternion& oldValue, Quaternion desired, float weight, bool align) {
    double dot = oldValue[0] * desired[0] + oldValue[1] * desired[1] + oldValue[2] * desired[2] +
                 oldValue[3] * desired[3];
    if (dot < 0) {
        for (auto& value : desired)
            value = -value;
        dot = -dot;
    }
    const double t = lrc::core::CameraQuaternionBlend(dot, weight);
    Quaternion result;
    for (int i = 0; i < 4; ++i)
        result[i] = oldValue[i] + (desired[i] - oldValue[i]) * t;
    const double lengthSquared =
        result[0] * result[0] + result[1] * result[1] + result[2] * result[2] + result[3] * result[3];
    double reciprocal = lrc::core::QuaternionScaleStep(lengthSquared);
    if (lengthSquared <= .91521198) {
        const double storedLength = align ? static_cast<float>(lengthSquared) : lengthSquared;
        reciprocal *= lrc::core::QuaternionScaleStep(reciprocal * reciprocal * storedLength);
        if (storedLength <= .6521197)
            reciprocal *= lrc::core::QuaternionScaleStep(reciprocal * reciprocal * storedLength);
    }
    for (auto& value : result)
        value *= reciprocal;
    return result;
}
inline Matrix3 quaternionMatrix(const Quaternion& q, double scale) {
    const double x = q[0], y = q[1], z = q[2], w = q[3], ww = w * w;
    const float storedSquare = static_cast<float>(ww); // Only the first diagonal uses the unrounded square.
    return {{static_cast<float>((x * x - .5 + ww) * 2 * scale),
             static_cast<float>((y * x + z * w) * 2 * scale), static_cast<float>((x * z - y * w) * 2 * scale),
             static_cast<float>((x * y - z * w) * 2 * scale),
             static_cast<float>((y * y - .5 + storedSquare) * 2 * scale),
             static_cast<float>((y * z + w * x) * 2 * scale), static_cast<float>((x * z + y * w) * 2 * scale),
             static_cast<float>((y * z - w * x) * 2 * scale),
             static_cast<float>((z * z - .5 + storedSquare) * 2 * scale)}};
}
inline double firstColumnLength(const Matrix3& m) {
    return std::sqrt((static_cast<double>(m[0]) * m[0] + static_cast<double>(m[1]) * m[1]) +
                     static_cast<double>(m[2]) * m[2]);
}
inline IntermediateMatrix3 rotateAboutAxis(float angle, double course) {
    const auto stored = [](double value) -> double { return static_cast<float>(value); };
    double x = 0, y = 0, z = 1;
    if (course != 0 && !std::isnan(course)) {
        x = static_cast<float>(-std::sin(course));
        z = static_cast<float>(std::cos(course));
    }
    const double length = std::sqrt((x * x + y * y) + z * z);
    if (length == 0 || std::isnan(length)) return {{1, 0, 0, 0, 1, 0, 0, 0, 1}};
    x /= length;
    y /= length;
    z /= length;
    const float s = static_cast<float>(std::sin(static_cast<double>(angle))),
                c = static_cast<float>(std::cos(static_cast<double>(angle)));
    const double oneMinus = 1.0 - c;
    // Keep column zero, row one at higher precision through multiplication.
    const double yy = stored(y * y), zz = stored(z * z), yz = stored(z * y), xs = stored(x * s);
    return {{stored(x * x * oneMinus + c), s * z + y * x * oneMinus, stored(x * z * oneMinus - y * s),
             stored(y * x * oneMinus - s * z), stored(yy * oneMinus + c), stored(yz * oneMinus + xs),
             stored(y * s + x * z * oneMinus), stored(yz * oneMinus - xs), stored(c + oneMinus * zz)}};
}

inline void applyAlignment(float* destination, const float* source, const float* offset, const float* local,
                           float weight) {
    const auto basis = multiply(rotation(source), rotation(offset));
    Matrix3 result;
    // The local composition accumulates columns in reverse order.
    for (int column = 0; column < 3; ++column) {
        const float* axis = local + column * 3;
        for (int row = 0; row < 3; ++row)
            result[column * 3 + row] = float(double(basis[row + 6]) * axis[2] +
                                             double(basis[row + 3]) * axis[1] + double(basis[row]) * axis[0]);
    }
    if (weight < .999f) {
        const auto current =
            matrixQuaternion(multiply(rotation(destination), exchangeXZ), QuaternionInput::Current);
        const auto desired = matrixQuaternion(result, QuaternionInput::Desired);
        result = quaternionMatrix(blendQuaternion(current, desired, weight, true), firstColumnLength(result));
    }
    result = multiply(result, exchangeXZ);
    std::copy(result.begin(), result.end(), destination);
}

inline void applyRotation(float* destination, const IntermediateMatrix3& turn, float weight) {
    auto result = multiply(turn, rotation(destination));
    if (weight < .999f) {
        const auto current =
            matrixQuaternion(multiply(rotation(destination), exchangeXZ), QuaternionInput::Current);
        const auto desired = matrixQuaternion(multiply(result, exchangeXZ), QuaternionInput::Desired);
        result = multiply(
            quaternionMatrix(blendQuaternion(current, desired, weight, false), firstColumnLength(result)),
            exchangeXZ);
    }
    std::copy(result.begin(), result.end(), destination);
}

} // namespace dagor::animation::postblend
