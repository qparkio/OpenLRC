#pragma once
#include "native_dx9_texture_access.h"
#include "native_dx9_texture_cube.h"
#include "native_dx9_texture_cube_pixels.h"
#include "native_dx9_texture_volume.h"

namespace dagor_native::shaders {struct ShaderStateRuntime;}
namespace dagor_native::dx9 {
// Full named views of the original resource tables. Their prefixes agree with
// the narrower views used by the independently recovered texture consumers.
struct TextureCommonMethods : TextureResourceMethods {
    void (LRC_DX9_THISCALL* PreLoad)(TextureResourceRecord*); // +0C
    std::uint32_t (LRC_DX9_THISCALL* SizeBytes)(TextureResourceRecord*); // +10
    std::uint32_t (LRC_DX9_THISCALL* MipCount)(TextureResourceRecord*); // +14
    std::uint32_t (LRC_DX9_THISCALL* SetAddress)(TextureResourceRecord*,std::uint32_t); // +18
    std::uint32_t (LRC_DX9_THISCALL* SetAddressU)(TextureResourceRecord*,std::uint32_t); // +1C
    std::uint32_t (LRC_DX9_THISCALL* SetAddressV)(TextureResourceRecord*,std::uint32_t); // +20
    std::uint32_t (LRC_DX9_THISCALL* SetBorderColor)(TextureResourceRecord*,std::uint32_t); // +24
    std::uint32_t (LRC_DX9_THISCALL* SetFilter)(TextureResourceRecord*,std::uint32_t); // +28
    std::uint32_t (LRC_DX9_THISCALL* SetMipFilter)(TextureResourceRecord*,std::uint32_t); // +2C
    std::uint32_t (LRC_DX9_THISCALL* SetLodBiasBits)(TextureResourceRecord*,std::uint32_t); // +30
    std::uint32_t (LRC_DX9_THISCALL* SetMaximumMipLevel)(TextureResourceRecord*,std::uint32_t); // +34
    std::uint32_t (LRC_DX9_THISCALL* SetAnisotropy)(TextureResourceRecord*,std::int32_t); // +38
};
struct CompleteTexture2DMethods : TextureCommonMethods {
    std::uint32_t (LRC_DX9_THISCALL* UploadPair)(TextureResourceRecord*,const void*,std::int32_t,std::int32_t,std::uint32_t); // +3C
    std::uint32_t (LRC_DX9_THISCALL* UploadLuminance)(TextureResourceRecord*,const void*,std::int32_t,std::int32_t,std::uint32_t); // +40
    std::uint32_t (LRC_DX9_THISCALL* UploadPixels)(TextureResourceRecord*,const void*,std::int32_t,std::int32_t,std::uint32_t); // +44
    std::uint32_t (LRC_DX9_THISCALL* UpdateRegion)(TextureResourceRecord*,const void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::uint32_t); // +48
    std::uint32_t (LRC_DX9_THISCALL* UploadRaw)(TextureResourceRecord*,const void*,std::int32_t,std::uint32_t,std::uint32_t); // +4C
    std::uint32_t (LRC_DX9_THISCALL* UploadDds)(TextureResourceRecord*,const void*,std::uint32_t,std::int32_t,std::int32_t); // +50
    std::uint32_t (LRC_DX9_THISCALL* ReadPixels)(TextureResourceRecord*,void*,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::int32_t,std::uint32_t); // +54
    std::uint32_t (LRC_DX9_THISCALL* Lock)(TextureResourceRecord*,void**,std::int32_t*,std::uint32_t); // +58
    std::int32_t (LRC_DX9_THISCALL* Unlock)(TextureResourceRecord*); // +5C
    std::uint32_t (LRC_DX9_THISCALL* LockWritableRgba)(TextureResourceRecord*,void**,std::int32_t*,std::uint32_t,std::int32_t,std::uint32_t); // +60
    std::uint32_t (LRC_DX9_THISCALL* UnlockWritableRgba)(TextureResourceRecord*); // +64
    std::uint32_t (LRC_DX9_THISCALL* MarkDirty)(TextureResourceRecord*,const void*); // +68
    std::uint32_t (LRC_DX9_THISCALL* GetLevelInfo)(TextureResourceRecord*,TextureLevelInfo*,std::uint32_t); // +6C
};
struct CompleteCubeTextureMethods : TextureCommonMethods {
    std::uint32_t (LRC_DX9_THISCALL* UploadPair)(CubeTextureRecord*,const void*,std::int32_t,std::uint32_t,std::int32_t,std::uint32_t); // +3C
    std::uint32_t (LRC_DX9_THISCALL* UploadLuminance)(CubeTextureRecord*,const void*,std::int32_t,std::uint32_t,std::int32_t,std::uint32_t); // +40
    std::uint32_t (LRC_DX9_THISCALL* UploadPixels)(CubeTextureRecord*,const void*,std::int32_t,std::uint32_t,std::int32_t,std::uint32_t); // +44
    std::uint32_t (LRC_DX9_THISCALL* UploadRaw)(CubeTextureRecord*,const void*,std::int32_t,std::uint32_t,std::uint32_t,std::uint32_t); // +48
    std::uint32_t (LRC_DX9_THISCALL* GetLevelInfo)(CubeTextureRecord*,CubeTextureLevelInfo*,std::uint32_t); // +4C
};
struct CompleteVolumeTextureMethods : TextureCommonMethods {
    std::uint32_t (LRC_DX9_THISCALL* SetAddressW)(VolumeTextureRecord*,std::uint32_t); // +3C
    std::uint32_t (LRC_DX9_THISCALL* UploadPair)(VolumeTextureRecord*,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t); // +40
    std::uint32_t (LRC_DX9_THISCALL* UploadLuminance)(VolumeTextureRecord*,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t); // +44
    std::uint32_t (LRC_DX9_THISCALL* UploadPixels)(VolumeTextureRecord*,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t); // +48
    std::uint32_t (LRC_DX9_THISCALL* UploadRaw)(VolumeTextureRecord*,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t); // +4C
    std::uint32_t (LRC_DX9_THISCALL* GetLevelInfo)(VolumeTextureRecord*,VolumeTextureLevelInfo*,std::uint32_t); // +50
};
struct TextureBaseMethods : TextureResourceMethods {
    void (LRC_DX9_THISCALL* PreLoad)(TextureResourceRecord*);
    std::uint32_t (LRC_DX9_THISCALL* SizeBytes)(TextureResourceRecord*);
};

struct TextureDispatchRuntime {
    TextureObjectRuntime* objects=nullptr;
    TexturePixelRuntime* pixels=nullptr;
    TextureChannelRuntime* channels=nullptr;
    TextureAccessRuntime* access=nullptr;
    CubeTextureFactoryRuntime* cube=nullptr;
    VolumeTextureFactoryRuntime* volume=nullptr;
    const std::uint32_t* maximumAnisotropy=nullptr; // canonical capability 009B75E0
    DimensionTextureDiagnostics dimensionDiagnostics;
    shaders::ShaderStateRuntime* shaderStates=nullptr;
    // Explicit CRT pure-virtual handler boundary; returning still aborts.
    void* pureVirtualContext=nullptr;
    void (*pureVirtual)(void*)=nullptr;
};
const CompleteTexture2DMethods& RecoveredTexture2DMethods(); // A11260
const CompleteCubeTextureMethods& RecoveredCubeTextureMethods(); // A113C0
const CompleteVolumeTextureMethods& RecoveredVolumeTextureMethods(); // A114E0
const TextureSamplerMethods& RecoveredTexture2DSamplerMethods(); // A112E0
const TextureSamplerMethods& RecoveredCubeSamplerMethods(); // A11420
const TextureSamplerMethods& RecoveredVolumeSamplerMethods(); // A11540
const TextureBaseMethods& RecoveredTextureBaseMethods(); // A111A0
const TextureSamplerMethods& RecoveredSamplerBaseMethods(); // A111B4
TextureDispatchRuntime* ActivateTextureDispatch(TextureDispatchRuntime*);
// Genuine base sampler release omitted from the old function inventory.
void ReleaseTextureSamplerBase(TextureSamplerRecord&,TextureObjectRuntime&); // 007EB6A0
// A pointer to the actual original module globals is represented by one host
// runtime; no additional fields are appended to any native texture object.
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(TextureCommonMethods)==0x3c && sizeof(TextureBaseMethods)==0x14);
static_assert(sizeof(CompleteTexture2DMethods)==0x70 && sizeof(CompleteCubeTextureMethods)==0x50);
static_assert(sizeof(CompleteVolumeTextureMethods)==0x54 && sizeof(TextureSamplerMethods)==0x20);
static_assert(offsetof(CompleteTexture2DMethods,UploadPixels)==offsetof(Texture2DResourceMethods,UploadPixels));
static_assert(offsetof(CompleteTexture2DMethods,Unlock)==offsetof(Texture2DAccessMethods,Unlock));
static_assert(offsetof(CompleteTexture2DMethods,GetLevelInfo)==0x6c);
static_assert(offsetof(CompleteCubeTextureMethods,GetLevelInfo)==offsetof(CubeTextureResourceMethods,GetLevelInfo));
static_assert(offsetof(CompleteVolumeTextureMethods,UploadPixels)==offsetof(VolumeTextureResourceMethods,UploadPixels));
static_assert(offsetof(CompleteVolumeTextureMethods,GetLevelInfo)==0x50);
#endif
} // namespace dagor_native::dx9
