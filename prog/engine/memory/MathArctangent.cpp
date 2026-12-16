#include "MathArctangent.h"
#include "MathArctangentTables.h"
#include <emmintrin.h>

namespace lrc::math {
namespace {
using Word = std::uint64_t;
using namespace arctangent_tables;

// MSVC's double type cannot retain an x87 register's 64-bit significand.
// These numbers store that register format without an intermediate double
// conversion. Each arithmetic operation still obeys the caller's FPCW.
struct ExtendedNumber {
    unsigned char bytes[10];
};

static ExtendedNumber ExtendedNumber64(Word bits)
{
    ExtendedNumber value;
    __asm {
        fld qword ptr bits
        fstp tbyte ptr value
    }
    return value;
}

static ExtendedNumber ExtendedNumber32(unsigned bits)
{
    ExtendedNumber value;
    __asm {
        fld dword ptr bits
        fstp tbyte ptr value
    }
    return value;
}

static Word Store64(const ExtendedNumber& value)
{
    Word result;
    const auto* source = &value;
    __asm {
        mov eax, source
        fld tbyte ptr [eax]
        fstp qword ptr result
    }
    return result;
}

static ExtendedNumber operator+(const ExtendedNumber& left, const ExtendedNumber& right)
{
    ExtendedNumber result;
    const auto* a = &left;
    const auto* b = &right;
    __asm {
        mov eax, a
        fld tbyte ptr [eax]
        mov eax, b
        fld tbyte ptr [eax]
        faddp st(1), st(0)
        fstp tbyte ptr result
    }
    return result;
}

static ExtendedNumber operator-(const ExtendedNumber& left, const ExtendedNumber& right)
{
    ExtendedNumber result;
    const auto* a = &left;
    const auto* b = &right;
    __asm {
        mov eax, a
        fld tbyte ptr [eax]
        mov eax, b
        fld tbyte ptr [eax]
        fsubp st(1), st(0)
        fstp tbyte ptr result
    }
    return result;
}

static ExtendedNumber operator*(const ExtendedNumber& left, const ExtendedNumber& right)
{
    ExtendedNumber result;
    const auto* a = &left;
    const auto* b = &right;
    __asm {
        mov eax, a
        fld tbyte ptr [eax]
        mov eax, b
        fld tbyte ptr [eax]
        fmulp st(1), st(0)
        fstp tbyte ptr result
    }
    return result;
}

static ExtendedNumber operator/(const ExtendedNumber& left, const ExtendedNumber& right)
{
    ExtendedNumber result;
    const auto* a = &left;
    const auto* b = &right;
    __asm {
        mov eax, a
        fld tbyte ptr [eax]
        mov eax, b
        fld tbyte ptr [eax]
        fdivp st(1), st(0)
        fstp tbyte ptr result
    }
    return result;
}


static ExtendedNumber FloatCoefficient(unsigned address)
{
    return ExtendedNumber64(FloatCoefficients[(address - 0x90B950) / 8]);
}

static ExtendedNumber DoubleCoefficient(unsigned address)
{
    return ExtendedNumber64(DoubleCoefficients[(address - 0x917360) / 8]);
}

static unsigned Store32(const ExtendedNumber& value)
{
    unsigned result;
    const auto* source = &value;
    __asm {
        mov eax, source
        fld tbyte ptr [eax]
        fstp dword ptr result
    }
    return result;
}

static ExtendedNumber Negate(ExtendedNumber value)
{
    value.bytes[9] ^= 0x80;
    return value;
}

static __m128d Vector(Word word)
{
    return _mm_castsi128_pd(_mm_set_epi32(0, 0, static_cast<int>(word >> 32), static_cast<int>(word)));
}

static Word WordOf(__m128d value)
{
    Word word;
    _mm_storel_epi64(reinterpret_cast<__m128i*>(&word), _mm_castpd_si128(value));
    return word;
}

static __m128 FloatVector(unsigned value)
{
    return _mm_castsi128_ps(_mm_cvtsi32_si128(static_cast<int>(value)));
}

static unsigned FloatWord(__m128 value)
{
    return static_cast<unsigned>(_mm_cvtsi128_si32(_mm_castps_si128(value)));
}

static __m128d FloatConstant(unsigned address)
{
    return Vector(FloatCoefficients[(address - 0x90B950) / 8]);
}

static __m128d DoubleConstant(unsigned address)
{
    return Vector(DoubleCoefficients[(address - 0x917360) / 8]);
}

static unsigned FloatScalar(unsigned address)
{
    if (address >= 0x90BA20) {
        return FloatScalarCoefficients[(address - 0x90BA20) / 4];
    }
    const Word packed = FloatCoefficients[(address - 0x90B950) / 8];
    return static_cast<unsigned>(packed >> ((address & 4) * 8));
}

static unsigned LoadFloat(unsigned value)
{
    return Store32(ExtendedNumber32(value));
}

static Word LoadDouble(Word value)
{
    return Store64(ExtendedNumber64(value));
}

} // namespace

std::uint32_t AtanFloatSimd(std::uint32_t input)
{
    const unsigned top = input >> 16;
    unsigned range = (top & 0x7FF8) - 0x3D00;
    const unsigned magnitude = input & 0x7FFFFFFF;
    const Word sign = static_cast<Word>(input >> 31) << 63;
    if (range <= 0x22F8) {
        Word bucketWord = (static_cast<Word>(input & 0x7FF80000) + 0x1C0000000ull) << 29;
        const Word magnitudeWord = (static_cast<Word>(magnitude) + 0x1C0000000ull) << 29;
        const __m128d cap = Vector(0x4050000000000000ull);
        const __m128d mask = _mm_cmpnle_sd(cap, Vector(bucketWord));
        bucketWord |= FloatCoefficients[(0x90B960 - 0x90B950) / 8];
        const __m128d bucket = _mm_min_sd(Vector(bucketWord), cap);
        const __m128d argument = Vector(magnitudeWord);
        const __m128d numerator = _mm_sub_sd(_mm_and_pd(argument, mask), bucket);
        const __m128d denominator = _mm_add_sd(_mm_mul_sd(argument, bucket),
            _mm_and_pd(FloatConstant(0x90B958), mask));
        const __m128d residual = _mm_div_sd(numerator, denominator);
        const unsigned index = static_cast<unsigned>(WordOf(bucket) >> 48) - 0x3F9F;
        const __m128d table = Vector(FloatValues[index] ^ sign);
        const __m128d signedResidual = _mm_xor_pd(residual, Vector(sign));
        const __m128d squared = _mm_mul_sd(residual, residual);
        const __m128d cubic = _mm_mul_sd(FloatConstant(0x90B950), signedResidual);
        const __m128d linear = _mm_add_sd(signedResidual, table);
        const __m128d result = _mm_add_sd(_mm_mul_sd(squared, cubic), linear);
        return LoadFloat(FloatWord(_mm_cvtpd_ps(result)));
    }
    range += 0x1D80;
    if (range <= 0x407F) {
        const __m128 argument = FloatVector(input);
        __m128 squared = _mm_mul_ss(FloatVector(magnitude), FloatVector(magnitude));
        __m128 cubic = _mm_mul_ss(FloatVector(FloatScalar(0x90B974)), argument);
        const __m128 fifth = _mm_mul_ss(FloatVector(FloatScalar(0x90B970)), argument);
        const __m128 originalSquare = squared;
        squared = _mm_mul_ss(squared, squared);
        cubic = _mm_mul_ss(cubic, originalSquare);
        squared = _mm_mul_ss(squared, fifth);
        const __m128 correction = _mm_add_ss(squared, cubic);
        return LoadFloat(FloatWord(_mm_add_ss(argument, correction)));
    }
    range += 0x1F80;
    if (range < 0x5F80) {
        // This multiply supplies the original underflow/inexact flags while
        // the function returns its unmodified argument through x87.
        const __m128 trigger = FloatVector(range < 0x80 ? input : 0x3F800001);
        volatile unsigned discarded = FloatWord(_mm_mul_ss(trigger, trigger));
        (void)discarded;
        return LoadFloat(input);
    }
    if (range <= 0x7F7F || magnitude == 0x7F800000) {
        const unsigned floatSign = input & 0x80000000;
        const __m128 high = FloatVector(FloatScalar(0x90B968) | floatSign);
        const __m128 low = FloatVector(FloatScalar(0x90B96C) | floatSign);
        return LoadFloat(FloatWord(_mm_add_ss(low, high)));
    }
    const __m128 argument = FloatVector(input);
    return LoadFloat(FloatWord(_mm_add_ss(argument, argument)));
}

std::uint64_t AtanDoubleSimd(std::uint64_t input)
{
    const Word magnitude = input & 0x7FFFFFFFFFFFFFFFull;
    const Word sign = input & 0x8000000000000000ull;
    unsigned range = static_cast<unsigned>(magnitude >> 48) - 0x3FA0;
    const __m128d absolute = Vector(magnitude);
    if (range <= 0x45F) {
        const __m128d cap = Vector(0x4040000000000000ull);
        const __m128d mask = _mm_cmpnle_sd(cap, absolute);
        const Word bucketWord = (magnitude & 0xFFFF000000000000ull)
            | DoubleCoefficients[(0x9173A0 - 0x917360) / 8];
        const __m128d bucket = _mm_min_sd(Vector(bucketWord), cap);
        const __m128d numerator = _mm_sub_sd(_mm_and_pd(absolute, mask), bucket);
        const __m128d denominator = _mm_add_sd(_mm_mul_sd(absolute, bucket),
            _mm_and_pd(DoubleConstant(0x917398), mask));
        const __m128d residual = _mm_div_sd(numerator, denominator);
        const unsigned index = static_cast<unsigned>(WordOf(bucket) >> 48) - 0x3F9F;
        const __m128d tableHigh = Vector(DoubleValues[index * 2] ^ sign);
        const __m128d tableLow = Vector(DoubleValues[index * 2 + 1] ^ sign);
        const __m128d signedResidual = _mm_xor_pd(residual, Vector(sign));
        const __m128d squared = _mm_mul_sd(residual, residual);
        const __m128d leading = _mm_add_sd(signedResidual, tableHigh);
        __m128d sumCorrection = _mm_add_sd(_mm_sub_sd(tableHigh, leading), signedResidual);
        __m128d odd = _mm_mul_sd(DoubleConstant(0x917388), squared);
        __m128d even = _mm_add_sd(DoubleConstant(0x917378), squared);
        odd = _mm_add_sd(odd, DoubleConstant(0x917390));
        even = _mm_mul_sd(even, squared);
        const __m128d cubic = _mm_mul_sd(signedResidual, squared);
        sumCorrection = _mm_add_sd(sumCorrection, tableLow);
        odd = _mm_mul_sd(odd, cubic);
        even = _mm_add_sd(even, DoubleConstant(0x917380));
        const __m128d polynomial = _mm_mul_sd(odd, even);
        return LoadDouble(WordOf(_mm_add_sd(leading, _mm_add_sd(polynomial, sumCorrection))));
    }
    range += 0x3B0;
    if (range <= 0x80F) {
        const __m128d squared = _mm_mul_sd(absolute, absolute);
        __m128d odd = _mm_mul_sd(DoubleConstant(0x917388), squared);
        __m128d even = _mm_add_sd(DoubleConstant(0x917378), squared);
        const __m128d argument = Vector(input);
        const __m128d cubic = _mm_mul_sd(squared, argument);
        odd = _mm_add_sd(DoubleConstant(0x917390), odd);
        even = _mm_mul_sd(even, squared);
        odd = _mm_mul_sd(odd, cubic);
        even = _mm_add_sd(even, DoubleConstant(0x917380));
        return LoadDouble(WordOf(_mm_add_sd(argument, _mm_mul_sd(odd, even))));
    }
    range += 0x3BF0;
    if (range < 0x43F0) {
        if (range < 0x10) {
            const __m128d argument = Vector(input);
            volatile Word discarded = WordOf(_mm_mul_sd(argument, argument));
            (void)discarded;
        }
        return LoadDouble(input);
    }
    if (magnitude <= 0x7FF0000000000000ull) {
        return LoadDouble(WordOf(_mm_add_sd(Vector(DoubleCoefficients[1] | sign),
            Vector(DoubleCoefficients[0] | sign))));
    }
    const __m128d argument = Vector(input);
    return LoadDouble(WordOf(_mm_add_sd(argument, argument)));
}

namespace {

static ExtendedNumber FloatSmallCorrection(const ExtendedNumber& input, bool inverted)
{
    const ExtendedNumber squared = input * input;
    const ExtendedNumber fourth = squared * squared;
    ExtendedNumber odd = FloatCoefficient(0x90B9A8) * fourth + FloatCoefficient(0x90B9A0);
    odd = odd * fourth + FloatCoefficient(0x90B998);
    odd = odd * fourth + FloatCoefficient(0x90B990);
    odd = odd * fourth + FloatCoefficient(0x90B988);
    ExtendedNumber even = FloatCoefficient(0x90B9C8) * fourth + FloatCoefficient(0x90B9C0);
    even = even * fourth + FloatCoefficient(0x90B9B8);
    even = even * fourth + FloatCoefficient(0x90B9B0);
    const ExtendedNumber oddPart = squared * odd;
    const ExtendedNumber evenPart = fourth * even;
    return inverted ? (oddPart + evenPart) * input : Negate(input) * (evenPart + oddPart);
}

} // namespace

std::uint32_t AtanFloatBaseline(std::uint32_t input)
{
    const ExtendedNumber argument = ExtendedNumber32(input);
    const unsigned magnitude = input & 0x7FFFFFFF;
    const unsigned sign = input >> 31;
    if (magnitude >= 0x4D800000) {
        if (magnitude > 0x7F800000) {
            return Store32(argument * ExtendedNumber32(FloatScalar(0x90BA20)));
        }
        const ExtendedNumber high = ExtendedNumber32(FloatScalar(0x90BA2C + sign * 4));
        const ExtendedNumber tail = ExtendedNumber32(FloatScalar(0x90BA34 + sign * 4));
        return Store32(high - tail);
    }
    if (magnitude >= 0x40000000) {
        const ExtendedNumber reciprocal = FloatCoefficient(0x90B980) / argument;
        const ExtendedNumber correction = FloatSmallCorrection(reciprocal, true);
        const ExtendedNumber high = FloatCoefficient(0x90BA08 + sign * 8);
        return Store32((high - reciprocal) + correction);
    }
    if (magnitude >= 0x3F000000) {
        const ExtendedNumber absolute = ExtendedNumber32(magnitude);
        const ExtendedNumber numerator = FloatCoefficient(0x90B9D0) + absolute;
        const ExtendedNumber denominator = FloatCoefficient(0x90B980) + absolute;
        const ExtendedNumber residual = numerator / denominator;
        const ExtendedNumber squared = residual * residual;
        const ExtendedNumber fourth = squared * squared;
        const ExtendedNumber odd = ((FloatCoefficient(0x90B9E8) * fourth
            + FloatCoefficient(0x90B9E0)) * fourth + FloatCoefficient(0x90B9D8)) * squared;
        const ExtendedNumber even = fourth * (FloatCoefficient(0x90BA00) * fourth
            + FloatCoefficient(0x90B9F8)) + FloatCoefficient(0x90B9F0);
        ExtendedNumber result = (odd + even) * residual + FloatCoefficient(0x90BA18);
        if (sign) {
            result = Negate(result);
        }
        return Store32(result);
    }
    if (magnitude >= 0x39800000) {
        return Store32(argument + FloatSmallCorrection(argument, false));
    }
    if (magnitude >= 0x800000) {
        const ExtendedNumber signedTiny = ExtendedNumber32(FloatScalar(0x90BA34 + sign * 4));
        return Store32(argument + signedTiny * ExtendedNumber32(FloatScalar(0x90BA28)));
    }
    if (magnitude != 0) {
        const ExtendedNumber signedTiny = ExtendedNumber32(FloatScalar(0x90BA34 + sign * 4));
        const ExtendedNumber tinyProduct = signedTiny * ExtendedNumber32(FloatScalar(0x90BA24));
        const unsigned discarded = Store32(tinyProduct);
        (void)discarded;
        return Store32(argument - tinyProduct);
    }
    return Store32(argument);
}

std::uint64_t AtanDoubleX87(const std::uint64_t* input)
{
    Word result;
    const Word one = DoubleCoefficients[(0x9173C0 - 0x917360) / 8];
    __asm {
        mov eax, input
        fld qword ptr [eax]
        fld qword ptr one
        fpatan
        fstp qword ptr result
    }
    return result;
}

namespace {

static ExtendedNumber DoubleNinthPolynomial(const ExtendedNumber& squared,
    const ExtendedNumber& fourth)
{
    const ExtendedNumber upper = (DoubleCoefficient(0x9174C8) * fourth
        + DoubleCoefficient(0x9174B8)) * fourth;
    const ExtendedNumber lower = squared * (fourth * DoubleCoefficient(0x9174C0)
        + DoubleCoefficient(0x9174B0));
    return lower + upper;
}

static ExtendedNumber DoubleThirteenthPolynomial(const ExtendedNumber& squared,
    const ExtendedNumber& fourth, bool reciprocalRange)
{
    ExtendedNumber upper = DoubleCoefficient(0x9174F8) * fourth + DoubleCoefficient(0x9174E8);
    upper = (upper * fourth + DoubleCoefficient(0x9174D8)) * fourth;
    const ExtendedNumber lower = squared * (fourth * (DoubleCoefficient(0x9174F0) * fourth
        + DoubleCoefficient(0x9174E0)) + DoubleCoefficient(0x9174D0));
    return reciprocalRange ? upper + lower : lower + upper;
}

static ExtendedNumber DoubleSeventeenthPolynomial(const ExtendedNumber& squared,
    const ExtendedNumber& fourth)
{
    ExtendedNumber upper = DoubleCoefficient(0x917418) * fourth + DoubleCoefficient(0x917408);
    upper = upper * fourth + DoubleCoefficient(0x9173F8);
    upper = (upper * fourth + DoubleCoefficient(0x9173E8)) * fourth;
    const ExtendedNumber lower = squared * ((fourth * (DoubleCoefficient(0x917410) * fourth
        + DoubleCoefficient(0x917400)) + DoubleCoefficient(0x9173F0)) * fourth
        + DoubleCoefficient(0x9173E0));
    return lower + upper;
}

static Word DoubleCompensatedSmall(Word input)
{
    const ExtendedNumber argument = ExtendedNumber64(input);
    const ExtendedNumber magic = DoubleCoefficient(0x917520);
    const ExtendedNumber chopped = ExtendedNumber64(Store64(argument + magic)) - magic;
    const Word choppedWord = Store64(chopped);
    const ExtendedNumber tail = argument - chopped;
    const ExtendedNumber squareTail = chopped * tail + argument * tail;
    const ExtendedNumber squareHigh = chopped * chopped;
    const ExtendedNumber squared = squareTail + squareHigh;
    const ExtendedNumber fourth = squared * squared;
    ExtendedNumber even = DoubleCoefficient(0x917468) * fourth + DoubleCoefficient(0x917458);
    even = even * fourth + DoubleCoefficient(0x917448);
    even = even * fourth + DoubleCoefficient(0x917438);
    even = fourth * (even * fourth + DoubleCoefficient(0x917428));
    ExtendedNumber odd = DoubleCoefficient(0x917460) * fourth + DoubleCoefficient(0x917450);
    odd = odd * fourth + DoubleCoefficient(0x917440);
    odd = odd * fourth + DoubleCoefficient(0x917430);
    odd = squared * (odd * fourth + DoubleCoefficient(0x917420));
    const ExtendedNumber polynomial = even + odd;
    const ExtendedNumber quadraticTail = squareTail * DoubleCoefficient(0x917470);
    const ExtendedNumber quadraticHigh = squareHigh * DoubleCoefficient(0x917470);
    const ExtendedNumber correction = tail + ((quadraticTail + polynomial) * argument
        + tail * quadraticHigh);
    const ExtendedNumber rounded = ExtendedNumber64(choppedWord);
    return Store64((quadraticHigh * rounded + rounded) + correction);
}

static Word DoubleReciprocalRange(Word input, unsigned magnitudeHigh, unsigned sign)
{
    const ExtendedNumber magic = DoubleCoefficient(0x9174A8);
    ExtendedNumber reciprocal;
    ExtendedNumber chopped;
    ExtendedNumber error;
    if (magnitudeHigh < 0x40600000) {
        const ExtendedNumber argument = ExtendedNumber64(input);
        const ExtendedNumber inputHigh = ExtendedNumber64(Store64(magic + argument)) - magic;
        const ExtendedNumber inputLow = argument - inputHigh;
        reciprocal = DoubleCoefficient(0x917480) / (inputHigh + inputLow);
        const Word storedArgument = Store64(reciprocal);
        (void)storedArgument;
        chopped = ExtendedNumber64(Store64(magic + reciprocal)) - magic;
        const ExtendedNumber low = reciprocal - chopped;
        const ExtendedNumber reconstructed = chopped + low;
        const ExtendedNumber highProduct = inputHigh * chopped + DoubleCoefficient(0x917478);
        const ExtendedNumber lowProduct = inputHigh * low + inputLow * reconstructed;
        error = low + reconstructed * (lowProduct + highProduct);
    } else {
        reciprocal = DoubleCoefficient(0x917480) / ExtendedNumber64(input);
        const Word storedArgument = Store64(reciprocal);
        (void)storedArgument;
        chopped = ExtendedNumber64(Store64(magic + reciprocal)) - magic;
        error = reciprocal - chopped;
    }
    const ExtendedNumber squared = reciprocal * reciprocal;
    const ExtendedNumber fourth = squared * squared;
    ExtendedNumber polynomial;
    if (magnitudeHigh < 0x40400000) {
        polynomial = reciprocal * DoubleSeventeenthPolynomial(squared, fourth);
    } else if (magnitudeHigh < 0x40600000) {
        polynomial = reciprocal * DoubleThirteenthPolynomial(squared, fourth, false);
    } else if (magnitudeHigh < 0x40E00000) {
        polynomial = DoubleThirteenthPolynomial(squared, fourth, true) * reciprocal;
    } else {
        const ExtendedNumber upper = (DoubleCoefficient(0x9174C8) * fourth
            + DoubleCoefficient(0x9174B8)) * fourth;
        const ExtendedNumber lower = squared * (fourth * DoubleCoefficient(0x9174C0)
            + DoubleCoefficient(0x9174B0));
        polynomial = (upper + lower) * reciprocal;
    }
    const ExtendedNumber low = error + DoubleCoefficient(0x917508 + sign * 16);
    const ExtendedNumber high = chopped + DoubleCoefficient(0x917500 + sign * 16);
    return Store64((low + polynomial) + high);
}

} // namespace

std::uint64_t AtanDoubleBaseline(std::uint64_t input)
{
    const unsigned magnitudeHigh = static_cast<unsigned>(input >> 32) & 0x7FFFFFFF;
    const unsigned sign = static_cast<unsigned>(input >> 63);
    if (magnitudeHigh >= 0x43600000) {
        const Word magnitude = input & 0x7FFFFFFFFFFFFFFFull;
        if (magnitude > 0x7FF0000000000000ull) {
            return Store64(ExtendedNumber64(input) * DoubleCoefficient(0x917478));
        }
        return Store64(DoubleCoefficient(0x917488 + sign * 8)
            - DoubleCoefficient(0x917498 + sign * 8));
    }
    if (magnitudeHigh >= 0x40200000) {
        return DoubleReciprocalRange(input, magnitudeHigh, sign);
    }
    if (magnitudeHigh >= 0x3FD00000) {
        return AtanDoubleX87(&input);
    }
    if (magnitudeHigh >= 0x3FA00000) {
        return DoubleCompensatedSmall(input);
    }
    if (magnitudeHigh >= 0x3F000000) {
        const ExtendedNumber argument = ExtendedNumber64(input);
        const ExtendedNumber squared = argument * argument;
        const ExtendedNumber fourth = squared * squared;
        const ExtendedNumber polynomial = magnitudeHigh >= 0x3F800000
            ? DoubleThirteenthPolynomial(squared, fourth, false)
            : DoubleNinthPolynomial(squared, fourth);
        return Store64(argument + polynomial * argument);
    }
    if (magnitudeHigh >= 0x3E400000) {
        const ExtendedNumber argument = ExtendedNumber64(input);
        const ExtendedNumber squared = argument * argument;
        const ExtendedNumber polynomial = (DoubleCoefficient(0x9174B8) * squared
            + DoubleCoefficient(0x9174B0)) * squared;
        return Store64(argument + polynomial * argument);
    }
    const ExtendedNumber signedTiny = DoubleCoefficient(0x917498 + sign * 8);
    const ExtendedNumber tiny = DoubleCoefficient(0x917498);
    if (magnitudeHigh >= 0x100000) {
        return Store64(Negate(tiny) * signedTiny + ExtendedNumber64(input));
    }
    if ((input & 0x7FFFFFFFFFFFFFFFull) != 0) {
        const Word discarded = Store64(signedTiny * tiny);
        (void)discarded;
    }
    return LoadDouble(input);
}

} // namespace lrc::math
