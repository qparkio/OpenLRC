#pragma once
#include "ShaderMeshVertexData.h"
#include "../include/native_dx9_driver_dispatch.h"
#include "../recovery/foundation_diagnostics.h"

namespace dagor_native::shaders {
struct ShaderMeshDeclaration {
    std::uint32_t* tokens;
    std::int32_t tokenCount,driverHandle,stride;
};
struct ShaderMeshDeclarationRuntime {
    ShaderValueTable<ShaderMeshDeclaration>& declarations; //00934FA8
    lrc::foundation::ContainerAllocator*& temporaryArrays; //009B6A28
    lrc::foundation::ContainerAllocator*& arrays; //009B6A30
    dx9::InitializingDriver*& driver; //009B560C
    lrc::foundation::EngineDiagnostics& diagnostics;
    void* resizeContext;
    std::uint8_t (*resizeInPlace)(void*,lrc::foundation::ContainerAllocator&,void*,std::uint32_t);
};
class ShaderDeclarationStorageFailure:public std::runtime_error {
public:ShaderDeclarationStorageFailure():std::runtime_error("native shader declaration reaches invalid storage"){}
};
std::int32_t FindOrCreateShaderMeshDeclaration(ShaderMeshDeclarationRuntime&,const ShaderVertexChannel*,std::int32_t count,std::int32_t stride); //00665188
std::int32_t ShaderMeshChannelStride(const ShaderVertexChannel*,std::int32_t count); //0066578C
void DestroyShaderMeshDeclarations(ShaderMeshDeclarationRuntime&); //0066589C, no storage clearing
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(ShaderMeshDeclaration)==16);
#endif
}
