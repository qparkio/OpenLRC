#include "GameLegacyTextureScript.h"
#include "GameTrackStorage.h"
#include "recovery/foundation_legacy_numeric.h"
#include <cstdlib>
#include <cstring>
#include <string>

namespace lrc::game {
namespace {
using Parser = NativeLegacyParser;
using BParser = NativeLegacyBParser;
using Input = NativeLegacyParserInput;
using Methods = NativeLegacyBParserMethods;
using lrc_score_host::assignString;
using track_storage::Text;
using namespace texture_script;

const Methods& methods(BParser* p) {
    return *static_cast<const Methods*>(p->base.methods);
}
void __fastcall ignoreReport(Parser*, void*, int, int, int, const char*) {}
void __fastcall ignoreError(Parser*, void*, const char*) {}
void __fastcall reserved(Parser*, void*, std::uintptr_t, std::uintptr_t, std::uintptr_t, std::uintptr_t) {}
void __fastcall forwardError(Parser* p, void*, const char* reason) {
    p->methods->error(p, reason);
}
int __fastcall query(Parser*, void*, std::uintptr_t) {
    return 0;
}
const char* __fastcall tokenBytes(Parser* p) {
    return Text(p->token);
}
int __fastcall tokenLength(Parser* p) {
    return p->token.count - 1;
}
NativeScoreString* __fastcall tokenString(Parser* p) {
    return &p->token;
}
template <int Parser::* field> void __fastcall set(Parser* p, void*, int value) {
    p->*field = value;
}
template <int Parser::* field> int __fastcall get(Parser* p) {
    return p->*field;
}
void __fastcall advancePosition(Parser* p, void*, std::uint8_t c) {
    const auto& m = *p->methods;
    if (c == '\n' || p->carriageReturn) {
        m.setLine(p, m.line(p) + 1);
        m.setColumn(p, 1);
        p->carriageReturn = 0;
    }
    if (c == '\r')
        p->carriageReturn = 1;
    else if (c != '\n') {
        const int col = m.column(p);
        const int width = c == '\t' ? m.tabWidth(p) : 1;
        m.setColumn(p, col + (width > 0 ? width - (col - 1) % width : 1));
    }
    m.setPosition(p, m.position(p) + 1);
}
void __fastcall clearEnd(Parser* p) {
    p->endOfInput = 0;
}
int __fastcall bufferedCount(Parser* p) {
    return p->buffer.count;
}
void __fastcall discardBuffer(Parser* p) {
    p->buffer.count = 0;
}
void __fastcall bindInput(Parser* p, void*, Input* input) {
    if (!input) return;
    p->input = input;
    input->methods->bindParser(input, p);
}
void consume(Parser* p) {
    const int count = tokenLength(p);
    if (count <= 0) return;
    auto& buffer = p->buffer;
    for (int i = 0; i < count; ++i)
        p->methods->advancePosition(p, buffer.entries[i]);
    buffer.count -= count;
    if (buffer.count) std::memmove(buffer.entries, buffer.entries + count, buffer.count);
    p->token.count = 1;
    p->token.characters[0] = 0;
}
int lookahead(Parser* p, int offset) {
    auto& buffer = p->buffer;
    while (offset >= buffer.count) {
        auto* input = p->input;
        if (!input || p->endOfInput) return -1;
        auto next = input->methods->readCharacter(input);
        if (input->methods->endOfSource(input)) {
            p->endOfInput = 1;
            return -1;
        }
        if (buffer.append(static_cast<std::uint8_t>(next)) < 0) throw std::bad_alloc();
    }
    return buffer.entries[offset];
}
bool digit(int c) {
    return c >= '0' && c <= '9';
}
int hexDigit(int c) {
    if (digit(c)) return c - '0';
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    return -1;
}
bool letter(int c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || c == '_';
}

struct Match {
    Token kind;
    int length;
    const char* error = nullptr;
};
Match number(Parser* p, int first) {
    const auto at = [&](int i) { return lookahead(p, i); };
    if (first == '0' && (at(1) == 'x' || at(1) == 'X') && hexDigit(at(2)) >= 0) {
        int n = 3;
        while (hexDigit(at(n)) >= 0)
            ++n;
        return {Integer, n};
    }
    int n = 0;
    while (digit(at(n)))
        ++n;
    Token kind = Integer;
    if (at(n) == '.') {
        ++n;
        kind = Real;
        while (digit(at(n)))
            ++n;
    }
    if (at(n) == 'e' || at(n) == 'E') {
        int exponent = n + 1;
        if (at(exponent) == '+' || at(exponent) == '-') ++exponent;
        if (digit(at(exponent))) {
            kind = Real;
            n = exponent + 1;
            while (digit(at(n)))
                ++n;
        }
    }
    return {kind, n};
}
Match scan(Parser* p) {
    const auto at = [&](int i) { return lookahead(p, i); };
    const int c = at(0);
    if (c < 0) return {End, 0};
    int n = 1;
    if (c == ' ' || c == '\t') {
        while (at(n) == ' ' || at(n) == '\t')
            ++n;
        return {Space, n};
    }
    if (c == '\n' || c == '\r') return {LineBreak, c == '\r' && at(1) == '\n' ? 2 : 1};
    if (letter(c)) {
        while (letter(at(n)) || digit(at(n)))
            ++n;
        return {Identifier, n};
    }
    if (digit(c) || (c == '.' && digit(at(1)))) return number(p, c);
    if (c == '/' && at(1) == '/') {
        n = 2;
        while (at(n) >= 0 && at(n) != '\r' && at(n) != '\n')
            ++n;
        // A line comment requires its terminating line break.
        if (at(n) >= 0) return {Comment, n + (at(n) == '\r' && at(n + 1) == '\n' ? 2 : 1)};
        return {Divide, 1};
    }
    if (c == '/' && at(1) == '*') {
        for (n = 2; at(n) >= 0; ++n)
            if (at(n) == '*' && at(n + 1) == '/') return {Comment, n + 2};
        return {Invalid, n, "incomplete comment"};
    }
    if (c == '"' || c == '\'') {
        for (; at(n) >= 0; ++n) {
            if (at(n) == c) return {c == '"' ? Quoted : SingleQuoted, n + 1};
            if (at(n) == '\r' || at(n) == '\n')
                return {Invalid, n + (at(n) == '\r' && at(n + 1) == '\n' ? 2 : 1), "incomplete string"};
            if (at(n) == '~') {
                ++n;
                if (at(n) < 0 || at(n) == '\r' || at(n) == '\n') break;
            }
        }
        return {Invalid, 0, "illegal char"};
    }
    static constexpr struct {
        char first, second;
        Token kind;
    } symbols[] = {
        {'=', '=', Equal},        {'!', '=', NotEqual},   {'<', '>', NotEqual},   {'<', '=', LessEqual},
        {'>', '=', GreaterEqual}, {'&', '&', LogicalAnd}, {'|', '|', LogicalOr},  {'>', '>', RightShift},
        {'<', '<', LeftShift},    {'@', '@', DoubleAt},   {'#', '#', DoubleHash}, {'$', '$', DoubleDollar},
        {'-', '>', Arrow},        {':', ':', Scope},      {'+', 0, Plus},         {'-', 0, Minus},
        {'*', 0, Multiply},       {'/', 0, Divide},       {'%', 0, Modulo},       {'=', 0, Assign},
        {'<', 0, Less},           {'>', 0, Greater},      {'(', 0, LeftParen},    {')', 0, RightParen},
        {'!', 0, LogicalNot},     {'~', 0, Complement},   {'^', 0, Xor},          {'&', 0, BitAnd},
        {'|', 0, BitOr},          {'[', 0, LeftBracket},  {']', 0, RightBracket}, {'{', 0, LeftBrace},
        {'}', 0, RightBrace},     {'@', 0, At},           {'#', 0, Hash},         {'$', 0, Dollar},
        {'?', 0, Question},       {'\\', 0, Backslash},   {',', 0, Comma},        {'.', 0, Dot},
        {';', 0, Semicolon},      {':', 0, Colon},
    };
    for (auto symbol : symbols) {
        if (symbol.first == c && (!symbol.second || at(1) == symbol.second))
            return {symbol.kind, symbol.second ? 2 : 1};
    }
    return {Invalid, 0, "illegal char"};
}
int __fastcall tokenize(Parser* p) {
    consume(p);
    const auto match = scan(p);
    if (match.length) {
        lookahead(p, match.length);
        if (AppendLegacyTextureBytes(&p->token, nullptr, reinterpret_cast<const char*>(p->buffer.entries),
                                     match.length) < 0)
            throw std::bad_alloc();
    }
    if (match.error) {
        p->sourceRequested = 1;
        const auto& m = *p->methods;
        m.report(p, m.source(p), m.line(p), m.column(p), match.error);
    }
    return match.kind;
}

template <int NativeLegacyParserToken::* member,
          int (__thiscall* NativeLegacyParserBaseMethods::*fallback)(Parser*)>
int __fastcall tokenProperty(BParser* p) {
    if (p->index < p->tokens.count) return p->tokens.entries[p->index].*member;
    return (p->base.methods->*fallback)(&p->base);
}
const char* __fastcall defaultSource(BParser*) {
    return "BaseParser";
}
const char* __fastcall inputSourceName(BParser* p, void*, int index) {
    auto* input = p->base.input;
    return input ? input->methods->sourceName(input, index) : nullptr;
}
constexpr const char* parserFile = "../..\\prog/engine/core\\bparser.cpp";
void __fastcall outOfMemory(BParser* p) {
    const auto& m = methods(p);
    auto& d = GameLegacyMaterialTextureServices::Required().foundation.Diagnostics();
    d.SetContext(parserFile, 0xbe);
    d.FatalWithShutdown("%s: not enough memory\nparsing file %s(%d) col %d", m.defaultSource(p),
                        m.inputSourceName(p, m.tokenSource(p)), m.tokenLine(p), m.tokenColumn(p));
}
void __fastcall diagnostic(BParser* p, void*, int kind, const char* text, int) {
    if (kind != 0 && kind != 1) return;
    auto& d = GameLegacyMaterialTextureServices::Required().foundation.Diagnostics();
    d.SetContext(parserFile, 0x150);
    d.FatalWithShutdown("%s:\n%s", methods(p).defaultSource(p), text);
}
void __fastcall message(BParser* p, void*, int kind, int source, int line, int column, const char* reason,
                        int extra) {
    const auto& m = methods(p);
    const char* file = m.inputSourceName(p, source);
    std::string text = file ? file : "<unknown file>";
    text += "(" + std::to_string(line) + "):";
    if (kind == 0 || kind == 1)
        text += "Error";
    else if (kind == 2)
        text += "Warning";
    if (extra != -1) text += " #" + std::to_string(extra);
    text += ":col(" + std::to_string(column) + ") ";
    if (reason) text += reason;
    m.diagnostic(p, kind, text.c_str(), extra);
}
void __fastcall report(Parser* base, void*, int source, int line, int column, const char* text) {
    auto* p = reinterpret_cast<BParser*>(base);
    methods(p).message(p, 0, source, line, column, text, -1);
}
void __fastcall error(Parser* base, void*, const char* text) {
    auto* p = reinterpret_cast<BParser*>(base);
    methods(p).reportError(p, text);
}
void tokenMessage(BParser* p, int kind, const char* text) {
    const auto& m = methods(p);
    m.message(p, kind, m.tokenSource(p), m.tokenLine(p), m.tokenColumn(p), text ? text : "syntax error", -1);
}
void __fastcall printError(BParser* p, void*, const char* text) {
    tokenMessage(p, 2, text);
}
void __fastcall reportError(BParser* p, void*, const char* text) {
    const auto& m = methods(p);
    m.rollBack(p);
    while (p->index < p->tokens.count) {
        const int kind = p->tokens.entries[p->index].kind;
        if (kind != Space && kind != LineBreak) break;
        ++p->index;
    }
    tokenMessage(p, 1, text);
    m.rollBack(p);
    m.readToken(p);
}
void __fastcall rollBack(BParser* p) {
    p->index = p->previousIndex;
}
int __fastcall saveIndices(BParser* p) {
    const int at = p->savedIndices.appendUninitialized(2);
    if (at < 0) {
        methods(p).outOfMemory(p);
        return 0;
    }
    p->savedIndices.entries[at] = p->index;
    p->savedIndices.entries[at + 1] = p->previousIndex;
    return 1;
}
template <bool restore> int __fastcall popIndices(BParser* p) {
    auto& saved = p->savedIndices;
    if (saved.count < 2) return 0;
    saved.count -= 2;
    if (restore) {
        p->index = saved.entries[saved.count];
        p->previousIndex = saved.entries[saved.count + 1];
    }
    return 1;
}
int __fastcall addToken(BParser* p, void*, int at, int kind, const char* text) {
    auto& table = p->tokens;
    const auto index =
        lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity, &table.count,
                                    table.allocator, at, 1, sizeof(NativeLegacyParserToken), nullptr, 8);
    if (index < 0) {
        methods(p).outOfMemory(p);
        return -1;
    }
    auto& record = table.entries[index];
    record = {kind, -1, 1, 1, -1};
    if (text) {
        auto& store = p->tokenStorage;
        record.textOffset = lrc_score_host::insertArray(reinterpret_cast<void**>(&store.characters),
                                                        &store.capacity, &store.count, store.allocator,
                                                        store.count, std::strlen(text) + 1, 1, text, 4096);
        if (record.textOffset < 0) {
            table.erase(index);
            methods(p).outOfMemory(p);
            return -1;
        }
    }
    return index;
}
int __fastcall keyword(BParser*, void*, const char*) {
    return Identifier;
}
void decodeQuoted(NativeScoreString& s) {
    if (s.count < 3) return;
    char* out = s.characters;
    const char* stop = s.characters + s.count - 2;
    for (const char* in = s.characters + 1; in < stop; ++in) {
        if (*in != '~' || in + 1 == stop) {
            *out++ = *in;
            continue;
        }
        switch (*++in) {
        case 'n':
            *out++ = '\n';
            break;
        case 'r':
            *out++ = '\r';
            break;
        case 't':
            *out++ = '\t';
            break;
        case 'x':
        case 'X': {
            // This dialect shifts after each digit, even the final one.
            int value = 0;
            const char* next = in + 1;
            while (next < stop && next <= in + 2 && hexDigit(*next) >= 0)
                value = (value + hexDigit(*next++)) << 4;
            if (value) {
                *out++ = static_cast<char>(value);
                in = next - 1;
            }
            break;
        }
        default:
            *out++ = *in;
            break;
        }
    }
    *out = 0;
    s.count = out - s.characters + 1;
}
int fetchToken(BParser* p) {
    auto& base = p->base;
    const auto& m = methods(p);
    if (p->index < p->tokens.count) {
        const auto& record = p->tokens.entries[p->index++];
        assignString(&p->currentText,
                     record.textOffset < 0 ? "" : p->tokenStorage.characters + record.textOffset);
        return record.kind;
    }
    int kind = m.tokenize(&base);
    assignString(&p->currentText, m.tokenBytes(&base));
    if (kind == End && base.input && !base.input->methods->noSource(base.input)) {
        kind = Space;
        assignString(&p->currentText, "\r\n");
        m.clearEndOfInput(&base);
    }
    const auto index = m.addToken(p, p->tokens.count, kind, Text(p->currentText));
    if (index < 0) {
        consume(&base);
        return Invalid;
    }
    auto& record = p->tokens.entries[index];
    record.source = m.source(&base);
    record.line = m.line(&base);
    record.column = m.column(&base);
    consume(&base);
    p->index = p->tokens.count;
    return kind;
}
int __fastcall readToken(BParser* p) {
    if (!p->retainTokens && !p->savedIndices.count && p->index >= p->tokens.count)
        p->tokenStorage.count = p->tokens.count = p->index = 0;
    p->previousIndex = p->index;
    int kind;
    do {
        kind = fetchToken(p);
    } while ((kind == Space && p->skipSpace) || (kind == LineBreak && p->skipLineBreaks) ||
             (kind == Comment && p->skipComments));
    auto* text = Text(p->currentText);
    if (kind == Identifier)
        kind = methods(p).keyword(p, text);
    else if (kind == Integer && p->convertNumbers) {
        const bool hex = text[0] == '0' && (text[1] == 'x' || text[1] == 'X');
        p->integer = std::strtol(hex ? text + 2 : text, nullptr, hex ? 16 : 10);
        p->real = static_cast<float>(p->integer);
    } else if (kind == Real && p->convertNumbers) {
        const auto value = foundation::detail::LegacyScalarDouble(text);
        p->real = static_cast<float>(value);
        p->integer = value >= INT32_MIN && value < 2147483648.0 ? static_cast<int>(value) : INT32_MIN;
    } else if (kind == Quoted || kind == SingleQuoted) {
        if (p->decodeStrings) decodeQuoted(p->currentText);
        if (kind == SingleQuoted && p->mergeQuotes) kind = Quoted;
    }
    p->kind = kind;
    return kind;
}

void __fastcall clearOffset(BParser* p) {
    p->textOffset = 0;
}
int __fastcall tokenTextDone(BParser* p) {
    if (p->index >= p->tokens.count) return 1;
    const int at = p->tokens.entries[p->index++].textOffset;
    return at < 0 || !p->tokenStorage.characters[at + p->textOffset];
}
std::uint32_t __fastcall readCharacter(BParser* p, void*, std::uint8_t* end) {
    *end = 0;
    while (p->index < p->tokens.count) {
        const auto& token = p->tokens.entries[p->index];
        if (token.kind == End) {
            ++p->index;
            *end = 1;
            return 0;
        }
        if (token.textOffset >= 0) {
            const auto c =
                static_cast<std::uint8_t>(p->tokenStorage.characters[token.textOffset + p->textOffset]);
            if (c) {
                ++p->textOffset;
                return c;
            }
            p->textOffset = 0;
        }
        ++p->index;
    }
    auto& base = p->base;
    if (lookahead(&base, 0) < 0) {
        *end = 1;
        return 0;
    }
    const auto c = base.buffer.entries[0];
    base.buffer.erase(0);
    base.methods->advancePosition(&base, c);
    return c;
}
std::uint32_t __fastcall atEnd(BParser* p) {
    auto* input = p->base.input;
    return p->index >= p->tokens.count && !p->base.buffer.count && p->base.endOfInput &&
           (!input || input->methods->noSource(input));
}
void __fastcall destroy(BParser* p, void*, std::uint32_t flags) {
    p->savedIndices.release();
    track_storage::Release(p->currentText);
    p->tokens.release();
    track_storage::Release(p->tokenStorage);
    track_storage::Release(p->base.token);
    p->base.buffer.release();
    if (flags & 1) lrc_score_host::releaseAnyMemory(p);
}
template <class T> void reserveBytes(T*& data, int& capacity, NativeScoreAllocator* memory) {
    data = static_cast<T*>(memory->methods->reallocate(memory, nullptr, 256));
    if (!data) throw std::bad_alloc();
    capacity = memory->methods->blockSize(memory, data);
}
} // namespace

NativeLegacyBParser* __fastcall ConstructLegacyBParser(BParser* p, void*, Input* input) {
    auto& services = GameLegacyMaterialTextureServices::Required();
    *p = {};
    try {
        auto& base = p->base;
        base.methods = &LegacyParserBaseMethods();
        base.tabWidth = 8;
        base.line = base.column = 1;
        base.source = -1;
        auto& buffer = base.buffer;
        buffer.initialize(services.state.parserAllocator ? services.state.parserAllocator
                                                         : services.foundation.RequiredDefaultAllocator());
        reserveBytes(buffer.entries, buffer.capacity, buffer.allocator);
        auto& token = base.token;
        track_storage::Initialize(token, true);
        reserveBytes(token.characters, token.capacity, token.allocator);
        token.characters[0] = 0;
        token.count = 1;
        bindInput(&base, nullptr, input);
        base.methods = &LegacyBParserMethods();
        track_storage::Initialize(p->tokenStorage, true);
        p->tokens.initialize(lrc_score_host::defaultAllocator);
        track_storage::Initialize(p->currentText, true);
        p->savedIndices.initialize(lrc_score_host::defaultAllocator);
        p->skipSpace = p->skipLineBreaks = p->skipComments = 1;
        p->convertNumbers = p->decodeStrings = p->mergeQuotes = 1;
        p->kind = Invalid;
        assignString(&p->currentText, "");
        return p;
    } catch (...) {
        destroy(p, nullptr, 0);
        throw;
    }
}

const NativeLegacyParserBaseMethods& LegacyParserBaseMethods() noexcept {
    using M = NativeLegacyParserBaseMethods;
    static const M methods{reinterpret_cast<decltype(M::report)>(&ignoreReport),
                           reinterpret_cast<decltype(M::error)>(&ignoreError),
                           reinterpret_cast<decltype(M::reservedReport08)>(&reserved),
                           reinterpret_cast<decltype(M::forwardError)>(&forwardError),
                           reinterpret_cast<decltype(M::query10)>(&query),
                           reinterpret_cast<decltype(M::query14)>(&query),
                           reinterpret_cast<decltype(M::query18)>(&query),
                           reinterpret_cast<decltype(M::tokenize)>(&tokenize),
                           reinterpret_cast<decltype(M::tokenBytes)>(&tokenBytes),
                           reinterpret_cast<decltype(M::tokenLength)>(&tokenLength),
                           reinterpret_cast<decltype(M::tokenString)>(&tokenString),
                           reinterpret_cast<decltype(M::setLine)>(&set<&Parser::line>),
                           reinterpret_cast<decltype(M::setColumn)>(&set<&Parser::column>),
                           reinterpret_cast<decltype(M::setPosition)>(&set<&Parser::position>),
                           reinterpret_cast<decltype(M::setSource)>(&set<&Parser::source>),
                           reinterpret_cast<decltype(M::setTabWidth)>(&set<&Parser::tabWidth>),
                           reinterpret_cast<decltype(M::line)>(&get<&Parser::line>),
                           reinterpret_cast<decltype(M::column)>(&get<&Parser::column>),
                           reinterpret_cast<decltype(M::position)>(&get<&Parser::position>),
                           reinterpret_cast<decltype(M::source)>(&get<&Parser::source>),
                           reinterpret_cast<decltype(M::tabWidth)>(&get<&Parser::tabWidth>),
                           reinterpret_cast<decltype(M::advancePosition)>(&advancePosition),
                           reinterpret_cast<decltype(M::clearEndOfInput)>(&clearEnd),
                           reinterpret_cast<decltype(M::bufferedCount)>(&bufferedCount),
                           reinterpret_cast<decltype(M::discardBuffer)>(&discardBuffer),
                           reinterpret_cast<decltype(M::bindInput)>(&bindInput)};
    return methods;
}
const NativeLegacyBParserMethods& LegacyBParserMethods() noexcept {
    using M = NativeLegacyBParserMethods;
    using T = NativeLegacyParserToken;
    using Base = NativeLegacyParserBaseMethods;
    static const M table = [] {
        M m{};
        static_cast<Base&>(m) = LegacyParserBaseMethods();
        m.report = reinterpret_cast<decltype(m.report)>(&report);
        m.error = reinterpret_cast<decltype(m.error)>(&error);
        m.destroy = reinterpret_cast<decltype(m.destroy)>(&destroy);
        m.keyword = reinterpret_cast<decltype(m.keyword)>(&keyword);
        m.readToken = reinterpret_cast<decltype(m.readToken)>(&readToken);
        m.rollBack = reinterpret_cast<decltype(m.rollBack)>(&rollBack);
        m.saveIndices = reinterpret_cast<decltype(m.saveIndices)>(&saveIndices);
        m.popIndices = reinterpret_cast<decltype(m.popIndices)>(&popIndices<false>);
        m.restoreIndices = reinterpret_cast<decltype(m.restoreIndices)>(&popIndices<true>);
        m.addToken = reinterpret_cast<decltype(m.addToken)>(&addToken);
        m.outOfMemory = reinterpret_cast<decltype(m.outOfMemory)>(&outOfMemory);
        m.message = reinterpret_cast<decltype(m.message)>(&message);
        m.diagnostic = reinterpret_cast<decltype(m.diagnostic)>(&diagnostic);
        m.reportError = reinterpret_cast<decltype(m.reportError)>(&reportError);
        m.printError = reinterpret_cast<decltype(m.printError)>(&printError);
        m.defaultSource = reinterpret_cast<decltype(m.defaultSource)>(&defaultSource);
        m.tokenSource = reinterpret_cast<decltype(m.tokenSource)>(&tokenProperty<&T::source, &Base::source>);
        m.tokenLine = reinterpret_cast<decltype(m.tokenLine)>(&tokenProperty<&T::line, &Base::line>);
        m.tokenColumn = reinterpret_cast<decltype(m.tokenColumn)>(&tokenProperty<&T::column, &Base::column>);
        m.inputSourceName = reinterpret_cast<decltype(m.inputSourceName)>(&inputSourceName);
        m.clearTextOffset = reinterpret_cast<decltype(m.clearTextOffset)>(&clearOffset);
        m.tokenTextDone = reinterpret_cast<decltype(m.tokenTextDone)>(&tokenTextDone);
        m.readCharacter = reinterpret_cast<decltype(m.readCharacter)>(&readCharacter);
        m.peekCharacter = reinterpret_cast<decltype(m.peekCharacter)>(&atEnd);
        return m;
    }();
    return table;
}
} // namespace lrc::game
