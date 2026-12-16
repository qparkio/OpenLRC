#pragma once
#include "GuiTextDrawing.h"

namespace lrc::gui {

struct GuiGlyphDrawingState {
    GuiTextDrawingState text;
    GuiTextVertex (&quad)[4]; // 00933980; scratch vertices used by both paths
    foundation::ContainerAllocator*& vertexAllocator; // 009339DC
    foundation::ContainerAllocator*& indexAllocator;  // 009339EC
};

struct GuiGlyphDrawingBindings {
    void* context;
    void (*selectTexture)(void*, std::int32_t, dagor_native::dx9::TextureResourceRecord*); // 005CD420
    void (*submit)(void*, GuiDrawState, GuiTextRectangle&,
        GuiTextVertex*, std::int32_t, std::int32_t*, std::int32_t); // 006122E8
};

// 005D005C. Only the low byte of each argument is used. The selected font must
// provide all 256 glyph records and matching texture/texture-ID arrays. Buffer
// sizes must be nonnegative, nonoverflowing and backed by readable storage.
void DrawGuiGlyph(GuiGlyphDrawingState, const GuiGlyphDrawingBindings&,
    std::uint32_t character, std::uint32_t buffered);

} // namespace lrc::gui
