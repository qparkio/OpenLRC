#pragma once
#include "native_dx9.h"

namespace dagor_native::dx9 {

// Internal Dagor token values, independently recovered from 009267E0.
// Versions 1/2/3/4 select PS 1.1/1.3/1.4/2.0 respectively.
enum class PixelToken : std::uint32_t {
    Nop=0, Version, Comment, End, Move, Add, Subtract, MultiplyAdd, Multiply,
    Dot3, Dot4, Interpolate, TextureCoordinate, TextureKill, Texture,
    TextureBump, TextureBumpLuminance, TextureRegister2AR, TextureRegister2GB,
    TextureMatrix32Pad, TextureMatrix32, TextureMatrix33Pad, TextureMatrix33,
    TextureMatrix33Specular, TextureMatrix33VSpecular, Conditional, Define,
    TextureRegister2RGB, TextureDot3, TextureMatrix32Depth, TextureDot,
    TextureMatrix, TextureDepth, Compare, BumpEnvironment, Phase,
    Register, Constant, Color0, Color1, Times2, Times4, Times8,
    Divide2, Divide4, Divide8, Saturate, Complement, Bias, Negate,
    R, G, B, A, RGB, XYW, DivideZ, DivideW, Coissue, Sampler,
    OutputColor, OutputDepth, PartialPrecision, Texture2D, Cube, Volume,
    LodBias, Project, Declare, Absolute, Dot2Add, Exp, Fraction, Log,
    Minimum, Maximum, Reciprocal, ReciprocalSqrt
};
enum class PixelTokenErrorKind {
    OutOfInput, VersionExpected, UnknownVersion, UnknownInstruction,
    UnknownDestination, UnknownSource, ComplementConflict, ScaleRequires14,
    UnknownTextureSource, SignedScaleRequired, UnknownConstant,
    BothDepthDivisors, DepthDivisorWithXYW, UnknownModernDestination,
    RegisterExpected, SamplerExpected, ConditionalR0AlphaExpected,
    ConstantExpected, R5Expected
};
struct PixelTokenError {
    PixelTokenErrorKind kind;
    std::int32_t consumed;
    std::uint32_t token;
};
struct PixelWordBuffer {
    std::int32_t capacity=0, count=0;
    std::uint32_t* words=nullptr;
    BufferAllocator allocator;
};
struct PixelTokenTranslator {
    PixelWordBuffer output;                      // 009B8440..4F, growth 256
    const std::uint32_t* cursor=nullptr;          // 009B8470
    const std::uint32_t* begin=nullptr;           // 009B8474
    std::int32_t inputCount=0, consumed=0;        // 009B8478/7C
    std::uint32_t version=0, current=0;           // 009B8480/84
    std::uint8_t coissue=0;                       // 009B8488; persists across calls
    void* diagnosticContext=nullptr;
    // Explicit String/diagnostic boundary. Native 007F7394 and its inline
    // copies format through 00795B54/00795C78 then throw type 0092F840.
    void (*report)(void*,PixelTokenErrorKind,std::int32_t consumed,
        std::uint32_t current)=nullptr;
};

std::uint32_t ReadPixelToken(PixelTokenTranslator&);             // 007F5B34
void RewindPixelToken(PixelTokenTranslator&);                    // 007F5B78
void EmitPixelOperand(PixelTokenTranslator&,std::uint32_t);      // 007F5BB0
void EmitPixelWord(PixelTokenTranslator&,std::uint32_t);         // 007F7AA4
void EmitPixelOpcode(PixelTokenTranslator&,std::uint32_t);       // 007F7A4C
const char* PixelTokenName(std::uint32_t);                       // 007F6624
void SkipPixelTokens(PixelTokenTranslator&,std::int32_t);        // 007F6810
std::uint32_t ReadPixelTextureDestination(PixelTokenTranslator&);// 007F7A6C
std::uint32_t ReadPixelLegacyDestination(PixelTokenTranslator&); // 007F68E4
std::uint32_t ReadPixelLegacySource(PixelTokenTranslator&);      // 007F6A74
std::uint32_t ReadPixelModernDestination(PixelTokenTranslator&,
    std::uint8_t allowInputs);                                 // 007F6488
void ParsePixelLegacyTexture(PixelTokenTranslator&,std::uint32_t);// 007F5468
void ParsePixel14Texture(PixelTokenTranslator&,std::uint32_t);   // 007F5544
void ParsePixelModernTernary(PixelTokenTranslator&,std::uint32_t);// 007F56D4
void ParsePixelModernBinary(PixelTokenTranslator&,std::uint32_t);// 007F5BBC
void ParsePixelModernUnary(PixelTokenTranslator&,std::uint32_t); // 007F5F14
void ParsePixelModernConstant(PixelTokenTranslator&);           // 007F6160
void ParsePixelDeclaration(PixelTokenTranslator&);              // 007F61D8
void ParsePixelModernTexture(PixelTokenTranslator&);            // 007F639C
void ParsePixelLegacyConstant(PixelTokenTranslator&);           // 007F6854
void ParsePixelLegacyTernary(PixelTokenTranslator&,std::uint32_t);// 007F6C60
void ParsePixelLegacyBinary(PixelTokenTranslator&,std::uint32_t);// 007F74F4
bool TranslatePixelProgram(PixelTokenTranslator&,
    const std::uint32_t* tokens,std::int32_t count);             // 007F30CC

} // namespace dagor_native::dx9
