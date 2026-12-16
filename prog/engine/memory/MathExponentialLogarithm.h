#pragma once
#include <cstdint>

namespace lrc::math {

using FloatBits = std::uint32_t;

struct FloatMathErrorRequest {
    unsigned code;
    FloatBits* first;
    FloatBits* second;
    FloatBits* result;
};

struct FloatMathErrorProvider {
    void* context;
    void (*handle)(void*, const FloatMathErrorRequest&);
};

FloatBits ExpFloatBaseline(FloatBits value, FloatMathErrorProvider&);
FloatBits ExpFloatSimd(FloatBits value, FloatMathErrorProvider&);
FloatBits LogFloatBaseline(FloatBits value, FloatMathErrorProvider&);
FloatBits LogFloatSimd(FloatBits value, FloatMathErrorProvider&);

} // namespace lrc::math
