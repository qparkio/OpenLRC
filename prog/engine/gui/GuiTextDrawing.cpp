#include "GuiTextDrawing.h"
#include "GuiTextArithmetic.h"
#include <cstring>
#include <limits>

namespace lrc::gui {

void DrawGuiText(GuiTextDrawingState state, const GuiTextDrawingBindings& bindings,
    const char* text, std::int32_t length) {
    using namespace text_arithmetic;

    // This entry uses the catalog index, independently of the selected pointer
    // used by glyph drawing. The original requires a valid index and catalog.
    const auto* catalog = reinterpret_cast<const GuiTextFont*>(state.fonts.catalog.data);
    std::int32_t height;
    const auto heightBits = catalog[state.fonts.selectedIndex].font.metrics[2];
    std::memcpy(&height, &heightBits, sizeof(height));
    const auto originX = AddMemory(Load(0.0f), state.cursor.x);
    const auto originY = SubtractFromMemory(state.cursor.y, FromInteger(height));
    if (!LessOrUnordered(originX, Load(state.clip.right)) ||
        !LessOrUnordered(originY, Load(state.clip.bottom))) {
        return;
    }

    if (text) {
        for (;;) {
            const auto character = static_cast<unsigned char>(*text++);
            if (!character || length == 0) {
                break;
            }
            if (length > 0) {
                --length;
            }
            bindings.drawGlyph(bindings.context, character, 1);
        }
    }

    // Glyph callbacks may replace these buffers and other renderer globals.
    auto* vertices = reinterpret_cast<GuiTextVertex*>(state.vertices.data);
    const auto vertexCount = state.vertices.count;
    auto* indices = reinterpret_cast<std::int32_t*>(state.indices.data);
    const auto triangleCount = state.indices.count / 3;
    const bool degenerate = EqualOrUnordered(state.clip.right, state.reference.x) &&
        EqualOrUnordered(state.clip.bottom, state.reference.y) &&
        EqualOrUnordered(state.clip.right, state.clip.left) &&
        EqualOrUnordered(state.clip.top, state.clip.bottom);

    if (!degenerate && vertexCount != 0) {
        state.boundsFlags |= 1;
        const auto maximum = std::numeric_limits<float>::max();
        // The original resets the bounds on every submitted batch, including
        // when boundsFlags bit 0 was already set before entering this function.
        state.bounds = {maximum, maximum, -maximum, -maximum};
        for (std::int32_t index = 0; index < vertexCount; ++index) {
            auto& vertex = vertices[index];
            state.bounds.left = Minimum(state.bounds.left, vertex.x);
            state.bounds.right = Maximum(state.bounds.right, vertex.x);
            state.bounds.top = Minimum(state.bounds.top, vertex.y);
            state.bounds.bottom = Maximum(state.bounds.bottom, vertex.y);
            vertex.x = Project(vertex.x, state.clip.left, state.clip.right, 2.0f, -1.0f);
            vertex.y = Project(vertex.y, state.clip.top, state.clip.bottom, -2.0f, 1.0f);
        }
        bindings.submit(bindings.context, state.draw, state.bounds,
            vertices, vertexCount, indices, triangleCount);
    }
    // The counters are cleared after submission, even if the callback changed
    // them. Capacity, data pointers and other callback mutations survive.
    state.vertices.count = 0;
    state.indices.count = 0;
}

} // namespace lrc::gui
