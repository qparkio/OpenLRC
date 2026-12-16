#pragma once
#include "native_shader_functions.h"
#include "native_dx9_texture_objects.h"
#include "../recovery/foundation_containers.h"

namespace dagor_native::shaders {
enum class ShaderScriptOpcode : std::uint32_t {
    AlphaTest=0x01,SeparateAlphaBlend,AlphaBlend,Cull,
    Diffuse,Emissive,Specular,Ambient,FogColor,PixelConstant,FogMode,FogDensity,
    GetInteger,GetReal,GetTexture,GetVector,GetGlobalInteger,GetGlobalReal,GetGlobalTexture,GetGlobalVector,
    SetLocalReal,SetLocalVector,GetLocalReal,GetLocalVector,
    AddReal,SubtractReal,MultiplyReal,DivideReal,AddVector,SubtractVector,MultiplyVector,DivideVector,
    NegateReal,NegateVector,GetChannel,Reserved24,Reserved25,CallFunction,WorldViewProjection,HalfInverseTextureSize,
    ImmediateInteger,ImmediateReal,ImmediateVector,LocalViewX,LocalViewY,LocalViewZ,LocalViewPosition,
    WorldX,WorldY,WorldZ,WorldPosition,MakeVector,DisableSeparateAlphaBlend,DisableAlphaBlend,SampleConstants,
    SlopeDepthBias,TextureProjection,Texture,VertexConstant,DepthBias,DepthWrite,AlphaFunction,ColorWrite,DepthTest,
    Stencil,VertexArray,TextureColorOperation,TextureColorArgument1,TextureColorArgument2,
    TextureAlphaOperation,TextureAlphaArgument1,TextureAlphaArgument2,TextureFactor
};
const char* ShaderScriptOpcodeName(std::uint32_t); //006770EC, original diagnostics
struct ShaderAffineMatrix {float value[12];}; // four columns of three floats
struct ShaderMatrix {float value[16];};
struct ShaderScriptCaps {
    std::uint32_t unrecovered0,flags; // bit0x400: separate alpha blend
    std::uint32_t unrecovered1[21];
    std::int32_t vertexConstants; // +5C
};
struct ShaderScriptTexture;
struct ShaderScriptTextureMethods {
    dx9::OpaqueMethod destroy,release;
    std::uint32_t (LRC_DX9_THISCALL* Kind)(ShaderScriptTexture*); // +08
    dx9::OpaqueMethod beforeInformation[24];
    std::int32_t (LRC_DX9_THISCALL* GetInformation)(ShaderScriptTexture*,dx9::TextureLevelInfo*,std::uint32_t); // +6C
};
struct ShaderScriptTexture {const ShaderScriptTextureMethods* methods;};
struct ShaderTextureResolver;
struct ShaderTextureResolverMethods {
    ShaderScriptTexture* (LRC_DX9_THISCALL* Resolve)(ShaderTextureResolver*,std::int32_t);
};
struct ShaderTextureResolver {const ShaderTextureResolverMethods* methods;};
struct ShaderScriptDriver;
// A second typed view of the same original Driver3d vtable. This independent
// slice avoids imposing a fabricated complete Driver object on the host.
struct ShaderScriptDriverMethods {
    dx9::OpaqueMethod beforeError[4];
    const char* (LRC_DX9_THISCALL* LastError)(ShaderScriptDriver*); // +10
    dx9::OpaqueMethod beforeCaps[3];
    const ShaderScriptCaps* (LRC_DX9_THISCALL* GetCaps)(ShaderScriptDriver*); // +20
    dx9::OpaqueMethod beforeTexture[13];
    std::uint32_t (LRC_DX9_THISCALL* SetTexture)(ShaderScriptDriver*,std::uint32_t,ShaderScriptTexture*); // +58
    dx9::OpaqueMethod textureCoordinateIndex;
    std::uint32_t (LRC_DX9_THISCALL* SetTextureTransformFlags)(ShaderScriptDriver*,std::uint32_t,std::uint32_t); // +60
    std::uint32_t (LRC_DX9_THISCALL* SetTextureColorOperation)(ShaderScriptDriver*,std::uint32_t,std::uint32_t);
    std::uint32_t (LRC_DX9_THISCALL* SetTextureColorArgument1)(ShaderScriptDriver*,std::uint32_t,std::uint32_t);
    std::uint32_t (LRC_DX9_THISCALL* SetTextureColorArgument2)(ShaderScriptDriver*,std::uint32_t,std::uint32_t);
    dx9::OpaqueMethod beforeTextureAlpha[5];
    std::uint32_t (LRC_DX9_THISCALL* SetTextureAlphaOperation)(ShaderScriptDriver*,std::uint32_t,std::uint32_t); // +84
    std::uint32_t (LRC_DX9_THISCALL* SetTextureAlphaArgument1)(ShaderScriptDriver*,std::uint32_t,std::uint32_t);
    std::uint32_t (LRC_DX9_THISCALL* SetTextureAlphaArgument2)(ShaderScriptDriver*,std::uint32_t,std::uint32_t);
    dx9::OpaqueMethod beforeTextureFactor[2];
    std::uint32_t (LRC_DX9_THISCALL* SetTextureFactor)(ShaderScriptDriver*,std::uint32_t); // +98
    dx9::OpaqueMethod beforePixelConstants[11];
    std::uint32_t (LRC_DX9_THISCALL* SetPixelConstants)(ShaderScriptDriver*,std::uint32_t,const float*,std::uint32_t); // +C8
    dx9::OpaqueMethod beforeAffineTransform[15];
    std::uint32_t (LRC_DX9_THISCALL* GetAffineTransform)(ShaderScriptDriver*,std::uint32_t,ShaderAffineMatrix*); // +108
    dx9::OpaqueMethod opaque10C;
    void (LRC_DX9_THISCALL* GetWorldView)(ShaderScriptDriver*,ShaderAffineMatrix*); // +110
    void (LRC_DX9_THISCALL* GetWorldViewProjection)(ShaderScriptDriver*,ShaderMatrix*,float* optionalExtents); // +114
    dx9::OpaqueMethod beforeFogMode[31];
    std::uint32_t (LRC_DX9_THISCALL* SetFogPipeline)(ShaderScriptDriver*,std::uint32_t); // +194,007E403C
    std::uint32_t (LRC_DX9_THISCALL* SetFogColor)(ShaderScriptDriver*,std::uint32_t);
    dx9::OpaqueMethod beforeFogDensity[2];
    std::uint32_t (LRC_DX9_THISCALL* SetFogDensity)(ShaderScriptDriver*,float); // +1A4
    dx9::OpaqueMethod opaque1A8;
    std::uint32_t (LRC_DX9_THISCALL* SetAlphaBlend)(ShaderScriptDriver*,std::uint32_t,std::uint32_t); // +1AC
    std::uint32_t (LRC_DX9_THISCALL* EnableAlphaBlend)(ShaderScriptDriver*,std::uint32_t);
    std::uint32_t (LRC_DX9_THISCALL* SetSeparateAlphaBlend)(ShaderScriptDriver*,std::uint32_t,std::uint32_t);
    std::uint32_t (LRC_DX9_THISCALL* EnableSeparateAlphaBlend)(ShaderScriptDriver*,std::uint32_t);
    std::uint32_t (LRC_DX9_THISCALL* SetAlphaTest)(ShaderScriptDriver*,std::uint32_t,std::uint32_t);
    std::uint32_t (LRC_DX9_THISCALL* EnableAlphaTest)(ShaderScriptDriver*,std::uint32_t);
    std::uint32_t (LRC_DX9_THISCALL* SetAlphaFunction)(ShaderScriptDriver*,std::uint32_t); // +1C4,007E4A3C
    std::uint32_t (LRC_DX9_THISCALL* SetCullMode)(ShaderScriptDriver*,std::uint32_t);
    dx9::OpaqueMethod beforeEnableDepth[3];
    std::uint32_t (LRC_DX9_THISCALL* EnableDepth)(ShaderScriptDriver*,std::uint32_t); // +1D8
    std::uint32_t (LRC_DX9_THISCALL* EnableDepthWrite)(ShaderScriptDriver*,std::uint32_t);
    dx9::OpaqueMethod opaque1E0;
    std::uint32_t (LRC_DX9_THISCALL* SetDepthBias)(ShaderScriptDriver*,float);
    std::uint32_t (LRC_DX9_THISCALL* SetSlopeDepthBias)(ShaderScriptDriver*,float);
    std::uint32_t (LRC_DX9_THISCALL* SetStencilFunction)(ShaderScriptDriver*,std::uint32_t,std::uint32_t); // +1EC
    dx9::OpaqueMethod opaque1F0;
    std::uint32_t (LRC_DX9_THISCALL* EnableStencil)(ShaderScriptDriver*,std::uint32_t);
    dx9::OpaqueMethod opaque1F8;
    std::uint32_t (LRC_DX9_THISCALL* SetStencilOperations)(ShaderScriptDriver*,std::uint32_t,std::uint32_t,std::uint32_t); // +1FC
    dx9::OpaqueMethod beforeColorWrite[16];
    std::uint32_t (LRC_DX9_THISCALL* SetColorWrite)(ShaderScriptDriver*,std::uint32_t); // +240
    dx9::OpaqueMethod beforeVertexConstants[4];
    std::uint32_t (LRC_DX9_THISCALL* SetVertexConstants)(ShaderScriptDriver*,std::uint32_t,const float*,std::uint32_t); // +254
};
struct ShaderScriptDriver {const ShaderScriptDriverMethods* methods;};
template<class T> struct ShaderScriptTab {std::int32_t capacity,count;T* data;void* allocator;};
using ShaderScriptWords=ShaderScriptTab<std::uint32_t>;
using ShaderScriptBytes=ShaderScriptTab<std::uint8_t>;
struct ShaderGlobalRecord {std::uint32_t metadata[2],value[4],unrecovered[4];}; //40 bytes
struct ShaderScriptClass {std::uint32_t unrecovered[25];std::int32_t specialTextureOffset;};
struct ShaderScriptElement {
    std::uint32_t unrecovered0[3];ShaderScriptClass* shaderClass; // +0C
    std::uint32_t unrecovered1[2];std::uint8_t* staticValues; // +18
    std::uint32_t unrecovered2;ShaderScriptBytes dynamicValues; // +20..2C
    ShaderScriptTab<float>* vertexParameters; // +30; count is vector count
    std::uint32_t unrecovered3[6];ShaderOverrideMap* overrides; // +4C
    std::uint32_t unrecovered4[10];std::int32_t nameCount;const char* name; // +78/+7C
    std::uint32_t unrecovered5[6];std::uint8_t vertexParametersUploaded; // +98
};
enum class ShaderScriptFailure {UnknownOpcode,ScalarDivideByZero,VectorDivideByZero,TextureInformation,VertexConstantRange};
struct ShaderScriptDiagnostics {
    void* context=nullptr;
    // Native String/debug/fatal formatting is kept at a typed boundary. The
    // actual driver LastError call and its order remain in the recovered body.
    void (*report)(void*,ShaderScriptFailure,std::uint32_t detail0,std::uint32_t detail1,
        const char* detailText)=nullptr;
};
struct ShaderScriptRuntime {
    ShaderScriptDriver* driver=nullptr; //009B560C
    ShaderGlobalRecord* globals=nullptr; //00934938
    ShaderTextureResolver* textureResolver=nullptr; //00934FC4
    std::uint8_t cachedRenderingMode=0; //0092B5C4
    std::uint32_t colorWriteMask=0; //0092B7D4
    const ShaderAffineMatrix* cachedWorld=nullptr; //0092B7D0
    //0066E46C/0066E808 cache/matrix subsystem dependencies. They are distinct
    // from the inline inversion in00668620, which is implemented here.
    void* matrixContext=nullptr;
    const ShaderAffineMatrix* (*cachedInverseWorldView)(void*)=nullptr;
    const ShaderMatrix* (*cachedWorldViewProjection)(void*)=nullptr;
    std::uint32_t defaultFogColor=0,defaultFogMode=0;float defaultFogDensity=0;
    std::uint8_t inverseWorldViewValid=0,worldValid=0; //00934864/868
    ShaderMatrix inverseWorldView{},world{}; //009347A0/7E0
    ShaderFunctionRuntime* functions=nullptr;
    std::uint8_t functionOffsetsInitialized=0; //00934FD8 bit1
    lrc::foundation::RawStorage functionOffsets; //00935000/004/008
    dx9::BufferAllocator functionOffsetsAllocator; //0093500C
    dx9::BufferAllocator generalAllocator; //009B6A30
    dx9::BufferAllocator argumentAllocator; //009B6A28
    void* finalizerContext=nullptr;
    void (*registerOffsetFinalizer)(void*,ShaderScriptRuntime*)=nullptr; //007BE280
    ShaderScriptDiagnostics diagnostics;
};

std::uint8_t CachedShaderRenderingMode(const ShaderScriptRuntime&); //0064F180
ShaderGlobalRecord* GetShaderGlobalRecord(const ShaderScriptRuntime&,std::uint32_t); //006539C8
ShaderScriptTexture* ResolveShaderTextureParameter(ShaderScriptRuntime&,std::int32_t); //00664C1C
std::uint32_t ShaderColorWriteMask(const ShaderScriptRuntime&); //0066E350
void EnableShaderDepth(ShaderScriptRuntime&,std::uint32_t); //0066E358
void SetShaderVertexConstants(ShaderScriptRuntime&,std::uint32_t,const float*,std::uint32_t); //0066E3F0
void SetShaderPixelConstants(ShaderScriptRuntime&,std::uint32_t,const float*,std::uint32_t); //0066E40C
const ShaderAffineMatrix* CachedShaderWorldTransform(const ShaderScriptRuntime&); //0066E464
void FinalizeShaderFunctionOffsets(ShaderScriptRuntime&); //00666180, frees without clearing
void ExecuteShaderScript(ShaderScriptRuntime&,ShaderScriptElement&,ShaderScriptWords&,
    std::uint8_t uploadVertexParameters,ShaderScriptBytes* overrideValues); //00668620
struct ShaderStateRuntime;
// Host composition, not another native claim. Installs the real interpreter
// behind the006778E4 caller's callback. Both runtimes must outlive the binding;
// the caller configures their driver views and the script's matrix/CRT hosts.
void ConnectShaderScriptExecutor(ShaderStateRuntime&,ShaderScriptRuntime&);

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(ShaderScriptWords)==16 && sizeof(ShaderGlobalRecord)==40,"native script/global storage");
static_assert(offsetof(ShaderScriptElement,dynamicValues)==0x20 && offsetof(ShaderScriptElement,vertexParametersUploaded)==0x98,"native script element");
static_assert(offsetof(ShaderScriptDriverMethods,SetTextureFactor)==0x98 && offsetof(ShaderScriptDriverMethods,GetWorldView)==0x110,"native texture/matrix slots");
static_assert(offsetof(ShaderScriptDriverMethods,SetFogPipeline)==0x194 && offsetof(ShaderScriptDriverMethods,SetVertexConstants)==0x254,"native render-state/constants slots");
static_assert(offsetof(ShaderScriptTextureMethods,GetInformation)==0x6c,"native texture information slot");
#endif
} // namespace dagor_native::shaders
