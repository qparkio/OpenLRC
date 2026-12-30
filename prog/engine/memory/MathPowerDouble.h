#pragma once
#include "MathCpuDispatch.h"
#include "MathExponentAndRemainder.h"

namespace lrc::math {
struct FloatPowerResult { float value; unsigned code; };
FloatPowerResult EvaluateFloatPower(float base, float exponent, bool simd);

// Retain input bit patterns for the caller's math error handler.
DoubleBits PowDoubleBaseline(DoubleBits value,DoubleBits exponent,MathErrorProvider&);
DoubleBits PowDoubleSimd(DoubleBits value,DoubleBits exponent,MathErrorProvider&);

//MathDispatchProvider::binaryDouble endpoint for these two verified targets.
//context is an optional MathErrorProvider*. With no handler, exceptional
//requests fail explicitly; positive finite career inputs use no handler.
MathDispatchProvider MakePowerDispatch(std::uint32_t& classification);
double PowDoubleDispatch(void* context,std::uint32_t target,double value,double exponent);
}
