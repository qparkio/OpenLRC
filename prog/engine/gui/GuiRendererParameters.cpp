#include "GuiRendererParameters.h"
#include <cstring>

namespace lrc::gui {

GuiTextRectangle& GetGuiClipRectangle(GuiRendererParameters state) {
    return state.clip;
}

std::uint8_t GetGuiRendererActive(GuiRendererParameters state) {
    return state.active;
}

GuiTextPoint& GetGuiRendererScale(GuiRendererParameters state) {
    return state.scale;
}

text_arithmetic::Extended GetGuiRendererScaleX(GuiRendererParameters state) {
    return text_arithmetic::Load(state.scale.x);
}

text_arithmetic::Extended GetGuiRendererScaleY(GuiRendererParameters state) {
    return text_arithmetic::Load(state.scale.y);
}

text_arithmetic::Extended GetGuiViewportWidth(GuiRendererParameters state) {
    return text_arithmetic::Subtract(text_arithmetic::Load(state.viewport.right),
        text_arithmetic::Load(state.viewport.left));
}

text_arithmetic::Extended GetGuiViewportHeight(GuiRendererParameters state) {
    return text_arithmetic::Subtract(text_arithmetic::Load(state.viewport.bottom),
        text_arithmetic::Load(state.viewport.top));
}

GuiTextRectangle& GetGuiProjectionRectangle(GuiRendererParameters state) {
    return state.projection;
}

namespace {
void SwapCoordinates(float& first, float& last, std::uint32_t& scratch) {
    if (text_arithmetic::Greater(text_arithmetic::Load(first),
        text_arithmetic::Load(last))) {
        // The original swaps raw words, preserving signed zero and NaN payloads.
        std::memcpy(&scratch, &first, sizeof(scratch));
        std::memcpy(&first, &last, sizeof(first));
        std::memcpy(&last, &scratch, sizeof(last));
    }
}
} // namespace

void NormalizeGuiRectangle(GuiTextRectangle& rectangle, std::uint32_t& scratch) {
    SwapCoordinates(rectangle.left, rectangle.right, scratch);
    SwapCoordinates(rectangle.top, rectangle.bottom, scratch);
}

void SelectGuiRendererTexture(GuiDrawState state,
    const GuiTextureSelectionBindings& bindings, std::int32_t index) {
    if (index == state.textureIndex) {
        return;
    }
    if (index == -1) {
        state.textureNeedsBlending = 0;
        state.textureIndex = index;
        UpdateGuiBlendMode(state);
        return;
    }
    // Original diagnostic source literal 009E5CE0 and callsite line numbers.
    constexpr const char* source = "../..\\prog/engine/gui\\GuiRenderer.cpp";
    auto* texture = bindings.acquire(bindings.context, index, source, 493, 0);
    SelectGuiDrawTexture(state, index, texture);
    bindings.release(bindings.context, index, source, 495, 0);
}

void DrawGuiFormattedText(char (&buffer)[1024],
    const GuiFormattedTextBindings& bindings, const char* format, void* arguments) {
    buffer[0] = '\0';
    bindings.format(bindings.context, buffer, sizeof(buffer), format, arguments);
    // A full legacy _vsnprintf result need not be NUL terminated. Do not append
    // a terminator: the original forwards the shared buffer with length -1.
    bindings.draw(bindings.context, buffer, -1);
}

void DrawGuiSingleCharacter(const GuiTextDrawingBindings& bindings,
    std::uint32_t character) {
    bindings.drawGlyph(bindings.context, character, 0);
}

void DrawGuiFormattedArguments(char (&buffer)[1024],
    const GuiFormattedTextBindings& bindings, const char* format, void* arguments) {
    DrawGuiFormattedText(buffer, bindings, format, arguments);
}

} // namespace lrc::gui
