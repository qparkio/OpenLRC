#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "foundation_datablock_text.h"
#include "foundation_legacy_numeric.h"
#include <cstdio>
#include <cstdlib>
#include <stdexcept>

namespace lrc::foundation {
namespace {
class ParseError final : public std::runtime_error {
public:
    explicit ParseError(const char* message) : std::runtime_error(message) {}
};
bool IdentifierByte(unsigned char value) noexcept {
    return value == '_' || (value >= 'a' && value <= 'z') ||
        (value >= 'A' && value <= 'Z') || (value >= '0' && value <= '9');
}
bool EqualAsciiInsensitive(std::string_view left, std::string_view right) noexcept {
    if (left.size() != right.size()) return false;
    for (std::size_t i = 0; i < left.size(); ++i) {
        unsigned char a = static_cast<unsigned char>(left[i]);
        unsigned char b = static_cast<unsigned char>(right[i]);
        if (a >= 'A' && a <= 'Z') a += 'a' - 'A';
        if (b >= 'A' && b <= 'Z') b += 'a' - 'A';
        if (a != b) return false;
    }
    return true;
}
ParamType ParseType(const std::string& text) {
    if (text == "t") return ParamType::String;
    if (text == "i") return ParamType::Int;
    if (text == "r") return ParamType::Real;
    if (text == "p2") return ParamType::Point2;
    if (text == "p3") return ParamType::Point3;
    if (text == "p4") return ParamType::Point4;
    if (text == "ip2") return ParamType::IPoint2;
    if (text == "ip3") return ParamType::IPoint3;
    if (text == "b") return ParamType::Bool;
    if (text == "c") return ParamType::Color;
    if (text == "m") return ParamType::Matrix;
    throw ParseError("unknown type");
}

bool NumericSpace(unsigned char value) noexcept {
    return value == ' ' || (value >= '\t' && value <= '\r');
}
bool DecimalToken(std::string_view text, std::size_t& cursor, std::string& token, bool allowD) {
    while (cursor < text.size() && NumericSpace(static_cast<unsigned char>(text[cursor]))) ++cursor;
    const auto begin = cursor;
    if (cursor < text.size() && (text[cursor] == '+' || text[cursor] == '-')) ++cursor;
    std::size_t digits = 0;
    while (cursor < text.size() && text[cursor] >= '0' && text[cursor] <= '9') { ++cursor; ++digits; }
    if (cursor < text.size() && text[cursor] == '.') {
        ++cursor;
        while (cursor < text.size() && text[cursor] >= '0' && text[cursor] <= '9') { ++cursor; ++digits; }
    }
    if (!digits) return false;
    if (cursor < text.size() && (text[cursor] == 'e' || text[cursor] == 'E' ||
            (allowD && (text[cursor] == 'd' || text[cursor] == 'D')))) {
        ++cursor;
        if (cursor < text.size() && (text[cursor] == '+' || text[cursor] == '-')) ++cursor;
        while (cursor < text.size() && text[cursor] >= '0' && text[cursor] <= '9') ++cursor;
    }
    token.assign(text.substr(begin, cursor - begin));
    for (char& c : token) if (c == 'd' || c == 'D') c = 'e';
    return true;
}
float NativeTextReal(std::string_view text) {
    std::size_t cursor = 0;
    std::string token;
    // The linked 2003 CRT accepts D exponents for strtod but predates C99 hex,
    // inf and nan tokens. Restrict lexical input before numeric conversion;
    // failed conversion yields +0 even when the rejected token starts '-'.
    return DecimalToken(text, cursor, token, true) ? detail::LegacyScalarReal(token) : 0.0f;
}
void ScanFloats(std::string_view text, std::string_view pattern, float* destination) {
    std::size_t cursor = 0;
    for (std::size_t i = 0; i < pattern.size(); ++i) {
        if (NumericSpace(static_cast<unsigned char>(pattern[i]))) {
            while (cursor < text.size() && NumericSpace(static_cast<unsigned char>(text[cursor]))) ++cursor;
        } else if (pattern[i] == '#') {
            std::string token;
            // Native scanf consumes an incomplete E exponent ("1e+,3") then
            // converts the number prefix. Its scanner does not consume D.
            if (!DecimalToken(text, cursor, token, false)) return;
            *destination++ = detail::LegacyScannedFloat(token);
        } else {
            if (cursor >= text.size() || text[cursor] != pattern[i]) return;
            ++cursor;
        }
    }
}

// 00684A34 initializes each numeric destination BEFORE the CRT conversion and
// ignores conversion counts. Missing components retain zero (matrix: identity;
// color: 255), and trailing text is accepted. This is not a strict validator.
void AddTextParameter(DataBlock& block, const std::string& name, ParamType type, const std::string& text) {
    const char* key = name.c_str();
    const char* value = text.c_str();
    switch (type) {
    case ParamType::String: block.AddStr(key, value); break;
    case ParamType::Int:
        static_assert(sizeof(long) == 4, "Native BLK integer conversion uses Win32 long");
        block.AddInt(key, static_cast<std::int32_t>(std::strtol(value, nullptr, 0)));
        break;
    case ParamType::Real: block.AddReal(key, NativeTextReal(text)); break;
    case ParamType::Point2: {
        float v[2]{};
        ScanFloats(text, " # , #", v);
        block.AddPoint2(key, {v[0], v[1]}); break;
    }
    case ParamType::Point3: {
        float v[3]{};
        ScanFloats(text, " # , # , #", v);
        block.AddPoint3(key, {v[0], v[1], v[2]}); break;
    }
    case ParamType::Point4: {
        float v[4]{};
        ScanFloats(text, " # , # , # , #", v);
        block.AddPoint4(key, {v[0], v[1], v[2], v[3]}); break;
    }
    case ParamType::IPoint2: {
        IntVector2 v{};
        std::sscanf(value, " %i , %i", &v.x, &v.y);
        block.AddIPoint2(key, v); break;
    }
    case ParamType::IPoint3: {
        IntVector3 v{};
        std::sscanf(value, " %i , %i , %i", &v.x, &v.y, &v.z);
        block.AddIPoint3(key, v); break;
    }
    case ParamType::Bool:
        block.AddBool(key, EqualAsciiInsensitive(text, "yes") || EqualAsciiInsensitive(text, "on") ||
            EqualAsciiInsensitive(text, "true") || text == "1");
        break;
    case ParamType::Color: {
        int r = 255, g = 255, b = 255, a = 255;
        std::sscanf(value, " %d , %d , %d , %d", &r, &g, &b, &a);
        block.AddColor(key, {static_cast<std::uint8_t>(b), static_cast<std::uint8_t>(g),
            static_cast<std::uint8_t>(r), static_cast<std::uint8_t>(a)});
        break;
    }
    case ParamType::Matrix: {
        AffineMatrix v = IdentityAffineMatrix();
        ScanFloats(text, "[[ # , # , # ] [ # , # , # ] [ # , # , # ] [ # , # , # ]]", v.m);
        block.AddMatrix(key, v); break;
    }
    default: throw ParseError("unknown type");
    }
}

class TextParser {
public:
    TextParser(std::string_view input, const char* source, TextIncludeReader* includes)
        : buffer_(input), end_(input.size()), source_(source ? source : ""), includes_(includes) {
        for (char& c : buffer_) if (c == 0) c = ' ';
        // 00682D38 appends a newline but end points AT that sentinel. A bare
        // value at EOF is therefore still an error; a closing quote is enough.
        buffer_.push_back('\n');
    }
    void Parse(DataBlock& block, bool top = true) {
        for (;;) {
            Skip();
            if (position_ >= end_) return;
            if (buffer_[position_] == '}') {
                if (top) throw ParseError("unexpected '}' in top block");
                ++position_;
                return;
            }
            const auto statementStart = position_;
            const std::string name = Identifier();
            Skip();
            if (position_ >= end_) throw ParseError("unexpected EOF");
            if (buffer_[position_] == '{') {
                ++position_;
                Parse(block.AddBlock(name.c_str()), false);
            } else if (buffer_[position_] == ':') {
                ++position_;
                const auto type = ParseType(Identifier());
                Skip();
                if (position_ >= end_) throw ParseError("unexpected EOF");
                if (buffer_[position_++] != '=') throw ParseError("expected '='");
                Skip();
                if (position_ >= end_) throw ParseError("unexpected EOF");
                const auto value = ReadValue();
                AddTextParameter(block, name, type, value);
            } else if (EqualAsciiInsensitive(name, "include")) {
                const auto includeName = ReadValue();
                Include(statementStart, includeName);
            } else {
                throw ParseError("syntax error");
            }
        }
    }
private:
    // 0068434C. Only these five whitespace bytes are accepted. Block comments
    // nest. Its original tail behavior for an unfinished comment is retained:
    // a remaining byte is processed by the outer skip/identifier machinery.
    void Skip() {
        while (position_ < end_) {
            const unsigned char c = static_cast<unsigned char>(buffer_[position_]);
            if (c == 0) {
                ++position_;
                if (!sources_.empty()) { source_ = std::move(sources_.back()); sources_.pop_back(); }
            } else if (c == ' ' || c == '\t' || c == '\r' || c == '\n' || c == 0x1a) {
                ++position_;
            } else if (c == '/' && position_ + 1 < end_ && buffer_[position_ + 1] == '/') {
                position_ += 2;
                while (position_ < end_ && buffer_[position_] != '\r' && buffer_[position_] != '\n') ++position_;
                if (position_ < end_) ++position_;
            } else if (c == '/' && position_ + 1 < end_ && buffer_[position_ + 1] == '*') {
                position_ += 2;
                std::size_t nesting = 1;
                while (position_ + 2 <= end_) {
                    if (buffer_[position_] == '/' && buffer_[position_ + 1] == '*') {
                        position_ += 2; ++nesting;
                    } else if (buffer_[position_] == '*' && buffer_[position_ + 1] == '/') {
                        position_ += 2;
                        if (--nesting == 0) break;
                    } else ++position_;
                }
            } else return;
        }
    }
    std::string Identifier() {
        Skip();
        const auto begin = position_;
        while (position_ < end_ && IdentifierByte(static_cast<unsigned char>(buffer_[position_]))) ++position_;
        if (begin == position_) throw ParseError("expected identifier");
        return buffer_.substr(begin, position_ - begin);
    }
    // 00684700. Bare values end only at CR/LF/NUL/semicolon. In particular,
    // braces and comment openers inside a bare value are ordinary characters.
    std::string ReadValue() {
        std::string value;
        char delimiter = 0;
        if (buffer_[position_] == '"' || buffer_[position_] == '\'') delimiter = buffer_[position_++];
        for (;;) {
            if (position_ >= end_) throw ParseError("unexpected EOF");
            char c = buffer_[position_];
            if (delimiter) {
                if (c == delimiter) {
                    ++position_;
                    Skip();
                    if (buffer_[position_] == ';') ++position_;
                    return value;
                }
                if (c == 0 || c == '\r' || c == '\n') throw ParseError("unclosed string");
                if (c == '~') {
                    if (++position_ >= end_) throw ParseError("unclosed string");
                    c = buffer_[position_];
                    if (c == 'r') c = '\r';
                    else if (c == 'n') c = '\n';
                    else if (c == 't') c = '\t';
                }
            } else if (c == ';' || c == '\r' || c == '\n' || c == 0) {
                if (c == ';') ++position_;
                while (!value.empty() && (value.back() == ' ' || value.back() == '\t')) value.pop_back();
                return value;
            }
            value.push_back(c);
            ++position_;
        }
    }
    void Include(std::size_t start, const std::string& requestedName) {
        std::string resolved = requestedName;
        if (!resolved.empty() && resolved[0] != '/' && resolved[0] != '\\') {
            const auto separator = source_.find_last_of("/\\:");
            if (separator != std::string::npos) resolved.insert(0, source_, 0, separator + 1);
        }
        std::string contents;
        if (!includes_ || !includes_->Read(resolved.c_str(), contents)) throw ParseError("can't open include file");
        for (char& c : contents) if (c == 0) c = ' ';
        contents.push_back(0); // native include return marker, consumed by Skip
        const auto removed = position_ - start;
        buffer_.replace(start, removed, contents);
        end_ = end_ - removed + contents.size();
        position_ = start;
        sources_.push_back(source_);
        source_ = std::move(resolved);
    }
    std::string buffer_;
    std::size_t position_ = 0, end_;
    std::string source_;
    std::vector<std::string> sources_;
    TextIncludeReader* includes_;
};
} // namespace

bool LoadDataBlockText(DataBlock& block, std::string_view bytes, const char* sourceName,
                       TextIncludeReader* includes, std::string* error) {
    block.Reset();
    if (error) error->clear();
    try {
        TextParser parser(bytes, sourceName, includes);
        parser.Parse(block);
        return true;
    } catch (const ParseError& failure) {
        block.Reset();
        if (error) *error = failure.what();
        return false;
    }
}

} // namespace lrc::foundation
