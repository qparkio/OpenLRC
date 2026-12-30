#include "MathExtended.h"
#include "MathScalarBits.h"
#include "MathExponentialLogarithm.h"
#include "MathExponentialLogarithmTables.h"
#include <emmintrin.h>

namespace lrc::math {
using namespace exp_log_tables;

using wide::From32;
using wide::From64;
using wide::Store32;

static __m128 FloatVector(FloatBits value)
{
    return _mm_castsi128_ps(_mm_cvtsi32_si128(static_cast<int>(value)));
}

static __m128d DoubleVector(std::uint64_t value)
{
    return _mm_castsi128_pd(_mm_set_epi32(0, 0,
        static_cast<int>(value >> 32), static_cast<int>(value)));
}

static FloatBits FloatWord(__m128 value)
{
    return static_cast<FloatBits>(_mm_cvtsi128_si32(_mm_castps_si128(value)));
}

static std::uint64_t DoubleWord(__m128d value)
{
    std::uint64_t result;
    _mm_storel_epi64(reinterpret_cast<__m128i*>(&result), _mm_castpd_si128(value));
    return result;
}

static FloatBits ProjectFloat(__m128d value)
{
    return FloatWord(_mm_cvtpd_ps(value));
}

static FloatBits LoadFloat(FloatBits value)
{
    return scalar::bits32(scalar::load(scalar::from32(value)));
}

static FloatBits FloatError(FloatMathErrorProvider& provider, unsigned code,
    FloatBits& value, FloatBits result)
{
    FloatMathErrorRequest request{code, &value, &value, &result};
    provider.handle(provider.context, request);
    return LoadFloat(result);
}

static FloatBits AddOneScalar(FloatBits value)
{
    return scalar::bits32(scalar::from32(ExpOne) + scalar::from32(value));
}

static FloatBits QuietFloatScalar(FloatBits value)
{
    return scalar::bits32(scalar::from32(value) * scalar::from32(ExpOne));
}

// Quantize the range to binary32 before evaluating the polynomial in extended precision.
static wide::Number ReduceExpFloat(FloatBits value, unsigned& quantum)
{
    const auto input = From32(value);
    quantum = Store32(input * From64(ExpReductionScale) + From64(ExpMagicBias));
    const auto step = From32(quantum) - From32(ExpMagicBiasFloat);
    const auto residual = step * From64(ExpNegativeReductionStep) + input;
    const auto squared = residual * residual;
    const auto even = (From64(ExpEvenQuartic) * squared + From64(ExpEvenQuadratic)) * squared;
    const auto odd = (From64(ExpOddCubic) * squared + From64(ExpOddLinear)) * residual;
    return even + odd;
}

static FloatBits ScaleExpFloat(const wide::Number& polynomial,
    std::uint64_t table, unsigned encodedScale, bool wideScale)
{
    const auto factor = From64(table);
    const auto scale = wideScale ? From64(std::uint64_t(encodedScale) << 32) : From32(encodedScale);
    return Store32((polynomial * factor + factor) * scale);
}

FloatBits ExpFloatBaseline(FloatBits value, FloatMathErrorProvider& provider)
{
    const unsigned magnitude = value & 0x7FFFFFFFu;
    if (magnitude < 0x31800000u) {
        return AddOneScalar(value);
    }
    const bool wideScale = magnitude >= 0x42AD496Bu;
    const unsigned bound = (value >> 31) ? ExpUnderflowBound : ExpOverflowBound;
    if (wideScale && magnitude > bound) {
        if (magnitude > 0x7F800000u) {
            return QuietFloatScalar(value);
        }
        if (magnitude == 0x7F800000u) {
            return LoadFloat(value >> 31 ? 0 : 0x7F800000u);
        }
        return FloatError(provider, value >> 31 ? 0x11 : 0x10,
            value, value >> 31 ? 0 : 0x7F800000u);
    }
    unsigned quantum;
    const auto polynomial = ReduceExpFloat(value, quantum);
    const int integral = static_cast<int>(quantum << 10) >> 10;
    const int centered = static_cast<int>(static_cast<unsigned>(integral) << 26) >> 26;
    const int exponent = (integral - centered) >> 6;
    const unsigned scale = static_cast<unsigned>(exponent + (wideScale ? 1023 : 127))
        << (wideScale ? 20 : 23);
    const FloatBits result = ScaleExpFloat(polynomial, ExpCentered[centered + 32], scale, wideScale);
    if (wideScale && static_cast<int>(result) < 0x00800000) {
        return FloatError(provider, 0x11, value, result);
    }
    return result;
}

FloatBits ExpFloatSimd(FloatBits value, FloatMathErrorProvider& provider)
{
    // CVTPS2PD occurs before all original branches and can raise SIMD flags.
    volatile std::uint64_t converted = DoubleWord(_mm_cvtps_pd(FloatVector(value)));
    const unsigned magnitude = value & 0x7FFFFFFFu;
    if (magnitude - 0x31800000u >= 0x12000000u) {
        if (magnitude <= 0x31800000u) {
            return LoadFloat(0x3F800000u);
        }
        if (magnitude >= 0x7F800000u) {
            if (magnitude == 0x7F800000u) {
                return LoadFloat(value >> 31 ? 0 : 0x7F800000u);
            }
            return LoadFloat(FloatWord(_mm_add_ss(FloatVector(value), FloatVector(value))));
        }
        const FloatBits extreme = value >> 31 ? 0x00800000u : 0x7F7FFFFFu;
        const FloatBits result = FloatWord(_mm_mul_ss(FloatVector(extreme), FloatVector(extreme)));
        return FloatError(provider, value >> 31 ? 0x11 : 0x10, value, result);
    }
    const int quantum = _mm_cvtss_si32(_mm_mul_ss(FloatVector(value), FloatVector(0x46B8AA3Bu)));
    const unsigned fine = static_cast<unsigned>(quantum) & 15;
    const unsigned middle = static_cast<unsigned>(quantum >> 4) & 31;
    const unsigned coarse = static_cast<unsigned>(quantum >> 9) & 31;
    const auto reduced = _mm_sub_sd(_mm_mul_sd(DoubleVector(converted), DoubleVector(ExpFineReciprocalStep)),
        _mm_cvtsi32_sd(_mm_setzero_pd(), quantum));
    const auto correction = _mm_mul_sd(_mm_mul_sd(DoubleVector(ExpFineStep), DoubleVector(ExpFine[fine])), reduced);
    const auto product = _mm_mul_sd(DoubleVector(ExpMiddle[middle]), DoubleVector(ExpCoarse[coarse]));
    const std::uint64_t scaledWord = DoubleWord(product)
        + (std::uint64_t(static_cast<unsigned>(quantum >> 14)) << 52);
    const auto sum = _mm_add_sd(DoubleVector(ExpFine[fine]), correction);
    const FloatBits result = ProjectFloat(_mm_mul_sd(sum, DoubleVector(scaledWord)));
    if (magnitude > 0x42AEAC4Fu && value >= 0x42B17218u) {
        return FloatError(provider, value >> 31 ? 0x11 : 0x10, value, result);
    }
    return LoadFloat(result);
}

static FloatBits LogNearOneScalar(FloatBits value)
{
    const auto x = From32(value) + From32(LogMinusOneFloat);
    const auto squared = x * x;
    const auto even = (From64(LogNearSextic) * squared + From64(LogNearQuartic)) * squared;
    const auto odd = (From64(LogNearQuintic) * squared + From64(LogNearCubic)) * x;
    return Store32(x + squared * (even + odd + From64(LogNearQuadratic)));
}

static FloatBits LogGeneralScalar(FloatBits mantissa, int exponent, unsigned index)
{
    const auto base = wide::Integer(exponent) * From64(LogX87LnTwo) + From64(LogX87Values[index]);
    const auto x = From32(mantissa) * From32(LogX87Reciprocals[index]) + From64(LogMinusOneDouble);
    const auto correction = (From64(LogGeneralCubic) * x + From64(LogGeneralQuadratic)) * x * x;
    return Store32((x + correction) + base);
}

static FloatBits LogInvalidScalar(bool zero)
{
    const float divisor = scalar::load(scalar::from32(LogZero));
    return scalar::bits32(zero ? scalar::from32(LogMinusOneFloat) / divisor
                               : divisor * scalar::from32(LogInfinity));
}

FloatBits LogFloatBaseline(FloatBits value, FloatMathErrorProvider& provider)
{
    if (value >= 0x7F800000u) {
        const unsigned magnitude = value & 0x7FFFFFFFu;
        if (magnitude > 0x7F800000u) {
            return QuietFloatScalar(value);
        }
        if ((value >> 31) == 0) {
            return LoadFloat(value);
        }
        return FloatError(provider, magnitude == 0 ? 4 : 5, value, LogInvalidScalar(magnitude == 0));
    }
    if (value - 0x3F7C0000u < 0x80000u) {
        return value == 0x3F800000u ? LoadFloat(LogZero) : LogNearOneScalar(value);
    }
    int exponent = static_cast<int>(value >> 23) - 127;
    FloatBits mantissa = value & 0x7FFFFFu;
    if (value < 0x00800000u) {
        if (value == 0) {
            return FloatError(provider, 4, value, LogInvalidScalar(true));
        }
        const FloatBits scaled = scalar::bits32(scalar::from32(value) * scalar::from32(LogX87Normalization));
        value = scaled;
        mantissa = scaled;
        exponent = static_cast<int>(scaled >> 23) - 152;
    }
    mantissa |= 0x3F800000u;
    return LogGeneralScalar(mantissa, exponent, (value >> 15) & 255);
}

FloatBits LogFloatSimd(FloatBits value, FloatMathErrorProvider& provider)
{
    unsigned upper = value >> 16;
    std::uint64_t mantissa = (std::uint64_t(value) << 29) & LogMantissaMask;
    unsigned exponentBias = 0x3F3F;
    if (((upper - 0x80u) | (0x7F7Fu - upper)) >= 0x8000u) {
        const unsigned magnitude = value & 0x7FFFFFFFu;
        if ((value >> 31) || value == 0 || value >= 0x7F800000u) {
            if (magnitude > 0x7F800000u || value == 0x7F800000u) {
                return LoadFloat(FloatWord(_mm_add_ss(FloatVector(value), FloatVector(value))));
            }
            if (magnitude == 0) {
                volatile FloatBits divide = FloatWord(_mm_div_ss(FloatVector(LogOneFloat), FloatVector(value)));
                (void)divide;
                return FloatError(provider, 4, value, LogNegativeInfinity);
            }
            const FloatBits invalid = FloatWord(_mm_add_ss(FloatVector(value), FloatVector(LogSignalingNaN)));
            return FloatError(provider, 5, value, invalid);
        }
        const auto scaled = _mm_mul_ss(FloatVector(value), FloatVector(LogSimdNormalization));
        upper = FloatWord(scaled) >> 16;
        mantissa = DoubleWord(_mm_cvtps_pd(scaled)) & LogMantissaMask;
        exponentBias = 0x5F3F;
    }
    mantissa |= LogOneDouble;
    const unsigned index = (((upper & 127) + 1) & 0xFE) >> 1;
    const int exponent = static_cast<int>(upper - exponentBias) >> 7;
    const auto reduced = _mm_sub_sd(_mm_mul_sd(DoubleVector(mantissa), DoubleVector(LogSimdReciprocals[index])),
        DoubleVector(LogOneDouble));
    const auto squared = _mm_mul_sd(reduced, reduced);
    const auto cubicCoefficient = _mm_add_sd(_mm_mul_sd(DoubleVector(LogSimdQuartic), reduced), DoubleVector(LogSimdCubic));
    const auto cubic = _mm_mul_sd(_mm_mul_sd(reduced, squared), cubicCoefficient);
    const auto quadratic = _mm_add_sd(_mm_mul_sd(DoubleVector(LogSimdQuadratic), squared), reduced);
    const auto exponentLog = _mm_mul_sd(_mm_cvtsi32_sd(_mm_setzero_pd(), exponent), DoubleVector(LogLnTwo));
    const auto tableLog = _mm_add_sd(DoubleVector(LogSimdValues[index]), exponentLog);
    return LoadFloat(ProjectFloat(_mm_add_sd(tableLog, _mm_add_sd(quadratic, cubic))));
}

} // namespace lrc::math
