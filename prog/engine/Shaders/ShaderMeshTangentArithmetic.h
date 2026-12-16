#pragma once
#if !defined(_MSC_VER) || !defined(_M_IX86)
#error Tangent arithmetic currently requires the recovered Win32 x87 target
#endif
namespace dagor_native::shaders::tangent_detail {
// Arithmetic values spill as 80-bit temporaries. Small x87 operations retain
// the caller's precision/rounding control; float spills are explicit in the
// readable tangent algorithm. MSVC long double is only 64 bits.
struct Extended {
    unsigned char bytes[10];
    Extended()=default;
    Extended(float value){unsigned char* target=bytes;__asm mov eax,target
        __asm fld value
        __asm fstp tbyte ptr [eax]
    }
};
__declspec(noinline) inline float Store(Extended value){float result;__asm fld tbyte ptr value
    __asm fstp result
    return result;
}
__declspec(noinline) inline Extended operator+(Extended a,Extended b){Extended result;__asm fld tbyte ptr a
    __asm fld tbyte ptr b
    __asm faddp st(1),st(0)
    __asm fstp tbyte ptr result
    return result;
}
__declspec(noinline) inline Extended operator-(Extended a,Extended b){Extended result;__asm fld tbyte ptr a
    __asm fld tbyte ptr b
    __asm fsubp st(1),st(0)
    __asm fstp tbyte ptr result
    return result;
}
__declspec(noinline) inline Extended operator*(Extended a,Extended b){Extended result;__asm fld tbyte ptr a
    __asm fld tbyte ptr b
    __asm fmulp st(1),st(0)
    __asm fstp tbyte ptr result
    return result;
}
__declspec(noinline) inline Extended operator/(Extended a,Extended b){Extended result;__asm fld tbyte ptr a
    __asm fld tbyte ptr b
    __asm fdivp st(1),st(0)
    __asm fstp tbyte ptr result
    return result;
}
__declspec(noinline) inline Extended operator-(Extended value){value.bytes[9]^=0x80;return value;}
__declspec(noinline) inline Extended Root(Extended value){Extended result;__asm fld tbyte ptr value
    __asm fsqrt
    __asm fstp tbyte ptr result
    return result;
}
__declspec(noinline) inline unsigned short CompareZero(Extended value){float zero=0;unsigned short flags;__asm fld tbyte ptr value
    __asm fcomp zero
    __asm fnstsw ax
    __asm mov flags,ax
    return flags;
}
__declspec(noinline) inline bool ZeroOrUnordered(Extended value){return (CompareZero(value)&0x4000)!=0;}
__declspec(noinline) inline bool NegativeOrUnordered(Extended value){return (CompareZero(value)&0x100)!=0;}
}

