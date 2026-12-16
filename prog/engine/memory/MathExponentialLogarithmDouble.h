#pragma once
#include <cstdint>

namespace lrc::math {

// The unary double handler receives the same writable argument slot twice.
// It is deliberately separate from the four-byte float request.
struct DoubleUnaryMathErrorRequest {
    unsigned code;
    std::uint64_t* first;
    std::uint64_t* second;
    std::uint64_t* result;
};

struct DoubleUnaryMathErrorProvider {
    void* context;
    void (*handle)(void*, const DoubleUnaryMathErrorRequest&);
};

std::uint64_t ExpDoubleBaseline(std::uint64_t, DoubleUnaryMathErrorProvider&);
std::uint64_t ExpDoubleSimd(std::uint64_t, DoubleUnaryMathErrorProvider&);
std::uint64_t LogDoubleBaseline(std::uint64_t, DoubleUnaryMathErrorProvider&);
std::uint64_t LogDoubleSimd(std::uint64_t, DoubleUnaryMathErrorProvider&);

} // namespace lrc::math
