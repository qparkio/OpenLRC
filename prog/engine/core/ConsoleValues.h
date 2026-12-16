#pragma once
#include <cstdint>

namespace lrc::console {
// These processor methods do not use their this pointer. Text must be a
// readable NUL-terminated string, as in the original C-runtime calls.
bool ParseBoolean(const char* text);          // 0067CE84
std::int32_t ParseInteger(const char* text);  // 0067CF24
double ParseReal(const char* text);           // 0067CF38, x87 double result
}
