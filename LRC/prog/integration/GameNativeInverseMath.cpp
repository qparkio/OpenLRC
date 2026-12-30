#include "GameNativeInverseMath.h"
#include "game/GameLegacyMaterialTextures.h"
#include "UserPrefs.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathPowerDouble.h"
#include <array>
#include <cmath>
#include <cstring>
#include <float.h>

namespace lrc::game {
namespace {
bool useSimdMath() {
    auto& classification = UserPreferenceServices::Required().mathCpuClassification;
    if (!classification) math::InitializeMathCpu(classification);
    return math::SelectMathBackend(classification) == math::MathBackend::Simd;
}

template<class T>
T reportMathError(unsigned code, T first, T second, T result) {
    try {
        auto& provider = GameLegacyMaterialTextureServices::Required().mathErrors;
        if (provider.handle) {
            math::DoubleBits input{}, output{};
            std::memcpy(&input, &first, sizeof(T));
            std::memcpy(&output, &result, sizeof(T));
            math::MathErrorRequest request{code, &input, &second, sizeof(T), &output};
            provider.handle(provider.context, request);
            std::memcpy(&result, &output, sizeof(T));
        }
    } catch (...) {
        // The game-side callbacks retain the default result if the owner declines.
    }
    return result;
}

// Split the arcsine series into even and odd powers of t = sin(angle)^2.
// The argument reduction keeps t <= 1/4 on either side of the midpoint.
double arcCorrection(double t) {
    const double r = t*t;
    const double even = ((0.029525364174794354*r + 0.019372190689943142)*r
        + 0.030398612059951577)*r + 0.07500000662160915;
    const double odd = ((0.005250955600071726*r + 0.022121234608674805)*r
        + 0.04464231786363512)*r + 0.16666666665331775;
    return even*r + odd*t;
}

float baselineArcCosine(float x) {
    constexpr double pi = 3.14159265358979323846;
    const double magnitude = std::abs(double(x));
    if (magnitude < 0.5) {
        const volatile double halfPi = 1.5707963267948966;
        const double base = halfPi - x;
        if (magnitude < 0x1p-27) return float(base);
        return float(base - x * arcCorrection(double(x)*x));
    }
    const double t = (1 - magnitude) * 0.5;
    const double angle = 2 * std::sqrt(t);
    const double correction = angle * arcCorrection(t);
    return float(x < 0 ? (pi - angle) - correction : angle + correction);
}

std::uint32_t floatBits(float x) {
    std::uint32_t bits;
    std::memcpy(&bits, &x, sizeof(bits));
    return bits;
}

float fromBits(std::uint32_t bits) {
    float x;
    std::memcpy(&x, &bits, sizeof(x));
    return x;
}

// The original single-precision camera path reduces the angle to one of 64
// midpoints per octave. Compute the anchors from the function itself.
struct ArcSample { float sine, cosine, high, low; };
const ArcSample& arcSample(float x) {
    static const auto samples = [] {
        std::array<ArcSample, 256> table{};
        const auto precision = _controlfp(0, 0) & _MCW_PC;
        _controlfp(_PC_53, _MCW_PC);
        for (std::size_t n = 0; n != table.size(); ++n) {
            const float sine = fromBits(0x3d810000u + (n << 17));
            const double arc = std::asin(double(sine));
            const float high = fromBits(floatBits(float(arc)) & ~31u);
            table[n] = {sine, float(std::sqrt(1.0 - double(sine)*sine)), high, float(arc - high)};
        }
        _controlfp(precision, _MCW_PC);
        return table;
    }();
    return samples[(floatBits(x) - 0x3d800000u) >> 17];
}

float cameraArcCosine(float x) {
    // Split constants retain the rounding of the 32-bit camera coordinates.
    constexpr float halfPi = 1.5707964897155762f, halfPiLow = -1.6292068494294654e-7f;
    constexpr float pi = 3.1415927410125732f, piLow = -8.742277657347586e-8f;
    constexpr float sixth = 1.f/6;
    const float a = std::abs(x);
    if (a < 0.0625f) {
        const float delta = x - halfPi;
        const float residual = (halfPi + delta) - x;
        if (a < 0x1p-16f) return (halfPiLow + residual) - delta;
        const float sq = x*x;
        const float cube = -sixth*x, fifth = -0.075f*x, fourth = sq*sq;
        const float thirdTerm = cube*sq, fifthTerm = fourth*fifth;
        const float thirdAndOffset = thirdTerm + halfPiLow;
        const float correction = fifthTerm + thirdAndOffset;
        return (correction + residual) - delta;
    }
    if (a < 0.8660253882408142f) {
        const auto& sample = arcSample(a);
        const float pivot = std::copysign(sample.sine, x);
        const float high = halfPi - std::copysign(sample.high, x);
        const float low = halfPiLow - (x < 0 ? -sample.low : sample.low);
        const float square = x*x, remaining = 1.f - square;
        const float left = pivot * std::sqrt(remaining);
        const float right = x * sample.cosine;
        const float sum = x + pivot, delta = x - pivot;
        const float numerator = sum * delta, divisor = left + right;
        const float distance = numerator / divisor;
        const float sine = left - right;
        const float first = sixth*sine, second = sine*sine;
        const float cubic = first * second;
        const float main = high - distance;
        const float removed = high - main, tail = distance - removed;
        const float offset = cubic + low, correction = offset - tail;
        return correction + main;
    }
    if (a < 0.9921875f) {
        // Near a vertical axis reduce the complementary angle to keep the
        // subtraction of nearly equal squares out of the denominator.
        const float highX = fromBits(floatBits(x) & ~4095u);
        const float lowX = x - highX;
        const float highSquare = 1.f - highX*highX;
        const float sum = x + highX, lowSquare = sum * lowX;
        const float square = highSquare - lowSquare, y = std::sqrt(square);
        const auto& sample = arcSample(y);
        const float pivot = std::copysign(sample.sine, x);
        const float product = y * sample.cosine;
        const float highProduct = highX*pivot, lowProduct = lowX*pivot;
        const float difference = highProduct - product, sine = difference + lowProduct;
        const float delta = highSquare - pivot*pivot, numerator = delta - lowSquare;
        const float divisor = (product+product) + sine, distance = numerator / divisor;
        const float high = x < 0 ? sample.high - pi : sample.high;
        const float low = x < 0 ? sample.low - piLow : sample.low;
        const float first = -sixth*sine, second = sine*sine;
        const float cubic = first * second;
        const float offset = cubic + low, step = offset + distance;
        const float angle = step + high;
        return x < 0 ? -angle : angle;
    }
    if (a == 1) return x < 0 ? pi : 0;
    const float t = 0.5f - 0.5f*a;
    const float y = std::sqrt(t);
    const float high = fromBits(floatBits(y) & ~4095u);
    const float low = y - high;
    const float angle = y + y;
    const float residual = ((t - high*high) - low*(angle - low)) / y;
    const float correction = ((-sixth - 0.075f*t) - (5.f/112)*(t*t))*t;
    const float diff = ((correction*angle + (x < 0 ? piLow : 0.f)) - residual) - angle;
    return x < 0 ? pi + diff : -diff;
}
}

double NativeGameAcosDouble(double x) {
    const bool simd = useSimdMath();
    // The old baseline polynomial could cancel to zero at 24-bit precision.
    const double angle = std::acos(x);
    return std::abs(x) > 1 ? reportMathError(simd ? 61u : 58u, x, x, angle) : angle;
}

float NativeGameAcosFloat(float x) {
    const bool simd = useSimdMath();
    if (std::isnan(x)) return x + 0.f;
    if (std::abs(x) > 1) return reportMathError(simd ? 62u : 59u, x, x, std::acos(x));
    return simd ? cameraArcCosine(x) : baselineArcCosine(x);
}

float NativeGamePowFloat(float base, float exponent) {
    const auto power = math::EvaluateFloatPower(base, exponent, useSimdMath());
    return power.code ? reportMathError(power.code, base, exponent, power.value) : power.value;
}
} // namespace lrc::game
