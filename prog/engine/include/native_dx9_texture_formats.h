#pragma once
#include "native_dx9_texture_objects.h"

namespace dagor_native::dx9 {
// Relocated original zero-terminated data lists. Repeated rows have their own
// storage as in the image; callbacks may change candidates before the reload.
struct TextureFormatPriorities {
    std::uint32_t color[12][14]; //0092F260..3CC, descending alpha/precision groups
    std::uint32_t luminance[12][14]; //0092F404..570
    std::uint32_t vectors[9][5]; //0092F5A8..620
    std::uint32_t tail[4]{}; //009B8000/04/08; zero in original mapped image
    TextureFormatPriorities(); //constant-data relocation, not a native function
};
enum class TextureFormatUse:std::uint32_t {Texture=0,RenderTarget=1,DepthCompatibleTarget=2};
struct TextureFormatRuntime {
    TextureSupportContext* support=nullptr;
    TextureFormatPriorities* priorities=nullptr;
    std::uint8_t matchDepthBitCount=0; //009B7D98
    std::uint32_t depthBits=0; //009B7EBC
    std::uint32_t depthFormat=0; //009B83F8
};
std::uint32_t SelectTextureFormat(TextureFormatRuntime&,std::uint32_t resourceType,
    const std::uint32_t* zeroTerminatedCandidates,std::uint32_t use); //007F22E8
void InitializeTextureFormatTable(TextureFormatRuntime&,std::uint32_t resourceType,TextureFormatTables&); //007F2440
bool InitializeTextureFormats(TextureFormatRuntime&); //007F240C
} //namespace dagor_native::dx9
