#pragma once
#include "native_dx9_texture_dimensions.h"
#include "native_dx9_texture_pixels.h"

namespace dagor_native::dx9 {
enum class VolumeTextureFailure {ObjectAllocation,UnsupportedFormat,CreateTexture,RegistryAllocation};
struct VolumeTextureDiagnostics {void* context=nullptr;void (*report)(void*,VolumeTextureFailure,Result)=nullptr;};
struct VolumeTextureFactoryRuntime {
    TextureObjectRuntime* objects=nullptr;
    const TextureResourceMethods* methods=nullptr; // original A114E0
    const TextureSamplerMethods* samplerMethods=nullptr; // original A11540
    std::int32_t renderTargetLimitWidth=0,renderTargetLimitHeight=0; //0092F114/118, not2D's120/124
    VolumeTextureDiagnostics diagnostics;
};
struct VolumeTextureResourceMethods:TextureResourceMethods {
    OpaqueMethod afterResourceType[13]; //+0C..+3C, including AddressW at+3C
    bool (LRC_DX9_THISCALL* UploadPair)(VolumeTextureRecord*,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t); //+40
    bool (LRC_DX9_THISCALL* UploadLuminance)(VolumeTextureRecord*,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t); //+44
    bool (LRC_DX9_THISCALL* UploadPixels)(VolumeTextureRecord*,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t); //+48
    bool (LRC_DX9_THISCALL* UploadRaw)(VolumeTextureRecord*,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t); //+4C
};
VolumeTextureRecord* CreateVolumeTexture(VolumeTextureFactoryRuntime&,const TextureFormatTables&,
    void* owner,std::int32_t width,std::int32_t height,std::int32_t depth,std::uint32_t flags,std::int32_t levels); //007E9FA8
//007F0B5C: positive dimensions and physically readable rows/slices are required.
// Preserves the native width-one/depth-changing branch: it averages two rows
// from both slices even when height is one. Subsequent mips may run in place.
void ReduceVolumeTextureMip(const void* source,std::int32_t rowPitch,std::int32_t slicePitch,
    void*& scratch,std::int32_t& width,std::int32_t& height,std::int32_t& depth,const BufferAllocator&);
//007F06FC: flags bit0 fills all subsequent mip levels. Exact HRESULT zero is
// required; UnlockBox errors are ignored. Original early errors retain scratch.
bool UploadVolumeTexturePixels(VolumeTextureRecord&,const void* source,std::int32_t rowPitch,
    std::int32_t slicePitch,std::int32_t level,std::uint32_t flags,TexturePixelRuntime&);
#if UINTPTR_MAX == 0xffffffffu
static_assert(offsetof(VolumeTextureResourceMethods,UploadPixels)==0x48,"native volume upload slot");
#endif
} // namespace dagor_native::dx9
