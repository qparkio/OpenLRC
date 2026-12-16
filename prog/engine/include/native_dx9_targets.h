#pragma once
#include "native_dx9_texture_dimensions.h"

namespace dagor_native::dx9 {
// Verified additional COM slices. They are the same native Device9/CubeTexture9
// interfaces used elsewhere, with only the render-target slots named here.
struct TargetDevice9;
struct TargetDevice9Methods {
    OpaqueMethod beforeSetRenderTarget[37];
    Result (LRC_DX9_STDCALL* SetRenderTarget)(TargetDevice9*,std::uint32_t,Surface9*); // +94
    OpaqueMethod GetRenderTarget;
    Result (LRC_DX9_STDCALL* SetDepthStencilSurface)(TargetDevice9*,Surface9*); // +9C
};
struct TargetDevice9 {const TargetDevice9Methods* methods;};
struct TargetCube9;
struct TargetCube9Methods {
    OpaqueMethod beforeGetDescription[17];
    Result (LRC_DX9_STDCALL* GetLevelDescription)(TargetCube9*,std::uint32_t,SurfaceDescription9*); // +44
    Result (LRC_DX9_STDCALL* GetCubeSurface)(TargetCube9*,std::uint32_t,std::uint32_t,Surface9**); // +48
};
struct TargetCube9 {const TargetCube9Methods* methods;};

struct SavedRenderTarget {
    TextureResourceRecord* texture;
    std::uint32_t level,face,depthEnabled;
};
enum class RenderTargetFailure {SetSurface,NullTexture,GetDescription,GetTextureSurface,DepthSize,GetCubeSurface};
struct RenderTargetDiagnostics {void* context=nullptr;void (*report)(void*,RenderTargetFailure,Result)=nullptr;};
struct RenderTargetRuntime {
    TargetDevice9* device=nullptr;       // 009B7DC8
    TextureObjectRuntime* textures=nullptr; // uses the same renderTarget/009B7E94 slot as texture destruction
    Surface9* backbuffer=nullptr;        // 009B7DCC
    Surface9* depthStencil=nullptr;      // 009B7DD0
    std::int32_t backbufferWidth=0,backbufferHeight=0; // 0092F114/118, distinct from texture-fit92F120/124
    std::uint32_t backbufferFormat=0;    // 009B83F4
    std::uint32_t width=0,height=0,level=0,face=0,depthEnabled=0,format=0; // 009B7E98..AC
    RenderTargetDiagnostics diagnostics;
};

// Real Driver3d slots. ApplySavedRenderTarget deliberately makes the original
// virtual calls and queries a non-2D resource type twice; callbacks can mutate
// the saved record between those operations.
struct TargetDriver;
struct TargetDriverMethods {
    OpaqueMethod beforeApply[53];
    std::uint32_t (LRC_DX9_THISCALL* Apply)(TargetDriver*,const SavedRenderTarget*); // +D4
    std::uint32_t (LRC_DX9_THISCALL* SetTexture2D)(TargetDriver*,std::uint32_t,Texture2DRecord*,std::uint32_t,std::uint8_t); // +D8
    std::uint32_t (LRC_DX9_THISCALL* SetCube)(TargetDriver*,CubeTextureRecord*,std::uint32_t,std::uint32_t,std::uint32_t); // +DC
    std::uint32_t (LRC_DX9_THISCALL* SetPrimaryTexture2D)(TargetDriver*,Texture2DRecord*,std::uint32_t,std::uint32_t); // +E0
    std::uint32_t (LRC_DX9_THISCALL* RestoreBackbuffer)(TargetDriver*); // +E4
};
struct TargetDriver {const TargetDriverMethods* methods;};

bool RestoreBackbuffer(RenderTargetRuntime&); // 007E6190
std::uint32_t SetPrimaryTextureRenderTarget(TargetDriver*,Texture2DRecord*,std::uint32_t level,std::uint32_t depthEnabled); // 007E6220
bool SetTextureRenderTarget(RenderTargetRuntime&,std::uint32_t slot,Texture2DRecord*,std::uint32_t level,std::uint8_t depthEnabled); // 007E6248
bool SetCubeRenderTarget(RenderTargetRuntime&,CubeTextureRecord*,std::uint32_t face,std::uint32_t level,std::uint32_t depthEnabled); // 007E647C
bool GetRenderTargetSize(const RenderTargetRuntime&,std::uint32_t& width,std::uint32_t& height); // 007E6600
void SaveRenderTarget(const RenderTargetRuntime&,SavedRenderTarget&); // 007E6620
std::uint32_t ApplySavedRenderTarget(TargetDriver*,const SavedRenderTarget&); // 007E664C
// Relocated-global composition, not a claimed original Driver3d object layout.
struct RenderTargetDriverBindings:TargetDriver {RenderTargetRuntime* runtime=nullptr;};
void ConnectRenderTargetDriver(RenderTargetDriverBindings&,RenderTargetRuntime&);

#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(SavedRenderTarget)==16,"native saved target layout");
static_assert(offsetof(TargetDevice9Methods,SetRenderTarget)==0x94 && offsetof(TargetDevice9Methods,SetDepthStencilSurface)==0x9c,"native target COM slots");
static_assert(offsetof(TargetCube9Methods,GetCubeSurface)==0x48,"native cube surface COM slot");
static_assert(offsetof(TargetDriverMethods,SetTexture2D)==0xd8 && offsetof(TargetDriverMethods,RestoreBackbuffer)==0xe4,"native target driver slots");
#endif
} // namespace dagor_native::dx9
