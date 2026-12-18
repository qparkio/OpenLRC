#include "foundation.h"
#include <cmath>
#include <cstring>
#include <algorithm>

namespace lrc::foundation {
namespace {
// Evaluate in wider precision as in the x87 implementation. Explicit float
// stores below are significant and follow the native FSTP boundaries. MSVC's
// double has 53 bits rather than x87's 64: the native oracle quantifies this
// portability boundary, rather than asserting bit parity for all inputs.
double Minor(const Matrix4x4& matrix, int excludedRow, int excludedColumn) {
    float values[9];
    int next = 0;
    for (int row = 0; row != 4; ++row) {
        if (row == excludedRow) continue;
        for (int column = 0; column != 4; ++column)
            if (column != excludedColumn) values[next++] = matrix.m[row][column];
    }
    return Determinant3x3(values);
}
}

double Determinant3x3(const float* m) {
    const double a = m[0], b = m[1], c = m[2];
    const double d = m[3], e = m[4], f = m[5];
    const double g = m[6], h = m[7], i = m[8];
    return ((e * i - f * h) * a - (i * b - h * c) * d)
        + (f * b - e * c) * g;
}
Matrix4x4 Adjugate4x4(const Matrix4x4& matrix) {
    Matrix4x4 result{};
    for (int row = 0; row != 4; ++row) {
        for (int column = 0; column != 4; ++column) {
            const double minor = Minor(matrix, row, column);
            result.m[column][row] = static_cast<float>((row + column) & 1 ? -minor : minor);
        }
    }
    return result;
}
double Determinant4x4(const Matrix4x4& matrix) {
    const float minor0 = static_cast<float>(Minor(matrix, 0, 0));
    const float minor1 = static_cast<float>(Minor(matrix, 0, 1));
    const float minor2 = static_cast<float>(Minor(matrix, 0, 2));
    const double minor3 = Minor(matrix, 0, 3);
    return ((static_cast<double>(matrix.m[0][0]) * minor0
        - static_cast<double>(matrix.m[0][1]) * minor1)
        + static_cast<double>(matrix.m[0][2]) * minor2)
        - static_cast<double>(matrix.m[0][3]) * minor3;
}
Matrix4x4 Inverse4x4(const Matrix4x4& matrix) {
    Matrix4x4 result = Adjugate4x4(matrix);
    const float determinant = static_cast<float>(Determinant4x4(matrix));
    // Native abs(det) < -7.0 condition can never be true for ordered numbers.
    for (auto& row : result.m)
        for (float& value : row) value = static_cast<float>(static_cast<double>(value) / determinant);
    return result;
}
Matrix4x4 PlaneReflection4x4(const Plane& plane) {
    const double normal[] = {plane.x, plane.y, plane.z};
    Matrix4x4 result{};
    for (int row = 0; row != 3; ++row) {
        for (int column = 0; column != 3; ++column) {
            result.m[row][column] = static_cast<float>(normal[column] * -2.0 * normal[row]
                + (row == column ? 1.0 : 0.0));
        }
        result.m[3][row] = static_cast<float>(normal[row] * -2.0 * plane.d);
    }
    result.m[3][3] = 1.0f;
    return result;
}

bool FrustumIntersectsBox(const Box3& box, const BoxAxes& axes, const PerspectiveFrustum& frustum) {
    // The long native routine is a separating-axis test. Work in camera space
    // exactly as its dot products at 00679D19 and 00679DB0 do. The box midpoint
    // is already in world space: applying box rotation to it would be wrong.
    struct Triple { double x, y, z; };
    const auto dot = [](const Triple& a, const Triple& b) {
        return (a.x * b.x + a.y * b.y) + a.z * b.z;
    };
    const auto cross = [](const Triple& a, const Triple& b) {
        return Triple{a.y*b.z - a.z*b.y, a.z*b.x - a.x*b.z, a.x*b.y - a.y*b.x};
    };
    const auto from = [](const Vector3& value) { return Triple{value.x,value.y,value.z}; };
    const Triple centerWorld{
        (static_cast<double>(box.minimum.x) + box.maximum.x) * 0.5 - frustum.origin.x,
        (static_cast<double>(box.minimum.y) + box.maximum.y) * 0.5 - frustum.origin.y,
        (static_cast<double>(box.minimum.z) + box.maximum.z) * 0.5 - frustum.origin.z};
    const double extents[] = {
        static_cast<float>((static_cast<double>(box.maximum.x) - box.minimum.x) * 0.5),
        static_cast<float>((static_cast<double>(box.maximum.y) - box.minimum.y) * 0.5),
        static_cast<float>((static_cast<double>(box.maximum.z) - box.minimum.z) * 0.5)};
    const Triple cameraAxes[] = {from(frustum.axis[0]), from(frustum.axis[1]), from(frustum.axis[2])};
    const Triple center{static_cast<float>(dot(centerWorld, cameraAxes[0])),
        static_cast<float>(dot(centerWorld, cameraAxes[1])),
        static_cast<float>(dot(centerWorld, cameraAxes[2]))};
    const double nearDistance = frustum.nearDistance, farDistance = frustum.farDistance;
    const double width = frustum.halfWidth, height = frustum.halfHeight;
    if (nearDistance < center.z && center.z < farDistance &&
        std::abs(center.x) <= width * center.z / nearDistance &&
        std::abs(center.y) <= height * center.z / nearDistance) return true;

    Triple boxAxes[3];
    for (int i = 0; i < 3; ++i) {
        const auto world = from(axes.axis[i]);
        boxAxes[i] = {static_cast<float>(dot(world, cameraAxes[0])),
            static_cast<float>(dot(world, cameraAxes[1])), static_cast<float>(dot(world, cameraAxes[2]))};
    }
    const float farRatio = static_cast<float>(farDistance / nearDistance);
    const auto separated = [&](const Triple& axis) {
        const double sideProjection = std::abs(axis.x) * width + std::abs(axis.y) * height;
        double low = nearDistance * axis.z - sideProjection;
        double high = nearDistance * axis.z + sideProjection;
        if (low < 0) low *= farRatio;
        if (high > 0) high *= farRatio;
        const double centerProjection = dot(axis, center);
        const double radius = (std::abs(dot(axis, boxAxes[0])) * extents[0]
            + std::abs(dot(axis, boxAxes[1])) * extents[1])
            + std::abs(dot(axis, boxAxes[2])) * extents[2];
        return centerProjection + radius < low || high < centerProjection - radius;
    };
    // Five frustum face normals (near/far share one), three box face normals.
    const Triple frustumNormals[] = {{0,0,1}, {nearDistance,0,-width},
        {-nearDistance,0,-width}, {0,nearDistance,-height}, {0,-nearDistance,-height}};
    for (const auto& normal : frustumNormals) if (separated(normal)) return false;
    for (const auto& normal : boxAxes) if (separated(normal)) return false;
    // Six distinct frustum edge directions, crossed with all three box edges.
    const Triple edges[] = {{1,0,0}, {0,1,0}, {width,height,nearDistance},
        {width,-height,nearDistance}, {-width,height,nearDistance}, {-width,-height,nearDistance}};
    for (const auto& edge : edges)
        for (const auto& boxAxis : boxAxes)
            if (separated(cross(boxAxis, edge))) return false;
    return true;
}

namespace {
float FloatFromBits(std::uint32_t bits) {
    float result;
    std::memcpy(&result, &bits, sizeof result);
    return result;
}
std::uint32_t FloatBits(float value) {
    std::uint32_t result;
    std::memcpy(&result, &value, sizeof result);
    return result;
}
}

MathTables::MathTables(std::uint32_t seed) {
    // 0067AE9C..0067AF8B: native canonical affine and four-dimensional matrices.
    identityAffine_[0] = identityAffine_[4] = identityAffine_[8] = 1.0f;
    for (int axis = 0; axis < 4; ++axis) identity4_.m[axis][axis] = 1.0f;
    // 0067AF94..0067B030 initializes two adjacent 32768-word ranges.
    // The exponent low bit selects the range in ApproximateSqrt.
    for (std::uint32_t index = 0; index < 32768; ++index) {
        const float fromTwo = FloatFromBits(0x40000000u | (index << 8));
        const float fromOne = FloatFromBits(0x3f800000u | (index << 8));
        sqrtMantissas_[index] = FloatBits(static_cast<float>(std::sqrt(static_cast<double>(fromTwo)))) & 0x7fffff;
        sqrtMantissas_[index + 32768] = FloatBits(static_cast<float>(std::sqrt(static_cast<double>(fromOne)))) & 0x7fffff;
    }
    Reseed(seed);
}
static float ApproximateSqrt(float value, const MathTables::Mantissas& roots) {
    const auto bits = FloatBits(value);
    if (bits == 0) return 0.0f;
    const auto exponent = (((bits + 0xc0800000u) >> 1) + 0x3f800000u) & 0x7f800000u;
    return FloatFromBits(exponent | roots[(bits >> 8) & 0xffff]);
}
void MathTables::Reseed(std::uint32_t seed) {
    BuildNoise(seed, sqrtMantissas_, permutation_, gradients_);
}
void MathTables::BuildNoise(std::uint32_t seed, const Mantissas& roots,
                            PermutationTable& permutation, GradientTable& gradients) {
    auto next = [&seed]() {
        seed = seed * 0x41c64e6du + 0x3039u;
        return seed;
    };
    for (auto& gradient : gradients) {
        double x, y, z, squared;
        do {
            x = (static_cast<std::int32_t>((next() >> 16) & 0x7fff) * 2 - 0x8000) / 32768.0;
            y = (static_cast<std::int32_t>((next() >> 16) & 0x7fff) * 2 - 0x8000) / 32768.0;
            z = (static_cast<std::int32_t>((next() >> 16) & 0x7fff) * 2 - 0x8000) / 32768.0;
            squared = (x * x + y * y) + z * z;
        } while (squared < static_cast<double>(0.1f));
        const float length = ApproximateSqrt(static_cast<float>(squared), roots);
        gradient[0] = static_cast<float>(x / length);
        gradient[1] = static_cast<float>(y / length);
    }
    for (std::uint32_t i = 0; i < 512; ++i) permutation[i] = i;
    for (int pass = 0; pass < 7; ++pass) {
        for (std::uint32_t i = 0; i < 512; ++i) {
            const auto other = (next() >> 16) & 0x1ff;
            std::swap(permutation[i], permutation[other]);
        }
    }
    std::copy_n(permutation.begin(), 512, permutation.begin() + 512);
}
double MathTables::Sample1D(float x) const {
    // Valid native input domain is finite x with floor representable in int32.
    // x87 changes rounding mode to downward for FRNDINT, then restores it.
    const double cell = std::floor(static_cast<double>(x));
    const auto index = static_cast<std::uint32_t>(static_cast<std::int32_t>(cell)) & 0x1ff;
    const double fraction = static_cast<double>(x) - cell;
    const double left = gradients_[permutation_[index]][0] * fraction;
    const double right = gradients_[permutation_[index + 1]][0] * (fraction - 1.0);
    const double blend = (3.0 - (fraction + fraction)) * fraction * fraction;
    return left + (right - left) * blend;
}

} // namespace lrc::foundation
