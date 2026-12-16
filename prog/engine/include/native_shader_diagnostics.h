#pragma once
#include "native_dx9_driver_diagnostics.h"
#include "../recovery/foundation_string_format.h"

namespace dagor_native::dx9 {
enum class ShaderDiagnosticStage:std::uint32_t {Pixel,Vertex};
struct ShaderDiagnosticException {ShaderDiagnosticStage stage;};
void RaiseShaderDiagnosticException(void*,ShaderDiagnosticStage);

struct ShaderDiagnosticRuntime {
    DriverDiagnosticState* driver=nullptr;
    const DriverDiagnosticFormatters* formatters=nullptr;
    lrc::foundation::ContainerAllocator* strings=nullptr; //009B6A34
    lrc::foundation::FormatWorkspace* workspace=nullptr; //009B6980 scratch
    void* exceptionContext=nullptr;
    // Original _CxxThrowException types are0092F840/0092F928. The host adapter
    // throws a readable typed exception; native MSVC EH ABI is not claimed.
    // If a test callback returns, the stock normal cleanup tail is preserved.
    void (*raise)(void*,ShaderDiagnosticStage)=RaiseShaderDiagnosticException;
    const char* pixelSource="../..\\prog/engine/drv/drvdx9\\pshader.cpp"; //00A11D18
    const char* vertexSource="../..\\prog/engine/drv/drvdx9\\vpparser.cpp"; //00A12538
};
// Parser globals are captured at the native call's entry. consumed/instruction
// are separate snapshots because the allocator/formatter can call host code.
void ThrowPixelShaderDiagnostic(ShaderDiagnosticRuntime&,std::int32_t consumed,
    const char* format,...); //007F7394
void ThrowVertexShaderDiagnostic(ShaderDiagnosticRuntime&,std::int32_t consumed,
    std::int32_t instruction,const char* format,...); //007FCCD8
} //namespace dagor_native::dx9
