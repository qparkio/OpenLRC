#pragma once
#include "native_dx9_texture_pixels.h"

namespace dagor_native::dx9 {
struct Rectangle9 {std::int32_t left,top,right,bottom;};
enum class TextureAccessFailure {
    NotRenderTarget,GetSurfaceLevel,GetSurfaceDescription,CreateStagingSurface,
    ReadRenderTarget,LockRectangle,UnsupportedReadbackFormat,UnlockRectangle,
    NullOutputPointer,NoLockedSurface,WritableRenderTarget,NullWritableOutput,ReservedLockArgument
};
struct TextureAccessDiagnostics {
    void* context=nullptr;
    void (*report)(void*,TextureAccessFailure,std::uint32_t detail)=nullptr;
};
struct TextureAccessRuntime {
    Device9* device=nullptr; // relocated 009B7DC8
    TextureAccessDiagnostics diagnostics;
    void* invalidationContext=nullptr;
    // 0067785C rebuilds recorded shader-state entries after the COM resource
    // changes. This is an explicit shader subsystem boundary, required when
    // LockWritableTextureRgba replaces a resource.
    void (*invalidateTextureStateBlocks)(void*)=nullptr;
    // Optional canonical global view for a complete driver composition. This
    // is reloaded at each COM call; the stand-alone device fixture remains valid.
    RenderContext* render=nullptr;
};
struct Texture2DAccessMethods : Texture2DResourceMethods {
    OpaqueMethod UpdateRegion; // +48
    bool (LRC_DX9_THISCALL* UploadRaw)(TextureResourceRecord*,const void*,std::int32_t,
        std::uint32_t,std::uint32_t); // +4C -> 007ED9A4
    OpaqueMethod UploadDds; // +50
    bool (LRC_DX9_THISCALL* ReadPixels)(TextureResourceRecord*,void*,std::int32_t,
        std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::uint32_t); // +54
    bool (LRC_DX9_THISCALL* Lock)(TextureResourceRecord*,void**,std::int32_t*,std::uint32_t); // +58
    std::int32_t (LRC_DX9_THISCALL* Unlock)(TextureResourceRecord*); // +5C, native EAX compared with 1
    bool (LRC_DX9_THISCALL* LockWritableRgba)(TextureResourceRecord*,void**,std::int32_t*,
        std::uint32_t,std::int32_t,std::uint32_t); // +60
    OpaqueMethod UnlockWritableRgba,MarkDirty,GetInformation; // +64,+68,+6C
};
#if UINTPTR_MAX == 0xffffffffu
static_assert(offsetof(Texture2DAccessMethods,ReadPixels)==0x54,"native readback slot");
static_assert(offsetof(Texture2DAccessMethods,Unlock)==0x5c,"native unlock slot");
static_assert(offsetof(Texture2DAccessMethods,LockWritableRgba)==0x60,"native writable lock slot");
static_assert(offsetof(Device9VTable,GetRenderTargetData)==0x80 && offsetof(Device9VTable,CreateOffscreenPlainSurface)==0x90,"native readback COM slots");
static_assert(offsetof(Surface9VTable,GetDescription)==0x30 && offsetof(Surface9VTable,LockRect)==0x34,"native surface COM slots");
#endif
// 007EDEAC reads an arbitrary rectangle through a temporary SYSTEMMEM surface.
// Conversion supports exactly native formats21..25 and preserves their masks.
bool ReadRenderTargetPixels(Texture2DRecord&,void* destination,std::int32_t destinationPitch,
    std::int32_t x,std::int32_t y,std::int32_t width,std::int32_t height,
    std::uint32_t level,TextureAccessRuntime&);
// 007EE250 locks native-format pixels. Render-target locks cache a SYSTEMMEM
// surface by width/height only and request readback; other textures lock directly.
bool LockTexturePixels(Texture2DRecord&,void** output,std::int32_t* pitch,
    std::uint32_t level,TextureAccessRuntime&);
bool UnlockTexturePixels(Texture2DRecord&,TextureAccessDiagnostics={}); // 007EE4E0
bool UnlockTexturePixelsVirtual(TextureResourceRecord&); // 007EF72C, exact native result==1
// 007EE57C: native writable BGRA lock, including DXT1/5 decompression and
// conversion to a D3DUSAGE_AUTOGENMIPMAP texture. It may replace COM ownership
// even when the eventual lock fails. Intermediate errors intentionally preserve
// the original outstanding locks and references; this is recovery, not repair.
bool LockWritableTextureRgba(Texture2DRecord&,void** output,std::int32_t* pitch,
    std::uint32_t level,std::int32_t reserved,std::uint32_t lockFlags,TextureAccessRuntime&);
} // namespace dagor_native::dx9
