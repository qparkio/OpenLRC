#include "MathExtended.h"
#include "MathScalarBits.h"
#include "MathSquareRoot.h"
#include <algorithm>
#include <climits>
#include <float.h>

namespace lrc::math::wide {
namespace {
using Word = std::uint64_t;
constexpr Word leading = 1ull << 63;
constexpr Word quietBit = 1ull << 62;
constexpr int bias = 16383;
constexpr int special = bias + 1;

Number number(bool sign, int exponent, Word digits) {
    return {digits, static_cast<std::uint16_t>((sign ? 0x8000 : 0) | (exponent + bias))};
}
Number zero(bool sign) { return number(sign, -bias, 0); }
Number infinity(bool sign) { return number(sign, special, leading); }
Number invalid() { return number(true, special, leading | quietBit); }

unsigned control() {
    unsigned word;
    __control87_2(0, 0, &word, nullptr);
    return word;
}

int precision(unsigned word) {
    switch (word & _MCW_PC) {
    case _PC_24: return 24;
    case _PC_53: return 53;
    default: return 64;
    }
}

Number normalize(bool sign, int exponent, Word digits) {
    if (!digits) return zero(sign);
    while (digits < leading) {
        digits <<= 1;
        --exponent;
    }
    return number(sign, exponent, digits);
}

// Two limbs retain the product or aligned sum until the one required
// rounding. A discarded nonzero tail is sufficient to break halfway ties.
struct Pair {
    Word high, low;

    void shiftLeft() {
        high = (high << 1) | (low >> 63);
        low <<= 1;
    }
    Pair operator-(Pair rhs) const {
        return {high - rhs.high - (low < rhs.low), low - rhs.low};
    }
    bool operator>=(Pair rhs) const {
        return high > rhs.high || (high == rhs.high && low >= rhs.low);
    }
};

Pair alignRight(Word value, int shift) {
    if (!shift) return {value, 0};
    if (shift < 64) return {value >> shift, value << (64 - shift)};
    if (shift == 64) return {0, value};
    if (shift >= 128) return {0, value != 0};
    return {0, (value >> (shift - 64)) | ((value << (128 - shift)) != 0)};
}

bool roundUp(bool sign, unsigned mode, Word kept, Word tail) {
    if (!tail) return false;
    switch (mode & _MCW_RC) {
    case _RC_DOWN: return sign;
    case _RC_UP: return !sign;
    case _RC_CHOP: return false;
    default: return tail > leading || (tail == leading && (kept & 1));
    }
}

Word rounded(bool sign, unsigned mode, Pair value, int discard) {
    auto result = alignRight(value.high, discard);
    if (!discard) result.low = value.low;
    else if (value.low) result.low |= 1;
    return result.high + roundUp(sign, mode, result.high, result.low);
}

Number finish(bool sign, int exponent, Pair digits, unsigned mode) {
    const int bits = precision(mode);
    const int shift = 64 - bits;
    const int tiny = (std::max)(0, 1 - bias - exponent);
    Word fraction = rounded(sign, mode, digits, shift + tiny);
    if (tiny) return number(sign, (fraction << shift) == leading ? 1 - bias : -bias, fraction << shift);
    if (!fraction || (shift && fraction == (1ull << bits))) {
        fraction = leading;
        ++exponent;
    } else {
        fraction <<= shift;
    }
    if (exponent < special) return number(sign, exponent, fraction);
    if ((mode & _MCW_RC) == _RC_NEAR || roundUp(sign, mode, 0, 1)) return infinity(sign);
    return number(sign, bias, ~Word(0) << shift);
}

template<int places, int offset>
Word encode(Number value) {
    constexpr Word signMask = Word(2 * offset + 2) << places;
    constexpr Word maximum = Word(2 * offset + 1) << places;
    const Word sign = value.negative() ? signMask : 0;
    if (!value.significand) return sign;
    constexpr int shift = 63 - places;
    if (value.special()) return sign | maximum | ((value.significand & ~leading) >> shift);
    const int exponent = value.exponent() + offset;
    if (exponent > 0 && exponent <= 2 * offset && !(value.significand << (places + 1)))
        return sign | (Word(exponent - 1) << places) + (value.significand >> shift);

    const unsigned mode = control();
    if (exponent > 2 * offset) {
        const bool overflow = (mode & _MCW_RC) == _RC_NEAR || roundUp(value.negative(), mode, 0, 1);
        return sign | (overflow ? maximum : maximum - 1);
    }
    const Word digits = rounded(value.negative(), mode, {value.significand, 0}, shift + (std::max)(0, 1 - exponent));
    return sign | ((Word((std::max)(0, exponent - 1)) << places) + digits);
}

template<int places, int offset>
Number decode(Word bits) {
    const bool sign = (bits >> places) > 2 * offset + 1;
    const int exponent = int((bits >> places) & (2 * offset + 1));
    const Word fraction = bits << (64 - places) >> 1;
    if (!exponent) return normalize(sign, 1 - offset, fraction);
    if (exponent == 2 * offset + 1)
        return number(sign, special, fraction ? leading | quietBit | fraction : leading);
    return number(sign, exponent - offset, leading | fraction);
}

Number propagate(Number a, Number b) {
    if (!a.unordered()) return b;
    if (!b.unordered()) return a;
    if (a.significand != b.significand) return a.significand > b.significand ? a : b;
    return a.negative() ? b : a;
}

Pair multiply(Word a, Word b) {
    const Word al = std::uint32_t(a), bl = std::uint32_t(b);
    const Word ah = a >> 32, bh = b >> 32;
    const Word low = al * bl, cross1 = al * bh, cross2 = ah * bl;
    const Word middle = (low >> 32) + std::uint32_t(cross1) + std::uint32_t(cross2);
    return {ah * bh + (cross1 >> 32) + (cross2 >> 32) + (middle >> 32),
            (middle << 32) | std::uint32_t(low)};
}
} // namespace

ExtendedPrecisionGuard::ExtendedPrecisionGuard() : previous_(control() & _MCW_PC) {
    if (previous_ != _PC_64) _controlfp(_PC_64, _MCW_PC);
}
void ExtendedPrecisionGuard::Retain() { previous_ = _PC_64; }
void ExtendedPrecisionGuard::Restore() {
    if (previous_ != _PC_64) {
        _controlfp(previous_, _MCW_PC);
        Retain();
    }
}

Number From64(Word bits) { return decode<52, 1023>(bits); }
Number From32(std::uint32_t bits) { return decode<23, 127>(bits); }
Number::Number(float value) : Number(From32(scalar::bits32(value))) {}
Number Integer(int value) { return From64(scalar::bits64(double(value))); }
Word Store64(Number value) { return encode<52, 1023>(value); }
std::uint32_t Store32(Number value) { return std::uint32_t(encode<23, 127>(value)); }

int TruncateInteger(Number value) {
    if (value.exponent() < 0) return 0;
    if (value.exponent() >= 31) return INT_MIN;
    const int integer = int(value.significand >> (63 - value.exponent()));
    return value.negative() ? -integer : integer;
}

bool Greater(Number a, Number b) {
    if (a.unordered() || b.unordered() || !(a.significand | b.significand)) return false;
    if (a.negative() != b.negative()) return b.negative();
    if (a.negative()) std::swap(a, b);
    return a.exponent() == b.exponent() ? a.significand > b.significand : a.exponent() > b.exponent();
}

Number operator+(Number a, Number b) {
    if (a.special() || b.special()) {
        if (a.unordered() || b.unordered()) return propagate(a, b);
        if (a.special() && b.special() && a.negative() != b.negative()) return invalid();
        return a.special() ? a : b;
    }
    const unsigned mode = control();
    if (a.exponent() < b.exponent() || (a.exponent() == b.exponent() && a.significand < b.significand))
        std::swap(a, b);
    int exponent = a.exponent();
    const auto smaller = alignRight(b.significand, exponent - b.exponent());
    Pair sum;
    if (a.negative() == b.negative()) {
        if (!a.significand) return a;
        sum = {a.significand + smaller.high, smaller.low};
        if (sum.high < a.significand) {
            sum.low = (sum.high << 63) | (sum.low >> 1) | (sum.low & 1);
            sum.high = leading | (sum.high >> 1);
            ++exponent;
        }
    } else {
        sum = Pair{a.significand, 0} - smaller;
        if (!(sum.high | sum.low)) return zero((mode & _MCW_RC) == _RC_DOWN);
        while (sum.high < leading) {
            sum.shiftLeft();
            --exponent;
        }
    }
    return finish(a.negative(), exponent, sum, mode);
}

Number operator-(Number a, Number b) {
    if (a.unordered() || b.unordered()) return propagate(a, b);
    return a + -b;
}

Number operator*(Number a, Number b) {
    const bool sign = a.negative() != b.negative();
    if (a.special() || b.special()) {
        if (a.unordered() || b.unordered()) return propagate(a, b);
        return a.significand && b.significand ? infinity(sign) : invalid();
    }
    if (!a.significand || !b.significand) return zero(sign);
    int exponent = a.exponent() + b.exponent() + 1;
    auto product = multiply(a.significand, b.significand);
    if (product.high < leading) {
        product.shiftLeft();
        --exponent;
    }
    return finish(sign, exponent, product, control());
}

Number operator/(Number a, Number b) {
    const bool sign = a.negative() != b.negative();
    if (a.unordered() || b.unordered()) return propagate(a, b);
    if ((a.special() && b.special()) || (!a.significand && !b.significand)) return invalid();
    if (a.special() || !b.significand) return infinity(sign);
    if (b.special() || !a.significand) return zero(sign);
    int exponent = a.exponent() - b.exponent();
    Word remainder = a.significand;
    const Word divisor = b.significand;
    if (remainder < divisor) {
        remainder <<= 1;
        --exponent;
    }
    remainder -= divisor;
    Word quotient = leading;
    for (Word bit = leading >> 1; bit && remainder; bit >>= 1) {
        const bool fits = remainder >= divisor - remainder;
        remainder <<= 1;
        if (fits) {
            remainder -= divisor;
            quotient |= bit;
        }
    }
    const Word tail = remainder < divisor - remainder ? Word(remainder != 0)
                    : leading + (remainder > divisor - remainder);
    return finish(sign, exponent, {quotient, tail}, control());
}

Number Root(Number value) {
    if (value.unordered() || !value.significand) return value;
    if (value.negative()) return invalid();
    if (value.special()) return value;
    const unsigned mode = control();
    if (precision(mode) <= 53 && !(value.significand << 53)
        && value.exponent() >= -1022 && value.exponent() <= 1023) {
        const double argument = scalar::from64(Store64(value));
        return From64(scalar::bits64(SquareRoot(argument)));
    }

    // One digit of the square root consumes two bits of the radicand.
    const int odd = value.exponent() & 1;
    Pair radicand = odd ? Pair{value.significand, 0}
                        : Pair{value.significand >> 1, value.significand << 63};
    Pair remainder{};
    Word root = 0;
    for (int i = 0; i < 64; ++i) {
        remainder.shiftLeft();
        remainder.shiftLeft();
        remainder.low |= radicand.high >> 62;
        radicand.shiftLeft();
        radicand.shiftLeft();
        const Pair step{root >> 62, (root << 2) | 1};
        root <<= 1;
        if (remainder >= step) {
            remainder = remainder - step;
            root |= 1;
        }
    }
    const Word tail = remainder.high || remainder.low > root ? leading + 1 : Word(remainder.low != 0);
    return finish(false, (value.exponent() - odd) / 2, {root, tail}, mode);
}

} // namespace lrc::math::wide
