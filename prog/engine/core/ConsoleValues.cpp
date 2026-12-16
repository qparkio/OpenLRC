#include "ConsoleValues.h"
#include "../recovery/foundation_legacy_numeric.h"
#include <cstdlib>
#include <string>

namespace lrc::console {
namespace {
bool EqualKeyword(const char* text, const char* keyword) {
    while (*text && *keyword) {
        unsigned char value = static_cast<unsigned char>(*text++);
        if (value >= 'A' && value <= 'Z') value += 'a' - 'A';
        if (value != static_cast<unsigned char>(*keyword++)) return false;
    }
    return *text == *keyword;
}
bool Digit(char value) { return value >= '0' && value <= '9'; }
bool Space(unsigned char value) { return value == ' ' || (value >= '\t' && value <= '\r'); }
}

std::int32_t ParseInteger(const char* text) {
    static_assert(sizeof(long) == 4, "Original strtol uses a signed 32-bit long");
    return static_cast<std::int32_t>(std::strtol(text, nullptr, 0));
}

bool ParseBoolean(const char* text) {
    if (EqualKeyword(text, "on") || EqualKeyword(text, "yes") || EqualKeyword(text, "true")) return true;
    if (EqualKeyword(text, "off") || EqualKeyword(text, "no") || EqualKeyword(text, "false")) return false;
    return ParseInteger(text) != 0;
}

double ParseReal(const char* text) {
    // The linked CRT predates hexadecimal floats and inf/nan tokens, but
    // accepts Fortran D exponents. Keep its lexical rules and its recovered
    // decimal conversion; a modern strtod has different accepted inputs and
    // rounding at some halfway values.
    while (Space(static_cast<unsigned char>(*text))) ++text;
    const char* begin = text;
    if (*text == '+' || *text == '-') ++text;
    bool digits = false;
    while (Digit(*text)) { digits = true; ++text; }
    if (*text == '.') {
        ++text;
        while (Digit(*text)) { digits = true; ++text; }
    }
    if (!digits) return 0.0;
    if (*text == 'e' || *text == 'E' || *text == 'd' || *text == 'D') {
        ++text;
        if (*text == '+' || *text == '-') ++text;
        while (Digit(*text)) ++text;
    }
    std::string token(begin, text);
    for (char& value : token) if (value == 'd' || value == 'D') value = 'e';
    return foundation::detail::LegacyScalarDouble(token);
}
}
