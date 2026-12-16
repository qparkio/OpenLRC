#pragma once
#include "../gui/GuiTextArithmetic.h"

namespace lrc::cutscene::drawing_arithmetic {
using namespace gui::text_arithmetic;

// A memory operand has not first undergone FLD's signaling-NaN conversion.
// Keep it as memory until the arithmetic instruction, as in 00808410.
__declspec(noinline) inline Extended MultiplyMemory(Extended value, float memory) {
    Extended result;
    __asm fld tbyte ptr value
    __asm fmul memory
    __asm fstp tbyte ptr result
    return result;
}
__declspec(noinline) inline Extended SubtractMemory(Extended value, float memory) {
    Extended result;
    __asm fld tbyte ptr value
    __asm fsub memory
    __asm fstp tbyte ptr result
    return result;
}
} // namespace lrc::cutscene::drawing_arithmetic
