#pragma once
#include <cstdint>
#include <cstring>
#include <utility>

namespace dagor::animation::detail {

// Binary arithmetic for the x87 intermediates used by node matrix products.
// Products of two binary32 inputs are exact. Each following sum rounds to
// the x87 64-bit significand; the final store rounds to binary32. The finite
// exponent range here is bounded by binary32 products, far inside x87 limits.
class ExtendedFloat {
public:
    static ExtendedFloat fromFloat(float value) {
        const auto p=decode(value);ExtendedFloat result;
        result.negative_=p.negative;result.kind_=p.kind;result.nan_=p.bits|0x00400000u;
        result.significand_=p.mantissa;result.exponent_=p.exponent;
        result.normalize();return result;
    }
    static ExtendedFloat product(float left,float right) {
        const auto a=decode(left),b=decode(right);
        if(a.kind==Kind::NaN || b.kind==Kind::NaN)return selectNaN(fromFloat(left),fromFloat(right));
        ExtendedFloat result;result.negative_=a.negative!=b.negative;
        if(a.kind==Kind::Infinity || b.kind==Kind::Infinity) {
            if((a.kind==Kind::Finite && !a.mantissa) || (b.kind==Kind::Finite && !b.mantissa))return invalid();
            result.kind_=Kind::Infinity;return result;
        }
        result.significand_=static_cast<std::uint64_t>(a.mantissa)*b.mantissa;
        result.exponent_=a.exponent+b.exponent;result.normalize();return result;
    }
    // FLD quiets an SNaN before register arithmetic. A memory source of
    // FMUL/FADD is different: when the destination is already a QNaN, that
    // QNaN wins over a signalling memory operand regardless of payload size.
    static ExtendedFloat productMemory(float loadedLeft,float memoryRight) {
        const auto a=decode(loadedLeft),b=decode(memoryRight);
        if(a.kind==Kind::NaN && isSignalling(b))return fromFloat(loadedLeft);
        return product(loadedLeft,memoryRight);
    }
    ExtendedFloat addMemory(float memory) const {
        if(kind_==Kind::NaN && isSignalling(decode(memory)))return *this;
        return add(fromFloat(memory));
    }
    ExtendedFloat add(ExtendedFloat other) const {
        ExtendedFloat a=*this,b=other;
        if(a.kind_==Kind::NaN || b.kind_==Kind::NaN)return selectNaN(a,b);
        if(a.kind_==Kind::Infinity || b.kind_==Kind::Infinity) {
            if(a.kind_==b.kind_ && a.negative_!=b.negative_)return invalid();
            return a.kind_==Kind::Infinity ? a : b;
        }
        if(!a.significand_) {
            if(!b.significand_)b.negative_=a.negative_ && b.negative_;
            return b;
        }
        if(!b.significand_)return a;
        if(a.exponent_<b.exponent_ || (a.exponent_==b.exponent_ && a.significand_<b.significand_))std::swap(a,b);
        std::uint64_t high=0,low=0;const int distance=a.exponent_-b.exponent_;
        if(!distance)high=b.significand_;
        else if(distance<64) {high=b.significand_>>distance;low=b.significand_<<(64-distance);}
        else if(distance==64)low=b.significand_;
        else if(distance<128) {
            const int shift=distance-64;low=b.significand_>>shift;
            if(b.significand_ & ((std::uint64_t{1}<<shift)-1))low|=1;
        } else low=1; // sticky bit retains every discarded nonzero tail
        if(a.negative_==b.negative_) {
            high+=a.significand_;
            if(high<a.significand_) {
                low=(high<<63)|(low>>1)|(low&1);
                high=(std::uint64_t{1}<<63)|(high>>1);++a.exponent_;
            }
        } else {
            high=a.significand_-high-(low!=0);low=0-low;
            if(!high && !low)return ExtendedFloat{}; // exact cancellation: +0
            while(!(high & (std::uint64_t{1}<<63))) {high=(high<<1)|(low>>63);low<<=1;--a.exponent_;}
        }
        constexpr auto half=std::uint64_t{1}<<63;
        if(low>half || (low==half && (high&1))) {
            if(++high==0) {high=half;++a.exponent_;}
        }
        a.significand_=high;return a;
    }
    float toFloat() const {
        const std::uint32_t sign=negative_ ? 0x80000000u : 0;
        if(kind_==Kind::NaN)return asFloat(nan_);
        if(kind_==Kind::Infinity)return asFloat(sign|0x7f800000u);
        if(!significand_)return asFloat(sign);
        int exponent=exponent_+63;
        if(exponent>127)return asFloat(sign|0x7f800000u);
        if(exponent < -126) {
            const auto rounded=roundRight(significand_,-exponent_-149);
            return asFloat(sign|static_cast<std::uint32_t>(rounded));
        }
        auto rounded=roundRight(significand_,40);
        if(rounded==0x1000000) {rounded>>=1;if(++exponent>127)return asFloat(sign|0x7f800000u);}
        return asFloat(sign|static_cast<std::uint32_t>(exponent+127)<<23|(static_cast<std::uint32_t>(rounded)&0x7fffffu));
    }
private:
    enum class Kind {Finite,Infinity,NaN};
    struct FloatParts {Kind kind;bool negative;std::uint32_t mantissa,bits;int exponent;};
    static bool isSignalling(const FloatParts& value) {return value.kind==Kind::NaN && !(value.bits&0x00400000u);}
    static FloatParts decode(float value) {
        std::uint32_t bits;std::memcpy(&bits,&value,4);
        const auto exponent=(bits>>23)&255, fraction=bits&0x7fffff;
        return {exponent==255 ? (fraction ? Kind::NaN : Kind::Infinity) : Kind::Finite,
            (bits>>31)!=0,exponent==255 ? 0 : fraction|(exponent ? 0x800000u : 0),bits,
            (exponent ? static_cast<int>(exponent)-127 : -126)-23};
    }
    void normalize() {
        if(!significand_)return;
        while(!(significand_ & (std::uint64_t{1}<<63))) {significand_<<=1;--exponent_;}
    }
    static std::uint64_t roundRight(std::uint64_t value,int shift) {
        if(shift>64)return 0;
        if(shift==64)return value>(std::uint64_t{1}<<63);
        const auto whole=value>>shift,tail=value&((std::uint64_t{1}<<shift)-1),half=std::uint64_t{1}<<(shift-1);
        return whole+(tail>half || (tail==half && (whole&1)));
    }
    static ExtendedFloat invalid() {ExtendedFloat result;result.kind_=Kind::NaN;result.nan_=0xffc00000u;return result;}
    static ExtendedFloat selectNaN(ExtendedFloat a,ExtendedFloat b) {
        if(a.kind_!=Kind::NaN)return b;
        if(b.kind_!=Kind::NaN)return a;
        const auto left=a.nan_&0x7fffffffu,right=b.nan_&0x7fffffffu;
        return left>right ? a : right>left ? b : a.nan_<b.nan_ ? a : b;
    }
    static float asFloat(std::uint32_t bits) {float value;std::memcpy(&value,&bits,4);return value;}
    Kind kind_=Kind::Finite;
    bool negative_=false;
    std::uint64_t significand_=0;
    int exponent_=0;
    std::uint32_t nan_=0xffc00000u;
};
} // namespace dagor::animation::detail
