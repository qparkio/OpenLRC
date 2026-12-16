#pragma once
#include <cstdint>
#include <cstring>
#include <cmath>

namespace dagor_native::matrix_detail {
// Finite precision is double, but NaN selection follows x87 arithmetic. x87
// selects the greater significand when both operands are quiet NaNs; for an
// equal significand it selects the positive sign. SSE/C++ operand selection
// can differ, including in finite-input singular/subnormal matrix inversion.
struct X87Intermediate {
    double value;
    X87Intermediate(double input=0.0):value(input){}
    operator double() const {return value;}
};
inline bool SelectX87NaN(X87Intermediate left,X87Intermediate right,X87Intermediate& result) {
    std::uint64_t a,b;std::memcpy(&a,&left.value,8);std::memcpy(&b,&right.value,8);
    constexpr std::uint64_t fraction=0x000fffffffffffffull,exponent=0x7ff0000000000000ull,quiet=0x0008000000000000ull;
    const bool aNaN=(a&exponent)==exponent && (a&fraction);
    const bool bNaN=(b&exponent)==exponent && (b&fraction);
    if(!aNaN && !bNaN)return false;
    if(aNaN)a|=quiet;
    if(bNaN)b|=quiet;
    std::uint64_t chosen;
    if(!aNaN)chosen=b;
    else if(!bNaN)chosen=a;
    else if((a&fraction)!=(b&fraction))chosen=(a&fraction)>(b&fraction)?a:b;
    else chosen=a<b?a:b; // positive precedes negative for the same payload
    std::memcpy(&result.value,&chosen,8);return true;
}
inline X87Intermediate operator+(X87Intermediate a,X87Intermediate b) {X87Intermediate out;if(SelectX87NaN(a,b,out))return out;return a.value+b.value;}
inline X87Intermediate operator-(X87Intermediate a,X87Intermediate b) {X87Intermediate out;if(SelectX87NaN(a,b,out))return out;return a.value-b.value;}
inline X87Intermediate operator*(X87Intermediate a,X87Intermediate b) {X87Intermediate out;if(SelectX87NaN(a,b,out))return out;return a.value*b.value;}
inline X87Intermediate operator/(X87Intermediate a,X87Intermediate b) {X87Intermediate out;if(SelectX87NaN(a,b,out))return out;return a.value/b.value;}
inline X87Intermediate operator-(X87Intermediate a) {return -a.value;}
inline X87Intermediate RoundFloat(X87Intermediate value) {return static_cast<float>(value.value);}
inline X87Intermediate Absolute(X87Intermediate value) {return std::abs(value.value);}
} // namespace dagor_native::matrix_detail
