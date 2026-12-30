#pragma once
#include <cstdint>

namespace lrc::gui::text_arithmetic {

// Layout accumulates in double. Round only when writing a widget or vertex.
using Extended = double;
constexpr double Load(float value) { return value; }
constexpr double FromInteger(std::int32_t value) { return value; }
constexpr float Store(double value) { return static_cast<float>(value); }
constexpr double AddMemory(double value, float memory) { return value + memory; }
constexpr double SubtractFromMemory(float memory, double value) { return memory - value; }
constexpr double Subtract(double left, double right) { return left - right; }
constexpr double Divide(double numerator, double denominator) { return numerator / denominator; }
constexpr double Multiply(double left, double right) { return left * right; }
constexpr double Add(double left, double right) { return left + right; }

inline bool LessOrUnordered(double left, double right) { return !(left >= right); }
inline bool Greater(double left, double right) { return left > right; }
inline bool EqualOrUnordered(double left, double right) {
    return !(left < right || left > right);
}

inline float Minimum(float previous, float next) {
    return previous > next ? next : previous;
}

inline float Maximum(float previous, float next) {
    return previous >= next ? previous : next;
}

inline float Project(float value, float first, float last, float scale, float offset) {
    const double extent = double(last) - first;
    return float(((-0.5 - first) + value) / extent * scale + offset);
}

} // namespace lrc::gui::text_arithmetic
