#pragma once
#include "GuiRendererParameters.h"

namespace lrc::gui {

// Intersect a mutable rectangle with the current clip. Empty results become the
// reference point, not an arbitrary zero rectangle. 005CD75C/391.
void IntersectGuiClipRectangle(const GuiTextRectangle& clip,
    GuiTextRectangle& rectangle, const GuiTextPoint& reference,
    std::uint32_t& swapScratch);

// Test the inclusive axis-aligned bounds of four points. 005CED94/411.
bool GuiQuadBoundsOverlap(const GuiTextRectangle& clip,
    const GuiTextPoint&, const GuiTextPoint&, const GuiTextPoint&, const GuiTextPoint&);

struct GuiClipStackState {
    foundation::RawStorage& rectangles; // 00933A44..4C, 16-byte elements
    foundation::ContainerAllocator*& allocator; // 00933A50, current provider
    GuiTextRectangle& clip; // 00933A54
    GuiTextPoint& pixelScale; // 00933A64..68
    GuiTextPoint& reference; // 00933AF0..F4
    std::uint32_t& swapScratch; // 009BA3C0
};

struct GuiClipStackBindings {
    void* context;
    void (*flush)(void*); // 00612978, before replacing the current clip
    void (*setViewport)(void*, std::int32_t x, std::int32_t y,
        std::int32_t width, std::int32_t height, std::int32_t, std::int32_t); // graphics virtual+120
};

void PushGuiClipRectangle(GuiClipStackState, const GuiClipStackBindings&,
    const GuiTextRectangle*); // 005CD470/746
bool PopGuiClipRectangle(GuiClipStackState, const GuiClipStackBindings&); // 005CD928/503

} // namespace lrc::gui
