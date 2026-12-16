#pragma once
#include "native_dx9_blocks.h"

namespace dagor_native::shaders {
enum class ShaderFunction : std::int32_t {
    TimePhase,Sin,Cos,Pow,Root,Sqrt,Radians,Degrees,AnimationFrame,WindCoefficient,FadeValue
};
enum class ShaderValueKind : std::int32_t {Invalid=-1,Scalar=0,Vector=1};
struct ShaderFunctionArgument {float value[4];ShaderValueKind kind;};
using ShaderFunctionArguments=dx9::StateRegistry<ShaderFunctionArgument>;
enum class ShaderFunctionFailure {InvalidRoot,InvalidSquareRoot,InvalidAnimationGrid,UnknownFunction};
struct ShaderFunctionDiagnostics {
    void* context=nullptr;
    // Original79455C/79429C diagnostic boundary. Native execution continues if
    // it returns, including an IDIV fault for a zero animation-grid divisor.
    void (*report)(void*,ShaderFunctionFailure,std::int32_t function,
        const float* values,const std::int32_t* integers)=nullptr;
};
struct ShaderFunctionMath {
    void* context=nullptr;
    // Explicit original float CRT dependencies. These callbacks do not claim
    // recovery of007ABC78,007ABC50 or007ABF20; no modern CRT is selected here.
    float (*sin)(void*,float)=nullptr;
    float (*cos)(void*,float)=nullptr;
    float (*pow)(void*,float,float)=nullptr;
};
struct ShaderFunctionRuntime {
    std::uint64_t timeMicroseconds=0; // relocated00934FA0/FA4; signed arithmetic
    ShaderFunctionMath math;
    ShaderFunctionDiagnostics diagnostics;
};
struct ShaderOverrideEntry {std::int32_t id,byteOffset;};
struct ShaderOverrideMap {
    std::uint32_t unrecovered[8];
    std::int32_t capacity,count;
    ShaderOverrideEntry* entries;
    void* allocator;
};

void SetShaderTime(ShaderFunctionRuntime&,std::uint64_t); //00664C34
void AdvanceShaderTime(ShaderFunctionRuntime&,std::int32_t microseconds); //00664C4C
//00664C5C returns an x87 quotient. The host uses double at this boundary:
// long double on MSVC is not an80-bit substitute. See the numeric oracle.
double ShaderTimePhase(const ShaderFunctionRuntime&,std::int32_t period,std::int32_t offset);
std::uint32_t ShaderParameterStorageSize(std::uint32_t type); //00664CD0
std::int32_t ShaderFunctionArgumentCount(std::int32_t); //006782D0
ShaderValueKind ShaderFunctionResultKind(std::int32_t); //00678324
const char* ShaderFunctionName(std::int32_t); //0067886C
void PrepareShaderFunctionArguments(std::int32_t,ShaderFunctionArguments&); //006781B0
bool EvaluateShaderFunction(ShaderFunctionRuntime&,std::int32_t,float* output,
    const ShaderFunctionArguments&); //00678360
std::int32_t FindShaderOverrideOffset(const ShaderOverrideMap&,std::int32_t id); //0066F660

static_assert(sizeof(ShaderFunctionArgument)==20,"native ShFunc argument record");
#if UINTPTR_MAX == 0xffffffffu
static_assert(offsetof(ShaderOverrideMap,count)==0x24 && offsetof(ShaderOverrideMap,entries)==0x28,"native override lookup fields");
#endif
} // namespace dagor_native::shaders
