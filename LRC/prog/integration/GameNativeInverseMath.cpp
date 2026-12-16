#include "GameNativeInverseMath.h"
#include "game/GameLegacyMaterialTextures.h"
#include "UserPrefs.h"
#include "memory/MathCpuDispatch.h"

namespace lrc::game {
namespace {
#include "GameNativeInverseMathTable.inc"
#include "GameNativeInverseFloatTable.inc"
#include "GameNativePowerFloatTable.inc"
std::uint32_t* __cdecl nativeClassificationAddress() {
    return &UserPreferenceServices::Required().mathCpuClassification;
}
void __cdecl nativeMathCpuInitialize() {
    math::InitializeMathCpu(UserPreferenceServices::Required().mathCpuClassification);
}
void __cdecl nativeDoubleMathError(std::uint64_t* first,std::uint64_t* second,
    std::uint64_t* result,std::uint32_t code) {
    try {
        auto& provider=GameLegacyMaterialTextureServices::Required().mathErrors;
        math::MathErrorRequest request{code,first,second,8,result};
        if (provider.handle) provider.handle(provider.context,request);
    } catch (...) {}
}
void __cdecl nativeFloatMathError(std::uint32_t* first,std::uint32_t* second,
    std::uint32_t* result,std::uint32_t code) {
    try {
        auto& provider=GameLegacyMaterialTextureServices::Required().mathErrors;
        math::MathErrorRequest request{code,reinterpret_cast<math::DoubleBits*>(first),second,4,
            reinterpret_cast<math::DoubleBits*>(result)};
        if (provider.handle) provider.handle(provider.context,request);
    } catch (...) {}
}
}
__declspec(naked) double __cdecl NativeGameAcosDouble(double) {
    __asm {
#include "GameNativeInverseMathKernel.inc"
    }
}
__declspec(naked) float __cdecl NativeGameAcosFloat(float) {
    __asm {
#include "GameNativeInverseFloatKernel.inc"
    }
}
__declspec(naked) float __cdecl NativeGamePowFloat007abf20(float,float) {
    __asm {
#include "GameNativePowerFloatKernel.inc"
    }
}
}
