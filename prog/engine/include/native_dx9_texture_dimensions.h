#pragma once
#include "native_dx9_texture_channels.h"

namespace dagor_native::dx9 {
struct CubeTexture9VTable {
    OpaqueMethod beforeRelease[2];
    std::uint32_t (LRC_DX9_STDCALL* Release)(CubeTexture9*);
    OpaqueMethod beforeLevelCount[10];
    std::uint32_t (LRC_DX9_STDCALL* GetLevelCount)(CubeTexture9*);
    OpaqueMethod beforeDescription[3];
    Result (LRC_DX9_STDCALL* GetLevelDescription)(CubeTexture9*,std::uint32_t,SurfaceDescription9*);
    OpaqueMethod GetCubeSurface;
    Result (LRC_DX9_STDCALL* LockRect)(CubeTexture9*,std::uint32_t face,std::uint32_t level,
        LockedRectangle9*,const void* rect,std::uint32_t flags);
    Result (LRC_DX9_STDCALL* UnlockRect)(CubeTexture9*,std::uint32_t face,std::uint32_t level);
    OpaqueMethod AddDirtyRect;
};
struct CubeTexture9 {const CubeTexture9VTable* methods;};
struct VolumeDescription9 {std::uint32_t format,type,usage,pool,width,height,depth;};
struct LockedBox9 {std::int32_t rowPitch,slicePitch;void* bits;};
struct VolumeTexture9VTable {
    OpaqueMethod beforeRelease[2];
    std::uint32_t (LRC_DX9_STDCALL* Release)(VolumeTexture9*);
    OpaqueMethod beforeLevelCount[10];
    std::uint32_t (LRC_DX9_STDCALL* GetLevelCount)(VolumeTexture9*);
    OpaqueMethod beforeDescription[3];
    Result (LRC_DX9_STDCALL* GetLevelDescription)(VolumeTexture9*,std::uint32_t,VolumeDescription9*);
    OpaqueMethod GetVolumeLevel;
    Result (LRC_DX9_STDCALL* LockBox)(VolumeTexture9*,std::uint32_t level,LockedBox9*,const void* box,std::uint32_t flags);
    Result (LRC_DX9_STDCALL* UnlockBox)(VolumeTexture9*,std::uint32_t level);
    OpaqueMethod AddDirtyBox;
};
struct VolumeTexture9 {const VolumeTexture9VTable* methods;};
// IUnknown prefix used by the original shared cube/volume release method.
// It deliberately does not assume either resource's level-description layout.
struct DimensionTexture9;
struct DimensionTexture9Methods {
    OpaqueMethod beforeRelease[2];
    std::uint32_t (LRC_DX9_STDCALL* Release)(DimensionTexture9*);
};
struct DimensionTexture9 {const DimensionTexture9Methods* methods;};
struct DimensionTextureRecord {
    const TextureResourceMethods* methods;
    TextureSamplerRecord sampler;
    void* owner;
    DimensionTexture9* texture; //+30; no 2D staging surface follows this field
};
struct CubeTextureRecord:DimensionTextureRecord {
    std::uint32_t edge,storageClass; //+34/+38, unlike 2D's surface/16-bit dimensions
};
struct VolumeTextureRecord:DimensionTextureRecord {
    std::uint32_t width,height,depth; //+34/+38/+3C
    std::uint8_t addressW,padding[3]; //+40, verified007F0664/69C
};
struct CubeTextureLevelInfo {std::uint32_t edge,flags;};
struct VolumeTextureLevelInfo {std::uint32_t width,height,depth,flags;};
enum class DimensionTextureFailure {RestoreCube,RestoreVolume,CubeLevelInfo,VolumeLevelInfo,UnsupportedVolumeUpload};
struct DimensionTextureDiagnostics {void* context=nullptr;void (*report)(void*,DimensionTextureFailure,Result)=nullptr;};

std::uint32_t CubeTextureResourceType(); //00525288
std::uint32_t VolumeTextureResourceType(); //00803F64
void ReleaseDimensionTexture(DimensionTextureRecord&,TextureObjectRuntime&); //007E7B24
void ReleaseDimensionTextureFromSampler(TextureSamplerRecord&,TextureObjectRuntime&); //007E7B1C
void DropDimensionTextureForReset(TextureSamplerRecord&); //007F05CC
bool RestoreCubeTextureAfterReset(TextureSamplerRecord&,Device9*,DimensionTextureDiagnostics={}); //007EF7EC
bool RestoreVolumeTextureAfterReset(TextureSamplerRecord&,Device9*,DimensionTextureDiagnostics={}); //007F05E8
bool SetVolumeTextureAddress(VolumeTextureRecord&,std::uint32_t); //007F0664
bool SetVolumeTextureAddressW(VolumeTextureRecord&,std::uint32_t); //007F069C
bool GetCubeTextureLevelInfo(CubeTextureRecord&,CubeTextureLevelInfo&,std::uint32_t,DimensionTextureDiagnostics={}); //007F056C
bool GetVolumeTextureLevelInfo(VolumeTextureRecord&,VolumeTextureLevelInfo&,std::uint32_t,DimensionTextureDiagnostics={}); //007F1884
// These three original entry points are diagnostic-only returns, not unfinished
// substitutes. Preserve their native five stack arguments and distinct slots.
bool UploadVolumePair(VolumeTextureRecord&,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t,DimensionTextureDiagnostics={}); //007F1844,+40
bool UploadVolumeLuminance(VolumeTextureRecord&,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t,DimensionTextureDiagnostics={}); //007F1824,+44
bool UploadVolumeRaw(VolumeTextureRecord&,const void*,std::int32_t,std::int32_t,std::int32_t,std::uint32_t,DimensionTextureDiagnostics={}); //007F1864,+4C

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(DimensionTextureRecord)==0x34 && sizeof(CubeTextureRecord)==0x3c && sizeof(VolumeTextureRecord)==0x44,"native non-2D records");
static_assert(offsetof(VolumeTextureRecord,addressW)==0x40 && offsetof(CubeTextureRecord,storageClass)==0x38,"native dimension tails");
static_assert(offsetof(Device9VTable,CreateVolumeTexture)==0x60 && offsetof(Device9VTable,CreateCubeTexture)==0x64,"native dimensional creation slots");
static_assert(offsetof(CubeTexture9VTable,LockRect)==0x4c && offsetof(VolumeTexture9VTable,GetLevelDescription)==0x44,"native dimensional texture slots");
#endif
} // namespace dagor_native::dx9
