#pragma once
#include "native_shader_script.h"

namespace dagor_native::shaders {
struct ShaderMatrixDriver;
// A typed view of the original Driver3d slots used by the cache owner. The
// runtime reads the current driver from ShaderScriptRuntime for every call.
struct ShaderMatrixDriverMethods {
    dx9::OpaqueMethod beforePixelShader[48];
    std::uint32_t (LRC_DX9_THISCALL* SetPixelShader)(ShaderMatrixDriver*,std::uint32_t); // +C0
    dx9::OpaqueMethod beforeAffine[17];
    std::uint32_t (LRC_DX9_THISCALL* GetAffineTransform)(ShaderMatrixDriver*,std::uint32_t,ShaderAffineMatrix*); // +108
    std::uint32_t (LRC_DX9_THISCALL* GetMatrixTransform)(ShaderMatrixDriver*,std::uint32_t,ShaderMatrix*); // +10C
    dx9::OpaqueMethod beforeStateBlock[23];
    std::uint32_t (LRC_DX9_THISCALL* ApplyStateBlock)(ShaderMatrixDriver*,std::uint32_t); // +16C
    dx9::OpaqueMethod beforeVertexDeclaration[59];
    std::uint32_t (LRC_DX9_THISCALL* SetVertexDeclaration)(ShaderMatrixDriver*,std::uint32_t); // +25C
};
struct ShaderMatrixDriver {const ShaderMatrixDriverMethods* methods;};

// The two original containers are twenty bytes apart. Only +4 (count) is
// accessed by0066E348; ownership/element semantics are not invented here.
struct ShaderConstantCacheStorage {
    std::uint32_t capacity=0,count=0;
    std::uint32_t unrecovered[3]{};
};
struct ShaderMatrixRuntime {
    ShaderScriptRuntime* script=nullptr;
    // This is the post-MathTables initialization value of009787C8. The actual
    //0067AE9C initializer is recovered by foundation::MathTables, not claimed
    // again by this module. Kept writable to preserve native pointer behavior.
    ShaderAffineMatrix identity{{1,0,0,0,1,0,0,0,1,0,0,0}};
    ShaderMatrix view{},projection{},worldViewProjection{}; //00935040/80/C0
    std::uint8_t shadersBound=0; //00935100
    ShaderConstantCacheStorage vertexConstants,pixelConstants; //00935104/118
    std::uint32_t stateBlock=0xffffffffu; //0092B7CC
    std::uint8_t inverseValid=0,projectionValid=0; //0093512C/130
    ShaderAffineMatrix affineView{}; //00935134
    std::uint32_t worldKey=0; //00935164
    ShaderAffineMatrix inverseWorldView{}; //00935168
    float projectionAxisExtents[4]{}; //00935198
};

void ResetShaderMatrixState(ShaderMatrixRuntime&); //0066E2C0
void ClearShaderConstantCache(ShaderConstantCacheStorage&); //0066E348
void SetShaderBindingsActive(ShaderMatrixRuntime&,std::uint32_t); //0066E370, low byte
bool ApplyCachedShaderStateBlock(ShaderMatrixRuntime&,std::uint32_t); //0066E378
void ClearShaderBindings(ShaderMatrixRuntime&); //0066E3A8
bool SetCachedShaderWorldTransform(ShaderMatrixRuntime&,std::uint32_t key,const ShaderAffineMatrix*); //0066E428
const ShaderAffineMatrix* GetCachedShaderInverseWorldView(ShaderMatrixRuntime&); //0066E46C
const float* GetCachedShaderProjectionAxisExtents(ShaderMatrixRuntime&); //0066E7F0
const ShaderMatrix* GetCachedShaderWorldViewProjection(ShaderMatrixRuntime&); //0066E808

// Host composition, not an additional native function. Both runtimes must
// outlive this binding. Configures the interpreter's actual cached getters;
// it does not reset their validity flags, world key, or driver state.
void ConnectShaderScriptMatrices(ShaderScriptRuntime&,ShaderMatrixRuntime&);

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(ShaderConstantCacheStorage)==20,"original cache spacing");
static_assert(offsetof(ShaderMatrixDriverMethods,GetAffineTransform)==0x108 && offsetof(ShaderMatrixDriverMethods,GetMatrixTransform)==0x10c,"native matrix getter slots");
static_assert(offsetof(ShaderMatrixDriverMethods,ApplyStateBlock)==0x16c && offsetof(ShaderMatrixDriverMethods,SetVertexDeclaration)==0x25c,"native shader binding slots");
#endif
} // namespace dagor_native::shaders
