#pragma once
#include "GuiTextDrawing.h"
#include "GuiTextArithmetic.h"

namespace lrc::gui {

struct GuiRendererParameters {
    GuiTextRectangle& clip;       // 00933A54
    GuiTextRectangle& projection; // 00933A64
    GuiTextRectangle& viewport;   // 00933A70
    GuiTextPoint& scale;          // 00933A80
    std::uint8_t& active;         // 00933A10
};

GuiTextRectangle& GetGuiClipRectangle(GuiRendererParameters); // 005CDB20
std::uint8_t GetGuiRendererActive(GuiRendererParameters); // 005CDDBC
GuiTextPoint& GetGuiRendererScale(GuiRendererParameters); // 005CDE38
text_arithmetic::Extended GetGuiRendererScaleX(GuiRendererParameters); // 005CDE40
text_arithmetic::Extended GetGuiRendererScaleY(GuiRendererParameters); // 005CDE48
text_arithmetic::Extended GetGuiViewportWidth(GuiRendererParameters); // 005CDE50
text_arithmetic::Extended GetGuiViewportHeight(GuiRendererParameters); // 005CDE60
GuiTextRectangle& GetGuiProjectionRectangle(GuiRendererParameters); // 005CDE70
void NormalizeGuiRectangle(GuiTextRectangle&, std::uint32_t& swapScratch); // 005CD8E4

struct GuiTextureSelectionBindings {
    void* context;
    dagor_native::dx9::TextureResourceRecord* (*acquire)(void*, std::int32_t,
        const char* sourceFile, std::int32_t sourceLine, std::int32_t flags);
    void (*release)(void*, std::int32_t, const char*, std::int32_t, std::int32_t);
};
void SelectGuiRendererTexture(GuiDrawState, const GuiTextureSelectionBindings&,
    std::int32_t index); // 005CD388

struct GuiFormattedTextBindings {
    void* context;
    std::int32_t (*format)(void*, char*, std::uint32_t capacity, const char*, void*);
    void (*draw)(void*, const char*, std::int32_t length);
};
void DrawGuiFormattedText(char (&buffer)[1024], const GuiFormattedTextBindings&,
    const char* format, void* arguments); // 005CFD0C

// These two entries only adapt arguments to already recovered endpoints.
// They have no separate recovery claims.
void DrawGuiSingleCharacter(const GuiTextDrawingBindings&, std::uint32_t); // 005CFCF4
void DrawGuiFormattedArguments(char (&buffer)[1024], const GuiFormattedTextBindings&,
    const char* format, void* arguments); // 005CFCFC

} // namespace lrc::gui
