#pragma once
#include "native_dx9_texture_objects.h"

namespace dagor_native::dx9 {
enum class TextureChannelFailure {
    UnsupportedLuminanceFormat,UnsupportedPairFormat,LockRectangle,
    GetLevelDescription,TemporaryAllocation,RawMipGeneration
};
struct TextureChannelDiagnostics {
    void* context=nullptr;
    void (*report)(void*,TextureChannelFailure,std::uint32_t detail)=nullptr;
};
struct TextureChannelRuntime {
    BufferAllocator temporaryAllocator; // native009B6A28 allocate+10/release+24
    TextureChannelDiagnostics diagnostics;
};
// The source byte is replicated as grayscale, except native vector formats
// which retain their original component masks. All row pitches are in bytes.
bool ConvertTextureLuminance(std::uint32_t format,const void* source,std::int32_t sourcePitch,
    void* destination,std::int32_t destinationPitch,std::int32_t width,std::int32_t height,
    TextureChannelDiagnostics={}); // 007EC7E8
// The two source bytes are luminance/alpha for color destinations and raw
// vector components for formats60/62. X formats retain the original alpha.
bool ConvertTextureLuminanceAlpha(std::uint32_t format,const void* source,std::int32_t sourcePitch,
    void* destination,std::int32_t destinationPitch,std::int32_t width,std::int32_t height,
    TextureChannelDiagnostics={}); // 007ED40C
bool IsSignedTextureVectorFormat(std::int32_t format); // 007ED910, range60..64
void ReduceSignedTexturePairMip(const void* source,std::int32_t sourcePitch,void*& scratch,
    std::int32_t& width,std::int32_t& height,const BufferAllocator&); // 007ECFCC
void ReduceUnsignedTexturePairMip(const void* source,std::int32_t sourcePitch,void*& scratch,
    std::int32_t& width,std::int32_t& height,const BufferAllocator&); // 007ED1EC
bool UploadTextureLuminanceLevel(Texture2DRecord&,const void* source,std::int32_t sourcePitch,
    std::uint32_t level,std::int32_t width,std::int32_t height,TextureChannelDiagnostics={}); // 007ECD0C
bool UploadTexturePairLevel(Texture2DRecord&,const void* source,std::int32_t sourcePitch,
    std::uint32_t level,std::int32_t width,std::int32_t height,TextureChannelDiagnostics={}); // 007ED924
bool UploadTextureLuminance(Texture2DRecord&,const void* source,std::int32_t sourcePitch,
    std::int32_t level,std::uint32_t flags,TextureChannelRuntime&); // 007EC214, vtable+40
bool UploadTexturePair(Texture2DRecord&,const void* source,std::int32_t sourcePitch,
    std::int32_t level,std::uint32_t flags,TextureChannelRuntime&); // 007ECD8C, vtable+3C
// Copies description.width bytes per row, regardless of the texture format.
// flags bit0 reports unsupported mip generation after the first upload.
bool UploadTextureRawBytes(Texture2DRecord&,const void* source,std::int32_t sourcePitch,
    std::uint32_t level,std::uint32_t flags,TextureChannelDiagnostics={}); // 007ED9A4, vtable+4C
} // namespace dagor_native::dx9
