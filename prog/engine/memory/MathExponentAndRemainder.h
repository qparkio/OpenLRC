#pragma once

#include <cstdint>

namespace lrc::math {

// Binary64 words avoid changing signaling NaNs before the original operation.
using DoubleBits = std::uint64_t;

struct MathErrorRequest {
    unsigned code;
    DoubleBits* first;
    void* second;
    unsigned secondBytes;
    DoubleBits* result;
};

struct MathErrorProvider {
    void* context;
    void (*handle)(void*, const MathErrorRequest&);
};

DoubleBits FrexpBaseline(DoubleBits value, int* exponent);
DoubleBits FrexpSimd(DoubleBits value, int* exponent);
DoubleBits LdexpBaseline(DoubleBits value, int exponent, MathErrorProvider&);
DoubleBits LdexpSimd(DoubleBits value, int exponent, MathErrorProvider&);
DoubleBits FmodBaseline(DoubleBits value, DoubleBits divisor, MathErrorProvider&);
DoubleBits FmodSimd(DoubleBits value, DoubleBits divisor, MathErrorProvider&);
unsigned FloatSignBit(std::uint32_t value) noexcept;

} // namespace lrc::math
