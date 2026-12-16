#pragma once
#include "GuiDrawState.h"
#include "GuiTextFonts.h"

namespace lrc::gui {

struct GuiTextVertex {
    float x, y;
    std::uint32_t color;
    float u, v;
};
static_assert(sizeof(GuiTextVertex) == 20);

struct GuiTextRectangle {
    float left, top, right, bottom;
};

struct GuiTextDrawingState {
    GuiTextFontState fonts;
    GuiDrawState draw;
    GuiTextPoint& cursor;               // 00933AB8
    GuiTextRectangle& clip;             // 00933A54
    GuiTextPoint& reference;            // 00933AF0
    foundation::RawStorage& vertices;   // 009339D0; GuiTextVertex elements
    foundation::RawStorage& indices;    // 009339E0; 32-bit index elements
    std::uint8_t& boundsFlags;          // 00933A9C; only bit 0 is set
    GuiTextRectangle& bounds;           // 00933AA0
};

struct GuiTextDrawingBindings {
    void* context;
    void (*drawGlyph)(void*, std::uint32_t character, std::uint32_t buffered); // 005D005C
    void (*submit)(void*, GuiDrawState, GuiTextRectangle&,
        GuiTextVertex*, std::int32_t vertexCount,
        std::int32_t* indices, std::int32_t triangleCount); // 006122E8
};

// A negative length reads until NUL. Even null/empty text flushes an existing
// batch when its origin passes the initial clip test. Glyph generation and the
// renderer submission are explicit endpoints supplied by the caller.
void DrawGuiText(GuiTextDrawingState, const GuiTextDrawingBindings&,
    const char* text, std::int32_t length); // 005CFD38

} // namespace lrc::gui
