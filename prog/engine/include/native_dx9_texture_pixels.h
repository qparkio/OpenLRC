#pragma once
#include "native_dx9_texture_objects.h"

namespace dagor_native::dx9 {
// The original TexImage32 header is followed immediately by width*height
// little-endian BGRA pixels. The dimensions are read as signed 16-bit values.
struct Image32Header {std::int16_t width,height;};
static_assert(sizeof(Image32Header)==4,"native TexImage32 header");

enum class TexturePixelFailure {
    UnsupportedFormat,LockRectangle,GetLevelDescription,TemporaryAllocation,
    ZeroResampleArea
};
struct TexturePixelDiagnostics {
    void* context=nullptr;
    void (*report)(void*,TexturePixelFailure,std::uint32_t detail)=nullptr;
};
// Relocated original 009B6480..009B64B4 scratch globals. Keeping this state
// explicit preserves the integer filter's diagnostics without a global singleton.
struct ImageResampleState {
    std::int32_t top,bottom,firstRowWeight,fullRows,lastRowWeight;
    std::int32_t left,right,firstColumnWeight,fullColumns,lastColumnWeight;
    std::uint32_t blue,green,red,alpha;
};
struct TexturePixelRuntime {
    BufferAllocator temporaryAllocator; // 009B6A28: allocate +10, release +24
    ImageResampleState resampleState{};
    TexturePixelDiagnostics diagnostics;
};
struct Texture2DResourceMethods : TextureResourceMethods {
    OpaqueMethod afterResourceType[12]; // +0C..+38, not yet all typed here
    bool (LRC_DX9_THISCALL* UploadPair)(TextureResourceRecord*,const void*,std::int32_t,
        std::int32_t,std::uint32_t); // +3C -> 007ECD8C
    bool (LRC_DX9_THISCALL* UploadLuminance)(TextureResourceRecord*,const void*,std::int32_t,
        std::int32_t,std::uint32_t); // +40 -> 007EC214
    bool (LRC_DX9_THISCALL* UploadPixels)(TextureResourceRecord*,const void*,std::int32_t,
        std::int32_t,std::uint32_t); // +44 -> 007EBC3C
};
#if UINTPTR_MAX == 0xffffffffu
static_assert(offsetof(Texture2DResourceMethods,UploadPixels)==0x44,"native image-upload virtual slot");
static_assert(offsetof(Texture2DResourceMethods,UploadPair)==0x3c && offsetof(Texture2DResourceMethods,UploadLuminance)==0x40,"native channel-upload virtual slots");
#endif

std::uint32_t TextureUploadBitsPerPixel(std::uint32_t format); // 007F18F0
// 007F1330: only the original uncompressed conversion formats are supported.
// startX applies to both rows; negative pitches are valid with readable buffers.
bool ConvertTexturePixels(std::uint32_t format,const void* source,std::int32_t sourcePitch,
    void* destination,std::int32_t destinationPitch,std::int32_t width,
    std::int32_t height,std::int32_t startX,TexturePixelDiagnostics={});
// 007EBE28: accepts an existing scratch allocation for in-place successive mips.
// The 1x1 case leaves scratch and both dimensions untouched, without allocation.
void ReduceTextureMip(const void* source,std::int32_t sourcePitch,void*& scratch,
    std::int32_t& width,std::int32_t& height,const BufferAllocator&);
// 007A3E60: original 8-bit fixed-point area filter, with wrapping 32-bit sums.
// Positive source dimensions and a nonzero fixed-point area are caller
// preconditions. A zero area reports the original fatal condition and aborts
// if the diagnostic callback returns; the original then executes DIV by zero.
void ResampleImage32(const void* source,std::int32_t sourceWidth,std::int32_t sourceHeight,
    void* destination,std::int32_t width,std::int32_t height,ImageResampleState&,
    TexturePixelDiagnostics={});
// 007A3DD0 replaces the pointer only after success; it never frees the old image.
bool ResizeImage32(Image32Header*& image,std::int32_t width,std::int32_t height,
    const BufferAllocator&,ImageResampleState&,TexturePixelDiagnostics={});

bool UploadTextureLevel(Texture2DRecord&,const void* source,std::int32_t sourcePitch,
    std::uint32_t level,std::int32_t width,std::int32_t height,TexturePixelDiagnostics={}); // 007EC0F8
bool UpdateTextureRegion(Texture2DRecord&,const void* source,std::int32_t sourcePitch,
    std::int32_t x,std::int32_t y,std::int32_t width,std::int32_t height,
    std::uint32_t level,TexturePixelDiagnostics={}); // 007EC17C
// 007EBC3C: flags bit0 generates every remaining mip. On a later upload error
// the original leaks the allocated scratch; successful completion releases it.
bool UploadTexturePixels(Texture2DRecord&,const void* source,std::int32_t sourcePitch,
    std::int32_t level,std::uint32_t flags,TexturePixelRuntime&);
// 007F1B10: creates a blank texture or resizes/uploads TexImage32 and its mips.
// Uses the real +44 texture virtual entry. Supplied methods must provide it;
// the image and mip helpers share the original temporary allocator (009B6A28).
Texture2DRecord* CreateTextureImage(TextureObjectRuntime&,TexturePixelRuntime&,
    const TextureFormatTables&,void* owner,Image32Header* image,std::int32_t width,
    std::int32_t height,std::uint32_t flags,std::int32_t levels);
} // namespace dagor_native::dx9
