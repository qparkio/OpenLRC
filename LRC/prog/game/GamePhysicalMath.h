#pragma once

#include "UserPrefs.h"
#include "GameParticleMath.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include "memory/MathExponentialLogarithm.h"
#include <cstring>

namespace lrc::game {
enum class NativeFloatOperation { Exponential,Logarithm,Cosine,Sine };
inline float nativeFloatOperation(float value,NativeFloatOperation operation) {
    auto& owner=UserPreferenceServices::Required();
    auto selected=math::SelectMathBackend(owner.mathCpuClassification);
    if(selected==math::MathBackend::Initialize) {
        math::InitializeMathCpu(owner.mathCpuClassification);
        selected=math::SelectMathBackend(owner.mathCpuClassification);
    }
    std::uint32_t bits;
    std::memcpy(&bits,&value,4);
    if(operation==NativeFloatOperation::Exponential)
        bits=selected==math::MathBackend::Simd ? math::ExpFloatSimd(bits,owner.mathErrors)
            : math::ExpFloatBaseline(bits,owner.mathErrors);
    else if(operation==NativeFloatOperation::Logarithm)
        bits=selected==math::MathBackend::Simd ? math::LogFloatSimd(bits,owner.mathErrors)
            : math::LogFloatBaseline(bits,owner.mathErrors);
    else if(operation==NativeFloatOperation::Cosine)
        bits=selected==math::MathBackend::Simd ? math::CosFloatSimd(bits) : math::CosFloatBaseline(bits);
    else bits=selected==math::MathBackend::Simd ? math::SinFloatSimd(bits) : math::SinFloatBaseline(bits);
    std::memcpy(&value,&bits,4);
    return value;
}
inline float __cdecl nativeExp(float value) { return nativeFloatOperation(value,NativeFloatOperation::Exponential); }
inline float __cdecl nativeLog(float value) { return nativeFloatOperation(value,NativeFloatOperation::Logarithm); }
inline float __cdecl nativeCos(float value) { return nativeFloatOperation(value,NativeFloatOperation::Cosine); }
inline float __cdecl nativeSin(float value) { return nativeFloatOperation(value,NativeFloatOperation::Sine); }

} // namespace lrc::game
