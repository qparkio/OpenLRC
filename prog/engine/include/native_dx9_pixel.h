#pragma once
#include "native_pixel_tokens.h"
#include "native_dx9_blocks.h"

namespace dagor_native::dx9 {
struct PixelShader9;
struct PixelShader9Methods {
    OpaqueMethod beforeRelease[2];
    std::uint32_t (LRC_DX9_STDCALL* Release)(PixelShader9*); // COM +08
};
struct PixelShader9 { const PixelShader9Methods* methods; };
struct PixelDevice9;
struct PixelDevice9Methods {
    OpaqueMethod beforeCreatePixelShader[106];
    Result (LRC_DX9_STDCALL* CreatePixelShader)(PixelDevice9*,
        const std::uint32_t*,PixelShader9**); // +1A8
    Result (LRC_DX9_STDCALL* SetPixelShader)(PixelDevice9*,PixelShader9*); // +1AC
    OpaqueMethod GetPixelShader;
    Result (LRC_DX9_STDCALL* SetPixelShaderConstantF)(PixelDevice9*,
        std::uint32_t firstRegister,const float* values,std::uint32_t vectors); // +1B4
};
struct PixelDevice9 {const PixelDevice9Methods* methods;};
struct PixelHandleList {
    std::int32_t capacity=0,count=0;
    std::int32_t* entries=nullptr;
    BufferAllocator allocator;
};
enum class PixelFailure {CreateProgram,InvalidProgram,BindProgram,SetConstants};
struct PixelRuntime {
    PixelDevice9* device=nullptr;                 // 009B7DC8
    PixelTokenTranslator* translator=nullptr;     // relocated 009B8440/8470 family
    PixelHandleList freeHandles;                 // 009B8450, growth512, LIFO
    BufferRegistry<PixelShader9> programs;        // 009B8460, growth512
    std::uint32_t pixelShaderCapability=0;        // 009B75D4, zero disables bind/constants
    void* diagnosticContext=nullptr;
    void (*report)(void*,PixelFailure,Result)=nullptr;
};
enum class PixelFinalizer {Translator,Programs,FreeHandles};
struct PixelInitialization {
    void* context=nullptr;
    BufferAllocator (*getTranslatorAllocator)(void*)=nullptr; // 007A7E2C
    BufferAllocator (*getRegistryAllocator)(void*)=nullptr;   // 007A7E44, twice
    void (*registerFinalizer)(void*,PixelRuntime*,PixelFinalizer)=nullptr;
};
// Native Driver3d +C4 forwards to its virtual +C8; preserve that dispatch.
struct PixelConstantDriver;
struct PixelConstantDriverMethods {
    OpaqueMethod beforeSetConstants[50];
    std::uint32_t (LRC_DX9_THISCALL* SetConstants)(PixelConstantDriver*,
        std::uint32_t,const float*,std::uint32_t); // +C8
};
struct PixelConstantDriver {const PixelConstantDriverMethods* methods;};

std::int32_t CreatePixelProgram(PixelRuntime&,const std::uint32_t*,std::int32_t); // 007F2EFC
void ReleasePixelProgram(PixelRuntime&,std::int32_t); // 007F7B80
bool BindPixelProgram(PixelRuntime&,std::int32_t); // 007F7C9C
bool SetPixelProgramConstants(PixelRuntime&,std::uint32_t,const float*,std::uint32_t); // 007F7D28
std::uint32_t SetPixelProgramConstant(PixelConstantDriver*,std::uint32_t,
    float r,float g,float b,float a); // 007F7D84
void ClearPixelRegistries(PixelRuntime&); // 007F7DC0
void InitializePixelRegistries(PixelRuntime&,const PixelInitialization&); // 007F7E4C
void FinalizePixelTranslator(PixelRuntime&); // 007F7EC8
void FinalizePixelPrograms(PixelRuntime&); // 007F7EE0
void FinalizePixelFreeHandles(PixelRuntime&); // 007F7EF8

#if UINTPTR_MAX==0xffffffffu
static_assert(offsetof(PixelDevice9Methods,CreatePixelShader)==0x1a8,"native create PS slot");
static_assert(offsetof(PixelDevice9Methods,SetPixelShader)==0x1ac,"native bind PS slot");
static_assert(offsetof(PixelDevice9Methods,SetPixelShaderConstantF)==0x1b4,"native constant slot");
static_assert(offsetof(PixelConstantDriverMethods,SetConstants)==0xc8,"native driver constant slot");
#endif
} // namespace dagor_native::dx9
