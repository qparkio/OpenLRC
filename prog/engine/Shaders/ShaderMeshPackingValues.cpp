#include "ShaderMeshPackingValues.h"
#include "ShaderMeshTangentArithmetic.h"
#include <cstring>

namespace dagor_native::shaders {
namespace {
using tangent_detail::Extended;
using tangent_detail::Store;

// The original uses FISTP, including the caller's rounding mode and the
// integer-indefinite result for nonfinite/out-of-range inputs.
__declspec(noinline) std::int32_t Integer(float value)
{
    std::int32_t result;
    __asm fld value
    __asm fistp result
    return result;
}

std::uint8_t Byte(float value)
{
    if (!(value > 0.0f))
        return 0;
    if (!(value < 1.0f))
        return 255;
    const float scaled = Store(Extended(value) * Extended(255.0f));
    return static_cast<std::uint8_t>(Integer(scaled));
}

void Word(unsigned char* destination, float value)
{
    const auto word = static_cast<std::uint16_t>(Integer(value));
    std::memcpy(destination, &word, sizeof(word));
}
}

std::uint32_t PackShaderMeshValue(ShaderMeshPackingValueState& state,
    std::array<float, 4> value, std::int32_t format,
    std::int32_t modifier, unsigned char* destination)
{
    if (!(state.initialized & 1)) {
        state.initialized |= 1;
        state.unit.fill(1.0f);
    }

    if (modifier == 1 || modifier == 2) {
        for (unsigned component = 0; component != 4; ++component) {
            const Extended input(value[component]);
            const Extended unit(state.unit[component]);
            value[component] = modifier == 1
                ? Store(input * Extended(2.0f) - unit)
                : Store((input + unit) / Extended(2.0f));
        }
    } else if (modifier >= 3 && modifier <= 7) {
        const float scale = static_cast<float>(1024u << (modifier - 3));
        for (float& component : value)
            component = Store(Extended(component) * Extended(scale));
    }

    switch (format) {
    case 0x00000:
    case 0x10000:
    case 0x20000:
    case 0x30000: {
        const auto bytes = static_cast<std::uint32_t>((format / 0x10000 + 1) * 4);
        std::memcpy(destination, value.data(), bytes);
        return bytes;
    }
    case 0x40000:
        destination[0] = Byte(value[2]);
        destination[1] = Byte(value[1]);
        destination[2] = Byte(value[0]);
        destination[3] = Byte(value[3]);
        return 4;
    case 0x50000:
        for (unsigned component = 0; component != 4; ++component)
            destination[component] = Byte(value[component]);
        return 4;
    case 0x60000:
        Word(destination, value[0]);
        Word(destination + 2, value[1]);
        return 4;
    case 0x70000:
        for (unsigned component = 0; component != 4; ++component)
            Word(destination + component * 2, value[component]);
        return 8;
    default:
        return 0;
    }
}
}
