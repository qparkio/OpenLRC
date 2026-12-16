#pragma once
#include "MathExponentAndRemainder.h"

namespace lrc::math {
//007B151C and007B0964 consume two binary64 stack arguments and return ST(0).
//Words preserve the input NaN payloads until the original instructions run.
DoubleBits PowDoubleBaseline(DoubleBits value,DoubleBits exponent,MathErrorProvider&);
DoubleBits PowDoubleSimd(DoubleBits value,DoubleBits exponent,MathErrorProvider&);

//MathDispatchProvider::binaryDouble endpoint for these two verified targets.
//context is an optional MathErrorProvider*. With no handler, exceptional
//native requests fail explicitly; positive finite career inputs use no handler.
double PowDoubleDispatch(void* context,std::uint32_t target,double value,double exponent);
}
