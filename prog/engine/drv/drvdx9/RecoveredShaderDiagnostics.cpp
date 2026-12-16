#include "../../include/native_shader_diagnostics.h"
#include <cstdarg>

namespace dagor_native::dx9 {
namespace {
void FormatShaderError(ShaderDiagnosticRuntime& runtime,ShaderDiagnosticStage stage,
    const std::int32_t* prefixArguments,const char* format,const unsigned char* arguments) {
    using namespace lrc::foundation;
    StringBuffer message(*runtime.strings);
    // The native inlined String constructor first attempts a one-byte empty
    // allocation. Failure skips the prefix, but still attempts the append.
    message.Assign(nullptr);
    if(message.Storage().count) {
        const auto* prefix=stage==ShaderDiagnosticStage::Pixel?
            "shader error at offset %d: ":"vprog error at offset %d (instr %d): ";
        VStringPrintf(message,*runtime.workspace,100,prefix,
            {reinterpret_cast<const unsigned char*>(prefixArguments)});
    }
    VStringAppendPrintf(message,*runtime.workspace,100,format,{arguments});
    SetDriverDiagnosticSource(*runtime.driver,
        stage==ShaderDiagnosticStage::Pixel?runtime.pixelSource:runtime.vertexSource,
        stage==ShaderDiagnosticStage::Pixel?0x94:0x27);
    FormatDriverDiagnostic(*runtime.driver,*runtime.formatters,"%s",message.CStr());
    runtime.raise(runtime.exceptionContext,stage);
    // This normal tail exists in the original body after _CxxThrowException.
    // Normal return is useful only for the controlled exception-boundary test.
}
}
void RaiseShaderDiagnosticException(void*,ShaderDiagnosticStage stage){throw ShaderDiagnosticException{stage};}

void ThrowPixelShaderDiagnostic(ShaderDiagnosticRuntime& runtime,std::int32_t consumed,const char* format,...) {
    std::va_list arguments;va_start(arguments,format);
    FormatShaderError(runtime,ShaderDiagnosticStage::Pixel,&consumed,format,
        reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
void ThrowVertexShaderDiagnostic(ShaderDiagnosticRuntime& runtime,std::int32_t consumed,
    std::int32_t instruction,const char* format,...) {
    const std::int32_t prefixArguments[]{consumed,instruction};
    std::va_list arguments;va_start(arguments,format);
    FormatShaderError(runtime,ShaderDiagnosticStage::Vertex,prefixArguments,format,
        reinterpret_cast<const unsigned char*>(arguments));
    va_end(arguments);
}
} //namespace dagor_native::dx9
