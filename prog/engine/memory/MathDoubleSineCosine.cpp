#include "MathDoubleSineCosine.h"
#include "MathDoubleSineCosineTables.h"
#include <emmintrin.h>
#include <cstring>

namespace lrc::math {
namespace {
using Word = std::uint64_t;
using namespace double_sincos_tables;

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

static ExtendedNumber ExtendedLiteral(const Word* words)
{
    ExtendedNumber value;
    std::memcpy(value.bytes, words, sizeof value.bytes);
    return value;
}

static ExtendedNumber ExtendedArgument(ExtendedMathArgument argument)
{
    ExtendedNumber value;
    std::memcpy(value.bytes, &argument, sizeof value.bytes);
    return value;
}

static ExtendedMathArgument ArgumentOf(const ExtendedNumber& value)
{
    ExtendedMathArgument argument{};
    std::memcpy(&argument, value.bytes, sizeof value.bytes);
    return argument;
}

static ExtendedNumber ReducerConstant(unsigned address)
{
    return ExtendedNumber64(ReducerCoefficients[(address - 0x91DDD0) / 8]);
}

struct CompensatedRemainder {
    ExtendedNumber low;
    ExtendedNumber high;
};

// Subtract one split pi/4 product and retain the arithmetic rounding residue.
static void SubtractCompensated(CompensatedRemainder& value,
    const ExtendedNumber& product)
{
    const ExtendedNumber high = value.high - product;
    const ExtendedNumber recovered = value.high - high;
    const ExtendedNumber error = recovered - product;
    value.low = value.low + error;
    value.high = high;
}

} // namespace

namespace {

static ExtendedNumber ReducerChunk(unsigned index)
{
    return ExtendedLiteral(ReducerChunks80 + index * 2);
}

static void AddCompensated(CompensatedRemainder& value,
    const ExtendedNumber& term)
{
    const ExtendedNumber high = value.high + term;
    const ExtendedNumber recovered = value.high - high;
    const ExtendedNumber error = term + recovered;
    value.low = value.low + error;
    value.high = high;
}

static CompensatedRemainder SplitWithMagic(const ExtendedNumber& value)
{
    const ExtendedNumber product = ReducerConstant(0x91DDF8) * value;
    const ExtendedNumber biased = value + product;
    const ExtendedNumber high = biased - product;
    return {value - high, high};
}

static unsigned ExtractIntegerBits(ExtendedMathArgument* value)
{
    const unsigned exponent = value->signExponent & 0x7FFF;
    const unsigned upper = static_cast<unsigned>(value->significand >> 32);
    unsigned lower = static_cast<unsigned>(value->significand);
    if (exponent < 0x401F) {
        const unsigned shift = (0x401E - exponent) & 31;
        const unsigned integer = upper >> shift;
        value->significand = static_cast<Word>(integer << shift) << 32;
        return integer;
    }
    const unsigned shift = (0x403E - exponent) & 31;
    const unsigned lowInteger = lower >> shift;
    lower = lowInteger << shift;
    value->significand = (static_cast<Word>(upper) << 32) | lower;
    return (upper << ((32 - shift) & 31)) | lowInteger;
}

static void StoreReduction(const CompensatedRemainder& value,
    DoubleReductionWords* output)
{
    const ExtendedNumber sum = value.low + value.high;
    const ExtendedNumber scaled = ReducerConstant(0x91DE58) * sum;
    const ExtendedNumber rounded = (sum + scaled) - scaled;
    output->high = Store64(rounded);
    output->low = Store64((value.high - rounded) + value.low);
}

} // namespace

unsigned ReduceExtendedPiOverTwo(ExtendedMathArgument input, unsigned mode,
    DoubleReductionWords* output)
{
    const unsigned exponent = input.signExponent & 0x7FFF;
    const ExtendedNumber argument = ExtendedArgument(input);
    if (exponent < 0x401D) {
        const ExtendedNumber scaled = ReducerConstant(0x91DE10) * argument;
        const ExtendedMathArgument product = ArgumentOf(scaled);
        const unsigned shift = (0x401E - (product.signExponent & 0x7FFF)) & 31;
        unsigned quantum = static_cast<unsigned>(product.significand >> 32) >> shift;
        const unsigned reductionInteger = mode == 0 ? (quantum + 1) & 0xFFFFFFFEu
            : quantum + ((quantum + mode) & 1);
        if (mode != 0) quantum += mode;
        const ExtendedNumber integer = Integer(static_cast<int>(reductionInteger));
        const unsigned first = exponent < 0x4010 ? 0x91DE40 : 0x91DE18;
        const ExtendedNumber leading = argument - ReducerConstant(first) * integer;
        CompensatedRemainder residual = SplitWithMagic(leading);
        SubtractCompensated(residual, ReducerConstant(first + 8) * integer);
        SubtractCompensated(residual, integer * ReducerConstant(first + 16));
        if (exponent >= 0x4010) {
            SubtractCompensated(residual, ReducerConstant(0x91DE30) * integer);
            SubtractCompensated(residual, integer * ReducerConstant(0x91DE38));
        }
        StoreReduction(residual, output);
        return quantum;
    }

    const ExtendedNumber scaled = argument * ReducerConstant(0x91DDE0);
    ExtendedMathArgument choppedArgument = ArgumentOf(scaled);
    choppedArgument.significand &= 0xFFFFFFFF00000000ull;
    const ExtendedNumber argumentHigh = ExtendedArgument(choppedArgument);
    const ExtendedNumber argumentLow = scaled - argumentHigh;
    const int partition = static_cast<int>(exponent) - 0x4021;
    int index = partition / 31;
    CompensatedRemainder residual {ExtendedNumber64(0), ExtendedNumber64(0)};
    if (partition - index * 31 >= 17) {
        const ExtendedNumber first = ReducerChunk(static_cast<unsigned>(index)) * argumentLow;
        const ExtendedNumber second = ReducerChunk(static_cast<unsigned>(index + 1)) * argumentHigh;
        const ExtendedNumber high = first + second;
        const ExtendedNumber low = second + (first - high);
        ExtendedMathArgument integerPart = ArgumentOf(low + high);
        integerPart.significand &= 0xFFFFFFFFFF000000ull;
        residual = {low, high - ExtendedArgument(integerPart)};
        ++index;
    }
    const unsigned chunk = static_cast<unsigned>(index);
    AddCompensated(residual, ReducerChunk(chunk) * argumentLow);
    AddCompensated(residual, argumentHigh * ReducerChunk(chunk + 1));
    const ExtendedNumber tailLow = ReducerChunk(chunk + 1) * argumentLow;
    const ExtendedNumber tailHigh = argumentHigh * ReducerChunk(chunk + 2);
    const ExtendedNumber total = ((residual.low + residual.high) + tailLow) + tailHigh;
    ExtendedMathArgument integerPart = ArgumentOf(total);
    unsigned quantum = ExtractIntegerBits(&integerPart);

    const ExtendedNumber difference = residual.high - ExtendedArgument(integerPart);
    const ExtendedNumber high = residual.low + difference;
    const ExtendedNumber low = residual.low + (difference - high);
    quantum += mode;
    residual = {low, high + ReducerConstant(0x91DDD0 + (quantum & 1) * 8)};
    AddCompensated(residual, tailLow);
    AddCompensated(residual, tailHigh);
    AddCompensated(residual, ReducerChunk(chunk + 2) * argumentLow);
    AddCompensated(residual, argumentHigh * ReducerChunk(chunk + 3));
    AddCompensated(residual, ReducerChunk(chunk + 3) * argumentLow);
    AddCompensated(residual, argumentHigh * ReducerChunk(chunk + 4));
    AddCompensated(residual, ReducerChunk(chunk + 4) * argumentLow
        + argumentHigh * ReducerChunk(chunk + 5));
    AddCompensated(residual, argumentHigh * ReducerChunk(chunk + 6)
        + ReducerChunk(chunk + 5) * argumentLow);
    const ExtendedNumber last = argumentLow * ReducerChunk(chunk + 6)
        + argumentHigh * ReducerChunk(chunk + 7);
    const ExtendedNumber leading = residual.high + last;
    const CompensatedRemainder split = SplitWithMagic(leading);
    const ExtendedNumber trailing = last + (residual.high - split.high);
    const ExtendedNumber correction = residual.low + trailing;
    CompensatedRemainder reduced {
        ReducerConstant(0x91DE00) * correction
            + (correction + split.high) * ReducerConstant(0x91DE08),
        ReducerConstant(0x91DE00) * split.high
    };
    StoreReduction(reduced, output);
    return quantum;
}


namespace {

class ExtendedPrecisionGuard {
public:
    ExtendedPrecisionGuard()
    {
        unsigned short previous;
        __asm { fnstcw previous }
        previous_ = previous;
        const unsigned short extended = previous | 0x300;
        changed_ = (previous & 0x300) != 0x300;
        if (changed_) {
            __asm { fldcw extended }
        }
    }
    void RetainExtendedPrecision()
    {
        changed_ = false;
    }
    ~ExtendedPrecisionGuard()
    {
        if (changed_) {
            const unsigned short previous = previous_;
            __asm { fldcw previous }
        }
    }
private:
    unsigned short previous_;
    bool changed_;
};

static ExtendedNumber SelectorConstant(unsigned address)
{
    return ExtendedNumber64(SelectorCoefficients[(address - 0x91BBE0) / 8]);
}

static ExtendedNumber PolynomialCoefficient(bool cosine, unsigned index)
{
    return ExtendedLiteral((cosine ? CosPolynomial80 : SinPolynomial80) + index * 2);
}

static ExtendedNumber HornerCorrection(bool cosine, const ExtendedNumber& squared)
{
    ExtendedNumber result = PolynomialCoefficient(cosine, 7) * squared;
    for (int index = 6; index >= 0; --index) {
        result = (result + PolynomialCoefficient(cosine, static_cast<unsigned>(index))) * squared;
    }
    return result;
}

static ExtendedNumber SplitCorrection(bool cosine, const ExtendedNumber& squared,
    const ExtendedNumber& fourth, bool upperFirst)
{
    ExtendedNumber upper = PolynomialCoefficient(cosine, 7) * fourth;
    ExtendedNumber lower = PolynomialCoefficient(cosine, 6) * fourth;
    for (int index = 5; index >= 1; index -= 2) {
        upper = (upper + PolynomialCoefficient(cosine, static_cast<unsigned>(index))) * fourth;
        lower = lower + PolynomialCoefficient(cosine, static_cast<unsigned>(index - 1));
        if (index != 1) lower = lower * fourth;
    }
    lower = lower * squared;
    return upperFirst ? upper + lower : lower + upper;
}

static ExtendedNumber SignedDoubleUnit(unsigned sign)
{
    return SelectorConstant(0x91BC30 + (sign & 1) * 8);
}

static unsigned ScaledInteger(Word scaled)
{
    const unsigned high = static_cast<unsigned>(scaled >> 32);
    const unsigned exponent = high >> 20;
    const unsigned significand = (high & 0xFFFFF) | 0x100000;
    if (high < 0x41400000) return significand >> ((0x413 - exponent) & 31);
    return (significand << ((exponent - 0x413) & 31))
        | (static_cast<unsigned>(scaled) >> ((0x433 - exponent) & 31));
}

struct ModerateReduction {
    ExtendedNumber residual;
    unsigned quantum;
};

static ModerateReduction ReduceModerateDouble(Word magnitude, Word scaledWord)
{
    const unsigned high = static_cast<unsigned>(magnitude >> 32);
    const unsigned quantum = ScaledInteger(scaledWord) + 1;
    const ExtendedNumber integer = Integer(static_cast<int>(quantum & 0xFFFFFFFEu));
    ExtendedNumber residual = ExtendedNumber64(magnitude);
    if (high < 0x41400000) {
        residual = residual + SelectorConstant(0x91BC10) * integer;
        residual = residual + SelectorConstant(0x91BC18) * integer;
        residual = residual + integer * SelectorConstant(0x91BC20);
    } else {
        residual = residual + SelectorConstant(0x91BBF0) * integer;
        residual = residual + SelectorConstant(0x91BBF8) * integer;
        residual = residual + SelectorConstant(0x91BC00) * integer;
        residual = residual + integer * SelectorConstant(0x91BC08);
    }
    return {residual, quantum};
}

} // namespace

void EvaluateDoubleSineCosine(Word input, DoubleSineCosineWords* output,
    unsigned selection)
{
    const Word magnitude = input & 0x7FFFFFFFFFFFFFFFull;
    const unsigned high = static_cast<unsigned>(magnitude >> 32);
    const unsigned sign = static_cast<unsigned>(input >> 63);
    Word scaledWord = 0;
    if (high < 0x41D00000) {
        scaledWord = Store64(SelectorConstant(0x91BBE0) * ExtendedNumber64(magnitude));
    }
    ExtendedPrecisionGuard precision;
    ExtendedNumber residual;
    unsigned quantum;
    if (high < 0x41D00000) {
        const ModerateReduction reduced = ReduceModerateDouble(magnitude, scaledWord);
        residual = reduced.residual;
        quantum = reduced.quantum;
    } else {
        DoubleReductionWords reduced;
        quantum = ReduceExtendedPiOverTwo(ArgumentOf(ExtendedNumber64(magnitude)), 0, &reduced) + 1;
        residual = ExtendedNumber64(reduced.high) + ExtendedNumber64(reduced.low);
    }
    const unsigned sineSign = sign ^ ((quantum >> 2) & 1);
    const unsigned cosineSign = ((quantum + 2) >> 2) & 1;
    const bool swapped = (quantum & 2) != 0;
    if ((selection & 3) == 0) {
        // Original 7BC971 -> 7BCA88 bypasses the restoration path.
        precision.RetainExtendedPrecision();
        return;
    }
    const ExtendedNumber squared = residual * residual;
    if ((selection & 3) == 3) {
        const ExtendedNumber sineCorrection = HornerCorrection(false, squared);
        const ExtendedNumber cosineCorrection = HornerCorrection(true, squared);
        const ExtendedNumber sineUnit = SignedDoubleUnit(sineSign);
        const ExtendedNumber cosineUnit = SignedDoubleUnit(cosineSign);
        if (swapped) {
            const ExtendedNumber cosineLeading = residual * cosineUnit;
            const ExtendedNumber sine = sineUnit + cosineCorrection * sineUnit;
            const ExtendedNumber cosine = cosineLeading + sineCorrection * cosineLeading;
            output->cosine = Store64(cosine);
            output->sine = Store64(sine);
        } else {
            const ExtendedNumber sineLeading = sineUnit * residual;
            const ExtendedNumber sine = sineCorrection * sineLeading + sineLeading;
            const ExtendedNumber cosine = cosineUnit * cosineCorrection + cosineUnit;
            output->sine = Store64(sine);
            output->cosine = Store64(cosine);
        }
        return;
    }
    const ExtendedNumber fourth = squared * squared;
    if (selection & 2) {
        const ExtendedNumber correction = SplitCorrection(swapped, squared, fourth, !swapped);
        const ExtendedNumber unit = SignedDoubleUnit(sineSign);
        if (swapped) {
            output->sine = Store64(correction * unit + unit);
        } else {
            const ExtendedNumber leading = residual * unit;
            output->sine = Store64(leading + correction * leading);
        }
    } else {
        const ExtendedNumber correction = SplitCorrection(!swapped, squared, fourth, swapped);
        const ExtendedNumber unit = SignedDoubleUnit(cosineSign);
        if (swapped) {
            const ExtendedNumber leading = residual * unit;
            output->cosine = Store64(leading + correction * leading);
        } else {
            output->cosine = Store64(correction * unit + unit);
        }
    }
}


namespace {

static __m128d ScalarVector(Word word)
{
    return _mm_castsi128_pd(_mm_set_epi32(0, 0,
        static_cast<int>(word >> 32), static_cast<int>(word)));
}

static __m128d PairVector(const Word* words)
{
    return _mm_castsi128_pd(_mm_loadu_si128(reinterpret_cast<const __m128i*>(words)));
}

static Word VectorWord(__m128d value)
{
    Word word;
    _mm_storel_epi64(reinterpret_cast<__m128i*>(&word), _mm_castpd_si128(value));
    return word;
}

static Word LoadDoubleWord(Word word)
{
    return Store64(ExtendedNumber64(word));
}

static Word TrigDoubleSimd(Word input, bool sine)
{
    const Word magnitude = input & 0x7FFFFFFFFFFFFFFFull;
    const unsigned short range = static_cast<unsigned short>((magnitude >> 48) - 0x3030);
    const Word* coefficients = sine ? SinSimdCoefficients : CosSimdCoefficients;
    const __m128d argument = ScalarVector(input);
    if (range > 0x10C5) {
        if (static_cast<short>(range) <= 0x10C5) {
            if (!sine) {
                return LoadDoubleWord(VectorWord(_mm_sub_sd(ScalarVector(coefficients[11]),
                    ScalarVector(magnitude))));
            }
            if ((range >> 4) != 0xCFD) {
                __m128d forceFlags = _mm_mul_sd(ScalarVector(coefficients[12]), argument);
                forceFlags = _mm_sub_sd(forceFlags, argument);
                forceFlags = _mm_mul_sd(forceFlags, ScalarVector(coefficients[11]));
                // The original evaluates this expression for its exception flags,
                // then returns the unchanged argument through an x87 load.
                volatile Word discarded = VectorWord(forceFlags);
                (void)discarded;
            }
            return LoadDoubleWord(input);
        }
        if ((magnitude >> 52) == 0x7FF) {
            return Store64(ExtendedNumber64(input) - ExtendedNumber64(input));
        }
        DoubleSineCosineWords result{};
        EvaluateDoubleSineCosine(input, &result, sine ? 2 : 1);
        return LoadDoubleWord(sine ? result.sine : result.cosine);
    }

    const unsigned shift = sine ? 1 : 0;
    __m128d scaled = _mm_mul_sd(ScalarVector(coefficients[15 + shift]), argument);
    const int integer = _mm_cvtsd_si32(scaled);
    const __m128d magic = ScalarVector(coefficients[14 + shift]);
    scaled = _mm_sub_sd(_mm_add_sd(scaled, magic), magic);
    const __m128d highProduct = _mm_mul_sd(ScalarVector(coefficients[13 + shift]), scaled);
    const __m128d quantum = _mm_unpacklo_pd(scaled, scaled);
    const __m128d secondProduct = _mm_mul_pd(PairVector(coefficients + 8), quantum);
    const __m128d firstResidual = _mm_sub_sd(argument, highProduct);
    __m128d residual = _mm_sub_sd(_mm_sub_sd(argument, highProduct), secondProduct);
    const __m128d residualError = _mm_sub_sd(_mm_sub_sd(firstResidual, residual), secondProduct);
    __m128d thirdProduct = _mm_mul_sd(quantum, ScalarVector(coefficients[12 + shift]));
    thirdProduct = _mm_sub_sd(thirdProduct, residualError);
    __m128d packedResidual = _mm_sub_pd(_mm_unpacklo_pd(firstResidual, firstResidual), secondProduct);
    const unsigned index = (static_cast<unsigned>(integer) + (sine ? 0x1C7600 : 0x1C7610)) & 63;
    const Word* grid = SimdGrid + index * 4;
    __m128d derivative = _mm_mul_sd(ScalarVector(grid[1]), residual);
    __m128d odd = _mm_mul_pd(PairVector(coefficients + 6), _mm_unpacklo_pd(firstResidual, firstResidual));
    odd = _mm_mul_pd(odd, packedResidual);
    __m128d squared = _mm_mul_pd(packedResidual, packedResidual);
    __m128d base = _mm_add_sd(PairVector(grid), ScalarVector(grid[3]));
    derivative = _mm_sub_sd(derivative, base);
    base = _mm_mul_sd(base, residual);
    __m128d tail = _mm_mul_sd(ScalarVector(grid[3]), residual);
    __m128d even = _mm_mul_pd(PairVector(coefficients + 4), squared);
    base = _mm_mul_pd(base, squared);
    const __m128d fourth = _mm_mul_pd(squared, squared);
    odd = _mm_add_pd(odd, PairVector(coefficients + 2));
    even = _mm_add_pd(even, PairVector(coefficients));
    odd = _mm_mul_pd(odd, fourth);
    const __m128d savedTail = tail;
    tail = _mm_add_sd(tail, ScalarVector(grid[1]));
    thirdProduct = _mm_mul_pd(thirdProduct, derivative);
    const __m128d savedLeading = _mm_mul_sd(residual, ScalarVector(grid[0]));
    residual = _mm_add_sd(savedLeading, tail);
    odd = _mm_add_pd(odd, even);
    __m128d leadingError = _mm_sub_sd(ScalarVector(grid[1]), tail);
    tail = _mm_sub_sd(tail, residual);
    thirdProduct = _mm_add_sd(thirdProduct, ScalarVector(grid[2]));
    odd = _mm_mul_pd(odd, base);
    leadingError = _mm_add_sd(leadingError, savedTail);
    tail = _mm_add_sd(tail, savedLeading);
    thirdProduct = _mm_add_sd(thirdProduct, leadingError);
    thirdProduct = _mm_add_sd(thirdProduct, tail);
    thirdProduct = _mm_add_sd(thirdProduct, odd);
    thirdProduct = _mm_add_sd(thirdProduct, _mm_unpackhi_pd(odd, odd));
    residual = _mm_add_sd(residual, thirdProduct);
    return LoadDoubleWord(VectorWord(residual));
}

} // namespace

Word SinDoubleSimd(Word input)
{
    return TrigDoubleSimd(input, true);
}
Word CosDoubleSimd(Word input)
{
    return TrigDoubleSimd(input, false);
}


namespace {

static ExtendedNumber BaselineTail(bool sine, unsigned offset)
{
    return ExtendedNumber64((sine ? SinBaselineTail : CosBaselineTail)[offset / 8]);
}

static ExtendedNumber CompensatedSmallTrig(Word input, bool sine)
{
    const ExtendedNumber argument = ExtendedNumber64(input);
    const ExtendedNumber squared = argument * argument;
    const Word storedSquare = Store64(squared);
    (void)storedSquare;
    const ExtendedNumber fourth = squared * squared;
    const ExtendedNumber magic = BaselineTail(sine, 0x80);
    const Word biased = Store64(argument + magic);
    const ExtendedNumber highArgument = ExtendedNumber64(biased) - magic;
    const ExtendedNumber lowArgument = argument - highArgument;
    const ExtendedNumber upper = (BaselineTail(sine, 0xA8) * fourth
        + BaselineTail(sine, 0x98)) * fourth;
    const ExtendedNumber lower = squared * (fourth * BaselineTail(sine, 0xA0)
        + BaselineTail(sine, 0x90));
    const ExtendedNumber highSquare = highArgument * highArgument;
    const ExtendedNumber cross = highArgument * lowArgument;
    const ExtendedNumber lowProduct = argument * lowArgument;
    const ExtendedNumber squareRemainder = cross + lowProduct;
    if (sine) {
        const ExtendedNumber higherCorrection = (upper + lower) * argument;
        const ExtendedNumber cubeRemainder = squareRemainder * argument
            + lowArgument * highSquare;
        const ExtendedNumber highCube = highArgument * highSquare;
        const ExtendedNumber cubicRemainder = cubeRemainder * BaselineTail(true, 0xB0);
        const ExtendedNumber cubicLeading = highCube * BaselineTail(true, 0xB0);
        const ExtendedNumber correction = higherCorrection + cubicRemainder;
        const ExtendedNumber leading = argument + cubicLeading;
        const ExtendedNumber roundoff = (argument - leading) + cubicLeading;
        return (roundoff + correction) + leading;
    }
    const ExtendedNumber correction = (upper + lower)
        + squareRemainder * BaselineTail(false, 0xB0);
    const ExtendedNumber leadingCorrection = highSquare * BaselineTail(false, 0xB0);
    const ExtendedNumber one = BaselineTail(false, 0);
    const ExtendedNumber leading = one + leadingCorrection;
    const ExtendedNumber roundoff = leadingCorrection + (one - leading);
    return (roundoff + correction) + leading;
}

static Word SmallDoubleBaseline(Word input, bool sine)
{
    const Word magnitude = input & 0x7FFFFFFFFFFFFFFFull;
    const unsigned high = static_cast<unsigned>(magnitude >> 32);
    const unsigned sign = static_cast<unsigned>(input >> 63);
    const ExtendedNumber argument = ExtendedNumber64(input);
    if (high < 0x3C600000) {
        if (!sine) return Store64(BaselineTail(false, 0) - ExtendedNumber64(magnitude));
        if (high >= 0x00100000) {
            return Store64(Negate(BaselineTail(true, 0xE0))
                * BaselineTail(true, 0xE0 + sign * 8) + argument);
        }
        if (magnitude == 0) return Store64(argument);
        const ExtendedNumber product = BaselineTail(true, 0xE0 + sign * 8)
            * BaselineTail(true, 0xE0);
        const Word discarded = Store64(product);
        (void)discarded;
        return Store64(argument - product);
    }
    if (high >= 0x3FB00000) {
        ExtendedPrecisionGuard precision;
        const ExtendedNumber extendedArgument = ExtendedNumber64(input);
        const ExtendedNumber extendedSquare = extendedArgument * extendedArgument;
        const ExtendedNumber fourth = extendedSquare * extendedSquare;
        const ExtendedNumber correction = SplitCorrection(!sine, extendedSquare, fourth, true);
        return sine ? Store64(extendedArgument + correction * extendedArgument)
            : Store64(correction + BaselineTail(false, 0));
    }
    if (high >= 0x3F500000) return Store64(CompensatedSmallTrig(input, sine));
    const ExtendedNumber squared = argument * argument;
    if (high < 0x3E300000) {
        return sine ? Store64(argument - squared * argument)
            : Store64(BaselineTail(false, 0) - squared);
    }
    if (high < 0x3EF00000) {
        return sine ? Store64(argument + (squared * BaselineTail(true, 0xD0)) * argument)
            : Store64((BaselineTail(false, 0xD0) * argument) * argument + BaselineTail(false, 0));
    }
    {
        const ExtendedNumber correction = (BaselineTail(sine, 0xC8) * squared
            + BaselineTail(sine, 0xC0)) * squared;
        return sine ? Store64(correction * argument + argument)
            : Store64(correction + BaselineTail(false, 0));
    }
}

static Word TrigDoubleBaseline(Word input, bool sine)
{
    const Word magnitude = input & 0x7FFFFFFFFFFFFFFFull;
    const unsigned high = static_cast<unsigned>(magnitude >> 32);
    if (high < 0x3FE921FB) return SmallDoubleBaseline(input, sine);
    if (high >= 0x7FF00000) {
        if (magnitude == 0x7FF0000000000000ull) {
            return Store64(BaselineTail(sine, 0x10) * BaselineTail(sine, 0x20));
        }
        return Store64(ExtendedNumber64(input) * BaselineTail(sine, 0));
    }
    Word scaledWord = 0;
    if (high < 0x41D00000) {
        scaledWord = Store64(SelectorConstant(0x91BBE0) * ExtendedNumber64(magnitude));
    }
    ExtendedPrecisionGuard precision;
    unsigned quantum;
    ExtendedNumber residual;
    if (high < 0x41D00000) {
        const ModerateReduction reduced = ReduceModerateDouble(magnitude, scaledWord);
        quantum = reduced.quantum;
        residual = reduced.residual;
    } else {
        DoubleReductionWords reduced;
        quantum = ReduceExtendedPiOverTwo(ArgumentOf(ExtendedNumber64(magnitude)), 0, &reduced) + 1;
        residual = ExtendedNumber64(reduced.high) + ExtendedNumber64(reduced.low);
    }
    const bool swapped = (quantum & 2) != 0;
    const bool cosine = sine ? swapped : !swapped;
    const unsigned sign = sine ? static_cast<unsigned>(input >> 63) ^ ((quantum >> 2) & 1)
        : ((quantum + 2) >> 2) & 1;
    const ExtendedNumber squared = residual * residual;
    const ExtendedNumber fourth = squared * squared;
    const ExtendedNumber unit = SignedDoubleUnit(sign);
    const ExtendedNumber correction = SplitCorrection(cosine, squared, fourth, !cosine);
    if (cosine) return Store64(correction * unit + unit);
    const ExtendedNumber leading = residual * unit;
    return Store64(leading + correction * leading);
}

} // namespace

Word SinDoubleBaseline(Word input)
{
    return TrigDoubleBaseline(input, true);
}

Word CosDoubleBaseline(Word input)
{
    return TrigDoubleBaseline(input, false);
}

} // namespace lrc::math
