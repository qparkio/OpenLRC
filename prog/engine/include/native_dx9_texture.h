#pragma once
#include "native_dx9_blocks.h"
namespace dagor_native::dx9 {
enum class TextureFilterMode : std::uint8_t {Default=0,Point=1,Linear=2,Anisotropic=3,None=4};
enum class TextureMipFilterMode : std::uint8_t {Default=0,None=1,Point=2,Linear=3};
struct TextureRuntime {
    StateBlockRuntime* blocks=nullptr; // shared recording flag, cache and debug textures
    StateRegistry<std::uint8_t> palettes; // 9B83E0..EC, a used-slot bitmap
    BufferAllocator temporaryAllocator; // native 9B6A28 for default white palette
    Surface9* backbuffer=nullptr;         // 9B7DCC
    std::uint32_t backbufferFormat=0;     // 9B7EAC
    std::int32_t minimumVolumeSize=0,maximumVolumeSize=0; // 9B7594/98
};
std::uint8_t DefaultMinMagFilter(const RenderStateContext&,const TextureSamplerRecord&); // 007EACEC
std::uint8_t DefaultMipFilter(const RenderStateContext&,const TextureSamplerRecord&); // 007EAD20
bool BindTexture(TextureRuntime&,std::uint32_t stage,TextureResourceRecord*); // 007EA634
bool CopyTextureSurface(TextureRuntime&,TextureResourceRecord* source,TextureResourceRecord* destination); // 007EA508
void FitTextureDimensions3D(const TextureRuntime&,std::int32_t& x,std::int32_t& y,std::int32_t& z); // 007EA424
bool SetTextureCoordinateIndex(TextureRuntime&,std::uint32_t stage,std::uint32_t); // 007EAD48
bool SetTextureTransformFlags(TextureRuntime&,std::uint32_t stage,std::uint32_t); // 007EADA4
bool SetBumpEnvironmentRow0(TextureRuntime&,std::uint32_t stage,std::uint32_t xBits,std::uint32_t yBits); // 007EAE00
bool SetBumpEnvironmentRow1(TextureRuntime&,std::uint32_t stage,std::uint32_t xBits,std::uint32_t yBits); // 007EAE90
bool SetBumpLuminanceScale(TextureRuntime&,std::uint32_t stage,std::uint32_t floatBits); // 007EAF20
bool SetBumpLuminanceOffset(TextureRuntime&,std::uint32_t stage,std::uint32_t floatBits); // 007EAF6C
bool SetTextureColorOperation(TextureRuntime&,std::uint32_t stage,std::uint32_t); // 007EAFB8
bool SetTextureColorArgument1(TextureRuntime&,std::uint32_t stage,std::uint32_t); // 007EB020
bool SetTextureColorArgument2(TextureRuntime&,std::uint32_t stage,std::uint32_t); // 007EB06C
bool SetTextureColorArgument0(TextureRuntime&,std::uint32_t stage,std::uint32_t); // 007EB0B8
bool SetTextureAlphaOperation(TextureRuntime&,std::uint32_t stage,std::uint32_t); // 007EB104
bool SetTextureAlphaArgument1(TextureRuntime&,std::uint32_t stage,std::uint32_t); // 007EB150
bool SetTextureAlphaArgument2(TextureRuntime&,std::uint32_t stage,std::uint32_t); // 007EB19C
bool SetTextureAlphaArgument0(TextureRuntime&,std::uint32_t stage,std::uint32_t); // 007EB1E8
bool SetTextureResultArgument(TextureRuntime&,std::uint32_t stage,std::uint32_t); // 007EB234
bool SetTextureFactor(TextureRuntime&,std::uint32_t); // 007EB280
bool ValidateTextureStages(TextureRuntime&); // 007EB2C8
std::int32_t AllocatePalette(TextureRuntime&,const std::uint32_t* entries); // 007EB2EC
bool SetPalette(TextureRuntime&,std::int32_t index,const std::uint32_t* entries); // 007EB4C4
void ReleasePalette(TextureRuntime&,std::int32_t index); // 007EB56C
bool SetCurrentTexturePalette(TextureRuntime&,std::int32_t index); // 007EB58C
void EvictManagedTextures(TextureRuntime&,std::uint32_t ignored); // 007EB5F8
void QuantizeBackbufferColor(const TextureRuntime&,std::uint32_t& output,std::uint32_t input); // 007EB60C
void ReleaseDebugTextures(StateBlockRuntime&); // 007EB678
} // namespace dagor_native::dx9
