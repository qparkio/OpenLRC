#pragma once
#include "native_dx9_texture_access.h"
#include "native_shader_variant_program.h"

namespace dagor_native::shaders {
// Verified slice of the original Driver3d table A106A0. These are native
// __thiscall slots, not the unrelated dagor_driver facade API.
struct Driver3d;
struct Driver3dShaderMethods {
    dx9::OpaqueMethod beforeLastError[4];
    const char* (LRC_DX9_THISCALL* LastError)(Driver3d*); // +10, 007E2194
    dx9::OpaqueMethod beforePixelProgram[41];
    std::int32_t (LRC_DX9_THISCALL* CreatePixelProgram)(Driver3d*,const void*,std::int32_t); // +B8,007F2EFC
    void (LRC_DX9_THISCALL* ReleasePixelProgram)(Driver3d*,std::int32_t); // +BC,007F7B80
    std::uint32_t (LRC_DX9_THISCALL* BindPixelProgram)(Driver3d*,std::int32_t); // +C0,007F7C9C
    std::uint32_t (LRC_DX9_THISCALL* SetPixelProgramConstant)(Driver3d*,
        std::uint32_t,float,float,float,float); // +C4,007F7D84; forwards virtual +C8
    std::uint32_t (LRC_DX9_THISCALL* SetPixelProgramConstants)(Driver3d*,
        std::uint32_t,const float*,std::uint32_t); // +C8,007F7D28
    dx9::OpaqueMethod beforeStateBlocks[38];
    std::uint32_t (LRC_DX9_THISCALL* BeginStateBlock)(Driver3d*); // +164,007E3788; caller tests AL
    std::int32_t (LRC_DX9_THISCALL* EndStateBlock)(Driver3d*); // +168,007E37F8
    std::uint32_t (LRC_DX9_THISCALL* ApplyStateBlock)(Driver3d*,std::int32_t); // +16C,007E3984
    void (LRC_DX9_THISCALL* ReleaseStateBlock)(Driver3d*,std::int32_t); // +170,007E3BD8
    dx9::OpaqueMethod beforeVertexProgram[55];
    std::int32_t (LRC_DX9_THISCALL* CreateVertexProgram)(Driver3d*,const void*,std::int32_t); // +250,007FA450
    std::uint32_t (LRC_DX9_THISCALL* SetVertexProgramConstants)(Driver3d*,
        std::uint32_t,const float*,std::uint32_t); // +254,007FA608
    void (LRC_DX9_THISCALL* ReleaseVertexProgram)(Driver3d*,std::int32_t); // +258,007FA658
    std::uint32_t (LRC_DX9_THISCALL* BindVertexProgram)(Driver3d*,std::int32_t); // +25C,007FA690
};
struct Driver3d {const Driver3dShaderMethods* methods;};
struct SourceAllocator;
struct SourceAllocatorMethods {
    dx9::OpaqueMethod beforeRelease[9];
    void (LRC_DX9_THISCALL* Release)(SourceAllocator*,void*); // original IMemAlloc+24
};
struct SourceAllocator {const SourceAllocatorMethods* methods;};
struct ShaderProgramRecord {
    std::int32_t capacity,count; // original Tab storage; count passed unchanged to creator
    void* data;
    SourceAllocator* allocator;
    std::int32_t handle;
};
struct ShaderStateScript {
    std::int32_t pixelProgram,vertexProgram;
    ShaderValueTable<std::uint32_t> drawCommands; // +08 per-draw parameters
    // MaterialStateScript::words follows at +18 for state-block creation.
};
struct ShaderStateBlockRecord {
    std::int32_t handle;
    const ShaderStateScript* script;
    void* context;
    std::uint8_t recorded,padding[3];
};
enum class ShaderStateFailure {BeginStateBlock,VertexProgramDiagnostic,PixelProgramDiagnostic};
struct ShaderStateDiagnostics {
    void* context=nullptr;
    // Native79429C fatal/assert boundary. If the host returns, original caller
    // continues; successArgument preserves its unusual boolean format argument.
    void (*report)(void*,ShaderStateFailure,bool successArgument,const char* driverError)=nullptr;
};
struct ShaderStateRuntime {
    Driver3d* driver=nullptr; // relocated009B560C
    dx9::StateRegistry<ShaderStateBlockRecord> blocks; // 009363A0..AC, growth100
    dx9::StateRegistry<ShaderProgramRecord> vertexPrograms; // 00934838..44
    dx9::StateRegistry<ShaderProgramRecord> pixelPrograms; // 00934828..34
    std::int32_t pixelShaderProfile=0; // 0092B7C8:0ffp,1ps1.1,2ps1.3,3ps1.4,4ps2.0
    std::int32_t auxiliaryState0=0,auxiliaryState1=1; // 009363B0/B4; semantics not yet attributed
    void* executorContext=nullptr;
    //00668620 interpreter boundary. Its two stack options are zero here; the
    // state-block caller does not supply a meaningful second register argument.
    void (*executeScript)(void*,void* stateContext,const void* scriptTab,
        std::uint32_t option0,std::uint32_t option1)=nullptr;
    ShaderStateDiagnostics diagnostics;
};
struct ShaderStateInitialization {
    void* context=nullptr;
    dx9::BufferAllocator (*getAllocator)(void*)=nullptr; //007A7E44
    void (*registerFinalizer)(void*,ShaderStateRuntime*)=nullptr; //007BE280 ->00678198
};

std::int32_t CurrentPixelShaderProfile(const ShaderStateRuntime&); //00664D28
const char* PixelShaderProfileName(std::int32_t); //00676DC4
std::int32_t GetVertexProgram(ShaderStateRuntime&,std::int32_t,bool suppressDiagnostic); //006779D4
std::int32_t GetPixelProgram(ShaderStateRuntime&,std::int32_t,bool suppressDiagnostic); //00677A70
void RebuildShaderStateBlock(ShaderStateRuntime&,std::int32_t); //006778E4
void InvalidateRecordedShaderStateBlocks(ShaderStateRuntime&); //0067785C
std::int32_t RegisterShaderStateBlock(ShaderStateRuntime&,const ShaderStateScript*,void* context,
    const void* unusedProgramBlock=nullptr); //00677B2C, third native argument is unused
void ReleaseShaderStateBlock(ShaderStateRuntime&,std::int32_t); //00677C4C
void RefreshShaderStateBlock(ShaderStateRuntime&,std::int32_t); //00677C84
std::int32_t GetShaderStateBlock(ShaderStateRuntime&,std::int32_t); //00677CDC
void ClearShaderStateRegistries(ShaderStateRuntime&); //00677D14, null-driver early return
void ClearPixelProgramRegistry(ShaderStateRuntime&); //00677F58
void ClearVertexProgramRegistry(ShaderStateRuntime&); //00678058
void InitializeShaderStateRegistry(ShaderStateRuntime&,const ShaderStateInitialization&); //00678158
void FinalizeShaderStateRegistry(ShaderStateRuntime&); //00678198, only frees registry storage
// Relocation glue, not a claimed native function. Connects texture replacement
// to the recovered67785C body; the script interpreter remains explicit above.
void ConnectTextureShaderInvalidation(dx9::TextureAccessRuntime&,ShaderStateRuntime&);

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(ShaderProgramRecord)==0x14 && offsetof(ShaderProgramRecord,handle)==0x10,"native program entry");
static_assert(sizeof(ShaderStateBlockRecord)==0x10 && offsetof(ShaderStateBlockRecord,recorded)==0xc,"native shader state entry");
static_assert(sizeof(ShaderStateScript)==0x18,"native state script prefix");
static_assert(offsetof(Driver3dShaderMethods,BeginStateBlock)==0x164 && offsetof(Driver3dShaderMethods,ReleaseStateBlock)==0x170,"native driver state block slots");
static_assert(offsetof(Driver3dShaderMethods,CreatePixelProgram)==0xb8 && offsetof(Driver3dShaderMethods,BindPixelProgram)==0xc0,"native driver pixel program slots");
static_assert(offsetof(Driver3dShaderMethods,SetPixelProgramConstant)==0xc4 && offsetof(Driver3dShaderMethods,SetPixelProgramConstants)==0xc8,"native driver pixel constants slots");
static_assert(offsetof(Driver3dShaderMethods,CreateVertexProgram)==0x250 && offsetof(Driver3dShaderMethods,BindVertexProgram)==0x25c,"native driver vertex program slots");
#endif
} // namespace dagor_native::shaders
