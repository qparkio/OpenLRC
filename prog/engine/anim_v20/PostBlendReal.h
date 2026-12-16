#pragma once
#include <array>
#include <cmath>
#include <cstdint>

namespace dagor::animation::detail {
// Arithmetic boundary for the original expanded x87 post-blend expressions.
// The algorithms remain typed C++; these primitives keep their intermediates
// in the actual 80-bit format on the target MSVC x86 build. No original bytes,
// function addresses or game objects are executed by this adapter.
class PostBlendPrecisionScope {
public:
#if defined(_MSC_VER) && defined(_M_IX86)
    PostBlendPrecisionScope() {
        unsigned short previous,next;
        __asm fnstcw previous
        previous_=previous;next=static_cast<unsigned short>(previous|0x0300);
        __asm fldcw next
    }
    ~PostBlendPrecisionScope() {const unsigned short previous=previous_;__asm fldcw previous}
private:unsigned short previous_;
#endif
};
class PostBlendReal {
public:
    PostBlendReal()=default;
    PostBlendReal(int value):PostBlendReal(static_cast<double>(value)) {}
    PostBlendReal(float value) {
#if defined(_MSC_VER) && defined(_M_IX86)
        auto* destination=bytes_.data();
        __asm {
            mov eax,destination
            fld value
            fstp tbyte ptr [eax]
        }
#else
        value_=value;
#endif
    }
    PostBlendReal(double value) {
#if defined(_MSC_VER) && defined(_M_IX86)
        auto* destination=bytes_.data();
        __asm {
            mov eax,destination
            fld value
            fstp tbyte ptr [eax]
        }
#else
        value_=value;
#endif
    }
    explicit operator float() const {
#if defined(_MSC_VER) && defined(_M_IX86)
        const auto* source=bytes_.data();float result;
        __asm {
            mov eax,source
            fld tbyte ptr [eax]
            fstp result
        }
        return result;
#else
        return static_cast<float>(value_);
#endif
    }
    explicit operator double() const {
#if defined(_MSC_VER) && defined(_M_IX86)
        const auto* source=bytes_.data();double result;
        __asm {
            mov eax,source
            fld tbyte ptr [eax]
            fstp result
        }
        return result;
#else
        return static_cast<double>(value_);
#endif
    }
    PostBlendReal operator-() const {
        auto result=*this;
#if defined(_MSC_VER) && defined(_M_IX86)
        result.bytes_[9]^=0x80;
#else
        result.value_=-result.value_;
#endif
        return result;
    }
    friend PostBlendReal operator+(const PostBlendReal& a,const PostBlendReal& b) {return binary(a,b,0);}
    friend PostBlendReal operator-(const PostBlendReal& a,const PostBlendReal& b) {return binary(a,b,1);}
    friend PostBlendReal operator*(const PostBlendReal& a,const PostBlendReal& b) {return binary(a,b,2);}
    friend PostBlendReal operator/(const PostBlendReal& a,const PostBlendReal& b) {return binary(a,b,3);}
    PostBlendReal& operator*=(const PostBlendReal& b) {return *this=*this*b;}
    PostBlendReal& operator/=(const PostBlendReal& b) {return *this=*this/b;}
    friend bool operator<(const PostBlendReal& a,const PostBlendReal& b) {return compare(a,b)==1;}
    friend bool operator>(const PostBlendReal& a,const PostBlendReal& b) {return compare(a,b)==0;}
    friend bool operator<=(const PostBlendReal& a,const PostBlendReal& b) {const int c=compare(a,b);return c==1 || c==4;}
    friend bool operator>=(const PostBlendReal& a,const PostBlendReal& b) {const int c=compare(a,b);return c==0 || c==4;}
    friend bool operator==(const PostBlendReal& a,const PostBlendReal& b) {return compare(a,b)==4;}
    friend bool operator!=(const PostBlendReal& a,const PostBlendReal& b) {return !(a==b);}
    static PostBlendReal squareRoot(const PostBlendReal& value) {return unary(value,0);}
    static PostBlendReal sine(const PostBlendReal& value) {return unary(value,1);}
    static PostBlendReal cosine(const PostBlendReal& value) {return unary(value,2);}
private:
    static PostBlendReal binary(const PostBlendReal& a,const PostBlendReal& b,int operation) {
        PostBlendReal result;
#if defined(_MSC_VER) && defined(_M_IX86)
        const auto* left=a.bytes_.data();const auto* right=b.bytes_.data();auto* destination=result.bytes_.data();
        __asm {
            mov eax,left
            fld tbyte ptr [eax]
            mov eax,right
            fld tbyte ptr [eax]
        }
        if(operation==0) {__asm faddp st(1),st(0)}
        else if(operation==1) {__asm fsubp st(1),st(0)}
        else if(operation==2) {__asm fmulp st(1),st(0)}
        else {__asm fdivp st(1),st(0)}
        __asm {
            mov eax,destination
            fstp tbyte ptr [eax]
        }
#else
        result.value_=operation==0 ? a.value_+b.value_ : operation==1 ? a.value_-b.value_ : operation==2 ? a.value_*b.value_ : a.value_/b.value_;
#endif
        return result;
    }
    static int compare(const PostBlendReal& a,const PostBlendReal& b) {
#if defined(_MSC_VER) && defined(_M_IX86)
        const auto* left=a.bytes_.data();const auto* right=b.bytes_.data();unsigned short status;
        __asm {
            mov eax,right
            fld tbyte ptr [eax]
            mov eax,left
            fld tbyte ptr [eax]
            fcompp
            fnstsw status
        }
        return ((status>>8)&1)|((status>>9)&2)|((status>>12)&4);
#else
        if(std::isnan(a.value_) || std::isnan(b.value_))return 7;
        return a.value_<b.value_ ? 1 : a.value_==b.value_ ? 4 : 0;
#endif
    }
    static PostBlendReal unary(const PostBlendReal& value,int operation) {
        PostBlendReal result;
#if defined(_MSC_VER) && defined(_M_IX86)
        const auto* source=value.bytes_.data();auto* destination=result.bytes_.data();
        __asm {
            mov eax,source
            fld tbyte ptr [eax]
        }
        if(operation==0) {__asm fsqrt}
        else if(operation==1) {__asm fsin}
        else {__asm fcos}
        __asm {
            mov eax,destination
            fstp tbyte ptr [eax]
        }
#else
        result.value_=operation==0 ? std::sqrt(value.value_) : operation==1 ? std::sin(value.value_) : std::cos(value.value_);
#endif
        return result;
    }
#if defined(_MSC_VER) && defined(_M_IX86)
    std::array<std::uint8_t,10> bytes_{};
#else
    // Other compilers use their long-double ABI; 80-bit parity is claimed only
    // for the target branch above, not MSVC x64's binary64 long double.
    long double value_=0;
#endif
};
} // namespace dagor::animation::detail
