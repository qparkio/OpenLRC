#include "MathFloatSineCosine.h"
#include "MathFloatSineCosineTables.h"
#include <emmintrin.h>

namespace lrc::math {
namespace {
using Word = std::uint64_t;
using namespace float_sincos_tables;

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

static ExtendedNumber Integer(int value)
{
    ExtendedNumber result;
    __asm {
        fild value
        fstp tbyte ptr result
    }
    return result;
}

static ExtendedNumber Negate(ExtendedNumber value)
{
    value.bytes[9] ^= 0x80;
    return value;
}

static int TruncateInteger(const ExtendedNumber& value)
{
    unsigned short previous, truncate;
    int result;
    const auto* source = &value;
    __asm {
        fnstcw previous
    }
    truncate = previous | 0xC00;
    __asm {
        fldcw truncate
        mov eax, source
        fld tbyte ptr [eax]
        fistp result
        fldcw previous
    }
    return result;
}

static bool Greater(const ExtendedNumber& left, const ExtendedNumber& right)
{
    unsigned short status;
    const auto* a = &left;
    const auto* b = &right;
    __asm {
        mov eax, b
        fld tbyte ptr [eax]
        mov eax, a
        fld tbyte ptr [eax]
        fcom st(1)
        fnstsw status
        fstp st(0)
        fstp st(0)
    }
    return (status & 0x4500) == 0;
}

static Word ReducerWord(unsigned address)
{
    return ReducerCoefficients[(address - 0x91B9B0) / 8];
}

static ExtendedNumber ReducerNumber(unsigned address)
{
    return ExtendedNumber64(ReducerWord(address));
}

static Word SelectorWord(unsigned address)
{
    return SelectorCoefficients[(address - 0x91B8F0) / 8];
}

static ExtendedNumber SelectorNumber(unsigned address)
{
    return ExtendedNumber64(address >= 0x91B9B0 ? ReducerWord(address) : SelectorWord(address));
}

static Word BaselineWord(bool sine, unsigned offset)
{
    return sine ? SinBaselineCoefficients[offset / 8] : CosBaselineCoefficients[offset / 8];
}

static ExtendedNumber BaselineNumber(bool sine, unsigned offset)
{
    return ExtendedNumber64(BaselineWord(sine, offset));
}

static unsigned BaselineScalar(bool sine, unsigned offset)
{
    return static_cast<unsigned>(BaselineWord(sine, offset) >> ((offset & 4) * 8));
}

static ExtendedNumber SignedUnit(unsigned sign)
{
    return ExtendedNumber32(sign ? 0xBF800000 : 0x3F800000);
}

struct GridReduction {
    ExtendedNumber residual;
    int quantum;
};

static GridReduction ReduceGrid256(unsigned magnitude)
{
    const ExtendedNumber argument = ExtendedNumber32(magnitude);
    const ExtendedNumber scale = SelectorNumber(0x91B960);
    const Word biased = Store64(scale * argument + SelectorNumber(0x91B970));
    const int quantum = static_cast<int>(static_cast<unsigned>(biased));
    const ExtendedNumber integer = Integer(quantum);
    const ExtendedNumber high = SelectorNumber(0x91B980) * integer;
    const ExtendedNumber low = integer * SelectorNumber(0x91B988);
    return {(argument + high) + low, quantum};
}

} // namespace

unsigned ReduceFloatPiOverTwo(std::uint32_t input, std::uint64_t* output)
{
    const unsigned exponent = (input >> 23) & 255;
    if (exponent < 150) {
        const ExtendedNumber argument = ExtendedNumber32(input);
        const int truncated = TruncateInteger(ReducerNumber(0x91BAB0) * argument);
        const unsigned next = static_cast<unsigned>(truncated) + 1;
        const ExtendedNumber even = Integer(static_cast<int>(next & 0xFFFFFFFEu));
        const ExtendedNumber high = ReducerNumber(0x91BAB8) * even;
        const ExtendedNumber low = even * ReducerNumber(0x91BAC0);
        const Word result = Store64((argument + high) + low);
        *output = Store64(ExtendedNumber64(result));
        return next & 7;
    }

    unsigned short previous, extended;
    __asm {
        fnstcw previous
    }
    extended = previous | 0x300;
    if ((previous & 0x300) != 0x300) {
        __asm {
            fldcw extended
        }
    }
    const int partition = static_cast<int>(exponent) - 68;
    const unsigned index = static_cast<unsigned>(partition / 28);
    const ExtendedNumber argument = ExtendedNumber32(input);
    ExtendedNumber high = ExtendedNumber64(ReducerCoefficients[index]) * argument;
    if (partition >= static_cast<int>(index * 28 + 19)) {
        const Word chopped = Store64(high) & 0xFFFFFFFF00000000ull;
        high = high - ExtendedNumber64(chopped);
    }
    const ExtendedNumber low = argument * ExtendedNumber64(ReducerCoefficients[index + 1]);
    const ExtendedNumber sum = high + low;
    const ExtendedNumber magic = ReducerNumber(0x91BAA8);
    const Word biased = Store64(magic + sum);
    ExtendedNumber rounded = ExtendedNumber64(biased) - magic;
    unsigned quantum = static_cast<unsigned>(biased);
    if (Greater(rounded, sum)) {
        rounded = rounded + ReducerNumber(0x91BA88);
        --quantum;
    }
    const ExtendedNumber remainderHigh = high - rounded;
    const ExtendedNumber third = ExtendedNumber64(ReducerCoefficients[index + 2]) * argument;
    const ExtendedNumber integerCorrection = ReducerNumber(0x91BA90 + (quantum & 1) * 8);
    const ExtendedNumber remainder = (third + (low + (remainderHigh + integerCorrection)))
        + argument * ExtendedNumber64(ReducerCoefficients[index + 3]);
    const Word result = Store64(remainder * ReducerNumber(0x91BAA0));
    if ((previous & 0x300) != 0x300) {
        __asm {
            fldcw previous
        }
    }
    *output = Store64(ExtendedNumber64(result));
    return (quantum + 1) & 7;
}

namespace {

static __m128d Vector(Word value)
{
    return _mm_castsi128_pd(_mm_set_epi32(0, 0,
        static_cast<int>(value >> 32), static_cast<int>(value)));
}

static __m128 FloatVector(unsigned value)
{
    return _mm_castsi128_ps(_mm_cvtsi32_si128(static_cast<int>(value)));
}

static unsigned FloatWord(__m128 value)
{
    return static_cast<unsigned>(_mm_cvtsi128_si32(_mm_castps_si128(value)));
}

static unsigned LoadFloat(unsigned value)
{
    return Store32(ExtendedNumber32(value));
}

static unsigned TrigSimd(unsigned input, bool sine)
{
    const unsigned magnitude = input & 0x7FFFFFFF;
    const unsigned short range = static_cast<unsigned short>((magnitude >> 16) - 0x80);
    if (range <= 0x457F) {
        const Word* coefficients = sine ? SinSimdCoefficients : CosSimdCoefficients;
        const unsigned shift = sine ? 1 : 0;
        const __m128 original = FloatVector(input);
        __m128 quantum = _mm_mul_ss(FloatVector(static_cast<unsigned>(coefficients[10 + shift])), original);
        const int integer = _mm_cvtss_si32(quantum);
        __m128d argument = _mm_cvtss_sd(_mm_setzero_pd(), original);
        const __m128 bias = FloatVector(static_cast<unsigned>(coefficients[11 + shift]));
        quantum = _mm_sub_ss(_mm_add_ss(quantum, bias), bias);
        const Word signBits = input & 0x80000000u;
        const Word signEncoding = (signBits << 32) ^ (signBits << 29);
        const Word encodedQuantum = static_cast<Word>(FloatWord(quantum)) << 29;
        const unsigned index = (static_cast<unsigned>(integer) + (sine ? 0x1C7600 : 0x1C7610)) & 63;
        const __m128d high = _mm_mul_sd(Vector(coefficients[9 + shift] ^ signEncoding), Vector(encodedQuantum));
        __m128d low = _mm_mul_sd(Vector(coefficients[0] ^ signEncoding), Vector(encodedQuantum));
        argument = _mm_sub_sd(argument, high);
        low = _mm_add_sd(low, argument);
        __m128d squared = _mm_mul_sd(argument, argument);
        __m128d even = _mm_mul_sd(Vector(coefficients[8 + shift]), squared);
        __m128d odd = _mm_mul_sd(Vector(coefficients[7 + shift]), squared);
        squared = _mm_mul_sd(squared, squared);
        even = _mm_add_sd(even, Vector(coefficients[4 + shift]));
        const __m128d evenFourth = _mm_mul_sd(Vector(coefficients[6 + shift]), squared);
        odd = _mm_add_sd(odd, Vector(coefficients[4 + shift]));
        const __m128d oddFourth = _mm_mul_sd(Vector(coefficients[5 + shift]), squared);
        even = _mm_add_sd(even, evenFourth);
        odd = _mm_add_sd(odd, oddFourth);
        const __m128d base = _mm_mul_sd(Vector(SimdGrid[index * 2]), even);
        low = _mm_mul_sd(low, Vector(SimdGrid[index * 2 + 1]));
        low = _mm_mul_sd(low, odd);
        return LoadFloat(FloatWord(_mm_cvtsd_ss(_mm_setzero_ps(), _mm_add_sd(base, low))));
    }
    if (static_cast<short>(range) <= 0x457F) {
        const __m128d argument = _mm_cvtss_sd(_mm_setzero_pd(), FloatVector(input));
        const __m128d result = sine ? _mm_mul_sd(argument, Vector(SinSimdCoefficients[4]))
            : _mm_sub_sd(Vector(CosSimdCoefficients[4]), _mm_mul_sd(argument, argument));
        return LoadFloat(FloatWord(_mm_cvtsd_ss(_mm_setzero_ps(), result)));
    }
    if ((input & 0x7F800000) == 0x7F800000) {
        const ExtendedNumber argument = ExtendedNumber32(input);
        return Store32(argument - argument);
    }
    FloatSineCosineWords result{};
    EvaluateFloatSineCosine(input, &result, sine ? 2 : 1);
    return LoadFloat(sine ? result.sine : result.cosine);
}

enum class PolynomialSource { BaselineCos, BaselineSin, Selector };

static ExtendedNumber ColdCoefficient(PolynomialSource source, bool cosine, unsigned index)
{
    if (source == PolynomialSource::Selector) {
        return SelectorNumber((cosine ? 0x91B930 : 0x91B8F0) + index * 8);
    }
    return BaselineNumber(source == PolynomialSource::BaselineSin,
        (cosine ? 0x40 : 0x10) + index * 8);
}

static ExtendedNumber ColdCorrection(PolynomialSource source, bool cosine,
    const ExtendedNumber& squared, const ExtendedNumber& fourth, bool upperFirst)
{
    ExtendedNumber upper = ColdCoefficient(source, cosine, 5) * fourth
        + ColdCoefficient(source, cosine, 3);
    upper = (upper * fourth + ColdCoefficient(source, cosine, 1)) * fourth;
    ExtendedNumber lower = ColdCoefficient(source, cosine, 4) * fourth
        + ColdCoefficient(source, cosine, 2);
    lower = squared * (fourth * lower + ColdCoefficient(source, cosine, 0));
    return upperFirst ? upper + lower : lower + upper;
}

static ExtendedNumber ColdHorner(PolynomialSource source, bool cosine,
    const ExtendedNumber& squared)
{
    ExtendedNumber result = ColdCoefficient(source, cosine, 5) * squared
        + ColdCoefficient(source, cosine, 4);
    for (int index = 3; index >= 0; --index) {
        result = result * squared + ColdCoefficient(source, cosine, static_cast<unsigned>(index));
    }
    return result * squared;
}

struct QuarterBases {
    ExtendedNumber sine;
    ExtendedNumber cosine;
};

static QuarterBases GridBases(int quantum)
{
    const unsigned index = static_cast<unsigned>(quantum) & 127;
    const bool swapped = ((quantum >> 6) & 2) != 0;
    const unsigned sineIndex = swapped ? 128 - index : index;
    const unsigned cosineIndex = swapped ? index : 128 - index;
    const unsigned sineSign = static_cast<unsigned>(quantum >> 8) & 1;
    const unsigned cosineSign = static_cast<unsigned>(((quantum >> 6) + 2) >> 2) & 1;
    return {ExtendedNumber64(QuarterWave[sineIndex]) * SignedUnit(sineSign),
        ExtendedNumber64(QuarterWave[cosineIndex]) * SignedUnit(cosineSign)};
}

} // namespace

std::uint32_t CosFloatSimd(std::uint32_t input)
{
    return TrigSimd(input, false);
}

std::uint32_t SinFloatSimd(std::uint32_t input)
{
    return TrigSimd(input, true);
}

void EvaluateFloatSineCosine(std::uint32_t input, FloatSineCosineWords* output,
    unsigned selection)
{
    const unsigned magnitude = input & 0x7FFFFFFF;
    const unsigned sign = input >> 31;
    if (magnitude < 0x4BC90FDB) {
        const GridReduction reduced = ReduceGrid256(magnitude);
        const ExtendedNumber squared = reduced.residual * reduced.residual;
        const ExtendedNumber fourth = squared * squared;
        const QuarterBases bases = GridBases(reduced.quantum);
        const ExtendedNumber sinCorrection = (SelectorNumber(0x91B990) * squared
            + SelectorNumber(0x91B998) * fourth) * reduced.residual;
        const ExtendedNumber cosCorrection = squared * SelectorNumber(0x91B9A0)
            + fourth * SelectorNumber(0x91B9A8);
        if ((selection & 3) == 3) {
            const ExtendedNumber sinCross = bases.cosine * sinCorrection;
            const ExtendedNumber cosCross = sinCorrection * bases.sine;
            const ExtendedNumber sinFourth = bases.sine * cosCorrection;
            const ExtendedNumber cosFourth = cosCorrection * bases.cosine;
            const ExtendedNumber leadingSine = bases.cosine * reduced.residual + bases.sine;
            output->sine = Store32((leadingSine + (sinCross + sinFourth)) * SignedUnit(sign));
            const ExtendedNumber leadingCosine = bases.sine * Negate(reduced.residual) + bases.cosine;
            output->cosine = Store32(leadingCosine + (cosFourth - cosCross));
            return;
        }
        const Word storedResidual = Store64(reduced.residual);
        if (selection & 2) {
            const ExtendedNumber leading = reduced.residual * bases.cosine + bases.sine;
            const ExtendedNumber correction = bases.cosine * sinCorrection + bases.sine * cosCorrection;
            output->sine = Store32((leading + correction) * SignedUnit(sign));
        }
        if (selection & 1) {
            const ExtendedNumber correction = cosCorrection * bases.cosine - sinCorrection * bases.sine;
            const ExtendedNumber leading = bases.sine * Negate(ExtendedNumber64(storedResidual)) + bases.cosine;
            output->cosine = Store32(leading + correction);
        }
        return;
    }
    Word residualWord;
    const unsigned octant = ReduceFloatPiOverTwo(magnitude, &residualWord);
    const ExtendedNumber residual = ExtendedNumber64(residualWord);
    const ExtendedNumber squared = residual * residual;
    const unsigned sineSign = sign ^ ((octant >> 2) & 1);
    const unsigned cosineSign = ((octant + 2) >> 2) & 1;
    const bool swapped = (octant & 2) != 0;
    if ((selection & 3) == 3) {
        const ExtendedNumber sine = residual + ColdHorner(PolynomialSource::Selector, false, squared) * residual;
        const ExtendedNumber cosine = ColdHorner(PolynomialSource::Selector, true, squared) + ReducerNumber(0x91B9B0);
        output->sine = Store32((swapped ? cosine : sine) * SignedUnit(sineSign));
        output->cosine = Store32((swapped ? sine : cosine) * SignedUnit(cosineSign));
        return;
    }
    const ExtendedNumber fourth = squared * squared;
    if (selection & 2) {
        const ExtendedNumber correction = ColdCorrection(PolynomialSource::Selector, swapped,
            squared, fourth, swapped);
        const ExtendedNumber result = swapped ? correction + ReducerNumber(0x91B9B0)
            : residual + correction * residual;
        output->sine = Store32(result * SignedUnit(sineSign));
    } else if (selection & 1) {
        const ExtendedNumber correction = ColdCorrection(PolynomialSource::Selector, !swapped,
            squared, fourth, true);
        const ExtendedNumber result = swapped ? residual + correction * residual
            : correction + ReducerNumber(0x91B9B0);
        output->cosine = Store32(result * SignedUnit(cosineSign));
    }
}

namespace {

static unsigned TrigBaseline(unsigned input, bool sine)
{
    const unsigned magnitude = input & 0x7FFFFFFF;
    const unsigned sign = input >> 31;
    if (magnitude >= 0x7F800000) {
        if (magnitude == 0x7F800000) {
            const unsigned infinity = BaselineScalar(sine, sine ? 0xFC : 0xF4);
            const unsigned zero = BaselineScalar(sine, sine ? 0x100 : 0xF8);
            return Store32(ExtendedNumber32(infinity) * ExtendedNumber32(zero));
        }
        return Store32(ExtendedNumber32(input) * ExtendedNumber32(
            BaselineScalar(sine, sine ? 0xF8 : 0xF0)));
    }
    if (magnitude >= 0x4BC90FDB) {
        Word residualWord;
        unsigned octant = ReduceFloatPiOverTwo(magnitude, &residualWord);
        if (!sine) {
            octant += 2;
        }
        const unsigned resultSign = ((octant >> 2) & 1) ^ (sine ? sign : 0);
        const bool cosine = (octant & 2) != 0;
        const ExtendedNumber residual = ExtendedNumber64(residualWord);
        const ExtendedNumber squared = residual * residual;
        const ExtendedNumber fourth = squared * squared;
        const PolynomialSource source = sine ? PolynomialSource::BaselineSin : PolynomialSource::BaselineCos;
        const ExtendedNumber correction = ColdCorrection(source, cosine, squared, fourth, cosine);
        const ExtendedNumber unit = SignedUnit(resultSign);
        if (cosine) {
            return Store32(correction * unit + unit);
        }
        const ExtendedNumber signedResidual = residual * unit;
        return Store32(signedResidual + correction * signedResidual);
    }
    if (magnitude >= 0x3F490FDB) {
        const GridReduction reduced = ReduceGrid256(magnitude);
        const QuarterBases bases = GridBases(reduced.quantum);
        const ExtendedNumber squared = reduced.residual * reduced.residual;
        if (sine) {
            const ExtendedNumber sinePolynomial = (BaselineNumber(true, 0xA8) * squared
                + BaselineNumber(true, 0xA0)) * bases.sine;
            const ExtendedNumber cosinePolynomial = (BaselineNumber(true, 0xB8) * squared
                + BaselineNumber(true, 0xB0)) * reduced.residual;
            const ExtendedNumber cross = cosinePolynomial * bases.cosine;
            const ExtendedNumber leading = reduced.residual * bases.cosine;
            const ExtendedNumber correction = (cross + sinePolynomial) * squared;
            return Store32((leading + (bases.sine + correction)) * SignedUnit(sign));
        }
        const ExtendedNumber sinePolynomial = (BaselineNumber(false, 0xA8) * squared
            + BaselineNumber(false, 0xA0)) * reduced.residual * bases.sine;
        const ExtendedNumber cosinePolynomial = BaselineNumber(false, 0xB8) * squared
            + BaselineNumber(false, 0xB0);
        const ExtendedNumber leading = bases.sine * Negate(reduced.residual);
        const ExtendedNumber correction = (cosinePolynomial * bases.cosine - sinePolynomial) * squared;
        return Store32(bases.cosine + (leading + correction));
    }
    const ExtendedNumber argument = ExtendedNumber32(input);
    if (magnitude >= 0x3D000000) {
        const ExtendedNumber squared = argument * argument;
        const ExtendedNumber fourth = squared * squared;
        const ExtendedNumber upper = (BaselineNumber(sine, 0xD8) * fourth
            + BaselineNumber(sine, 0xC8)) * fourth;
        const ExtendedNumber lower = squared * (fourth * (BaselineNumber(sine, 0xE0) * fourth
            + BaselineNumber(sine, 0xD0)) + BaselineNumber(sine, 0xC0));
        const ExtendedNumber correction = lower + upper;
        return sine ? Store32(argument + correction * argument)
            : Store32(correction + BaselineNumber(false, 0xE8));
    }
    if (magnitude >= 0x32000000) {
        const ExtendedNumber squared = argument * argument;
        if (sine) {
            const ExtendedNumber correction = (BaselineNumber(true, 0xB8) * squared
                + BaselineNumber(true, 0xB0)) * squared;
            return Store32(argument + correction * argument);
        }
        const ExtendedNumber fourth = squared * squared;
        return Store32(squared * BaselineNumber(false, 0xB0)
            + fourth * BaselineNumber(false, 0xB8) + BaselineNumber(false, 0xE8));
    }
    if (!sine) {
        return Store32(BaselineNumber(false, 0xE8) - ExtendedNumber32(magnitude));
    }
    if (magnitude >= 0x800000) {
        const ExtendedNumber signedTiny = ExtendedNumber32(BaselineScalar(true, 0xF0 + sign * 4));
        return Store32(signedTiny * ExtendedNumber32(BaselineScalar(true, 0x108)) + argument);
    }
    if (magnitude != 0) {
        const ExtendedNumber signedTiny = ExtendedNumber32(BaselineScalar(true, 0xF0 + sign * 4));
        const ExtendedNumber product = signedTiny * ExtendedNumber32(BaselineScalar(true, 0x104));
        const unsigned discarded = Store32(product);
        (void)discarded;
        return Store32(argument - product);
    }
    return Store32(argument);
}

} // namespace

std::uint32_t CosFloatBaseline(std::uint32_t input)
{
    return TrigBaseline(input, false);
}

std::uint32_t SinFloatBaseline(std::uint32_t input)
{
    return TrigBaseline(input, true);
}

} // namespace lrc::math
