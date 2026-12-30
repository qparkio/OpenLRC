#pragma once
#include "GameLegacyMaterialTextures.h"

namespace lrc::game {
namespace texture_script {
// Numeric token IDs are shared with the script method table and saved tokens.
enum Token : std::int32_t {
    End, Invalid, Space, LineBreak, Comment, Identifier, Real, Integer, Quoted, SingleQuoted,
    Plus, Minus, Multiply, Divide, Modulo, Equal, Assign, Less, Greater, NotEqual, LessEqual, GreaterEqual,
    LeftParen, RightParen, LogicalNot, LogicalAnd, LogicalOr, Complement, Xor, BitAnd, BitOr, RightShift, LeftShift,
    LeftBracket, RightBracket, LeftBrace, RightBrace, DoubleAt, At, DoubleHash, Hash, Dollar, DoubleDollar, Arrow,
    Question, Backslash, Comma, Dot, Semicolon, Colon, Scope,
    Rate, Texture, U, V, Wrap, Clamp, Border, Quality, LodBias, Anisotropy
};
} // namespace texture_script
struct NativeLegacyParser;
struct NativeLegacyBParser;
struct NativeLegacyParserInput;
struct NativeLegacyParserBaseMethods {
    void (__thiscall* report)(NativeLegacyParser*, std::int32_t source, std::int32_t line,
        std::int32_t column, const char*); //+00,base696a08 RET10 does not writeEAX
    void (__thiscall* error)(NativeLegacyParser*, const char*); //+04
    void (__thiscall* reservedReport08)(NativeLegacyParser*, std::uintptr_t,
        std::uintptr_t, std::uintptr_t, std::uintptr_t); //+08,696a08 RET10/noEAXwrite
    void (__thiscall* forwardError)(NativeLegacyParser*, const char*); //+0c
    std::int32_t (__thiscall* query10)(NativeLegacyParser*, std::uintptr_t); //+10,EAX0/RET4
    std::int32_t (__thiscall* query14)(NativeLegacyParser*, std::uintptr_t);
    std::int32_t (__thiscall* query18)(NativeLegacyParser*, std::uintptr_t);
    std::int32_t (__thiscall* tokenize)(NativeLegacyParser*); //+1c,71eee4
    const char* (__thiscall* tokenBytes)(NativeLegacyParser*); //+20
    std::int32_t (__thiscall* tokenLength)(NativeLegacyParser*); //+24,count-1
    NativeScoreString* (__thiscall* tokenString)(NativeLegacyParser*); //+28
    void (__thiscall* setLine)(NativeLegacyParser*, std::int32_t); //+2c,field34
    void (__thiscall* setColumn)(NativeLegacyParser*, std::int32_t); //+30,field38
    void (__thiscall* setPosition)(NativeLegacyParser*, std::int32_t); //+34,field3c
    void (__thiscall* setSource)(NativeLegacyParser*, std::int32_t); //+38,field40
    void (__thiscall* setTabWidth)(NativeLegacyParser*, std::int32_t); //+3c,field04
    std::int32_t (__thiscall* line)(NativeLegacyParser*); //+40
    std::int32_t (__thiscall* column)(NativeLegacyParser*); //+44
    std::int32_t (__thiscall* position)(NativeLegacyParser*); //+48
    std::int32_t (__thiscall* source)(NativeLegacyParser*); //+4c
    std::int32_t (__thiscall* tabWidth)(NativeLegacyParser*); //+50
    void (__thiscall* advancePosition)(NativeLegacyParser*, std::uint8_t); //+54
    void (__thiscall* clearEndOfInput)(NativeLegacyParser*); //+58
    std::int32_t (__thiscall* bufferedCount)(NativeLegacyParser*); //+5c
    void (__thiscall* discardBuffer)(NativeLegacyParser*); //+60
    void (__thiscall* bindInput)(NativeLegacyParser*, NativeLegacyParserInput*); //+64
};
struct NativeLegacyBParserMethods : NativeLegacyParserBaseMethods {
    void (__thiscall* destroy)(NativeLegacyBParser*, std::uint32_t); //+68
    std::int32_t (__thiscall* keyword)(NativeLegacyBParser*, const char*); //+6c
    std::int32_t (__thiscall* readToken)(NativeLegacyBParser*); //+70
    void (__thiscall* rollBack)(NativeLegacyBParser*); //+74
    std::int32_t (__thiscall* saveIndices)(NativeLegacyBParser*); //+78
    std::int32_t (__thiscall* popIndices)(NativeLegacyBParser*); //+7c
    std::int32_t (__thiscall* restoreIndices)(NativeLegacyBParser*); //+80
    std::int32_t (__thiscall* addToken)(NativeLegacyBParser*, std::int32_t,
        std::int32_t, const char*); //+84,RET0c
    void (__thiscall* outOfMemory)(NativeLegacyBParser*); //+88
    void (__thiscall* message)(NativeLegacyBParser*, std::int32_t kind,
        std::int32_t source, std::int32_t line, std::int32_t column,
        const char*, std::int32_t extra); //+8c,RET18
    void (__thiscall* diagnostic)(NativeLegacyBParser*, std::int32_t,
        const char*, std::int32_t); //+90,RET0c including ignored third word
    void (__thiscall* reportError)(NativeLegacyBParser*, const char*); //+94
    void (__thiscall* printError)(NativeLegacyBParser*, const char*); //+98
    const char* (__thiscall* defaultSource)(NativeLegacyBParser*); //+9c
    std::int32_t (__thiscall* tokenSource)(NativeLegacyBParser*); //+a0
    std::int32_t (__thiscall* tokenLine)(NativeLegacyBParser*); //+a4
    std::int32_t (__thiscall* tokenColumn)(NativeLegacyBParser*); //+a8
    const char* (__thiscall* inputSourceName)(NativeLegacyBParser*, std::int32_t); //+ac
    void (__thiscall* clearTextOffset)(NativeLegacyBParser*); //+b0
    std::int32_t (__thiscall* tokenTextDone)(NativeLegacyBParser*); //+b4
    std::uint32_t (__thiscall* readCharacter)(NativeLegacyBParser*, std::uint8_t*); //+b8
    std::uint32_t (__thiscall* peekCharacter)(NativeLegacyBParser*); //+bc
};
struct NativeLegacyParserInputMethods {
    std::uint32_t (__thiscall* endOfSource)(NativeLegacyParserInput*); //+00
    std::uint32_t (__thiscall* readCharacter)(NativeLegacyParserInput*); //+04
    void (__thiscall* bindParser)(NativeLegacyParserInput*, NativeLegacyParser*); //+08
    std::uint32_t (__thiscall* noSource)(NativeLegacyParserInput*); //+0c
    const char* (__thiscall* sourceName)(NativeLegacyParserInput*, std::int32_t); //+10
    void (__thiscall* destroy)(NativeLegacyParserInput*, std::uint32_t); //+14
    std::int32_t (__thiscall* findSource)(NativeLegacyParserInput*, const char*); //+18
    std::uint32_t (__thiscall* loadBuffer)(NativeLegacyParserInput*, const void*,
        std::int32_t, const char*); //+1c,RET0c
    std::uint32_t (__thiscall* selectSource)(NativeLegacyParserInput*, std::int32_t); //+20
    std::uint32_t (__thiscall* loadFile)(NativeLegacyParserInput*, const char*); //+24
    void (__thiscall* outOfMemory)(NativeLegacyParserInput*); //+28
    void (__thiscall* openError)(NativeLegacyParserInput*, const char*); //+2c
    void (__thiscall* readError)(NativeLegacyParserInput*, const char*); //+30
};
struct NativeLegacyParser {
    const NativeLegacyParserBaseMethods* methods; //+00
    std::int32_t tabWidth; //+04,constructor8
    std::uint8_t carriageReturn; //+08
    std::uint8_t unknown09[3];
    NativeLegacyParserInput* input; //+0c
    ScoreNativeTable<std::uint8_t> buffer; //+10,reserves256 with getterdefault28
    std::uint8_t endOfInput; //+20
    std::uint8_t unknown21[3];
    NativeScoreString token; //+24,reserves256,string34
    std::int32_t line, column, position, source; //+34/+38/+3c/+40
    std::uint8_t sourceRequested; //+44
    std::uint8_t unknown45[3];
};
struct NativeLegacyParserToken {
    std::int32_t kind, source, line, column, textOffset; //stride14
};
struct NativeLegacyBParser {
    NativeLegacyParser base;
    NativeScoreString tokenStorage; //+48
    ScoreNativeTable<NativeLegacyParserToken> tokens; //+58
    NativeScoreString currentText; //+68
    std::int32_t kind; //+78
    std::int32_t integer; //+7c
    float real; //+80
    std::int32_t index, previousIndex, textOffset; //+84/+88/+8c
    ScoreNativeTable<std::int32_t> savedIndices; //+90
    std::uint8_t skipSpace, skipLineBreaks, skipComments, retainTokens;
    std::uint8_t convertNumbers, decodeStrings, mergeQuotes;
    std::uint8_t unknowna7;
};
struct NativeLegacyParserSource {
    char* name; //+00,owned by live stringAllocator34
    std::uint8_t* bytes; //+04,same ownership
    std::uint32_t count; //+08
};
struct NativeLegacyParserSourcePosition {
    std::int32_t source, line, column;
    std::uint32_t position;
};
struct NativeLegacyParserInput {
    const NativeLegacyParserInputMethods* methods;
    NativeLegacyParser* parser; //+04
    ScoreNativeTable<NativeLegacyParserSource> sources; //+08,table default28
    ScoreNativeTable<NativeLegacyParserSourcePosition> savedSources; //+18,table default28
    std::int32_t currentSource; //+28,constructor-1
    std::uint32_t position; //+2c
    std::uint8_t endOfSource, retainSources; //+30/+31
    std::uint8_t unknown32[2];
};
struct NativeLegacyTextureScriptParser {
    NativeLegacyBParser parser; //+00
    NativeLegacyParserInput input; //+a8
    NativeScoreString diagnosticText, directory, stem; //+dc/+ec/+fc
    ScoreNativeTable<NativeScoreString> frameNames; //+10c
    NativeLegacyTextureAnimation* animation; //+11c
    NativeLegacyTextureFactory* factory; //+120
    float lodBias; //+124,texture virtual+30 receives the original float bits
    std::uint8_t setLodBias; //+128
    std::uint8_t unknown129[3];
    float anisotropyMultiplier; //+12c
    std::int32_t addressU, addressV; //+130/+134,texture virtual+1c/+20
    std::uint32_t borderColor; //+138,texture virtual+24
    std::uint8_t required; //+13c
    std::uint8_t unknown13d[3];
};
const NativeLegacyParserBaseMethods& LegacyParserBaseMethods() noexcept;
const NativeLegacyBParserMethods& LegacyBParserMethods() noexcept;
const NativeLegacyBParserMethods& LegacyTextureScriptParserMethods() noexcept;
const NativeLegacyParserInputMethods& LegacyParserInputMethods() noexcept;
NativeLegacyBParser* __fastcall ConstructLegacyBParser(NativeLegacyBParser*, void*, NativeLegacyParserInput*);
NativeLegacyParserInput* __fastcall ConstructLegacyParserInput(NativeLegacyParserInput*, void*, NativeLegacyParser*);
NativeLegacyTextureScriptParser* __fastcall ConstructLegacyTextureScriptParser(NativeLegacyTextureScriptParser*);
void __fastcall DestroyLegacyTextureScriptParserMembers(NativeLegacyTextureScriptParser*); //711a8c,stack owner
}
static_assert(sizeof(lrc::game::NativeLegacyParserBaseMethods) == 0x68);
static_assert(sizeof(lrc::game::NativeLegacyBParserMethods) == 0xc0);
static_assert(sizeof(lrc::game::NativeLegacyParserInputMethods) == 0x34);
static_assert(sizeof(lrc::game::NativeLegacyParser) == 0x48);
static_assert(sizeof(lrc::game::NativeLegacyBParser) == 0xa8);
static_assert(sizeof(lrc::game::NativeLegacyParserToken) == 0x14);
static_assert(sizeof(lrc::game::NativeLegacyParserSource) == 0x0c);
static_assert(sizeof(lrc::game::NativeLegacyParserSourcePosition) == 0x10);
static_assert(sizeof(lrc::game::NativeLegacyParserInput) == 0x34);
static_assert(sizeof(lrc::game::NativeLegacyTextureScriptParser) == 0x140);
static_assert(offsetof(lrc::game::NativeLegacyBParser, tokens) == 0x58);
static_assert(offsetof(lrc::game::NativeLegacyBParser, savedIndices) == 0x90);
static_assert(offsetof(lrc::game::NativeLegacyTextureScriptParser, input) == 0xa8);
static_assert(offsetof(lrc::game::NativeLegacyTextureScriptParser, animation) == 0x11c);
static_assert(offsetof(lrc::game::NativeLegacyTextureScriptParser, required) == 0x13c);
