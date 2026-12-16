#pragma once
#include "../include/native_dx9_texture_dispatch.h"

namespace lrc::gui {
struct GuiDrawState {
    std::uint32_t& color;               // 00933A34, little-endian ARGB
    std::int32_t& textureIndex;          // 00933A38
    std::int32_t& blendMode;             // 00933A3C
    std::uint8_t& textureNeedsBlending;  // 00933A40, only this byte is written
};
void SetGuiBlendMode(GuiDrawState, std::uint32_t enabled); // 005CD408; low byte
void UpdateGuiBlendMode(GuiDrawState); // 005CD3E0
void SetGuiDrawColor(GuiDrawState, const std::uint32_t& color); // 005CEFC0
void SelectGuiDrawTexture(GuiDrawState, std::int32_t index,
    dagor_native::dx9::TextureResourceRecord* texture); // 005CD420
}
