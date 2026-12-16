#pragma once
#include "native_dx9_texture_pixels.h"

namespace dagor_native::textures {
// Original TexImageF: two signed16-bit dimensions followed by RGB float triples.
struct HdrImageHeader {std::int16_t width,height;};
enum class HdrEncoding:std::int32_t {Rgbe=0,SquareRoot=1,ClampedRgb=2,ToneMappedDxt=3};
struct HdrDriver3d;
struct HdrDriver3dMethods {
    dx9::OpaqueMethod beforeLastError[4];
    const char* (LRC_DX9_THISCALL* LastError)(HdrDriver3d*); //+10
    dx9::OpaqueMethod beforeCreate[13];
    dx9::Texture2DRecord* (LRC_DX9_THISCALL* CreateImage)(HdrDriver3d*,dx9::Image32Header*,std::int32_t,std::int32_t,std::uint32_t,std::int32_t); //+48,007F1B10
    dx9::TextureResourceRecord* (LRC_DX9_THISCALL* CreateDds)(HdrDriver3d*,const void*,std::uint32_t,std::uint32_t,std::int32_t,std::int32_t); //+4C,007E8498, may create a cube
};
struct HdrDriver3d {const HdrDriver3dMethods* methods;};
struct HdrTextureMethods:dx9::Texture2DResourceMethods {
    dx9::OpaqueMethod beforeLevelInfo[9];
    bool (LRC_DX9_THISCALL* GetLevelInfo)(dx9::Texture2DRecord*,dx9::TextureLevelInfo*,std::uint32_t); //+6C,007EF780
};
enum class HdrTextureFailure {CreateTexture,GetLevelInfo,DimensionsChanged,UploadPixels,ReadImage};
struct HdrTextureDiagnostics {
    void* context=nullptr;
    //79429C fatal boundary. The original continues its failure cleanup if it returns.
    void (*report)(void*,HdrTextureFailure,const char* name,const char* driverError,
        std::int32_t actualWidth,std::int32_t actualHeight,std::int32_t sourceWidth,std::int32_t sourceHeight)=nullptr;
};
struct HdrTextureRuntime {
    HdrDriver3d* driver=nullptr; //009B560C, reloaded after each external callback
    dx9::BufferAllocator temporaryAllocator; //009B6A28,+10 allocate,+24 release
    HdrTextureDiagnostics diagnostics;
    void* codecContext=nullptr;
    //0058630C DXT codec boundary, not replaced with a modern compressor. The
    // returned DDS header must be readable and retain its original mipCount+1C.
    const std::uint32_t* (*compressDxt)(void*,std::int32_t compression,const void* pixels,
        std::int32_t pitch,std::int32_t width,std::int32_t height,std::int32_t levels,
        std::uint32_t* bytes,std::int32_t quality)=nullptr;
    //0071FEB0 Radiance stream decoder; ReadRadianceImage/RadianceImageReader
    // provide the recovered parser/RLE body. Supplies exposure[0] and gamma[1].
    HdrImageHeader* (*readImage)(void*,void* input,std::int32_t bytes,const dx9::BufferAllocator&,float exposureGamma[2])=nullptr;
};
//0070F7F4 consumes image on success/create/info errors. Its original upload
// failure retains the source image. Positive pixel count requires allocation
// success, as the original dereferences allocation failure without a guard.
dx9::Texture2DRecord* CreateHdrTexture(HdrTextureRuntime&,HdrImageHeader* image,
    const float* exposureGamma,const char* name,std::uint32_t flags,bool fatalOnError,
    HdrEncoding,float toneScale,float whitePoint,float toneDenominator);
dx9::Texture2DRecord* LoadHdrTexture(HdrTextureRuntime&,void* input,std::int32_t bytes,
    std::uint32_t flags,bool fatalOnError,HdrEncoding,float toneScale,float whitePoint,float toneDenominator); //00710120
struct HdrPixelBuffer {void* pixels;std::int32_t count;};
void ClearHdrPixelBuffer(HdrPixelBuffer&,const dx9::BufferAllocator&); //00710100
#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(HdrImageHeader)==4 && sizeof(HdrPixelBuffer)==8,"native HDR records");
static_assert(offsetof(HdrDriver3dMethods,CreateImage)==0x48 && offsetof(HdrDriver3dMethods,CreateDds)==0x4c,"native HDR driver slots");
static_assert(offsetof(HdrTextureMethods,GetLevelInfo)==0x6c,"native HDR texture slot");
#endif
} // namespace dagor_native::textures
