#pragma once
#include <cstdint>

namespace lrc::math::wide {

// Coefficients and compensated remainders use a 64-bit significand. MSVC
// treats long double as double, which would lose the last eleven bits.
struct Number {
    std::uint64_t significand;
    std::uint16_t signExponent;

    Number() = default;
    constexpr Number(std::uint64_t fraction, std::uint16_t tag)
        : significand(fraction), signExponent(tag) {}
    Number(float value);

    bool negative() const { return (signExponent & 0x8000) != 0; }
    int exponent() const { return (signExponent & 0x7fff) - 16383; }
    bool special() const { return exponent() == 16384; }
    bool unordered() const { return special() && significand != (1ull << 63); }
};

Number From64(std::uint64_t bits);
Number From32(std::uint32_t bits);
Number Integer(int value);
std::uint64_t Store64(Number value);
std::uint32_t Store32(Number value);
int TruncateInteger(Number value);
bool Greater(Number left, Number right);

Number operator+(Number left, Number right);
Number operator-(Number left, Number right);
Number operator*(Number left, Number right);
Number operator/(Number left, Number right);
Number Root(Number value);
inline Number operator-(Number value) {
    value.signExponent ^= 0x8000;
    return value;
}

// Only the precision field is changed. Rounding and exception masks are
// inherited, including in nested reductions and callbacks.
class ExtendedPrecisionGuard {
public:
    ExtendedPrecisionGuard();
    ~ExtendedPrecisionGuard() { Restore(); }
    ExtendedPrecisionGuard(const ExtendedPrecisionGuard&) = delete;
    ExtendedPrecisionGuard& operator=(const ExtendedPrecisionGuard&) = delete;
    void Retain();
    void Restore();
private:
    unsigned previous_;
};

} // namespace lrc::math::wide
