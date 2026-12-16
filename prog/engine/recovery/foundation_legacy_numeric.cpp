#include "foundation_legacy_numeric.h"
#include <array>
#include <cstdint>
#include <cstring>
#include <string>

namespace lrc::foundation::detail {
namespace {
// The CRT's internal decimal representation has an 80-bit significand and a
// separate 15-bit exponent, unlike the x87 64-bit-significand extended type.
struct Words96 { std::uint32_t w[3]{}; };
struct Extended { Words96 mantissa; std::uint16_t exponent = 0; };

bool Zero(const Words96& x) { return !(x.w[0] | x.w[1] | x.w[2]); }
bool Bit(const Words96& x, unsigned bit) { return (x.w[bit / 32] >> (bit % 32)) & 1; }
bool AddAt(Words96& x, std::uint32_t value, unsigned word = 0) {
    std::uint64_t carry = value;
    for (; word < 3 && carry; ++word) {
        carry += x.w[word];
        x.w[word] = static_cast<std::uint32_t>(carry);
        carry >>= 32;
    }
    return carry != 0;
}
void Left(Words96& x) {
    x.w[2] = (x.w[2] << 1) | (x.w[1] >> 31);
    x.w[1] = (x.w[1] << 1) | (x.w[0] >> 31);
    x.w[0] <<= 1;
}
void Right(Words96& x, unsigned count) {
    if (count >= 96) { x = {}; return; }
    for (unsigned i = 0; i < count; ++i) {
        x.w[0] = (x.w[0] >> 1) | (x.w[1] << 31);
        x.w[1] = (x.w[1] >> 1) | (x.w[2] << 31);
        x.w[2] >>= 1;
    }
}
void ClearBelow(Words96& x, unsigned count) {
    for (unsigned i = 0; i < 3; ++i) {
        if (count >= 32) { x.w[i] = 0; count -= 32; }
        else { if (count) x.w[i] &= 0xffffffffu << count; break; }
    }
}
bool AnyBelow(const Words96& x, unsigned count) {
    for (unsigned i = 0; i < count; ++i) if (Bit(x, i)) return true;
    return false;
}
// 007CD9C1: this conversion rounds an exact halfway magnitude DOWN, not to
// even. 007CD942 returns true when every bit below the rounding bit is zero;
// that branch explicitly skips the increment at 007CD9FD.
bool RoundHigh(Words96& x, unsigned precision) {
    const unsigned discarded = 96 - precision;
    bool overflow = false;
    if (Bit(x, discarded - 1) && AnyBelow(x, discarded - 1))
        overflow = AddAt(x, std::uint32_t(1) << (discarded % 32), discarded / 32);
    ClearBelow(x, discarded);
    return overflow;
}

std::uint16_t Word16(const Words96& x, unsigned i) {
    return static_cast<std::uint16_t>(x.w[i / 2] >> ((i & 1) * 16));
}
void SetWord16(Words96& x, unsigned i, std::uint16_t value) {
    const unsigned shift = (i & 1) * 16;
    x.w[i / 2] = (x.w[i / 2] & ~(0xffffu << shift)) | (std::uint32_t(value) << shift);
}
Extended Infinity() { Extended x; x.exponent = 0x7fff; x.mantissa.w[2] = 0x8000; return x; }

// 007CF8A7 retains exactly the native high partial products. The four lowest
// base-65536 columns are omitted, including their carry into column four.
// Replacing this with exact rational multiplication changes halfway cases.
Extended Multiply(Extended a, const Extended& b) {
    const unsigned sum = a.exponent + b.exponent;
    if (a.exponent >= 0x7fff || b.exponent >= 0x7fff || sum >= 0xbffe) return Infinity();
    if (sum < 0x3fc0 || Zero(a.mantissa) || Zero(b.mantissa)) return {};
    int exponent = int(sum) - 0x3ffe + (a.exponent == 0) + (b.exponent == 0);
    Words96 product;
    for (unsigned column = 0; column < 5; ++column) {
        for (unsigned i = column; i < 5; ++i) {
            const auto part = std::uint32_t(Word16(a.mantissa, i)) * Word16(b.mantissa, 4 + column - i);
            const std::uint32_t old = std::uint32_t(Word16(product, column)) |
                (std::uint32_t(Word16(product, column + 1)) << 16);
            const auto total = old + part;
            SetWord16(product, column, static_cast<std::uint16_t>(total));
            SetWord16(product, column + 1, static_cast<std::uint16_t>(total >> 16));
            if (total < old && column + 2 < 6)
                SetWord16(product, column + 2, static_cast<std::uint16_t>(Word16(product, column + 2) + 1));
        }
    }
    while (exponent > 0 && !Bit(product, 95)) { Left(product); --exponent; }
    if (exponent <= 0) {
        --exponent;
        const unsigned shift = static_cast<unsigned>(-exponent);
        const bool sticky = AnyBelow(product, shift > 96 ? 96 : shift);
        Right(product, shift);
        if (sticky) product.w[0] |= 1;
        exponent = 0;
    }
    // This earlier 96->80 multiplication stage DOES use ties-to-even.
    const auto low = product.w[0] & 0xffff;
    if (low > 0x8000 || (product.w[0] & 0x1ffff) == 0x18000) {
        if (AddAt(product, 0x10000)) {
            product = {}; product.w[2] = 0x80000000; ++exponent;
        }
    }
    if (exponent >= 0x7fff) return Infinity();
    Right(product, 16);
    return {product, static_cast<std::uint16_t>(exponent)};
}

// Exact bytes at 0092E788 / 0092E8E8 are kept in this generated data include.
#include "foundation_legacy_numeric_tables.inc"

Extended ScaleTen(Extended value, int exponent, bool keepLowWord = false) {
    if (!exponent) return value;
    const auto& table = exponent < 0 ? NegativePowers : PositivePowers;
    unsigned remaining = static_cast<unsigned>(exponent < 0 ? -exponent : exponent);
    if (!keepLowWord) value.mantissa.w[0] &= 0xffff0000; // 007CFB0C, use12=0
    unsigned row = 0;
    while (remaining) {
        const unsigned digit = remaining & 7;
        remaining >>= 3;
        if (digit) {
            const auto& raw = table[row * 7 + digit - 1];
            Extended factor;
            for (unsigned i = 0; i < 5; ++i) SetWord16(factor.mantissa, i, raw[i]);
            factor.exponent = raw[5];
            if (raw[0] >= 0x8000) { // 007CFB3A: subtract one at unaligned +02
                std::uint32_t middle = factor.mantissa.w[0] >> 16 | factor.mantissa.w[1] << 16;
                --middle;
                SetWord16(factor.mantissa, 1, static_cast<std::uint16_t>(middle));
                SetWord16(factor.mantissa, 2, static_cast<std::uint16_t>(middle >> 16));
            }
            value = Multiply(value, factor);
        }
        ++row;
    }
    return value;
}

Extended Decimal(std::string_view token, bool& negative, bool& underflow) {
    std::size_t position = 0;
    negative = !token.empty() && token[0] == '-';
    underflow = false;
    if (!token.empty() && (token[0] == '+' || token[0] == '-')) ++position;
    std::string digits;
    int decimalExponent = 0;
    bool fractional = false;
    for (; position < token.size(); ++position) {
        const char c = token[position];
        if (c == '.') { fractional = true; continue; }
        if (c < '0' || c > '9') break;
        if (digits.empty() && c == '0') { if (fractional) --decimalExponent; continue; }
        if (digits.size() < 25) {
            digits.push_back(c);
            if (fractional) --decimalExponent;
        } else if (!fractional) ++decimalExponent;
    }
    if (position < token.size() && (token[position] == 'e' || token[position] == 'E')) {
        ++position;
        const bool exponentNegative = position < token.size() && token[position] == '-';
        if (position < token.size() && (token[position] == '+' || token[position] == '-')) ++position;
        int explicitExponent = 0;
        for (; position < token.size() && token[position] >= '0' && token[position] <= '9'; ++position) {
            if (explicitExponent <= 5200) explicitExponent = explicitExponent * 10 + token[position] - '0';
        }
        if (explicitExponent > 5200) explicitExponent = 5201;
        decimalExponent += exponentNegative ? -explicitExponent : explicitExponent;
    }
    // 007CE27D increments the discarded 25th digit, then discards it. There
    // is no carry into digit 24: its resulting behavior is truncation.
    if (digits.size() > 24) { digits.resize(24); ++decimalExponent; }
    while (!digits.empty() && digits.back() == '0') { digits.pop_back(); ++decimalExponent; }
    if (digits.empty()) return {};
    if (decimalExponent > 5200) return Infinity();
    if (decimalExponent < -5200) { underflow = true; return {}; }
    Extended value;
    for (char digit : digits) {
        const Words96 previous = value.mantissa;
        Left(value.mantissa); Left(value.mantissa);
        std::uint64_t carry = 0;
        for (unsigned i = 0; i < 3; ++i) {
            carry += std::uint64_t(value.mantissa.w[i]) + previous.w[i];
            value.mantissa.w[i] = static_cast<std::uint32_t>(carry); carry >>= 32;
        }
        Left(value.mantissa);
        AddAt(value.mantissa, static_cast<unsigned>(digit - '0'));
    }
    value.exponent = 0x404e;
    while (!Bit(value.mantissa, 79)) { Left(value.mantissa); --value.exponent; }
    return ScaleTen(value, decimalExponent);
}

// 007CDAE2, parameter tables 0092E750 (double) / 0092E768 (float).
std::uint64_t Convert(const Extended& value, bool negative, bool doublePrecision, bool& underflow) {
    const unsigned precision = doublePrecision ? 53 : 24;
    const unsigned exponentBits = doublePrecision ? 11 : 8;
    const int minimum = doublePrecision ? -1023 : -127;
    const int maximum = doublePrecision ? 1024 : 128;
    const int bias = doublePrecision ? 1023 : 127;
    int exponent = int(value.exponent) - 0x3fff;
    Words96 significand = value.mantissa;
    for (unsigned i = 0; i < 16; ++i) Left(significand);
    const auto original = significand;
    std::uint32_t field = 0;
    if (exponent == -0x3fff) {
        if (!Zero(significand)) underflow = true;
        significand = {};
    }
    else {
        if (RoundHigh(significand, precision)) ++exponent;
        if (exponent < minimum - int(precision)) { significand = {}; underflow = true; }
        else if (exponent <= minimum) {
            underflow = true;
            significand = original;
            Right(significand, static_cast<unsigned>(minimum - exponent));
            RoundHigh(significand, precision);
            Right(significand, exponentBits + 1);
        } else if (exponent >= maximum) {
            significand = {};
            field = static_cast<std::uint32_t>(maximum + bias);
        } else {
            field = static_cast<std::uint32_t>(exponent + bias);
            significand.w[2] &= 0x7fffffff;
            Right(significand, exponentBits);
        }
    }
    const std::uint32_t high = significand.w[2] | (field << (31 - exponentBits)) | (negative ? 0x80000000 : 0);
    return doublePrecision ? (std::uint64_t(high) << 32) | significand.w[1] : high;
}
} // namespace

double LegacyScalarDouble(std::string_view token) {
    bool negative, underflow;
    const auto extended = Decimal(token, negative, underflow);
    const auto bits = Convert(extended, negative, true, underflow);
    // strtod's 007BEB72..79 replaces ERANGE underflow with FLDZ, discarding
    // even a negative sign. The scanf callback retains the converter's bits.
    if (underflow) return 0.0;
    double value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}
float LegacyScalarReal(std::string_view token) {
    return static_cast<float>(LegacyScalarDouble(token));
}
float LegacyScannedFloat(std::string_view token) {
    bool negative, underflow;
    const auto extended = Decimal(token, negative, underflow);
    const auto bits = static_cast<std::uint32_t>(Convert(extended, negative, false, underflow));
    float value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

std::string LegacyFixedFour(float value) {
    // 007CD81C promotes the supplied double to the old extended format.
    // The caller 006E5CAC first promotes an IEEE float with FLD/FSTP, so a
    // direct exact float->80-bit significand conversion is sufficient here.
    std::uint32_t bits;
    std::memcpy(&bits, &value, sizeof(bits));
    const auto magnitude = bits & 0x7fffffffu;
    bool negative = (bits >> 31) != 0;
    std::string digits;
    int decimalPoint = 0;
    if (!magnitude) { digits = "0"; negative = false; }
    else if (magnitude >= 0x7f800000) {
        decimalPoint = 1;
        if (magnitude == 0x7f800000) digits = "1#INF";
        else if (negative && (magnitude | 0x00400000) == 0x7fc00000) digits = "1#IND";
        else digits = "1#QNAN"; // FLD/FSTP has quieted signaling NaNs.
    } else {
        auto significand = magnitude & 0x7fffff;
        int exponent = int(magnitude >> 23) - 127 + 0x3fff;
        if (magnitude >> 23) significand |= 0x800000;
        else {
            ++exponent;
            while (!(significand & 0x800000)) { significand <<= 1; --exponent; }
        }
        Extended extended;
        extended.mantissa.w[1] = significand << 24;
        extended.mantissa.w[2] = significand >> 8;
        extended.exponent = static_cast<std::uint16_t>(exponent);

        // Integer decimal exponent estimate from 007CF561..007CF59F.
        // Keep the native 80-bit scaling and truncated multiplication;
        // replacing this with a modern dtoa changes some last digits.
        const int estimate = exponent * 0x4d10 +
            ((exponent >> 8) + 2 * int(significand >> 16)) * 0x4d - 0x134312f4;
        decimalPoint = estimate >= 0 ? estimate / 65536 : -((-estimate + 65535) / 65536);
        extended = ScaleTen(extended, -decimalPoint, true);
        if (extended.exponent >= 0x3fff) {
            Extended tenth;
            tenth.mantissa = {{0xcccccccc, 0xcccccccc, 0x0000cccc}};
            tenth.exponent = 0x3ffb;
            extended = Multiply(extended, tenth);
            ++decimalPoint;
        }
        auto fraction = extended.mantissa;
        for (unsigned i = 0; i < 8; ++i) Left(fraction);
        const int shift = int(extended.exponent) - 0x3ffe;
        if (shift < 0) Right(fraction, static_cast<unsigned>(-shift) & 255);

        // The CRT requests 17 digits plus one rounding digit. The temporary
        // fraction is a 96-bit integer with its binary point at bit 88.
        for (unsigned digit = 0; digit < 18; ++digit) {
            std::uint64_t carry = 0;
            for (auto& word : fraction.w) {
                carry += std::uint64_t(word) * 10;
                word = static_cast<std::uint32_t>(carry); carry >>= 32;
            }
            digits.push_back(static_cast<char>('0' + (fraction.w[2] >> 24)));
            fraction.w[2] &= 0xffffff;
        }
        const bool roundUp = digits.back() >= '5';
        digits.pop_back();
        if (roundUp) {
            auto position = digits.size();
            while (position && digits[position - 1] == '9') digits[--position] = '0';
            if (position) ++digits[position - 1];
            else { digits[0] = '1'; ++decimalPoint; }
        }
        while (!digits.empty() && digits.back() == '0') digits.pop_back();
        if (digits.empty()) { digits = "0"; decimalPoint = 0; negative = false; }
    }

    // 007CD7A5 rounds again to precision + decimalPoint, filling missing
    // digits with zero. It uses an ASCII >= '5' test even for NaN strings:
    // at precision four the native result is therefore "1.#QNB".
    const int wanted = decimalPoint + 4;
    std::string fixed("0");
    if (wanted > 0) for (int i = 0; i < wanted; ++i)
        fixed.push_back(std::size_t(i) < digits.size() ? digits[i] : '0');
    if (wanted >= 0 && std::size_t(wanted) < digits.size() && digits[wanted] >= '5') {
        auto position = fixed.size();
        while (position && fixed[position - 1] == '9') fixed[--position] = '0';
        if (position) ++fixed[position - 1];
    }
    if (fixed[0] == '1') ++decimalPoint;
    else fixed.erase(0, 1);

    // 007A66F0..007A682B: the Dagor formatter emits every leading zero for
    // a negative decimalPoint, even when fcvt returned an empty string.
    std::string result = negative ? "-" : "";
    if (decimalPoint <= 0) {
        result += '0';
        if (!fixed.empty() || decimalPoint < 0) result += '.';
        result.append(static_cast<std::size_t>(-decimalPoint), '0');
        result += fixed;
    } else {
        const auto before = fixed.size() < std::size_t(decimalPoint) ? fixed.size() : std::size_t(decimalPoint);
        result.append(fixed, 0, before);
        if (before < fixed.size()) { result += '.'; result.append(fixed, before, std::string::npos); }
    }
    return result;
}
}
