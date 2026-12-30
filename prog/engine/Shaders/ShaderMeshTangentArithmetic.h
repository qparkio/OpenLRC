#pragma once
#include "ShaderMeshTangentBasis.h"
#include "../memory/MathExtended.h"
#include "../memory/MathScalarBits.h"
#include "../memory/MathSquareRoot.h"
#include <float.h>

namespace dagor_native::shaders::tangent_detail {
using Extended = lrc::math::wide::Number;
using lrc::math::wide::Root;

// The input positions and texture coordinates are floats. Their products,
// cross products and squared lengths fit the exponent range of a double.
// Use the wider significand only when the caller has actually requested it.
inline bool extendedPrecision() { return (_controlfp(0, 0) & _MCW_PC) == _PC_64; }

inline double Root(double x) { return lrc::math::SquareRoot(x); }
inline float Store(double x) { return float(x); }
inline float Store(Extended value) {
    return lrc::math::scalar::from32(lrc::math::wide::Store32(value));
}

inline bool ZeroOrUnordered(double x) { return !(x < 0 || x > 0); }
inline bool ZeroOrUnordered(Extended value) {
    return !value.significand || value.unordered();
}

inline bool NegativeOrUnordered(double x) { return !(x >= 0); }
inline bool NegativeOrUnordered(Extended value) {
    return (value.negative() && value.significand) || value.unordered();
}

template<class Real>
struct Vector {
    Real x, y, z;

    ShaderMeshPoint3 store() const { return {Store(x), Store(y), Store(z)}; }

    Vector normalized() const {
        const auto length = Root(x * x + y * y + z * z);
        if (ZeroOrUnordered(length)) return {0, 0, 0};
        return {x / length, y / length, z / length};
    }
};
} // namespace dagor_native::shaders::tangent_detail
