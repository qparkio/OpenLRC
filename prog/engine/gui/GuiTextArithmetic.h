#pragma once
#include <cstdint>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error GUI text projection currently requires the recovered Win32 x87 target
#endif

namespace lrc::gui::text_arithmetic {

// MSVC's long double has only 64 bits. These small arithmetic operations keep
// the original x87 intermediates until an explicit float store. The readable
// drawing algorithm below uses no assembly for control flow or buffer access.
struct Extended {
    unsigned char bytes[10];
};

__declspec(noinline) inline Extended Load(float value) {
    Extended result;
    __asm fld value
    __asm fstp tbyte ptr result
    return result;
}

__declspec(noinline) inline Extended FromInteger(std::int32_t value) {
    Extended result;
    __asm fild value
    __asm fstp tbyte ptr result
    return result;
}

__declspec(noinline) inline float Store(Extended value) {
    float result;
    __asm fld tbyte ptr value
    __asm fstp result
    return result;
}

__declspec(noinline) inline Extended AddMemory(Extended value, float memory) {
    Extended result;
    __asm fld tbyte ptr value
    __asm fadd memory
    __asm fstp tbyte ptr result
    return result;
}

__declspec(noinline) inline Extended SubtractFromMemory(float memory, Extended value) {
    Extended result;
    __asm fld tbyte ptr value
    __asm fsubr memory
    __asm fstp tbyte ptr result
    return result;
}

__declspec(noinline) inline Extended Subtract(Extended left, Extended right) {
    Extended result;
    __asm fld tbyte ptr left
    __asm fld tbyte ptr right
    __asm fsubp st(1), st(0)
    __asm fstp tbyte ptr result
    return result;
}

__declspec(noinline) inline Extended Divide(Extended numerator, Extended denominator) {
    Extended result;
    __asm fld tbyte ptr numerator
    __asm fld tbyte ptr denominator
    __asm fdivp st(1), st(0)
    __asm fstp tbyte ptr result
    return result;
}

__declspec(noinline) inline Extended Multiply(Extended left, Extended right) {
    Extended result;
    __asm fld tbyte ptr left
    __asm fld tbyte ptr right
    __asm fmulp st(1), st(0)
    __asm fstp tbyte ptr result
    return result;
}

__declspec(noinline) inline Extended Add(Extended left, Extended right) {
    Extended result;
    __asm fld tbyte ptr left
    __asm fld tbyte ptr right
    __asm faddp st(1), st(0)
    __asm fstp tbyte ptr result
    return result;
}

__declspec(noinline) inline std::uint16_t Compare(Extended left, Extended right) {
    std::uint16_t status;
    __asm fld tbyte ptr right
    __asm fld tbyte ptr left
    __asm fcompp
    __asm fnstsw ax
    __asm mov status, ax
    return status;
}

inline bool LessOrUnordered(Extended left, Extended right) {
    return (Compare(left, right) & 0x0100) != 0;
}

inline bool Greater(Extended left, Extended right) {
    return (Compare(left, right) & 0x4100) == 0;
}

inline bool EqualOrUnordered(float left, float right) {
    return (Compare(Load(left), Load(right)) & 0x4000) != 0;
}

inline float Minimum(float oldValue, float value) {
    const auto previous = Load(oldValue);
    const auto next = Load(value);
    return Store(Greater(previous, next) ? next : previous);
}

inline float Maximum(float oldValue, float value) {
    const auto previous = Load(oldValue);
    const auto next = Load(value);
    return Store(LessOrUnordered(previous, next) ? next : previous);
}

inline float Project(float value, float first, float last, float scale, float offset) {
    const auto left = Load(first);
    const auto extent = Subtract(Load(last), left);
    const auto shifted = AddMemory(Subtract(Load(-0.5f), left), value);
    return Store(Add(Multiply(Divide(shifted, extent), Load(scale)), Load(offset)));
}

} // namespace lrc::gui::text_arithmetic
