#include "MathPowerDouble.h"
#include <cstring>
#include <stdexcept>
#include <string>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error The restored original power backends require MSVC x86 inline assembly.
#endif

namespace lrc::math {
namespace {
thread_local MathErrorProvider* powErrors=nullptr;
void __cdecl PowDoubleErrorBridge(DoubleBits* first,DoubleBits* second,
    DoubleBits* result,unsigned code) { //007B522C, caller removes four arguments
    if (!powErrors || !powErrors->handle)
        throw std::domain_error("Original PowDouble requested math-error handler007B522C (code="+
            std::to_string(code)+")");
    const MathErrorRequest request{code,first,second,8,result};
    powErrors->handle(powErrors->context,request);
}
#include "MathPowerDoubleKernels.inc"
struct ErrorScope {
    MathErrorProvider* previous;
    explicit ErrorScope(MathErrorProvider* provider):previous(powErrors) {powErrors=provider;}
    ~ErrorScope() {powErrors=previous;}
};
DoubleBits evaluate(DoubleBits value,DoubleBits exponent,bool simd,MathErrorProvider* errors) {
    ErrorScope scope(errors);
    DoubleBits result;
    //Push the binary words directly. A C++ conversion before the original
    //SSE instructions would otherwise quiet signaling NaNs on x87.
    if (simd) {
        __asm {
            sub esp,16
            mov eax,dword ptr value
            mov dword ptr [esp],eax
            mov eax,dword ptr value+4
            mov dword ptr [esp+4],eax
            mov eax,dword ptr exponent
            mov dword ptr [esp+8],eax
            mov eax,dword ptr exponent+4
            mov dword ptr [esp+12],eax
            call PowDoubleSimdNative
            add esp,16
            fstp qword ptr result
        }
    } else {
        __asm {
            sub esp,16
            mov eax,dword ptr value
            mov dword ptr [esp],eax
            mov eax,dword ptr value+4
            mov dword ptr [esp+4],eax
            mov eax,dword ptr exponent
            mov dword ptr [esp+8],eax
            mov eax,dword ptr exponent+4
            mov dword ptr [esp+12],eax
            call PowDoubleBaselineNative
            add esp,16
            fstp qword ptr result
        }
    }
    return result;
}
}
DoubleBits PowDoubleBaseline(DoubleBits value,DoubleBits exponent,MathErrorProvider& errors) {
    return evaluate(value,exponent,false,&errors);
}
DoubleBits PowDoubleSimd(DoubleBits value,DoubleBits exponent,MathErrorProvider& errors) {
    return evaluate(value,exponent,true,&errors);
}
double PowDoubleDispatch(void* context,std::uint32_t target,double value,double exponent) {
    if (target!=0x7B0964 && target!=0x7B151C)
        throw std::invalid_argument("PowDoubleDispatch received an unreconstructed binary-double target");
    DoubleBits baseBits,exponentBits;
    std::memcpy(&baseBits,&value,8);std::memcpy(&exponentBits,&exponent,8);
    const auto word=evaluate(baseBits,exponentBits,target==0x7B0964,static_cast<MathErrorProvider*>(context));
    double result;std::memcpy(&result,&word,8);return result;
}
}
