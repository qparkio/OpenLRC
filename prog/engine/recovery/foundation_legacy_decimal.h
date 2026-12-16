#pragma once
#include <array>

namespace lrc::foundation::detail {
// Linked CRT conversion dependency used by the Dagor formatter, not additional
// engine-function claims. The 349-byte TLS buffer retains bytes beyond NUL.
struct LegacyDecimalDigits {
    std::array<char,349> bytes{};
    int decimalPoint=0;
    bool negative=false;
};
void LegacyConvertDecimal(double value,int precision,bool fixed,LegacyDecimalDigits&);
}
