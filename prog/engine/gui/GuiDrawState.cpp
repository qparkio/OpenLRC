#include "GuiDrawState.h"

namespace lrc::gui {
void SetGuiBlendMode(GuiDrawState state, std::uint32_t enabled) {
    state.blendMode = (enabled & 0xff) != 0;
}
void UpdateGuiBlendMode(GuiDrawState state) {
    const auto alpha = state.color >> 24;
    SetGuiBlendMode(state, alpha != 255 || state.textureNeedsBlending != 0);
}
void SetGuiDrawColor(GuiDrawState state, const std::uint32_t& color) {
    state.color = color;
    UpdateGuiBlendMode(state);
}
void SelectGuiDrawTexture(GuiDrawState state, std::int32_t index,
    dagor_native::dx9::TextureResourceRecord* texture) {
    if (index == state.textureIndex)
        return;
    state.textureNeedsBlending = 0;
    if (texture) {
        dagor_native::dx9::TextureLevelInfo information;
        const auto* methods = static_cast<const dagor_native::dx9::CompleteTexture2DMethods*>(texture->methods);
        if (methods->GetLevelInfo(texture, &information, 0) != 0 && (information.flags & 0xc0) != 0)
            state.textureNeedsBlending = 1;
    }
    // The original updates the cached index after the virtual call, then reads
    // the current color and texture flag again when deriving the blend mode.
    state.textureIndex = index;
    UpdateGuiBlendMode(state);
}
}
