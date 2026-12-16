#include "MathTangent.h"
#include "MathTangentTables.h"
#include "MathFloatSineCosine.h"
#include "MathDoubleSineCosine.h"
#include <cstring>
#include <emmintrin.h>

namespace lrc::math {
namespace {
// Keep x87 values in their actual register representation between operations.
// MSVC double would discard the additional eleven significand bits.
struct ExtendedNumber { unsigned char bytes[10]; };

static ExtendedNumber From32(std::uint32_t bits)
{
    ExtendedNumber result;
    __asm { fld dword ptr bits
            fstp tbyte ptr result }
    return result;
}

static ExtendedNumber From64(std::uint64_t bits)
{
    ExtendedNumber result;
    __asm { fld qword ptr bits
            fstp tbyte ptr result }
    return result;
}

static std::uint64_t Store64(const ExtendedNumber& value)
{
    std::uint64_t result;
    const auto* source = &value;
    __asm { mov eax, source
            fld tbyte ptr [eax]
            fstp qword ptr result }
    return result;
}

static std::uint32_t Store32(const ExtendedNumber& value)
{
    std::uint32_t result;
    const auto* source = &value;
    __asm { mov eax, source
            fld tbyte ptr [eax]
            fstp dword ptr result }
    return result;
}

static ExtendedNumber Integer(int value)
{
    ExtendedNumber result;
    __asm { fild value
            fstp tbyte ptr result }
    return result;
}

static ExtendedNumber operator+(const ExtendedNumber& left, const ExtendedNumber& right)
{
    ExtendedNumber result;
    const auto* a = &left;
    const auto* b = &right;
    __asm { mov eax, a
            fld tbyte ptr [eax]
            mov eax, b
            fld tbyte ptr [eax]
            faddp st(1), st(0)
            fstp tbyte ptr result }
    return result;
}

static ExtendedNumber operator*(const ExtendedNumber& left, const ExtendedNumber& right)
{
    ExtendedNumber result;
    const auto* a = &left;
    const auto* b = &right;
    __asm { mov eax, a
            fld tbyte ptr [eax]
            mov eax, b
            fld tbyte ptr [eax]
            fmulp st(1), st(0)
            fstp tbyte ptr result }
    return result;
}

static ExtendedNumber operator-(const ExtendedNumber& left, const ExtendedNumber& right)
{
    ExtendedNumber result;
    const auto* a = &left;
    const auto* b = &right;
    __asm { mov eax, a
            fld tbyte ptr [eax]
            mov eax, b
            fld tbyte ptr [eax]
            fsubp st(1), st(0)
            fstp tbyte ptr result }
    return result;
}

static ExtendedNumber operator/(const ExtendedNumber& left, const ExtendedNumber& right)
{
    ExtendedNumber result;
    const auto* a = &left;
    const auto* b = &right;
    __asm { mov eax, a
            fld tbyte ptr [eax]
            mov eax, b
            fld tbyte ptr [eax]
            fdivp st(1), st(0)
            fstp tbyte ptr result }
    return result;
}

static int TruncateInteger(const ExtendedNumber& value)
{
    unsigned short saved, truncation;
    int result;
    const auto* source = &value;
    __asm { fnstcw saved }
    truncation = saved | 0x0C00;
    __asm { fldcw truncation
            mov eax, source
            fld tbyte ptr [eax]
            fistp result
            fldcw saved }
    return result;
}

static ExtendedNumber FloatConstant(unsigned address)
{
    return From64(tangent_tables::FloatBaseline[(address - 0x916800) / 8]);
}

static ExtendedNumber FloatWord(unsigned address)
{
    const auto* data = reinterpret_cast<const unsigned char*>(tangent_tables::FloatBaseline);
    std::uint32_t value;
    std::memcpy(&value, data + address - 0x916800, sizeof value);
    return From32(value);
}

static ExtendedNumber SmallFloatTangent(const ExtendedNumber& input)
{
    const auto squared = input * input;
    const auto fourth = squared * squared;
    auto odd = FloatConstant(0x916888) * fourth + FloatConstant(0x916878);
    odd = odd * fourth + FloatConstant(0x916868);
    odd = odd * fourth + FloatConstant(0x916858);
    odd = odd * fourth + FloatConstant(0x916848);
    odd = odd * fourth;
    auto even = FloatConstant(0x916880) * fourth + FloatConstant(0x916870);
    even = even * fourth + FloatConstant(0x916860);
    even = even * fourth + FloatConstant(0x916850);
    even = fourth * even + FloatConstant(0x916840);
    const auto correction = squared * even + odd;
    return input + correction * input;
}

static ExtendedNumber ReducedFloatTangent(const ExtendedNumber& residual,
    unsigned quantum, unsigned sign)
{
    const auto squared = residual * residual;
    const auto fourth = squared * squared;
    if (quantum & 2) {
        const auto signedResidual = residual * FloatWord(0x9168B0 + ((sign ^ 1) * 4));
        auto odd = FloatConstant(0x916838) * fourth + FloatConstant(0x916828);
        odd = odd * fourth + FloatConstant(0x916818);
        odd = odd * fourth + FloatConstant(0x916808);
        odd = squared * odd;
        auto even = FloatConstant(0x916830) * fourth + FloatConstant(0x916820);
        even = even * fourth + FloatConstant(0x916810);
        even = fourth * even + FloatConstant(0x916800);
        const auto oddCorrection = odd * signedResidual;
        const auto evenCorrection = even * signedResidual;
        const auto reciprocal = FloatConstant(0x916908) / signedResidual;
        return reciprocal + (oddCorrection + evenCorrection);
    }
    const auto signedResidual = residual * FloatWord(0x9168B0 + sign * 4);
    auto odd = FloatConstant(0x9168D0) * fourth + FloatConstant(0x9168C0);
    odd = odd * squared;
    auto even = FloatConstant(0x9168D8) * fourth + FloatConstant(0x9168C8);
    even = even * fourth;
    const auto numerator = even + odd;
    const auto denominatorEven = FloatConstant(0x9168F0) * fourth + FloatConstant(0x9168E0);
    const auto denominatorOdd = squared * (fourth * FloatConstant(0x9168F8) + FloatConstant(0x9168E8));
    const auto quotient = numerator / (denominatorOdd + denominatorEven);
    return quotient * signedResidual + signedResidual;
}

static ExtendedNumber SelectorFloatTangent(const ExtendedNumber& residual,
    const ExtendedNumber& squared, const ExtendedNumber& fourth,
    unsigned quantum, unsigned sign)
{
    if (quantum & 2)
        return ReducedFloatTangent(residual, quantum, sign);
    const auto signedResidual = residual * FloatWord(0x9168B0 + sign * 4);
    auto numerator = FloatConstant(0x9168D8) * squared + FloatConstant(0x9168D0);
    numerator = numerator * squared + FloatConstant(0x9168C8);
    numerator = numerator * squared + FloatConstant(0x9168C0);
    numerator = numerator * squared;
    auto denominator = FloatConstant(0x9168F8) * squared + FloatConstant(0x9168F0);
    denominator = denominator * squared + FloatConstant(0x9168E8);
    denominator = squared * denominator + FloatConstant(0x9168E0);
    const auto quotient = numerator / denominator;
    (void)fourth;
    return quotient * signedResidual + signedResidual;
}

struct FloatReduction {
    ExtendedNumber residual;
    unsigned quantum;
};

static FloatReduction ReduceFloatTangent(std::uint32_t magnitude)
{
    if (magnitude < 0x4B000000) {
        const auto absolute = From32(magnitude);
        const auto product = FloatConstant(0x916890) * absolute;
        const unsigned quantum = static_cast<unsigned>(TruncateInteger(product)) + 1;
        const auto integral = Integer(static_cast<int>(quantum & ~1u));
        const auto first = FloatConstant(0x9168A0) * integral;
        const auto second = FloatConstant(0x9168A8) * integral;
        return {(first + absolute) + second, quantum & 7};
    }
    std::uint64_t remainder;
    const unsigned quantum = ReduceFloatPiOverTwo(magnitude, &remainder);
    return {From64(remainder), quantum};
}

class ExtendedPrecisionGuard {
public:
    ExtendedPrecisionGuard()
    {
        unsigned short saved;
        __asm { fnstcw saved }
        saved_ = saved;
        changed_ = (saved_ & 0x300) != 0x300;
        if (changed_) {
            const unsigned short extended = saved_ | 0x300;
            __asm { fldcw extended }
        }
    }
    void Restore()
    {
        if (changed_) {
            const unsigned short saved = saved_;
            __asm { fldcw saved }
            changed_ = false;
        }
    }
    void Retain() { changed_ = false; }
    ~ExtendedPrecisionGuard() { Restore(); }
private:
    unsigned short saved_;
    bool changed_;
};

static ExtendedNumber DoubleSelectorConstant(unsigned address)
{
    return From64(tangent_tables::DoubleSelector[(address - 0x91DE60) / 8]);
}

static ExtendedNumber DoubleSelectorCoefficient(unsigned address)
{
    ExtendedNumber result;
    const auto* bytes = reinterpret_cast<const unsigned char*>(tangent_tables::DoubleSelector);
    std::memcpy(result.bytes, bytes + address - 0x91DE60, sizeof result.bytes);
    return result;
}

static unsigned DoubleScaledInteger(std::uint64_t word)
{
    const unsigned high = static_cast<unsigned>(word >> 32);
    const unsigned exponent = high >> 20;
    const unsigned mantissa = (high & 0xFFFFF) | 0x100000;
    if (high < 0x41400000)
        return mantissa >> ((0x413 - exponent) & 31);
    return (mantissa << ((exponent - 0x413) & 31))
        | (static_cast<unsigned>(word) >> ((0x433 - exponent) & 31));
}

struct DoubleReduction {
    ExtendedNumber residual;
    unsigned quantum;
};

static DoubleReduction ReduceDoubleTangent(std::uint64_t magnitude,
    std::uint64_t scaledWord)
{
    if (static_cast<unsigned>(magnitude >> 32) >= 0x41D00000) {
        const auto absolute = From64(magnitude);
        ExtendedMathArgument argument{};
        std::memcpy(&argument, absolute.bytes, sizeof absolute.bytes);
        DoubleReductionWords output;
        const unsigned quantum = ReduceExtendedPiOverTwo(argument, 0, &output);
        return {From64(output.high) + From64(output.low), quantum};
    }
    const unsigned quantum = DoubleScaledInteger(scaledWord);
    const auto integral = Integer(static_cast<int>((quantum + 1) & ~1u));
    auto residual = From64(magnitude);
    if (static_cast<unsigned>(magnitude >> 32) < 0x41400000) {
        const auto first = DoubleSelectorConstant(0x91DFD0) * integral;
        residual = residual + first;
        const auto second = DoubleSelectorConstant(0x91DFD8) * integral;
        const auto third = integral * DoubleSelectorConstant(0x91DFE0);
        residual = second + residual;
        residual = third + residual;
    } else {
        const auto first = DoubleSelectorConstant(0x91DFB0) * integral;
        residual = residual + first;
        const auto second = DoubleSelectorConstant(0x91DFB8) * integral;
        residual = residual + second;
        const auto third = DoubleSelectorConstant(0x91DFC0) * integral;
        const auto fourth = integral * DoubleSelectorConstant(0x91DFC8);
        residual = third + residual;
        residual = fourth + residual;
    }
    return {residual, quantum};
}

static ExtendedNumber DoubleRationalCorrection(const ExtendedNumber& squared)
{
    auto numerator = DoubleSelectorCoefficient(0x91DE90) * squared;
    auto denominator = DoubleSelectorCoefficient(0x91DED0) * squared;
    numerator = (numerator + DoubleSelectorCoefficient(0x91DE80)) * squared;
    denominator = (denominator + DoubleSelectorCoefficient(0x91DEC0)) * squared;
    numerator = (numerator + DoubleSelectorCoefficient(0x91DE70)) * squared;
    denominator = (denominator + DoubleSelectorCoefficient(0x91DEB0)) * squared;
    numerator = numerator + DoubleSelectorCoefficient(0x91DE60);
    denominator = denominator + DoubleSelectorCoefficient(0x91DEA0);
    return squared * (numerator / denominator);
}

static ExtendedNumber DoubleInverseCorrection(const ExtendedNumber& residual,
    const ExtendedNumber& squared, const ExtendedNumber& fourth)
{
    auto odd = DoubleSelectorCoefficient(0x91DF90) * fourth;
    auto even = DoubleSelectorCoefficient(0x91DF80) * fourth;
    for (unsigned index = 0; index < 4; ++index) {
        odd = (odd + DoubleSelectorCoefficient(0x91DF70 - index * 0x20)) * fourth;
        even = (even + DoubleSelectorCoefficient(0x91DF60 - index * 0x20)) * fourth;
    }
    odd = odd + DoubleSelectorCoefficient(0x91DEF0);
    odd = odd * squared;
    const auto oddTerm = odd * residual;
    even = even + DoubleSelectorCoefficient(0x91DEE0);
    const auto evenTerm = even * residual;
    return oddTerm + evenTerm;
}

static ExtendedNumber DoubleSignedUnit(unsigned sign)
{
    return DoubleSelectorConstant(0x91DFF0 + (sign & 1) * 8);
}

static ExtendedNumber DoubleBaselineConstant(unsigned address)
{
    return From64(tangent_tables::DoubleBaseline[(address - 0x90EA70) / 8]);
}

static ExtendedNumber DoubleBaselineCoefficient(unsigned address)
{
    ExtendedNumber result;
    const auto* bytes = reinterpret_cast<const unsigned char*>(tangent_tables::DoubleBaseline);
    std::memcpy(result.bytes, bytes + address - 0x90EA70, sizeof result.bytes);
    return result;
}

static ExtendedNumber CompensatedSmallDoubleTangent(const ExtendedNumber& input)
{
    const auto offset = DoubleBaselineConstant(0x90ED50) * input;
    const auto rounded = From64(Store64(input + offset));
    const auto high = rounded - offset;
    const auto low = input - high;
    const auto squared = input * input;
    const auto fourth = squared * squared;
    const auto highSquared = high * high;
    auto odd = DoubleBaselineConstant(0x90ECB8) * fourth;
    auto even = DoubleBaselineConstant(0x90ECB0) * fourth;
    odd = (odd + DoubleBaselineConstant(0x90ECA8)) * fourth;
    odd = (odd + DoubleBaselineConstant(0x90EC98)) * fourth;
    even = (even + DoubleBaselineConstant(0x90ECA0)) * fourth;
    odd = (odd + DoubleBaselineConstant(0x90EC88)) * fourth;
    const auto oddTerm = odd * input;
    even = fourth * (even + DoubleBaselineConstant(0x90EC90));
    even = even + DoubleBaselineConstant(0x90EC80);
    const auto evenTerm = (even * squared) * input;
    const auto polynomial = oddTerm + evenTerm;
    const auto splitError = ((input + high) * low) * high;
    const auto lowCubic = low * squared;
    const auto highCubic = high * highSquared;
    const auto cubicRemainder = splitError + lowCubic;
    const auto leading = highCubic * DoubleBaselineConstant(0x90ECC0);
    const auto trailing = cubicRemainder * DoubleBaselineConstant(0x90ECC0);
    const auto sum = input + leading;
    const auto sumError = leading + (input - sum);
    const auto correction = trailing + (polynomial + sumError);
    return sum + correction;
}

static ExtendedNumber ExtendedSmallDoubleTangent(const ExtendedNumber& input)
{
    const auto squared = input * input;
    const auto fourth = squared * squared;
    auto odd = DoubleBaselineCoefficient(0x90EC70) * fourth;
    auto even = DoubleBaselineCoefficient(0x90EC60) * fourth;
    for (unsigned index = 0; index < 4; ++index) {
        odd = (odd + DoubleBaselineCoefficient(0x90EC50 - index * 0x20)) * fourth;
        even = (even + DoubleBaselineCoefficient(0x90EC40 - index * 0x20)) * fourth;
    }
    odd = (odd + DoubleBaselineCoefficient(0x90EBD0)) * fourth;
    const auto oddTerm = odd * input;
    even = even + DoubleBaselineCoefficient(0x90EBC0);
    const auto evenTerm = (even * squared) * input;
    return input + (oddTerm + evenTerm);
}
} // namespace

std::uint32_t TanFloatBaseline(std::uint32_t input)
{
    const unsigned magnitude = input & 0x7FFFFFFF;
    const unsigned sign = input >> 31;
    const auto value = From32(input);
    if (magnitude >= 0x7F800000) {
        if (magnitude == 0x7F800000)
            return Store32(FloatWord(0x916914) * FloatWord(0x916918));
        return Store32(value * FloatWord(0x916910));
    }
    if (magnitude <= 0x3F490FDB) {
        if (magnitude <= 0x32000000) {
            if (!magnitude)
                return Store32(value);
            const auto offset = FloatWord(0x916900 + sign * 4) * FloatWord(0x91691C);
            if (magnitude < 0x00800000)
                (void)Store32(offset);
            return Store32(offset + value);
        }
        return Store32(SmallFloatTangent(value));
    }
    const auto reduced = ReduceFloatTangent(magnitude);
    return Store32(ReducedFloatTangent(reduced.residual, reduced.quantum, sign));
}

void EvaluateFloatTangentCotangent(std::uint32_t input,
    FloatTangentCotangentWords* output, unsigned selection)
{
    const auto reduced = ReduceFloatTangent(input & 0x7FFFFFFF);
    const auto squared = reduced.residual * reduced.residual;
    const auto fourth = squared * squared;
    const unsigned sign = input >> 31;
    if ((selection & 3) == 3) {
        // Both are computed before either binary32 projection, as in the
        // original paired path; the two disabled-slot paths stay independent.
        const auto tangent = SelectorFloatTangent(reduced.residual, squared,
            fourth, reduced.quantum, sign);
        const auto cotangent = SelectorFloatTangent(reduced.residual, squared,
            fourth, reduced.quantum ^ 2, sign ^ 1);
        output->tangent = Store32(tangent);
        output->cotangent = Store32(cotangent);
    } else if (selection & 2) {
        output->tangent = Store32(SelectorFloatTangent(reduced.residual, squared,
            fourth, reduced.quantum, sign));
    } else if (selection & 1) {
        output->cotangent = Store32(SelectorFloatTangent(reduced.residual, squared,
            fourth, reduced.quantum ^ 2, sign ^ 1));
    }
}

std::uint32_t TanFloatSimd(std::uint32_t input)
{
    const auto inputLane = _mm_castsi128_ps(_mm_cvtsi32_si128(static_cast<int>(input)));
    const auto range = static_cast<unsigned short>(((input >> 16) & 0x7FFF) - 0x80);
    const auto scalar = [](unsigned address) {
        return _mm_castsi128_pd(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(
            reinterpret_cast<const unsigned char*>(tangent_tables::FloatSimd) + address - 0x916760)));
    };
    if (range > 0x46FF) {
        if (static_cast<short>(range) <= 0x46FF) {
            const auto promoted = _mm_cvtss_sd(_mm_setzero_pd(), inputLane);
            const auto scaled = _mm_mul_sd(promoted, scalar(0x916760));
            const auto projected = _mm_cvtsd_ss(_mm_setzero_ps(), scaled);
            const auto bits = static_cast<unsigned>(_mm_cvtsi128_si32(_mm_castps_si128(projected)));
            return Store32(From32(bits));
        }
        if ((input & 0x7F800000) == 0x7F800000) {
            const auto value = From32(input);
            return Store32(value - value);
        }
        FloatTangentCotangentWords output;
        EvaluateFloatTangentCotangent(input, &output, 2);
        return output.tangent;
    }
    auto scaled = _mm_mul_ss(_mm_castpd_ps(scalar(0x9167D8)), inputLane);
    const unsigned quantum = static_cast<unsigned>(_mm_cvtss_si32(scaled));
    const auto signMask = _mm_load_pd(reinterpret_cast<const double*>(
        tangent_tables::FloatSimd + (0x9167C0 - 0x916760) / 8));
    auto signBits = _mm_castpd_si128(_mm_and_pd(signMask, _mm_castps_pd(inputLane)));
    const auto promoted = _mm_cvtss_sd(_mm_setzero_pd(), inputLane);
    auto firstQuantum = _mm_add_ss(_mm_castpd_ps(scalar(0x9167D0)), scaled);
    auto secondQuantum = _mm_add_ss(scaled, _mm_castpd_ps(scalar(0x9167E0)));
    firstQuantum = _mm_sub_ss(firstQuantum, _mm_castpd_ps(scalar(0x9167D0)));
    secondQuantum = _mm_sub_ss(secondQuantum, _mm_castpd_ps(scalar(0x9167E0)));
    signBits = _mm_xor_si128(_mm_slli_epi64(signBits, 32), _mm_slli_epi64(signBits, 29));
    const auto sign = _mm_castsi128_pd(signBits);
    const auto first = _mm_castsi128_pd(_mm_slli_epi64(_mm_castps_si128(firstQuantum), 29));
    const auto second = _mm_castsi128_pd(_mm_slli_epi64(_mm_castps_si128(secondQuantum), 29));
    auto reciprocalResidual = _mm_mul_sd(_mm_xor_pd(scalar(0x9167B0), sign), first);
    auto polynomialResidual = _mm_mul_sd(_mm_xor_pd(scalar(0x9167A0), sign), second);
    const auto firstTail = _mm_mul_sd(_mm_xor_pd(scalar(0x916790), sign), first);
    const auto secondTail = _mm_mul_sd(_mm_xor_pd(scalar(0x916780), sign), second);
    reciprocalResidual = _mm_add_sd(reciprocalResidual, promoted);
    polynomialResidual = _mm_add_sd(polynomialResidual, promoted);
    reciprocalResidual = _mm_add_sd(reciprocalResidual, firstTail);
    polynomialResidual = _mm_add_sd(polynomialResidual, secondTail);
    const auto* table = reinterpret_cast<const double*>(tangent_tables::FloatSimdGrid)
        + ((quantum + 0x1C7600) & 31) * 9;
    const auto coefficient = [table](unsigned offset) { return _mm_load_sd(table + offset); };
    auto reciprocal = _mm_div_sd(scalar(0x916770), reciprocalResidual);
    reciprocal = _mm_mul_sd(reciprocal, coefficient(8));
    auto odd = _mm_mul_sd(coefficient(7), polynomialResidual);
    auto even = _mm_mul_sd(coefficient(3), polynomialResidual);
    auto oddTail = _mm_mul_sd(coefficient(5), polynomialResidual);
    auto evenTail = _mm_mul_sd(coefficient(1), polynomialResidual);
    auto power = _mm_mul_sd(polynomialResidual, polynomialResidual);
    odd = _mm_add_sd(odd, coefficient(6));
    even = _mm_add_sd(even, coefficient(2));
    oddTail = _mm_add_sd(oddTail, coefficient(4));
    evenTail = _mm_add_sd(evenTail, coefficient(0));
    odd = _mm_mul_sd(odd, power);
    even = _mm_mul_sd(even, power);
    power = _mm_mul_sd(power, power);
    odd = _mm_add_sd(odd, oddTail);
    even = _mm_add_sd(even, evenTail);
    odd = _mm_mul_sd(odd, power);
    odd = _mm_add_sd(odd, even);
    odd = _mm_sub_sd(odd, reciprocal);
    const auto projected = _mm_cvtsd_ss(_mm_setzero_ps(), odd);
    const auto bits = static_cast<unsigned>(_mm_cvtsi128_si32(_mm_castps_si128(projected)));
    return Store32(From32(bits));
}

void EvaluateDoubleTangentCotangent(std::uint64_t input,
    DoubleTangentCotangentWords* output, unsigned selection)
{
    const std::uint64_t magnitude = input & 0x7FFFFFFFFFFFFFFFull;
    std::uint64_t scaledWord = 0;
    if (static_cast<unsigned>(magnitude >> 32) < 0x41D00000)
        scaledWord = Store64(DoubleSelectorConstant(0x91DFA0) * From64(magnitude));
    ExtendedPrecisionGuard precision;
    const auto reduced = ReduceDoubleTangent(magnitude, scaledWord);
    const unsigned quadrant = reduced.quantum + 1;
    const unsigned sign = static_cast<unsigned>(input >> 63);
    if (!(selection & 3)) {
        precision.Retain();
        return;
    }
    const auto squared = reduced.residual * reduced.residual;
    if ((selection & 3) == 3) {
        const auto reciprocal = DoubleSelectorConstant(0x91DFF0) / reduced.residual;
        const auto fourth = squared * squared;
        const auto rational = DoubleRationalCorrection(squared) * reduced.residual;
        const auto correction = DoubleInverseCorrection(reduced.residual, squared, fourth);
        const auto inverseSign = DoubleSignedUnit(sign ^ ((quadrant & 2) ? 1 : 0));
        const auto directSign = inverseSign;
        const auto direct = rational * directSign + reduced.residual * directSign;
        const auto inverse = reciprocal * inverseSign + correction * inverseSign;
        precision.Restore();
        if (quadrant & 2) {
            output->tangent = Store64(inverse);
            output->cotangent = Store64(direct);
        } else {
            output->tangent = Store64(direct);
            output->cotangent = Store64(inverse);
        }
    } else {
        const bool tangent = (selection & 2) != 0;
        const bool inverse = ((quadrant & 2) != 0) == tangent;
        ExtendedNumber value;
        if (inverse) {
            const auto fourth = squared * squared;
            const auto reciprocal = DoubleSelectorConstant(0x91DFF0) / reduced.residual;
            const auto correction = DoubleInverseCorrection(reduced.residual, squared, fourth);
            const auto unit = DoubleSignedUnit(sign ^ (tangent ? 1 : 0));
            value = reciprocal * unit + correction * unit;
        } else {
            const auto rational = DoubleRationalCorrection(squared) * reduced.residual;
            const auto unit = DoubleSignedUnit(sign ^ (tangent ? 0 : 1));
            value = rational * unit + reduced.residual * unit;
        }
        precision.Restore();
        if (tangent)
            output->tangent = Store64(value);
        else
            output->cotangent = Store64(value);
    }
}

std::uint64_t TanDoubleSimd(std::uint64_t input)
{
    const auto scalar = [](unsigned address) {
        return _mm_castsi128_pd(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(
            reinterpret_cast<const unsigned char*>(tangent_tables::DoubleSimd) + address - 0x90E9E0)));
    };
    const auto pair = [](unsigned address) {
        return _mm_load_pd(reinterpret_cast<const double*>(tangent_tables::DoubleSimd
            + (address - 0x90E9E0) / 8));
    };
    const auto word = [](__m128d value) {
        std::uint64_t result;
        _mm_store_sd(reinterpret_cast<double*>(&result), value);
        return result;
    };
    const auto argument = _mm_castsi128_pd(_mm_loadl_epi64(reinterpret_cast<const __m128i*>(&input)));
    const auto range = static_cast<unsigned short>(((input >> 48) & 0x7FFF) - 0x3820);
    if (range > 0x08A8) {
        if (static_cast<short>(range) <= 0x08A8) {
            if ((range >> 4) == 0xC7E) {
                volatile std::uint64_t discarded = word(_mm_mul_sd(argument, scalar(0x90EA50)));
                (void)discarded;
            }
            auto scaled = _mm_mul_sd(scalar(0x90EA58), argument);
            scaled = _mm_add_sd(scaled, argument);
            scaled = _mm_mul_sd(scaled, scalar(0x90EA50));
            return Store64(From64(word(scaled)));
        }
        const auto absolute = _mm_xor_pd(_mm_and_pd(scalar(0x90EA48), argument), argument);
        const auto infinity = scalar(0x90EA40);
        unsigned char equalOrUnordered;
        const auto* absolutePointer = &absolute;
        const auto* infinityPointer = &infinity;
        // This original branch tests ZF alone after UCOMISD, including unordered.
        __asm { mov eax, absolutePointer
                movsd xmm0, qword ptr [eax]
                mov eax, infinityPointer
                ucomisd xmm0, qword ptr [eax]
                sete equalOrUnordered }
        if (equalOrUnordered) {
            const auto value = From64(input);
            return Store64(value - value);
        }
        DoubleTangentCotangentWords output;
        EvaluateDoubleTangentCotangent(input, &output, 2);
        return Store64(From64(output.tangent));
    }
    auto residual = _mm_unpacklo_pd(argument, argument);
    auto quantum = _mm_mul_pd(pair(0x90EA30), residual);
    const unsigned integer = static_cast<unsigned>(_mm_cvtsd_si32(quantum));
    quantum = _mm_add_pd(quantum, pair(0x90EA20));
    quantum = _mm_sub_pd(quantum, pair(0x90EA20));
    auto firstProduct = _mm_mul_pd(pair(0x90EA10), quantum);
    auto pole = _mm_mul_sd(scalar(0x90EA68), quantum);
    const unsigned index = ((integer + 0x72900) & 31) * 22;
    const auto* record = reinterpret_cast<const double*>(tangent_tables::DoubleSimdGrid) + index;
    const auto tablePair = [record](unsigned offset) { return _mm_load_pd(record + offset); };
    const auto tableScalar = [record](unsigned offset) { return _mm_load_sd(record + offset); };
    const auto secondProduct = _mm_mul_pd(pair(0x90EA00), quantum);
    residual = _mm_sub_pd(residual, firstProduct);
    quantum = _mm_mul_pd(quantum, pair(0x90E9F0));
    pole = _mm_add_sd(pole, residual);
    auto residualError = residual;
    residual = _mm_sub_pd(residual, secondProduct);
    pole = _mm_and_pd(pole, pair(0x90E9E0));
    auto firstResidual = residual;
    residualError = _mm_sub_pd(residualError, residual);
    auto inversePole = _mm_div_sd(scalar(0x90EA60), pole);
    residualError = _mm_sub_pd(residualError, secondProduct);
    auto oddPolynomial = _mm_mul_pd(tablePair(2), _mm_unpackhi_pd(residual, residual));
    firstResidual = _mm_sub_sd(firstResidual, pole);
    residualError = _mm_sub_pd(residualError, quantum);
    auto evenPolynomial = _mm_mul_pd(tablePair(6), _mm_unpackhi_pd(residual, residual));
    auto tailPolynomial = _mm_mul_pd(tablePair(12), _mm_unpackhi_pd(residual, residual));
    residualError = _mm_add_sd(residualError, firstResidual);
    auto reducedArgument = _mm_unpackhi_pd(residual, residual);
    auto power = _mm_mul_pd(reducedArgument, reducedArgument);
    oddPolynomial = _mm_add_pd(oddPolynomial, tablePair(0));
    evenPolynomial = _mm_add_pd(evenPolynomial, tablePair(4));
    evenPolynomial = _mm_mul_pd(evenPolynomial, power);
    tailPolynomial = _mm_add_pd(tailPolynomial, tablePair(10));
    oddPolynomial = _mm_add_pd(oddPolynomial, evenPolynomial);
    auto upperTail = _mm_mul_pd(tablePair(14), power);
    power = _mm_mul_pd(power, power);
    tailPolynomial = _mm_add_pd(tailPolynomial, upperTail);
    auto middle = _mm_mul_pd(tablePair(8), power);
    oddPolynomial = _mm_add_pd(oddPolynomial, middle);
    auto splitLinear = _mm_mul_pd(reducedArgument, tablePair(18));
    reducedArgument = _mm_mul_pd(reducedArgument, power);
    power = _mm_mul_sd(power, power);
    tailPolynomial = _mm_mul_pd(tailPolynomial, reducedArgument);
    auto linearSum = splitLinear;
    auto linearHigh = splitLinear;
    oddPolynomial = _mm_add_pd(oddPolynomial, tailPolynomial);
    power = _mm_mul_sd(power, oddPolynomial);
    power = _mm_add_sd(power, _mm_unpackhi_pd(oddPolynomial, oddPolynomial));
    const auto linearLow = _mm_unpackhi_pd(splitLinear, splitLinear);
    linearSum = _mm_add_sd(linearSum, linearLow);
    linearHigh = _mm_sub_sd(linearHigh, linearSum);
    auto linearError = _mm_add_sd(linearLow, linearHigh);
    const auto poleError = _mm_mul_sd(residualError, inversePole);
    auto remainderCorrection = _mm_add_sd(tableScalar(18), tableScalar(19));
    remainderCorrection = _mm_mul_sd(remainderCorrection, _mm_unpackhi_pd(residualError, residualError));
    remainderCorrection = _mm_add_sd(remainderCorrection, tableScalar(17));
    remainderCorrection = _mm_add_sd(remainderCorrection, linearError);
    power = _mm_add_sd(power, remainderCorrection);
    auto reciprocalCorrection = scalar(0x90EA60);
    auto choppedReciprocal = _mm_and_pd(tableScalar(21), inversePole);
    pole = _mm_mul_sd(pole, choppedReciprocal);
    inversePole = _mm_mul_sd(inversePole, tableScalar(20));
    reciprocalCorrection = _mm_sub_sd(reciprocalCorrection, pole);
    choppedReciprocal = _mm_sub_sd(choppedReciprocal, tableScalar(16));
    reciprocalCorrection = _mm_sub_sd(reciprocalCorrection, poleError);
    reciprocalCorrection = _mm_mul_sd(reciprocalCorrection, inversePole);
    const auto linearBefore = linearSum;
    linearSum = _mm_sub_sd(linearSum, choppedReciprocal);
    choppedReciprocal = _mm_add_sd(choppedReciprocal, linearSum);
    linearError = _mm_sub_sd(linearBefore, choppedReciprocal);
    power = _mm_add_sd(power, linearError);
    power = _mm_sub_sd(power, reciprocalCorrection);
    power = _mm_add_sd(power, linearSum);
    return Store64(From64(word(power)));
}

std::uint64_t TanDoubleBaseline(std::uint64_t input)
{
    const std::uint64_t magnitude = input & 0x7FFFFFFFFFFFFFFFull;
    const unsigned high = static_cast<unsigned>(magnitude >> 32);
    const unsigned sign = static_cast<unsigned>(input >> 63);
    if (high < 0x3FE921FB) {
        const auto value = From64(input);
        if (high < 0x3C600000) {
            if (!magnitude)
                return Store64(value);
            const auto offset = DoubleBaselineConstant(0x90EDA0 + sign * 8)
                * DoubleBaselineConstant(0x90EDA0);
            if (high < 0x00100000)
                (void)Store64(offset);
            return Store64(offset + value);
        }
        if (high < 0x3EE00000) {
            auto correction = DoubleBaselineConstant(0x90ED90) * value;
            correction = correction * value;
            correction = correction * value;
            return Store64(value + correction);
        }
        if (high < 0x3F500000) {
            const auto squared = value * value;
            auto correction = DoubleBaselineConstant(0x90ED88) * squared
                + DoubleBaselineConstant(0x90ED80);
            correction = squared * correction;
            correction = correction * value;
            return Store64(value + correction);
        }
        if (high < 0x3F900000) {
            const auto squared = value * value;
            const auto fourth = squared * squared;
            auto odd = DoubleBaselineConstant(0x90ED78) * fourth + DoubleBaselineConstant(0x90ED68);
            odd = odd * fourth;
            auto even = fourth * DoubleBaselineConstant(0x90ED70) + DoubleBaselineConstant(0x90ED60);
            even = squared * even;
            return Store64(value + (odd * value + even * value));
        }
        if (high < 0x3FC00000)
            return Store64(CompensatedSmallDoubleTangent(value));
        ExtendedPrecisionGuard precision;
        ExtendedNumber result;
        if (high < 0x3FE00000) {
            result = ExtendedSmallDoubleTangent(value);
        } else {
            const auto squared = value * value;
            const auto correction = DoubleRationalCorrection(squared) * value;
            result = value + correction;
        }
        precision.Restore();
        return Store64(result);
    }
    if (high >= 0x7FF00000) {
        if (magnitude == 0x7FF0000000000000ull)
            return Store64(DoubleBaselineConstant(0x90ECE0) * DoubleBaselineConstant(0x90ECF0));
        return Store64(From64(input) * DoubleBaselineConstant(0x90ECD0));
    }
    std::uint64_t scaledWord = 0;
    if (high < 0x41D00000)
        scaledWord = Store64(DoubleSelectorConstant(0x91DFA0) * From64(magnitude));
    ExtendedPrecisionGuard precision;
    const auto reduced = ReduceDoubleTangent(magnitude, scaledWord);
    const auto squared = reduced.residual * reduced.residual;
    const bool inverse = ((reduced.quantum + 1) & 2) != 0;
    ExtendedNumber result;
    if (inverse) {
        const auto fourth = squared * squared;
        const auto reciprocal = DoubleSelectorConstant(0x91DFF0) / reduced.residual;
        const auto correction = DoubleInverseCorrection(reduced.residual, squared, fourth);
        const auto unit = DoubleSignedUnit(sign ^ 1);
        result = correction * unit + reciprocal * unit;
    } else {
        const auto correction = DoubleRationalCorrection(squared) * reduced.residual;
        const auto unit = DoubleSignedUnit(sign);
        result = reduced.residual * unit + correction * unit;
    }
    precision.Restore();
    return Store64(result);
}
} // namespace lrc::math
