#pragma once
#include "native_shader_variant_program.h"
#include "../recovery/foundation_string_format.h"
namespace dagor_native::shaders {
struct ShaderVariantValueRuntime {
    ShaderVariantProgramRuntime& program;
    lrc::foundation::FormatWorkspace& formatting;
    void* diagnosticContext=nullptr;
    void (*fatalNormalization)(void*,const char*,double,std::int32_t,const char*)=nullptr;
};
void ConnectShaderVariantValueDiagnostics(ShaderVariantValueRuntime&,lrc::foundation::EngineDiagnostics&);
// The destination is an unconstructed native String result. Each call writes
// its complete header and transfers ownership to the caller.
void DescribeShaderVariantParameter(ShaderVariantValueRuntime&,const ShaderVariantProgram&,ShaderGlobalText& destination,std::int32_t index); //00672870
void DescribeShaderVariantProgram(ShaderVariantValueRuntime&,const ShaderVariantProgram&,ShaderGlobalText& destination); //00672338
std::int32_t NormalizeShaderVariantValue(ShaderVariantValueRuntime&,ShaderVariantProgram&,std::int32_t index,float value); //00672160
} // namespace dagor_native::shaders
