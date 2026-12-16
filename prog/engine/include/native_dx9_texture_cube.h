#pragma once
#include "native_dx9_texture_dimensions.h"

namespace dagor_native::dx9 {
enum class CubeTextureFailure {NullDds,InvalidDds,NotCube,NonSquare,InvalidMipCount,
    UnsupportedDdsFormat,ShapeOrFormatMismatch,InsufficientBytes,LockRectangle,
    ObjectAllocation,NonPowerOfTwoUnsupported,InvalidDdsFlags,CreateDdsCube,
    RegistryAllocation,UnsupportedBlankFormat,CreateBlankCube};
struct CubeTextureDiagnostics {void* context=nullptr;void (*report)(void*,CubeTextureFailure,Result)=nullptr;};
struct CubeTextureFactoryRuntime {
    TextureObjectRuntime* objects=nullptr;
    const TextureResourceMethods* methods=nullptr; // native A113C0
    const TextureSamplerMethods* samplerMethods=nullptr; // native A11420
    CubeTextureDiagnostics diagnostics;
};
// 007E9568: encoded face data in DDS face-bit order. Native data bounds compare
// each level with the original total, not bytes remaining; pitch is ignored.
// Preserve caller responsibility for physically readable source/destination.
bool UploadCubeTextureDds(CubeTextureRecord&,const void*,std::uint32_t bytes,
    std::int32_t levels,std::int32_t skippedLevels,CubeTextureDiagnostics={});
CubeTextureRecord* CreateCubeTextureDds(CubeTextureFactoryRuntime&,void* owner,
    const void*,std::uint32_t bytes,std::uint32_t flags,std::int32_t levels,std::int32_t skippedLevels); //007E8D28
CubeTextureRecord* CreateCubeTexture(CubeTextureFactoryRuntime&,const TextureFormatTables&,
    void* owner,std::int32_t edge,std::uint32_t flags,std::int32_t levels); //007E9AF4
} // namespace dagor_native::dx9
