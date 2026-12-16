#pragma once
#include "../../include/native_dx9_texture_objects.h"

namespace dagor_native::dx9::texture_detail {
// Shared readable factoring of the inlined constructor and registry insertion
// in 007E8498 and 007F1B10. These are not additional claimed native functions.
void InitializeTexture2D(Texture2DRecord&,TextureObjectRuntime&,void* owner,std::uint32_t flags);
std::int32_t RegisterTexture(TextureObjectRuntime&,TextureSamplerRecord*);
}
