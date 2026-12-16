#pragma once
#include <array>
#include <cstdint>

namespace dagor_native::shaders {
// State actually read/written at 00934560 and 00934564..00934570.
struct ShaderMeshPackingValueState {
    std::uint8_t initialized = 0;
    std::array<float, 4> unit;
};

// Internal value-conversion blocks of 00648D08, not a native function entry.
// Format is the full channel word at +08, modifier the full word at +14.
// Unknown formats return zero bytes, matching the diagnostic continuation.
// Destination must hold sixteen bytes. Caller retains its x87 control word.
std::uint32_t PackShaderMeshValue(ShaderMeshPackingValueState&,
    std::array<float, 4> value, std::int32_t format,
    std::int32_t modifier, unsigned char* destination);
}
