#include "MathPowerDouble.h"
#include <cmath>
#include <cfenv>
#include <cstring>
#include <limits>
#include <stdexcept>
#include <string>
#include <type_traits>

namespace lrc::math {
namespace {
template<class To, class From>
To wordCast(From value) {
    static_assert(sizeof(To) == sizeof(From));
    To result;
    std::memcpy(&result, &value, sizeof(result));
    return result;
}

// The two backends deliver different status codes even for some powers with
// a finite answer. Preserve the supplied result and let the owner override it.
enum PowerStatus : unsigned {
    success = 0, overflow = 24, underflow, zeroToZero,
    zeroToNegative, negativeToFraction, nanToZero
};

// The baseline reports only inexact subnormals. Repeat that rare calculation
// with isolated flags so a previous operation cannot trigger the callback.
template<class T>
bool inexactSubnormal(T base, T exponent) {
    if constexpr (std::is_same_v<T, float>) {
        // Only the integer-power shortcut checked rounding to binary32.
        const float degree = std::abs(exponent);
        if (degree < 2 || degree >= 0x1p24f || std::trunc(degree) != degree) return false;
        constexpr unsigned trailingBits[] = {1,8,12,15,17,18,19,20,20,21,21,21,22,22,22,22};
        const unsigned shift = degree < 18 ? trailingBits[unsigned(degree) - 2] : 23;
        if (wordCast<std::uint32_t>(base) & ((1u << shift) - 1)) return false;
    }
    if constexpr (std::is_same_v<T, double>) {
        // Powers of two are exact iff their resulting binary exponent is integral.
        int scale;
        if (std::frexp(std::abs(base), &scale) == 0.5) {
            const double power = (scale - 1) * exponent;
            return power != std::trunc(power);
        }
    }
    std::fenv_t saved;
    std::feholdexcept(&saved);
    volatile T input = base;
    volatile T rounded = std::pow(input, exponent);
    (void)rounded;
    const bool lostPrecision = std::fetestexcept(FE_UNDERFLOW) != 0;
    std::fesetenv(&saved);
    return lostPrecision;
}

template<class T>
PowerStatus powerStatus(T base, T exponent, T answer, bool simd) {
    if (exponent == 0) {
        if (simd && std::isnan(base)) return nanToZero;
        if (simd && base == 0 && (sizeof(T) == 8 || !std::signbit(base))) return zeroToZero;
        return success;
    }
    if (base == 0 && exponent < 0 && (!simd || std::isfinite(exponent))) return zeroToNegative;
    if (base == 0 || !std::isfinite(base) || !std::isfinite(exponent)) return success;
    if (std::isnan(answer)) return negativeToFraction;
    if (std::isinf(answer)) {
        // The baseline reciprocal shortcut has no error callback.
        if (!simd && exponent == -1) return success;
        return overflow;
    }
    if (answer == 0) return underflow;
    if (simd) {
        if constexpr (std::is_same_v<T, float>) {
            if (std::abs(answer) < 0x1p-129f) return underflow;
        } else if (std::abs(answer) < (std::numeric_limits<double>::min)()) return underflow;
    } else if (std::abs(answer) < (std::numeric_limits<T>::min)() &&
               inexactSubnormal(base, exponent)) {
        return underflow;
    }
    return success;
}

DoubleBits evaluate(DoubleBits baseBits, DoubleBits exponentBits, bool simd, MathErrorProvider* errors) {
    const double base = wordCast<double>(baseBits), exponent = wordCast<double>(exponentBits);
    const double value = std::pow(base, exponent);
    const auto code = powerStatus(base, exponent, value, simd);
    auto result = wordCast<DoubleBits>(value);
    if (simd && code == negativeToFraction) result = 0x7ff8000000000001ull;
    if (!simd && std::isnan(base) && std::isnan(exponent)) {
        // With two NaNs the x87 path selects the larger quiet payload.
        constexpr DoubleBits quiet = 0x0008000000000000ull;
        if (((exponentBits | quiet) << 1) > ((baseBits | quiet) << 1)) result = exponentBits | quiet;
    }
    if (code != success) {
        if (!errors || !errors->handle)
            throw std::domain_error("PowDouble math error " + std::to_string(code));
        const MathErrorRequest request{code, &baseBits, &exponentBits, sizeof(double), &result};
        errors->handle(errors->context, request);
    }
    return result;
}
}

FloatPowerResult EvaluateFloatPower(float base, float exponent, bool simd) {
    const float value = std::pow(base, exponent);
    const auto code = powerStatus(base, exponent, value, simd);
    const float result = simd && code == negativeToFraction ? wordCast<float>(0x7fc00001u) : value;
    return {result, code == success ? 0u : unsigned(code) + 6u};
}

DoubleBits PowDoubleBaseline(DoubleBits value, DoubleBits exponent, MathErrorProvider& errors) {
    return evaluate(value, exponent, false, &errors);
}

DoubleBits PowDoubleSimd(DoubleBits value, DoubleBits exponent, MathErrorProvider& errors) {
    return evaluate(value, exponent, true, &errors);
}

double PowDoubleDispatch(void* context, std::uint32_t target, double value, double exponent) {
    if (target != 0x7B0964 && target != 0x7B151C)
        throw std::invalid_argument("Unknown double-precision power target");
    const auto result = evaluate(wordCast<DoubleBits>(value), wordCast<DoubleBits>(exponent),
        target == 0x7B0964, static_cast<MathErrorProvider*>(context));
    return wordCast<double>(result);
}

MathDispatchProvider MakePowerDispatch(std::uint32_t& classification) {
    MathDispatchProvider provider{};
    provider.classification = &classification;
    provider.initialize = [](void*, std::uint32_t& state) { InitializeMathCpu(state); };
    provider.binaryDouble = &PowDoubleDispatch;
    return provider;
}
} // namespace lrc::math
