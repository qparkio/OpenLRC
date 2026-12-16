#pragma once
#include "native_dx9_texture.h"

namespace dagor_native::dx9 {
enum class TextureResourceKind : std::uint32_t {Texture2D=0,Cube=1,Volume=2};
struct TextureSupportContext {
    Direct3D9* api=nullptr; // 9B7DC4
    std::uint32_t adapter=0,deviceType=1,adapterFormat=0; // 92F200/204,9B83F0
    TextureFormatTables texture2D{},cube{},volume{}; // 9B8020,9B8160,9B82A0
};
struct TextureDimensionLimits {
    std::int32_t minimumWidth=0,minimumHeight=0,maximumWidth=0,maximumHeight=0; // 9B757C..88
    std::int32_t maximumAspectRatio=0; // 9B759C, integer width/height limit
    std::int32_t minimumCubeSize=0,maximumCubeSize=0; // 9B758C/90
};
struct Texture2DRecord : TextureResourceRecord {
    std::uint16_t lockState; // +3C, retained name until lock modes are recovered
    std::uint16_t storageClass; // +3E: bytes/pixel, or DXT block-size shift 3/4
};
struct TextureLevelInfo {std::uint16_t width,height;std::uint32_t flags;};
enum class TextureObjectFailure {
    RestoreTexture,GetLevelDescription,DirtyRectangle,NullDds,InvalidDds,
    UnsupportedDdsFormat,DdsShapeOrFormatMismatch,InsufficientDdsBytes,LockRectangle,
    TextureOutOfMemory,NonPowerOfTwoUnsupported,InvalidDdsMipCount,CreateDdsTexture,
    RegistryOutOfMemory,InvalidImageDimensions,UnsupportedImageFormat,CreateImageTexture
};
struct TextureObjectDiagnostics {
    void* context=nullptr;
    void (*report)(void*,TextureObjectFailure,Result)=nullptr;
};
struct TextureObjectRuntime {
    TextureRuntime* shared=nullptr;
    StateRegistry<TextureSamplerRecord*> textures; // 9B83D0..DC, secondary interfaces
    BufferAllocator objectAllocator; // 9B6A30; temporary allocator is shared->temporaryAllocator
    void* deleteContext=nullptr;
    void (*deleteObject)(void*,void*)=nullptr; // native 007A792C
    const TextureResourceMethods* texture2DMethods=nullptr; // relocated A11260
    const TextureSamplerMethods* texture2DSamplerMethods=nullptr; // relocated A112E0
    const TextureResourceMethods* deletedResourceMethods=nullptr; // relocated A111A0
    const TextureSamplerMethods* deletedSamplerMethods=nullptr; // relocated A111B4
    std::uint32_t defaultMipLodBiasBits=0; // 9B7D8C
    TextureDimensionLimits limits;
    bool clampRenderTargets=false; // 9B7DA8
    std::int32_t backbufferWidth=0,backbufferHeight=0; // 92F120/124
    TextureResourceRecord* renderTarget=nullptr; // 9B7E94
    // Explicit driver-command boundary, not a fabricated Driver3d vtable.
    void* driverContext=nullptr;
    bool driverPresent=false; // 9B7D90 != null
    void (*resetRenderTarget)(void*)=nullptr; // Driver+E4, 007E6190
    void (*releaseStateBlock)(void*,std::int32_t)=nullptr; // Driver+170, 007E3BD8
    TextureResourceRecord* (*createCubeDds)(void*,const void*,std::uint32_t,
        std::uint32_t,std::int32_t,std::int32_t)=nullptr; // Driver+264, 007E8D28
    std::int32_t textureStateBlock=-1; // 92F7C0
    TextureObjectDiagnostics diagnostics;
};

std::uint32_t CubeTextureFormat(std::uint32_t,const TextureFormatTables&); // 007E8130
std::uint32_t VolumeTextureFormat(std::uint32_t,const TextureFormatTables&); // 007E8394
bool SupportsTexture2D(const TextureSupportContext&,std::uint32_t); // 007E7E48
bool SupportsCubeTexture(const TextureSupportContext&,std::uint32_t); // 007E80AC
bool SupportsVolumeTexture(const TextureSupportContext&,std::uint32_t); // 007E8310
bool SameTexture2DFormat(const TextureSupportContext&,std::uint32_t,std::uint32_t); // 007E7EA0
bool SameCubeTextureFormat(const TextureSupportContext&,std::uint32_t,std::uint32_t); // 007E8104
bool SameVolumeTextureFormat(const TextureSupportContext&,std::uint32_t,std::uint32_t); // 007E8368
void FitTextureDimensions2D(const TextureDimensionLimits&,std::int32_t&,std::int32_t&); // 007F21C0
void FitCubeTextureSize(const TextureDimensionLimits&,std::int32_t&); // 007E9F5C

TextureResourceRecord* TextureFromSampler(TextureSamplerRecord*); // 00761AA0
std::uint32_t Texture2DResourceType(); // 007EF7E8, also null cube/volume casts
void DestroyTextureSampler(TextureSamplerRecord&,const TextureSamplerMethods*); // 007E7A04
void DeleteTextureResourceBase(TextureResourceRecord&,std::uint32_t,TextureObjectRuntime&); // 007E79EC
void DeleteTexture2D(Texture2DRecord&,std::uint32_t,TextureObjectRuntime&); // 007E7A0C
void DeleteTextureSampler(TextureSamplerRecord&,std::uint32_t,TextureObjectRuntime&); // 007E7A34
void DeleteTexture2DFromSampler(TextureSamplerRecord&,std::uint32_t,TextureObjectRuntime&); // 007E7A54
void ReleaseTexture2D(Texture2DRecord&,TextureObjectRuntime&); // 007E7A64
void ReleaseTexture2DFromSampler(TextureSamplerRecord&,TextureObjectRuntime&); // 007E7A5C
void DropTexture2DForReset(TextureSamplerRecord&); // 007EB72C
bool RestoreTexture2DAfterReset(TextureSamplerRecord&,TextureObjectRuntime&); // 007EB764
void ReleaseTexturesForReset(TextureObjectRuntime&); // 007F191C
bool RestoreTexturesAfterReset(TextureObjectRuntime&); // 007F195C
void ClearTextureRegistries(TextureObjectRuntime&); // 007F19A0

void PreLoadTexture2D(Texture2DRecord&); // 007F064C
std::uint16_t TextureMipCount(const TextureResourceRecord&); // 007F065C
bool SetTextureAddress(TextureResourceRecord&,std::uint32_t); // 007EBC00
bool SetTextureAddressU(TextureResourceRecord&,std::uint32_t); // 007F067C
bool SetTextureAddressV(TextureResourceRecord&,std::uint32_t); // 007F068C
bool SetTextureBorderColor(TextureResourceRecord&,std::uint32_t); // 007F06AC
bool SetTextureFilter(TextureResourceRecord&,std::uint32_t); // 007F06BC
bool SetTextureMipFilter(TextureResourceRecord&,std::uint32_t); // 007F06CC
bool SetTextureLodBiasBits(TextureResourceRecord&,std::uint32_t); // 007F06DC
bool SetTextureMaximumMipLevel(TextureResourceRecord&,std::uint32_t); // 007F06EC
bool SetTextureAnisotropy(TextureResourceRecord&,std::int32_t,std::int32_t capability); // 007EBC14
std::uint32_t Texture2DSizeBytes(const Texture2DRecord&); // 007EB7D4
bool AddTextureDirtyRectangle(Texture2DRecord&,const void*,TextureObjectDiagnostics={}); // 007EF740
bool GetTextureLevelInfo(Texture2DRecord&,TextureLevelInfo&,std::uint32_t,TextureObjectDiagnostics={}); // 007EF780

// 007EDAB8 copies encoded DDS levels exactly as stored. Original ignores the
// locked pitch, does not subtract skipped/copied levels from remaining bytes,
// and ignores UnlockRect failures. Callers must provide a physically readable
// source and a destination large enough for the native contiguous copy.
bool UploadTextureDds(Texture2DRecord&,const void*,std::uint32_t bytes,
    std::int32_t levels,std::int32_t skipLevels,TextureObjectDiagnostics={});
// 007E8498: full 2D DDS creator. Cubemaps use the original driver virtual
// command above. The original failure path calls scalar delete, not Release:
// a COM resource and an inserted registry entry can survive upload failure.
TextureResourceRecord* CreateTextureDds(TextureObjectRuntime&,void* owner,
    const void* data,std::uint32_t bytes,std::uint32_t flags,
    std::int32_t levels,std::int32_t skipLevels);
#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(Texture2DRecord)==0x40,"native 2D texture object");
static_assert(offsetof(TextureSamplerRecord,flags)==8 && offsetof(TextureSamplerRecord,mipCount)==0x22,"native secondary layout");
static_assert(offsetof(TextureResourceRecord,texture)==0x30 && offsetof(TextureResourceRecord,lockedSurface)==0x34,"native texture resources");
static_assert(offsetof(Texture9VTable,GetLevelCount)==0x34 && offsetof(Texture9VTable,LockRect)==0x4c,"native texture COM slots");
static_assert(offsetof(Surface9VTable,UnlockRect)==0x38,"native surface COM slot");
#endif
} // namespace dagor_native::dx9
