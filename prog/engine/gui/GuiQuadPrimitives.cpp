#include "GuiQuadPrimitives.h"
#include "GuiTextArithmetic.h"
#include <cstring>
#include <limits>

namespace lrc::gui {
namespace {
using namespace text_arithmetic;

bool EmptyClip(GuiQuadPrimitiveState state) {
    return EqualOrUnordered(state.clip.right, state.reference.x)
        && EqualOrUnordered(state.clip.bottom, state.reference.y)
        && EqualOrUnordered(state.clip.right, state.clip.left)
        && EqualOrUnordered(state.clip.top, state.clip.bottom);
}

void ResetBounds(GuiQuadPrimitiveState state) {
    state.boundsFlags |= 1;
    const auto maximum = std::numeric_limits<float>::max();
    state.bounds = {maximum, maximum, -maximum, -maximum};
}

void SwapRaw(float& first, float& second, std::uint32_t& scratch) {
    std::memcpy(&scratch, &first, sizeof(first));
    std::memcpy(&first, &second, sizeof(first));
    std::memcpy(&second, &scratch, sizeof(second));
}

float AddCoordinate(float coordinate, float amount) {
    return Store(Add(Load(coordinate), Load(amount)));
}

float SubtractCoordinate(float coordinate, float amount) {
    return Store(Subtract(Load(coordinate), Load(amount)));
}
} // namespace

void TransformAndSubmitGuiVertices(GuiQuadPrimitiveState state,
    const GuiTextDrawingBindings& bindings, GuiTextVertex* vertices,
    std::int32_t count, std::int32_t* indices, std::int32_t triangles) {
    if (EmptyClip(state) || count == 0) {
        return;
    }
    ResetBounds(state);
    for (std::int32_t index = 0; index < count; ++index) {
        auto& vertex = vertices[index];
        state.bounds.left = Minimum(state.bounds.left, vertex.x);
        state.bounds.right = Maximum(state.bounds.right, vertex.x);
        state.bounds.top = Minimum(state.bounds.top, vertex.y);
        state.bounds.bottom = Maximum(state.bounds.bottom, vertex.y);
        vertex.x = Project(vertex.x, state.clip.left, state.clip.right, 2.0f, -1.0f);
        vertex.y = Project(vertex.y, state.clip.top, state.clip.bottom, -2.0f, 1.0f);
    }
    // Negative nonzero counts reset the bounds and still reach this endpoint.
    bindings.submit(bindings.context, state.draw, state.bounds, vertices, count, indices, triangles);
}

void DrawGuiRectangle(GuiQuadPrimitiveState state, const GuiTextDrawingBindings& bindings,
    float left, float top, float right, float bottom) {
    if (Greater(Load(left), Load(right))) SwapRaw(left, right, state.swapScratch);
    if (Greater(Load(top), Load(bottom))) SwapRaw(top, bottom, state.swapScratch);
    if (LessOrUnordered(Load(right), Load(state.clip.left))
        || LessOrUnordered(Load(bottom), Load(state.clip.top))
        || Greater(Load(left), Load(state.clip.right))
        || Greater(Load(top), Load(state.clip.bottom))) {
        return;
    }
    for (auto& vertex : state.quad) {
        vertex.color = state.draw.color;
    }
    if (state.draw.textureIndex != -1) {
        state.draw.textureNeedsBlending = 0;
        state.draw.textureIndex = -1;
        UpdateGuiBlendMode(state.draw);
    }
    for (auto& vertex : state.quad) {
        vertex.u = state.reference.x;
        vertex.v = state.reference.y;
    }
    state.quad[0].x = left;  state.quad[0].y = top;
    state.quad[1].x = left;  state.quad[1].y = bottom;
    state.quad[2].x = right; state.quad[2].y = bottom;
    state.quad[3].x = right; state.quad[3].y = top;
    SubmitGuiQuad(state, bindings);
}

void SubmitGuiQuad(GuiQuadPrimitiveState state, const GuiTextDrawingBindings& bindings) {
    if (EmptyClip(state)) {
        return;
    }
    ResetBounds(state);
    // This unrolled native body compares each vertex against accumulated
    // extrema with a different operand order from TransformAndSubmit. Preserve
    // those choices for unordered operands and equal signed-zero values.
    for (unsigned index = 0; index < state.quad.size(); ++index) {
        auto& vertex = state.quad[index];
        if (LessOrUnordered(Load(vertex.x), Load(state.bounds.left))) {
            state.bounds.left = Store(Load(vertex.x));
        }
        if (LessOrUnordered(Load(vertex.y), Load(state.bounds.top))) {
            state.bounds.top = Store(Load(vertex.y));
        }
        if (index == 0) {
            state.bounds.right = Maximum(state.bounds.right, vertex.x);
            state.bounds.bottom = Maximum(state.bounds.bottom, vertex.y);
        } else {
            if (Greater(Load(vertex.x), Load(state.bounds.right))) {
                state.bounds.right = Store(Load(vertex.x));
            }
            if (Greater(Load(vertex.y), Load(state.bounds.bottom))) {
                state.bounds.bottom = Store(Load(vertex.y));
            }
        }
        vertex.x = Project(vertex.x, state.clip.left, state.clip.right, 2.0f, -1.0f);
        vertex.y = Project(vertex.y, state.clip.top, state.clip.bottom, -2.0f, 1.0f);
    }
    static std::int32_t indices[6] = {0, 2, 1, 2, 0, 3}; // 009019E8
    bindings.submit(bindings.context, state.draw, state.bounds, state.quad.data(), 4, indices, 2);
}

void DrawGuiRectangleBorder(GuiQuadPrimitiveState state, const GuiTextDrawingBindings& bindings,
    float left, float top, float right, float bottom, float thickness) {
    if (EqualOrUnordered(thickness, 0.0f)) {
        return;
    }
    const auto innerTop = AddCoordinate(top, thickness);
    DrawGuiRectangle(state, bindings, left, top, right, innerTop);
    const auto innerBottom = SubtractCoordinate(bottom, thickness);
    DrawGuiRectangle(state, bindings, left, innerBottom, right, bottom);
    DrawGuiRectangle(state, bindings, left, innerTop, AddCoordinate(left, thickness), innerBottom);
    DrawGuiRectangle(state, bindings, SubtractCoordinate(right, thickness), innerTop, right, innerBottom);
}

void DrawGuiPanel(GuiQuadPrimitiveState state, const GuiTextDrawingBindings& bindings,
    const std::uint32_t& fillColor, const std::uint32_t& borderColor,
    float left, float top, float right, float bottom, float thickness) {
    const auto innerLeft = Add(Load(left), Load(thickness));
    const auto innerRight = Subtract(Load(right), Load(thickness));
    if (LessOrUnordered(innerLeft, innerRight)) {
        SetGuiDrawColor(state.draw, fillColor);
        DrawGuiRectangle(state, bindings, Store(innerLeft), AddCoordinate(top, thickness),
            Store(innerRight), SubtractCoordinate(bottom, thickness));
    }
    if (Greater(Load(thickness), Load(0.0f))) {
        SetGuiDrawColor(state.draw, borderColor);
        DrawGuiRectangleBorder(state, bindings, left, top, right, bottom, thickness);
    }
}

} // namespace lrc::gui
