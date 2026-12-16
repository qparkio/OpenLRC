#pragma once
#include <string>
#include <string_view>

namespace lrc::foundation::detail {
// Numeric dependencies of DataBlock's linked 2003 CRT. Input is the decimal
// token already selected by its strtod/scanf lexical rules. These two paths
// differ: scalar real converts through a double; scanf %f converts directly.
float LegacyScalarReal(std::string_view token);
// The same scalar conversion before its caller rounds the double to float.
double LegacyScalarDouble(std::string_view token);
float LegacyScannedFloat(std::string_view token);
// SimplePBlock's fixed-four-decimal output. Reproduces the linked CRT's
// 17-digit conversion and the Dagor formatter's tiny-value/special quirks.
std::string LegacyFixedFour(float value);
}
