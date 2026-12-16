#include "MathExponentialLogarithmDouble.h"
#include "MathExponentialLogarithmDoubleTables.h"
#include <emmintrin.h>

namespace lrc::math {
using namespace double_exp_log_tables;
using Word = std::uint64_t;

static __m128d Vector(Word value)
{
    return _mm_castsi128_pd(_mm_set_epi32(0, 0,
        static_cast<int>(value >> 32), static_cast<int>(value)));
}

static Word WordOf(__m128d value)
{
    Word word;
    _mm_storel_epi64(reinterpret_cast<__m128i*>(&word), _mm_castpd_si128(value));
    return word;
}

static __m128d Pair(const Word* words)
{
    return _mm_castsi128_pd(_mm_loadu_si128(reinterpret_cast<const __m128i*>(words)));
}

static __m128d LogConstant(unsigned address)
{
    return Pair(LogCoefficients + (address - 0x917D90) / 8);
}

static __m128d ExpConstant(unsigned address)
{
    return Pair(ExpCoefficients + (address - 0x918340) / 8);
}

static Word LoadX87(Word value)
{
    Word result;
    __asm {
        fld qword ptr value
        fstp qword ptr result
    }
    return result;
}

static Word UnaryError(DoubleUnaryMathErrorProvider& provider, unsigned code,
    Word& argument, Word result)
{
    DoubleUnaryMathErrorRequest request{code, &argument, &argument, &result};
    provider.handle(provider.context, request);
    return LoadX87(result);
}

// MSVC's double type cannot retain an x87 register's 64-bit significand.
// These numbers store that register format without an intermediate double
// conversion. Each arithmetic operation still obeys the caller's FPCW.
struct Extended {
    unsigned char bytes[10];
};

static Extended Extended64(Word bits)
{
    Extended value;
    __asm {
        fld qword ptr bits
        fstp tbyte ptr value
    }
    return value;
}

static Extended Extended32(unsigned bits)
{
    Extended value;
    __asm {
        fld dword ptr bits
        fstp tbyte ptr value
    }
    return value;
}

static Extended ExtendedInteger(int integer)
{
    Extended value;
    __asm {
        fild integer
        fstp tbyte ptr value
    }
    return value;
}

static Word Store64(const Extended& value)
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

static Extended operator+(const Extended& left, const Extended& right)
{
    Extended result;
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

static Extended operator-(const Extended& left, const Extended& right)
{
    Extended result;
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

static Extended operator*(const Extended& left, const Extended& right)
{
    Extended result;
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

static Extended operator/(const Extended& left, const Extended& right)
{
    Extended result;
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

static Extended LogCoefficient(unsigned address)
{
    return Extended64(LogCoefficients[(address - 0x917D90) / 8]);
}

static Extended ExpCoefficient(unsigned address)
{
    return Extended64(ExpCoefficients[(address - 0x918340) / 8]);
}

// A split power avoids intermediate binary64 overflow. The original explicitly
// selects 64-bit x87 precision for this step and restores the caller's word.
static Word ScaleExpTail(Word correction, Word firstScale, Word secondScale)
{
    Word result;
    unsigned short previous;
    unsigned short extended;
    __asm {
        fnstcw previous
    }
    extended = previous | 0x300;
    __asm {
        fldcw extended
        fld qword ptr correction
        fld qword ptr firstScale
        fmul st(1), st(0)
        faddp st(1), st(0)
        fld qword ptr secondScale
        fmulp st(1), st(0)
        fstp qword ptr result
        fldcw previous
    }
    return result;
}

Word ExpDoubleSimd(Word argument, DoubleUnaryMathErrorProvider& provider)
{
    __m128d input = _mm_unpacklo_pd(Vector(argument), Vector(argument));
    const unsigned magnitudeTop = static_cast<unsigned>(argument >> 48) & 0x7FFF;
    if (((0x408Fu - magnitudeTop) | (magnitudeTop - 0x3C90u)) >= 0x80000000u) {
        const unsigned magnitudeHigh = static_cast<unsigned>(argument >> 32) & 0x7FFFFFFF;
        if (magnitudeHigh < 0x40900000) {
            return LoadX87(WordOf(_mm_add_sd(input, ExpConstant(0x9183D0))));
        }
        if (magnitudeHigh >= 0x7FF00000) {
            if ((argument & 0x7FFFFFFFFFFFFFFFull) == 0x7FF0000000000000ull) {
                return LoadX87(argument >> 63 ? 0 : 0x7FF0000000000000ull);
            }
            return LoadX87(WordOf(_mm_add_sd(input, input)));
        }
        const bool negative = (argument >> 63) != 0;
        const __m128d boundary = ExpConstant(negative ? 0x9183E8 : 0x9183F0);
        return UnaryError(provider, negative ? 0xF : 0xE, argument,
            WordOf(_mm_mul_sd(boundary, boundary)));
    }

    __m128d biased = _mm_add_pd(_mm_mul_pd(ExpConstant(0x918340), input),
        ExpConstant(0x9183C0));
    const __m128d quantum = _mm_sub_pd(biased, ExpConstant(0x9183C0));
    __m128d reduced = _mm_sub_pd(input, _mm_mul_pd(ExpConstant(0x918350), quantum));
    reduced = _mm_sub_pd(reduced, _mm_mul_pd(ExpConstant(0x918360), quantum));
    const int encodedQuantum = _mm_cvtsi128_si32(_mm_castpd_si128(biased));
    const unsigned tableIndex = static_cast<unsigned>(encodedQuantum) & 63;
    const int exponent = encodedQuantum >> 6;
    __m128d table = Pair(ExpSimdValues + tableIndex * 2);
    const __m128d coefficients = _mm_add_pd(ExpConstant(0x918380),
        _mm_mul_pd(ExpConstant(0x918370), reduced));
    __m128d powers = _mm_mul_pd(reduced, reduced);
    powers = _mm_mul_sd(powers, powers);
    __m128d residual = _mm_add_sd(reduced, table);
    table = _mm_unpackhi_pd(table, table);
    __m128i powerEncoding = _mm_and_si128(_mm_castpd_si128(biased),
        _mm_castpd_si128(ExpConstant(0x9183B0)));
    powerEncoding = _mm_add_epi64(powerEncoding,
        _mm_castpd_si128(ExpConstant(0x9183A0)));
    powerEncoding = _mm_slli_epi64(powerEncoding, 46);
    powers = _mm_mul_pd(powers, coefficients);
    residual = _mm_add_sd(residual, powers);
    const __m128d scale = _mm_or_pd(table, _mm_castsi128_pd(powerEncoding));
    const __m128d correction = _mm_add_sd(_mm_unpackhi_pd(powers, powers), residual);
    if (static_cast<unsigned>(exponent + 0x37E) <= 0x77C) {
        return LoadX87(WordOf(_mm_add_sd(_mm_mul_sd(correction, scale), scale)));
    }

    const int firstExponent = exponent >> 1;
    const int secondExponent = exponent - firstExponent;
    const Word firstScale = (WordOf(scale) & 0x000FFFFFFFFFFFFFull)
        | (static_cast<Word>(firstExponent + 1023) << 52);
    const Word secondScale = static_cast<Word>(secondExponent + 1023) << 52;
    Word result = ScaleExpTail(WordOf(correction), firstScale, secondScale);
    const unsigned resultExponent = static_cast<unsigned>(result >> 52) & 0x7FF;
    if (resultExponent == 0x7FF || resultExponent == 0) {
        return UnaryError(provider, resultExponent ? 0xE : 0xF, argument, result);
    }
    return LoadX87(result);
}

Word LogDoubleSimd(Word argument, DoubleUnaryMathErrorProvider& provider)
{
    __m128d input = Vector(argument);
    int exponentCorrection = 0;
    for (;;) {
        const unsigned exponentCode = static_cast<unsigned>(WordOf(input) >> 52) & 0xFFF;
        __m128d mantissa = _mm_unpacklo_pd(input, input);
        mantissa = _mm_or_pd(_mm_and_pd(mantissa, LogConstant(0x917DA0)),
            LogConstant(0x917D90));
        const __m128d rounded = _mm_add_pd(LogConstant(0x917E30), mantissa);
        const unsigned tableOffset = static_cast<unsigned>(_mm_extract_epi16(
            _mm_castpd_si128(rounded), 0)) & 0x7F0;
        const __m128d reciprocal = Pair(LogSimdReciprocals + tableOffset / 8);
        __m128d table = Pair(LogSimdValues + tableOffset / 8);
        const __m128d highMantissa = _mm_and_pd(LogConstant(0x917E20), mantissa);
        const __m128d lowMantissa = _mm_sub_pd(mantissa, highMantissa);
        const __m128d highResidual = _mm_sub_pd(_mm_mul_pd(highMantissa, reciprocal),
            LogConstant(0x917D90));
        table = _mm_add_sd(table, highResidual);
        const __m128d lowResidual = _mm_mul_pd(lowMantissa, reciprocal);
        const __m128d residual = _mm_add_pd(lowResidual, highResidual);
        const unsigned biasedExponent = exponentCode - 1;
        if (biasedExponent <= 0x7FD) {
            const int exponent = static_cast<int>(biasedExponent) - 0x3FE + exponentCorrection;
            __m128d exponentVector = _mm_cvtsi32_sd(_mm_setzero_pd(), exponent);
            exponentVector = _mm_unpacklo_pd(exponentVector, exponentVector);
            const bool nearOne = tableOffset + (static_cast<unsigned>(exponent) << 10) == 0;
            __m128d polynomial = _mm_add_pd(_mm_mul_pd(LogConstant(0x917DF0), residual),
                LogConstant(0x917E00));
            __m128d powers = _mm_mul_pd(residual, residual);
            powers = _mm_mul_sd(powers, powers);
            const __m128d correctionMask = LogConstant(nearOne ? 0x917DD0 : 0x917DC0);
            table = _mm_add_pd(table, _mm_mul_pd(exponentVector, LogConstant(0x917DE0)));
            table = _mm_add_pd(table, _mm_and_pd(lowResidual, correctionMask));
            polynomial = _mm_add_pd(_mm_mul_pd(polynomial, residual), LogConstant(0x917E10));
            powers = _mm_mul_sd(powers, residual);
            polynomial = _mm_mul_pd(polynomial, powers);
            __m128d result = _mm_add_sd(polynomial, _mm_unpackhi_pd(polynomial, polynomial));
            result = _mm_add_sd(result, _mm_unpackhi_pd(table, table));
            result = _mm_add_sd(result, table);
            return LoadX87(WordOf(result));
        }

        // The bucket preparation above also happens for exceptional inputs.
        // Keeping it before classification preserves its SSE exception flags.
        input = Vector(argument);
        const __m128d zeroTest = _mm_cmpeq_sd(LogConstant(0x917DB0), input);
        if (_mm_extract_epi16(_mm_castpd_si128(zeroTest), 0) != 0) {
            volatile Word division = WordOf(_mm_div_sd(LogConstant(0x917D90), input));
            (void)division;
            return UnaryError(provider, 2, argument, 0xFFF0000000000000ull);
        }
        if (biasedExponent == 0xFFFFFFFFu) {
            input = _mm_mul_sd(input, LogConstant(0x917E40));
            exponentCorrection = -52;
            continue;
        }
        if (biasedExponent <= 0x7FE) {
            const __m128d fraction = _mm_or_pd(_mm_and_pd(input, LogConstant(0x917DA0)),
                LogConstant(0x917D90));
            if (_mm_extract_epi16(_mm_castpd_si128(_mm_cmpeq_sd(
                LogConstant(0x917D90), fraction)), 0) != 0) {
                return LoadX87(0x7FF0000000000000ull);
            }
            return LoadX87(WordOf(_mm_add_sd(input, input)));
        }
        if ((exponentCode & 0x7FF) == 0x7FF &&
            (argument & 0x000FFFFFFFFFFFFFull) != 0) {
            return LoadX87(WordOf(_mm_add_sd(input, input)));
        }
        const __m128d zero = _mm_setzero_pd();
        return UnaryError(provider, 3, argument, WordOf(_mm_div_sd(zero, zero)));
    }
}

struct ExpReduction {
    int quantum;
    Extended roundedOne;
    Extended correction;
};

static ExpReduction ReduceExpBaseline(Word& argument, bool wide)
{
    const Extended bias = ExpCoefficient(0x918450);
    const Word biasedWord = Store64(Extended64(argument) * ExpCoefficient(0x918448) + bias);
    const Extended quantum = Extended64(biasedWord) - bias;
    const Extended highReduction = ExpCoefficient(0x918408) * quantum + Extended64(argument);
    const Extended lowReduction = quantum * ExpCoefficient(0x918410);
    argument = Store64(highReduction);
    const Extended mainResidual = highReduction - lowReduction;
    const Extended subtractionError = highReduction - mainResidual;
    const Extended lowResidual = subtractionError - lowReduction;
    const Word roundedOne = Store64(ExpCoefficient(0x918400) + mainResidual)
        & 0xFFFFFFFF00000000ull;
    const Extended rounded = Extended64(roundedOne);
    const Extended choppedResidual = ExpCoefficient(0x918418) + rounded;
    const Extended compensatedResidual = mainResidual - choppedResidual + lowResidual;
    const Extended residual = mainResidual + lowResidual;
    const Extended squared = residual * residual;
    const Extended even = (ExpCoefficient(0x918430) * squared + ExpCoefficient(0x918428)) * squared;
    const Extended odd = residual * (ExpCoefficient(0x918440) * squared + ExpCoefficient(0x918438));
    const Extended quadratic = ExpCoefficient(0x918420) * squared;
    // The two original ranges use different final addition orders.
    const Extended correction = wide
        ? compensatedResidual + (quadratic + (odd + even) * squared)
        : (quadratic + (even + odd) * squared) + compensatedResidual;
    return {static_cast<int>(static_cast<unsigned>(biasedWord)), rounded, correction};
}

static Extended AssembleExpBaseline(const ExpReduction& reduced, unsigned tableIndex, bool wide)
{
    const Extended high = Extended64(ExpBaselineValues[tableIndex * 2]);
    const Extended low = Extended64(ExpBaselineValues[tableIndex * 2 + 1]);
    const Extended sum = reduced.roundedOne + reduced.correction;
    const Extended highProduct = wide ? high * sum : sum * high;
    const Extended lowCorrection = reduced.correction * low;
    const Extended lowRounded = reduced.roundedOne * low;
    return wide ? (lowCorrection + highProduct) + lowRounded
        : lowRounded + (lowCorrection + highProduct);
}

Word ExpDoubleBaseline(Word argument, DoubleUnaryMathErrorProvider& provider)
{
    const Word original = argument;
    const unsigned magnitudeHigh = static_cast<unsigned>(argument >> 32) & 0x7FFFFFFF;
    if (magnitudeHigh < 0x4055A92D) {
        if (magnitudeHigh < 0x3C600000) {
            return Store64(ExpCoefficient(0x918400) + Extended64(argument));
        }
        const ExpReduction reduced = ReduceExpBaseline(argument, false);
        const int bucket = static_cast<unsigned>(reduced.quantum) & 127;
        const int centeredIndex = bucket < 64 ? bucket : bucket - 128;
        const int exponent = (reduced.quantum - centeredIndex) >> 7;
        const unsigned scale = static_cast<unsigned>(exponent + 127) << 23;
        return Store64(AssembleExpBaseline(reduced, static_cast<unsigned>(centeredIndex + 64), false)
            * Extended32(scale));
    }

    const unsigned sign = static_cast<unsigned>(original >> 63);
    const Word magnitude = original & 0x7FFFFFFFFFFFFFFFull;
    const Word bound = ExpCoefficients[((sign ? 0x918460 : 0x918458) - 0x918340) / 8];
    if (magnitude > bound) {
        if (magnitudeHigh >= 0x7FF00000) {
            if (magnitude == 0x7FF0000000000000ull) {
                return LoadX87(sign ? 0 : 0x7FF0000000000000ull);
            }
            return Store64(Extended64(argument) * ExpCoefficient(0x918400));
        }
        const Extended boundary = ExpCoefficient(sign ? 0x9184A0 : 0x918490);
        return UnaryError(provider, sign ? 0xF : 0xE, argument, Store64(boundary * boundary));
    }

    const ExpReduction reduced = ReduceExpBaseline(argument, true);
    const int bucket = static_cast<unsigned>(reduced.quantum) & 127;
    const int centeredIndex = bucket < 64 ? bucket : bucket - 128;
    const int exponent = (reduced.quantum - centeredIndex) >> 7;
    const Word firstScale = static_cast<Word>(exponent + (sign ? 0x5FF : 0x1FF)) << 52;
    const Extended secondScale = ExpCoefficient(sign ? 0x918478 : 0x918470);
    const unsigned tableIndex = static_cast<unsigned>(centeredIndex + 64);
    if (reduced.quantum > -130815) {
        return Store64(AssembleExpBaseline(reduced, tableIndex, true) * Extended64(firstScale) * secondScale);
    }

    // Very small results retain a separate high/low product and clear twelve
    // low mantissa bits before the final 64-bit-precision scaling operation.
    const Extended high = Extended64(ExpBaselineValues[tableIndex * 2]);
    const Extended low = Extended64(ExpBaselineValues[tableIndex * 2 + 1]);
    const Extended lowRounded = low * reduced.roundedOne;
    const Extended lowCorrection = low * reduced.correction;
    const Extended highProduct = high * (reduced.correction + reduced.roundedOne);
    const Extended subtotal = lowCorrection + highProduct;
    const Word chopped = Store64(subtotal + lowRounded) & 0xFFFFFFFFFFFFF000ull;
    const Extended remainder = (lowRounded - Extended64(chopped)) + subtotal;
    const Word remainderWord = Store64(remainder);
    unsigned short previous;
    unsigned short extended;
    __asm {
        fnstcw previous
    }
    extended = previous | 0x300;
    if ((previous & 0x300) != 0x300) {
        __asm {
            fldcw extended
        }
    }
    const Word result = Store64((Extended64(chopped) + Extended64(remainderWord))
        * Extended64(firstScale) * secondScale);
    if ((previous & 0x300) != 0x300) {
        __asm {
            fldcw previous
        }
    }
    if (static_cast<unsigned>(result >> 32) < 0x100000) {
        return UnaryError(provider, 0xF, argument, result);
    }
    return LoadX87(result);
}

static Word LogVeryNearOne(Word argument)
{
    const Extended residual = Extended64(argument) + LogCoefficient(0x917ED0);
    const Extended squared = residual * residual;
    const Extended even = (LogCoefficient(0x917F30) * squared + LogCoefficient(0x917F20)) * squared;
    const Extended odd = (squared * LogCoefficient(0x917F28) + LogCoefficient(0x917F18)) * residual;
    return Store64(residual + (even + odd) * residual);
}

static Word LogNearOne(Word argument)
{
    const Extended residual = Extended64(argument) + LogCoefficient(0x917ED0);
    const Word choppedWord = Store64(residual) & 0xFFFFFFFF00000000ull;
    const Extended chopped = Extended64(choppedWord);
    const Extended squared = residual * residual;
    const Extended choppedSquared = chopped * chopped;
    const Word squaredHighWord = Store64(choppedSquared) & 0xFFFFFFFF00000000ull;
    const Extended tail = residual - chopped;
    const Extended squaredTail = chopped * tail + (chopped + tail) * tail;
    Extended odd = LogCoefficient(0x917E98) * squared + LogCoefficient(0x917E88);
    odd = odd * squared + LogCoefficient(0x917E78);
    odd = odd * squared + LogCoefficient(0x917E68);
    odd = residual * odd;
    const Extended squaredCorrection = squaredTail + (choppedSquared - Extended64(squaredHighWord));
    Extended even = LogCoefficient(0x917EA0) * squared + LogCoefficient(0x917E90);
    even = even * squared + LogCoefficient(0x917E80);
    even = even * squared + LogCoefficient(0x917E70);
    even = even * squared;
    const Extended polynomial = (odd + even) * squared;
    const Extended quadraticTail = squaredCorrection * LogCoefficient(0x917E60);
    const Extended quadraticHigh = LogCoefficient(0x917E60) * Extended64(squaredHighWord);
    return Store64(((polynomial + tail) + quadraticTail) + (chopped + quadraticHigh));
}

Word LogDoubleBaseline(Word argument, DoubleUnaryMathErrorProvider& provider)
{
    const unsigned high = static_cast<unsigned>(argument >> 32);
    const Word magnitude = argument & 0x7FFFFFFFFFFFFFFFull;
    if (high >= 0x7FF00000) {
        if (magnitude > 0x7FF0000000000000ull) {
            return Store64(Extended64(argument) * LogCoefficient(0x917EC8));
        }
        if ((argument >> 63) == 0) {
            return LoadX87(argument);
        }
        if (magnitude != 0) {
            const Word invalid = Store64(LogCoefficient(0x917EA8) * LogCoefficient(0x917EB8));
            return UnaryError(provider, 3, argument, invalid);
        }
    }
    if (magnitude == 0) {
        const Word infinity = Store64(LogCoefficient(0x917ED0) / LogCoefficient(0x917EB8));
        return UnaryError(provider, 2, argument, infinity);
    }
    if (high - 0x3FEF8000u < 0xC000) {
        if (high - 0x3FEFFF00u < 0x180) {
            return argument == 0x3FF0000000000000ull ? LoadX87(0) : LogVeryNearOne(argument);
        }
        return LogNearOne(argument);
    }

    int exponent = static_cast<int>(high >> 20) - 1023;
    if (high < 0x100000) {
        argument = Store64(Extended64(argument) * LogCoefficient(0x917ED8));
        exponent = static_cast<int>(argument >> 52) - 1078;
    }
    const unsigned bucket = static_cast<unsigned>(argument >> 44) & 255;
    const Word normalized = (argument & 0x000FFFFFFFFFFFFFull) | 0x3FF0000000000000ull;
    const Extended mantissa = Extended64(normalized);
    const Extended reciprocal = Extended32(LogBaselineReciprocals[bucket]);
    const Extended highMantissa = Extended64(normalized & 0xFFFFFFFF00000000ull);
    const Extended lowResidual = (mantissa - highMantissa) * reciprocal;
    const Extended highResidual = highMantissa * reciprocal + LogCoefficient(0x917ED0);
    // Original FST does not pop; its rounding exceptions remain observable.
    const Word storedResidual = Store64(highResidual);
    (void)storedResidual;
    const Extended residual = highResidual + lowResidual;
    const Extended squared = residual * residual;
    Extended even = LogCoefficient(0x917F00) * squared + LogCoefficient(0x917EF0);
    Extended odd = LogCoefficient(0x917EF8) * squared + LogCoefficient(0x917EE8);
    even = even * squared + LogCoefficient(0x917EE0);
    odd = odd * residual;
    even = even * squared;
    odd = odd * squared;
    const Extended exponentValue = ExtendedInteger(exponent);
    const Extended exponentLow = LogCoefficient(0x917F08) * exponentValue;
    const Extended exponentHigh = LogCoefficient(0x917F10) * exponentValue;
    const Word storedSquare = Store64(squared);
    (void)storedSquare;
    const Extended polynomial = even + odd;
    const Extended tableLow = exponentLow + Extended64(LogBaselineValues[bucket * 2]);
    const Extended tableHigh = exponentHigh + Extended64(LogBaselineValues[bucket * 2 + 1]);
    const Extended lowSum = lowResidual + polynomial;
    const Extended highSum = highResidual + tableHigh;
    return Store64(highSum + (lowSum + tableLow));
}

} // namespace lrc::math
