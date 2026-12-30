#include "MathSquareRoot.h"
#include <cmath>

// The x86 CRT sqrt can force round-to-nearest. Select the compiler intrinsic
// for this one operation, keeping the caller's rounding mode and IA32 target.
// The function boundary excludes reassociation of the inputs or result.
#if defined(_MSC_VER) && defined(_M_IX86)
#pragma float_control(except, off, push)
#pragma fenv_access(off)
#pragma float_control(precise, off)
#pragma intrinsic(sqrt)
#endif

double lrc::math::SquareRoot(double value) noexcept {
    return ::sqrt(value);
}

#if defined(_MSC_VER) && defined(_M_IX86)
#pragma float_control(pop)
#endif
