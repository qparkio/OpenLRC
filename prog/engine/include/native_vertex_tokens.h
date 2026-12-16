#pragma once
#include "native_dx9.h"

namespace dagor_native::dx9 {

// Internal Dagor vertex-program tokens, before translation to D3D VS 1.1.
// The numeric values are from the jump table at 00926990 and reader bodies.
enum class VertexToken : std::uint32_t {
    Version=1, End=3, Declaration=4, DefineConstant=5, Add=6,
    MoveAddress=7, Dot3=8, Dot4=9, Distance=10, ExpPartial=11,
    Light=12, LogPartial=13, MultiplyAdd=14, Maximum=15,
    Minimum=16, Move=17, Multiply=18, Reciprocal=19,
    ReciprocalSqrt=20, SetGreaterEqual=21, SetLessThan=22,
    Subtract=23, Negate=24, RelativeAddress=25,
    X=26, Y=27, Z=28, W=29, Constant=30, Temporary=31, Input=32,
    Color0=33, Color1=34, Fog=35, Position=36, PointSize=37, Texture=38
};
enum class VertexTokenErrorKind {
    OutOfInput, VersionExpected, Version11Expected, UnknownInstruction,
    SourceRegisterExpected, ComponentExpected, VectorComponentsExpected,
    UnknownOutputRegister, InputRegisterExpected, ConstantRegisterExpected
};
struct VertexTokenError {
    VertexTokenErrorKind kind;
    std::int32_t consumed;
    std::int32_t instruction;
};
struct VertexWordBuffer {
    std::int32_t capacity=0, count=0;
    std::uint32_t* words=nullptr;
    BufferAllocator allocator;
};
struct VertexTokenTranslator {
    VertexWordBuffer output;                    // 009B8580..8F, growth 100 words
    const std::uint32_t* cursor=nullptr;         // 009B8590
    const std::uint32_t* begin=nullptr;          // 009B8594
    std::int32_t inputCount=0, consumed=0;       // 009B8598/9C
    std::int32_t instruction=0;                 // 009B85A0; includes End
    std::uint32_t current=0;                    // 009B85A4; not restored by rewind
    void* diagnosticContext=nullptr;
    // Explicit boundary for native String formatting / driver diagnostics.
    // 007FCCD8 uses external 00795B54/00795C78, then throws type 0092F928.
    void (*report)(void*,VertexTokenErrorKind,std::int32_t consumed,
        std::int32_t instruction)=nullptr;
};
struct VertexTokenInitialization {
    void* context=nullptr;
    BufferAllocator (*getAllocator)(void*)=nullptr; // 007A7E2C
    void (*registerFinalizer)(void*,VertexTokenTranslator*)=nullptr;
};

std::uint32_t ReadVertexToken(VertexTokenTranslator&); // 007FCE44
void RewindVertexToken(VertexTokenTranslator&); // 007FCC94
std::uint32_t EmitVertexWord(VertexTokenTranslator&,std::uint32_t); // 007FCEF8
std::uint32_t EmitVertexOperand(VertexTokenTranslator&,std::uint32_t); // 007FCCCC
std::uint32_t ReadVertexSourceRegister(VertexTokenTranslator&); // 007FCE88
std::uint32_t ReadVertexDestination(VertexTokenTranslator&); // 007FCFD8
std::uint32_t ReadVertexScalarSource(VertexTokenTranslator&); // 007FD0EC
void ParseVertexMultiplyAdd(VertexTokenTranslator&); // 007FD14C
void ParseVertexUnaryVector(VertexTokenTranslator&,std::uint32_t d3dOpcode); // 007FD4E8
void ParseVertexAddressMove(VertexTokenTranslator&); // 007FD620
void ParseVertexConstant(VertexTokenTranslator&); // 007FD714
void ParseVertexDeclaration(VertexTokenTranslator&); // 007FD854
void ParseCurrentVertexInstruction(VertexTokenTranslator&); // 007FB13C
void ParseVertexProgram(VertexTokenTranslator&); // 007FAECC
const std::uint32_t* TranslateVertexProgram(VertexTokenTranslator&,
    const std::uint32_t* tokens,std::int32_t count,std::int32_t* outputCount); // 007FADF4
void InitializeVertexTokenTranslator(VertexTokenTranslator&,
    const VertexTokenInitialization&); // 007FD980
void FinalizeVertexTokenTranslator(VertexTokenTranslator&); // 007FD9AC

} // namespace dagor_native::dx9
