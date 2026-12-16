#pragma once
#include "native_vertex_tokens.h"

namespace dagor_native::dx9 {
struct VertexElement9 {
    std::uint16_t stream,offset;
    std::uint8_t type,method,usage,usageIndex;
};
struct VertexObject9;
struct VertexObject9Methods {
    OpaqueMethod beforeRelease[2];
    std::uint32_t (LRC_DX9_STDCALL* Release)(VertexObject9*);
};
struct VertexObject9 { const VertexObject9Methods* methods; };
using VertexDeclaration9=VertexObject9;
using VertexShader9=VertexObject9;

// Independent verified IDirect3DDevice9 slice. The same actual COM interface
// is used by the other device slices; this is not a new invented GPU API.
struct VertexDevice9;
struct VertexDevice9Methods {
    OpaqueMethod beforeCreateDeclaration[86];
    Result (LRC_DX9_STDCALL* CreateVertexDeclaration)(VertexDevice9*,
        const VertexElement9*,VertexDeclaration9**); // +158
    Result (LRC_DX9_STDCALL* SetVertexDeclaration)(VertexDevice9*,VertexDeclaration9*); // +15C
    OpaqueMethod GetVertexDeclaration;
    Result (LRC_DX9_STDCALL* SetFVF)(VertexDevice9*,std::uint32_t); // +164
    OpaqueMethod GetFVF;
    Result (LRC_DX9_STDCALL* CreateVertexShader)(VertexDevice9*,
        const std::uint32_t*,VertexShader9**); // +16C
    Result (LRC_DX9_STDCALL* SetVertexShader)(VertexDevice9*,VertexShader9*); // +170
    OpaqueMethod GetVertexShader;
    Result (LRC_DX9_STDCALL* SetVertexShaderConstantF)(VertexDevice9*,
        std::uint32_t firstRegister,const float* values,std::uint32_t vectors); // +178
};
struct VertexDevice9 { const VertexDevice9Methods* methods; };
struct VertexElementBuffer {
    std::int32_t capacity=0,count=0;
    VertexElement9* entries=nullptr;
    BufferAllocator allocator;
};
enum class VertexFailure {
    NullDeclaration,DeclarationOutOfMemory,CreateDeclaration,
    InvalidDeclaration,MissingDeclaration,BindDeclaration,SetFixedFormat,
    NullProgram,ProgramOutOfMemory,CreateProgram,SetConstants,
    InvalidProgram,MissingProgram,BindProgram
};
struct VertexRuntime {
    VertexDevice9* device=nullptr;                 // 009B7DC8
    BufferRegistry<VertexDeclaration9> declarations; // 009B8560, growth512
    BufferRegistry<VertexShader9> programs;          // 009B8570, growth8
    BufferAllocator temporaryAllocator;             // 009B6A28, elements grow32
    VertexTokenTranslator* translator=nullptr;       // relocated parser globals
    std::uint8_t vertexProcessingMode=0;             // 009B7DA0; exactly1 clears flag
    std::uint32_t capabilityFlags=0;                 // 009B75DC, Dagor flags
    std::uint8_t pointSizeFallback=0;                // 009B7F9C
    void* diagnosticContext=nullptr;
    void (*report)(void*,VertexFailure,Result)=nullptr;
};
enum class VertexFinalizer { Declarations,Programs };
struct VertexInitialization {
    void* context=nullptr;
    BufferAllocator (*getAllocator)(void*)=nullptr; // 007A7E44, called twice
    void (*registerFinalizer)(void*,VertexRuntime*,VertexFinalizer)=nullptr;
};

void ConvertVertexDeclaration(const std::uint32_t* vsd,VertexElementBuffer&); // 007F9F00
std::int32_t CreateVertexDeclaration(VertexRuntime&,const std::uint32_t* vsd); // 007F9BCC
void ReleaseVertexDeclaration(VertexRuntime&,std::int32_t); // 007FA304
bool BindVertexDeclaration(VertexRuntime&,std::int32_t); // 007FA33C
bool SetFixedVertexFormat(VertexRuntime&,std::uint32_t fvf); // 007FA3DC
std::int32_t CreateVertexProgram(VertexRuntime&,const std::uint32_t*,std::int32_t); // 007FA450
bool SetVertexProgramConstants(VertexRuntime&,std::uint32_t,const float*,std::uint32_t); // 007FA608
void ReleaseVertexProgram(VertexRuntime&,std::int32_t); // 007FA658
bool BindVertexProgram(VertexRuntime&,std::int32_t); // 007FA690
void ClearVertexRegistries(VertexRuntime&); // 007FA77C
void InitializeVertexRegistries(VertexRuntime&,const VertexInitialization&); // 007FA838
void FinalizeVertexDeclarations(VertexRuntime&); // 007FA88C
void FinalizeVertexPrograms(VertexRuntime&); // 007FA8A4

static_assert(sizeof(VertexElement9)==8,"native D3D declaration element");
#if UINTPTR_MAX==0xffffffffu
static_assert(offsetof(VertexDevice9Methods,CreateVertexDeclaration)==0x158,"native declaration slot");
static_assert(offsetof(VertexDevice9Methods,SetFVF)==0x164,"native fixed format slot");
static_assert(offsetof(VertexDevice9Methods,CreateVertexShader)==0x16c,"native shader slot");
static_assert(offsetof(VertexDevice9Methods,SetVertexShaderConstantF)==0x178,"native constant slot");
#endif
} // namespace dagor_native::dx9
