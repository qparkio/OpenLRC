#include "MathExponentAndRemainder.h"
#include <emmintrin.h>
#include <cstring>

namespace lrc::math {

static constexpr DoubleBits Sign = 0x8000000000000000ull;
static constexpr DoubleBits Magnitude = 0x7FFFFFFFFFFFFFFFull;
static constexpr DoubleBits Fraction = 0x000FFFFFFFFFFFFFull;
static constexpr DoubleBits Infinity = 0x7FF0000000000000ull;
static constexpr DoubleBits Half = 0x3FE0000000000000ull;
static constexpr DoubleBits One = 0x3FF0000000000000ull;
static constexpr DoubleBits NormalizeScale = 0x4360000000000000ull; // 2^55
static constexpr DoubleBits SubnormalScale = 0x3C80000000000000ull; // 2^-55
static constexpr DoubleBits Tiny = 0x0170000000000000ull;
static constexpr DoubleBits Huge = 0x7E70000000000000ull;

static DoubleBits LoadX87(DoubleBits value)
{
    DoubleBits result;
    __asm {
        fld qword ptr value
        fstp qword ptr result
    }
    return result;
}

static DoubleBits MultiplyX87(DoubleBits first, DoubleBits second)
{
    DoubleBits result;
    __asm {
        fld qword ptr first
        fmul qword ptr second
        fstp qword ptr result
    }
    return result;
}

static __m128d Vector(DoubleBits value)
{
    return _mm_castsi128_pd(_mm_set_epi32(0, 0,
        static_cast<int>(value >> 32), static_cast<int>(value)));
}

static DoubleBits Bits(__m128d value)
{
    DoubleBits result;
    _mm_storel_epi64(reinterpret_cast<__m128i*>(&result), _mm_castpd_si128(value));
    return result;
}

static DoubleBits MultiplySimd(DoubleBits first, DoubleBits second)
{
    return Bits(_mm_mul_sd(Vector(first), Vector(second)));
}

static bool SimdZero(DoubleBits value)
{
    return _mm_comieq_sd(Vector(value), _mm_setzero_pd()) != 0;
}

static DoubleBits HandleError(MathErrorProvider& provider, unsigned code,
    DoubleBits& first, void* second, unsigned secondBytes, DoubleBits result)
{
    MathErrorRequest request{code, &first, second, secondBytes, &result};
    provider.handle(provider.context, request);
    return LoadX87(result);
}

DoubleBits FrexpBaseline(DoubleBits value, int* exponent)
{
    const DoubleBits magnitude = value & Magnitude;
    if (magnitude >= 0x0010000000000000ull && magnitude < Infinity) {
        *exponent = static_cast<int>(magnitude >> 52) - 1022;
        return LoadX87((value & (Sign | Fraction)) | Half);
    }
    if (magnitude == 0 || magnitude >= Infinity) {
        *exponent = 0;
        return LoadX87(value);
    }
    value = MultiplyX87(value, NormalizeScale);
    *exponent = static_cast<int>((value & Magnitude) >> 52) - 1077;
    return LoadX87((value & (Sign | Fraction)) | Half);
}

DoubleBits FrexpSimd(DoubleBits value, int* exponent)
{
    const DoubleBits magnitude = value & Magnitude;
    if (magnitude >= 0x0010000000000000ull && magnitude < Infinity) {
        *exponent = static_cast<int>(magnitude >> 52) - 1022;
        return LoadX87((value & (Sign | Fraction)) | Half);
    }
    if (magnitude >= Infinity) {
        *exponent = 0;
        return MultiplyX87(One, value);
    }
    if (SimdZero(value)) {
        *exponent = 0;
        return LoadX87(value);
    }
    value = MultiplySimd(value, NormalizeScale);
    *exponent = static_cast<int>((value & Magnitude) >> 52) - 1077;
    return LoadX87((value & (Sign | Fraction)) | Half);
}

static int ClampExponent(int exponent)
{
    if (exponent > 65536) {
        return 65536;
    }
    if (exponent < -65536) {
        return -65536;
    }
    return exponent;
}

DoubleBits LdexpBaseline(DoubleBits value, int exponent, MathErrorProvider& provider)
{
    int encoded = static_cast<int>((value >> 52) & 0x7FF);
    if (encoded == 0x7FF) {
        return MultiplyX87(value, One);
    }
    if (encoded == 0) {
        if ((value & Magnitude) == 0) {
            return LoadX87(value);
        }
        value = MultiplyX87(value, NormalizeScale);
        encoded = static_cast<int>((value >> 52) & 0x7FF) - 55;
    }
    exponent = ClampExponent(exponent);
    encoded += exponent;
    if (encoded > 0 && encoded < 0x7FF) {
        return LoadX87((value & (Sign | Fraction)) | (DoubleBits(encoded) << 52));
    }
    if (encoded >= 0x7FF) {
        const DoubleBits result = MultiplyX87(Huge | (value & Sign), Huge);
        return HandleError(provider, 0x92, value, &exponent, 4, result);
    }
    if (encoded < -52) {
        const DoubleBits result = MultiplyX87(Tiny | (value & Sign), Tiny);
        return HandleError(provider, 0x93, value, &exponent, 4, result);
    }
    const DoubleBits normalized = (value & (Sign | Fraction)) | (DoubleBits(encoded + 55) << 52);
    const DoubleBits result = MultiplyX87(normalized, SubnormalScale);
    if ((result & Magnitude) == 0) {
        return HandleError(provider, 0x93, value, &exponent, 4, result);
    }
    return result;
}

DoubleBits LdexpSimd(DoubleBits value, int exponent, MathErrorProvider& provider)
{
    const int clamped = ClampExponent(exponent);
    DoubleBits magnitude = value & Magnitude;
    // UCOMISD raises the SIMD invalid flag for a signaling NaN, even though
    // the branch decision can also be expressed using the exponent bits.
    volatile int infinityComparison = _mm_ucomieq_sd(Vector(magnitude), Vector(Infinity));
    (void)infinityComparison;
    if (magnitude >= Infinity) {
        return LoadX87(value);
    }
    int adjusted = clamped;
    if (magnitude < 0x0010000000000000ull) {
        if (SimdZero(magnitude)) {
            return LoadX87(value);
        }
        magnitude = MultiplySimd(magnitude, NormalizeScale);
        adjusted -= 55;
    }
    const int encoded = static_cast<int>(magnitude >> 52) + adjusted;
    if (encoded > 0 && encoded < 0x7FF) {
        return LoadX87((value & Sign) | (magnitude & Fraction) | (DoubleBits(encoded) << 52));
    }
    if (encoded >= 0x7FF) {
        const DoubleBits result = MultiplySimd(Huge, Huge | (value & Sign));
        return HandleError(provider, 0x92, value, &exponent, 4, result);
    }
    if (encoded < -52) {
        const DoubleBits result = MultiplySimd(Tiny, Tiny | (value & Sign));
        return HandleError(provider, 0x93, value, &exponent, 4, result);
    }
    const DoubleBits normalized = (value & Sign) | (magnitude & Fraction)
        | (DoubleBits(encoded + 55) << 52);
    const DoubleBits result = MultiplySimd(normalized, SubnormalScale);
    if (SimdZero(result)) {
        const DoubleBits fallback = MultiplySimd(Tiny, Tiny | (value & Sign));
        return HandleError(provider, 0x93, value, &exponent, 4, fallback);
    }
    return LoadX87(result);
}

static DoubleBits RemainderX87(DoubleBits value, DoubleBits divisor)
{
    DoubleBits result;
    __asm {
        fld qword ptr divisor
        fld qword ptr value
    reduce:
        fprem
        fwait
        fnstsw ax
        test ax, 400h
        jnz reduce
        fstp st(1)
        fstp qword ptr result
    }
    return result;
}

static DoubleBits AddX87(DoubleBits value, DoubleBits divisor)
{
    DoubleBits result;
    __asm {
        fld qword ptr divisor
        fld qword ptr value
        faddp st(1), st(0)
        fstp qword ptr result
    }
    return result;
}

static DoubleBits FmodSpecial(DoubleBits value, DoubleBits divisor, MathErrorProvider& provider)
{
    const DoubleBits first = value & Magnitude;
    const DoubleBits second = divisor & Magnitude;
    if (second == 0 && first <= Infinity) {
        const DoubleBits result = MultiplyX87(0, Infinity);
        return HandleError(provider, 0x79, value, &divisor, 8, result);
    }
    if (first > Infinity || second > Infinity) {
        return AddX87(value, divisor);
    }
    if (first == Infinity) {
        return MultiplyX87(value, 0);
    }
    return LoadX87(value);
}

DoubleBits FmodBaseline(DoubleBits value, DoubleBits divisor, MathErrorProvider& provider)
{
    if ((value & Magnitude) < Infinity && (divisor & Magnitude) < Infinity
        && (divisor & Magnitude) != 0) {
        return RemainderX87(value, divisor);
    }
    // Both operands are loaded before the original slow-path classification.
    // Those loads raise denormal/signaling-NaN exceptions even if discarded.
    LoadX87(divisor);
    LoadX87(value);
    return FmodSpecial(value, divisor, provider);
}

DoubleBits FmodSimd(DoubleBits value, DoubleBits divisor, MathErrorProvider& provider)
{
    // The SIMD precheck detects zero divisor and all-ones exponent words;
    // the numerical remainder itself is the same x87 FPREM reduction.
    return FmodBaseline(value, divisor, provider);
}

unsigned FloatSignBit(std::uint32_t value) noexcept
{
    return value >> 31;
}

} // namespace lrc::math
