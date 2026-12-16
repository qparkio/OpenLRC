#pragma once
#include "native_dx9_texture_dimensions.h"
#include "native_dx9_texture_pixels.h"
namespace dagor_native::dx9 {
bool UploadCubeTextureLevel(CubeTextureRecord&,const void*,std::int32_t pitch,std::uint32_t face,
    std::uint32_t level,std::int32_t width,std::int32_t height,TexturePixelDiagnostics={}); //007EFA54
bool UploadCubeLuminanceLevel(CubeTextureRecord&,const void*,std::int32_t pitch,std::uint32_t face,
    std::uint32_t level,std::int32_t width,std::int32_t height,TextureChannelDiagnostics={}); //007F00E4
bool UploadCubePairLevel(CubeTextureRecord&,const void*,std::int32_t pitch,std::uint32_t face,
    std::uint32_t level,std::int32_t width,std::int32_t height,TextureChannelDiagnostics={}); //007F03C4
bool UploadCubeTexturePixels(CubeTextureRecord&,const void*,std::int32_t pitch,std::uint32_t face,
    std::int32_t level,std::uint32_t flags,TexturePixelRuntime&); //007EF84C
bool UploadCubeTextureLuminance(CubeTextureRecord&,const void*,std::int32_t pitch,std::uint32_t face,
    std::int32_t level,std::uint32_t flags,TextureChannelRuntime&); //007EFAE0
bool UploadCubeTexturePair(CubeTextureRecord&,const void*,std::int32_t pitch,std::uint32_t face,
    std::int32_t level,std::uint32_t flags,TextureChannelRuntime&); //007F0170
bool UploadCubeTextureRaw(CubeTextureRecord&,const void*,std::int32_t pitch,std::uint32_t face,
    std::uint32_t level,std::uint32_t flags,TextureChannelDiagnostics={}); //007F0450
struct CubeTextureResourceMethods:TextureResourceMethods {
    OpaqueMethod afterResourceType[12];
    bool (LRC_DX9_THISCALL* UploadPair)(CubeTextureRecord*,const void*,std::int32_t,std::uint32_t,std::int32_t,std::uint32_t); //+3C
    bool (LRC_DX9_THISCALL* UploadLuminance)(CubeTextureRecord*,const void*,std::int32_t,std::uint32_t,std::int32_t,std::uint32_t); //+40
    bool (LRC_DX9_THISCALL* UploadPixels)(CubeTextureRecord*,const void*,std::int32_t,std::uint32_t,std::int32_t,std::uint32_t); //+44
    bool (LRC_DX9_THISCALL* UploadRaw)(CubeTextureRecord*,const void*,std::int32_t,std::uint32_t,std::uint32_t,std::uint32_t); //+48
    bool (LRC_DX9_THISCALL* GetLevelInfo)(CubeTextureRecord*,CubeTextureLevelInfo*,std::uint32_t); //+4C
};
#if UINTPTR_MAX == 0xffffffffu
static_assert(offsetof(CubeTextureResourceMethods,UploadPixels)==0x44 && offsetof(CubeTextureResourceMethods,GetLevelInfo)==0x4c,"native cube upload virtual slots");
#endif
} // namespace dagor_native::dx9
