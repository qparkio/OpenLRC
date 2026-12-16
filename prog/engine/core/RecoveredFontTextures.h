#pragma once
#include "RecoveredBinaryFont.h"
#include "../recovery/foundation_string_format.h"
#include "../include/native_dx9_texture_pixels.h"
#include "../include/native_dx9_driver_dispatch.h"
namespace lrc::fonts {
struct TexturedFont {
    RawStorage textures;ContainerAllocator* textureArrayAllocator;
    RawStorage glyphs;ContainerAllocator* glyphAllocator;
    std::array<std::uint32_t,5> metrics;
};
#if INTPTR_MAX==INT32_MAX
static_assert(sizeof(TexturedFont)==52);
#endif
enum class FontTextureDiagnostic { FilesNotFound,CreateTexture };
struct FontTextureDiagnostics {
    void* context;
    void (*sourceContext)(void*,std::int32_t line);
    void (*fatal)(void*,FontTextureDiagnostic,const char* first,const char* second);
};
struct FontTextureContext {
    BinaryFontAllocators& allocators;
    BinaryFontFiles files;
    foundation::FormatWorkspace& format;
    dagor_native::dx9::InitializingDriver*& driver; // current global 009B560C
    FontTextureDiagnostics diagnostics;
    void* capacityContext;
    bool (*allocationHasCapacity)(void*,ContainerAllocator&,void*,std::uint32_t); // allocator +1C
};
void ConstructTexturedFont(TexturedFont&,BinaryFontAllocators&); // 007058B8
void DestroyTexturedFont(TexturedFont&); // 00705928
void LoadFontTextures(TexturedFont&,FontTextureContext&,const char* baseName,
    std::int32_t viewportWidth,std::int32_t viewportHeight,
    foundation::StringBuffer* loadedName=nullptr); // 00705A20
}
