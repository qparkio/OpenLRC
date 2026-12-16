#include "foundation_legacy_decimal.h"
#include <array>
#include <cstdint>
#include <cstring>
#include <string>
#include <stdexcept>
#include <algorithm>

namespace lrc::foundation::detail {
namespace {
// These private 80-bit kernels retain the same byte-verified operations as
// foundation_legacy_numeric.cpp. They are kept here so extending printf does
// not change the already-verified parser/float-only consumer implementations.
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


struct DecimalSource {std::string digits;int point=0;bool negative=false;};
DecimalSource ConvertSeventeen(double value) {
    std::uint64_t bits;std::memcpy(&bits,&value,sizeof bits);
    const auto magnitude=bits&0x7fffffffffffffffull;
    DecimalSource out;out.negative=(bits>>63)!=0;
    if (!magnitude) {out.digits="0";out.negative=false;return out;}
    if (magnitude>=0x7ff0000000000000ull) {
        out.point=1;
        if (magnitude==0x7ff0000000000000ull) out.digits="1#INF";
        else if (!(magnitude&0x0008000000000000ull)) out.digits="1#SNAN";
        else if (out.negative && magnitude==0x7ff8000000000000ull) out.digits="1#IND";
        else out.digits="1#QNAN";
        return out;
    }
    auto significand=magnitude&0x000fffffffffffffull;
    int exponent=int(magnitude>>52)-1023+0x3fff;
    if (magnitude>>52) significand|=0x0010000000000000ull;
    else {++exponent;while (!(significand&0x0010000000000000ull)) {significand<<=1;--exponent;}}
    Extended extended;
    extended.mantissa.w[0]=static_cast<std::uint32_t>(significand<<27);
    extended.mantissa.w[1]=static_cast<std::uint32_t>(significand>>5);
    extended.mantissa.w[2]=static_cast<std::uint32_t>(significand>>37);
    extended.exponent=static_cast<std::uint16_t>(exponent);
    const int estimate=exponent*0x4d10+((exponent>>8)+2*int(significand>>45))*0x4d-0x134312f4;
    out.point=estimate>=0?estimate/65536:-((-estimate+65535)/65536);
    extended=ScaleTen(extended,-out.point,true);
    if (extended.exponent>=0x3fff) {
        Extended tenth;tenth.mantissa={{0xcccccccc,0xcccccccc,0x0000cccc}};tenth.exponent=0x3ffb;
        extended=Multiply(extended,tenth);++out.point;
    }
    auto fraction=extended.mantissa;
    for (unsigned i=0;i<8;++i) Left(fraction);
    const int shift=int(extended.exponent)-0x3ffe;
    if (shift<0) Right(fraction,static_cast<unsigned>(-shift)&255);
    for (unsigned digit=0;digit<18;++digit) {
        std::uint64_t carry=0;
        for (auto& word:fraction.w) {carry+=std::uint64_t(word)*10;word=static_cast<std::uint32_t>(carry);carry>>=32;}
        out.digits.push_back(static_cast<char>('0'+(fraction.w[2]>>24)));fraction.w[2]&=0xffffff;
    }
    const bool up=out.digits.back()>='5';out.digits.pop_back();
    if (up) {
        auto at=out.digits.size();while (at && out.digits[at-1]=='9') out.digits[--at]='0';
        if (at) ++out.digits[at-1];else {out.digits[0]='1';++out.point;}
    }
    while (!out.digits.empty() && out.digits.back()=='0') out.digits.pop_back();
    if (out.digits.empty()) {out.digits="0";out.point=0;out.negative=false;}
    return out;
}
}
void LegacyConvertDecimal(double value,int precision,bool fixed,LegacyDecimalDigits& state) {
    if (!fixed && (precision<0 || precision>348)) throw std::invalid_argument("unsafe native ecvt precision");
    auto source=ConvertSeventeen(value);
    const auto wanted=std::min<std::int64_t>(347,std::int64_t(precision)+(fixed?source.point:0));
    auto& bytes=state.bytes;bytes[0]='0';std::size_t output=1,input=0;
    for (std::int64_t i=0;i<wanted;++i) bytes[output++]=input<source.digits.size()?source.digits[input++]:'0';
    bytes[output]=0;
    if (wanted>=0 && input<source.digits.size() && source.digits[input]>='5') {
        while (bytes[--output]=='9') bytes[output]='0';
        ++bytes[output];
    }
    if (bytes[0]=='1') ++source.point;
    else std::memmove(bytes.data(),bytes.data()+1,std::strlen(bytes.data()+1)+1);
    if (!fixed && bytes[precision]) bytes[precision]=0;
    state.decimalPoint=source.point;state.negative=source.negative;
}
}
