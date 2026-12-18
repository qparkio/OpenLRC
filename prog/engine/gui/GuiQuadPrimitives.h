#pragma once
#include "GuiTextDrawing.h"
#include <array>

namespace lrc::gui {
struct GuiQuadPrimitiveState {
    GuiDrawState draw;
    GuiTextRectangle& clip; // 00933A54
    GuiTextPoint& reference; // 00933AF0
    std::uint8_t& boundsFlags; // 00933A9C
    GuiTextRectangle& bounds; // 00933AA0
    std::array<GuiTextVertex, 4>& quad; // 00933980, shared mutable storage
    std::uint32_t& swapScratch; // 009BA3C0
};

void TransformAndSubmitGuiVertices(GuiQuadPrimitiveState,
    const GuiTextDrawingBindings&, GuiTextVertex*, std::int32_t vertexCount,
    std::int32_t* indices, std::int32_t triangleCount); // 005CDE78/595
// Submit the four prepared vertices, projecting their coordinates in place.
void SubmitGuiQuad(GuiQuadPrimitiveState, const GuiTextDrawingBindings&);
void DrawGuiRectangle(GuiQuadPrimitiveState, const GuiTextDrawingBindings&,
    float left, float top, float right, float bottom); // 005CF094/1467
void DrawGuiRectangleBorder(GuiQuadPrimitiveState, const GuiTextDrawingBindings&,
    float left, float top, float right, float bottom, float thickness); // 005CEFD0/195
void DrawGuiPanel(GuiQuadPrimitiveState, const GuiTextDrawingBindings&,
    const std::uint32_t& fillColor, const std::uint32_t& borderColor,
    float left, float top, float right, float bottom, float thickness); // 005CEF30/144
} // namespace lrc::gui
