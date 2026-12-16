#include "GuiGlyphDrawing.h"
#include "GuiTextArithmetic.h"
#include <cstring>
#include <limits>

namespace lrc::gui {
namespace {
using namespace text_arithmetic;

std::int32_t AddWithWrap(std::int32_t left, std::int32_t right) {
    const auto bits = static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right);
    std::int32_t result;
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}

void AppendGlyphRecords(foundation::RawStorage& storage,
    foundation::ContainerAllocator& allocator, const void* records,
    std::int32_t count, std::uint32_t stride, std::int32_t growth) {
    if (storage.count + count > storage.capacity) {
        const auto capacity = ((storage.count + count + growth - 1) / growth) * growth;
        auto* replacement = static_cast<unsigned char*>(allocator.reallocate(
            allocator.context, storage.data, static_cast<std::uint32_t>(capacity) * stride));
        const auto bytes = allocator.getSize(allocator.context, replacement);
        if (!replacement) {
            // The inline native fast path retries through the ordinary Tab
            // insertion helper. It ignores that helper's failure result.
            foundation::InsertRecords(storage, allocator, storage.count, count,
                stride, records, growth);
            return;
        }
        storage.capacity = static_cast<std::int32_t>(bytes / stride);
        storage.data = replacement;
    }
    std::memcpy(storage.data + static_cast<std::uint32_t>(storage.count) * stride,
        records, static_cast<std::uint32_t>(count) * stride);
    storage.count += count;
}

bool DegenerateClip(const GuiTextDrawingState& state) {
    return EqualOrUnordered(state.clip.right, state.reference.x) &&
        EqualOrUnordered(state.clip.bottom, state.reference.y) &&
        EqualOrUnordered(state.clip.right, state.clip.left) &&
        EqualOrUnordered(state.clip.top, state.clip.bottom);
}
}

void DrawGuiGlyph(GuiGlyphDrawingState state, const GuiGlyphDrawingBindings& bindings,
    std::uint32_t character, std::uint32_t buffered) {
    using namespace text_arithmetic;
    auto& text = state.text;
    auto& font = *text.fonts.selected;
    const auto* glyphs = reinterpret_cast<const fonts::Glyph*>(font.font.glyphs.data);
    const auto& glyph = glyphs[character & 0xff];
    const auto advance = AddWithWrap(glyph.advance, text.fonts.characterSpacing);
    if (glyph.atlas >= font.textureIndices.count) {
        text.cursor.x = Store(AddMemory(FromInteger(advance), text.cursor.x));
        return;
    }

    const auto left = Store(Add(FromInteger(glyph.x0), Load(text.cursor.x)));
    const auto top = Store(Add(FromInteger(glyph.y0), Load(text.cursor.y)));
    const auto extendedRight = Add(FromInteger(glyph.x1), Load(text.cursor.x));
    const auto right = Store(extendedRight);
    const auto bottom = Store(Add(FromInteger(glyph.y1), Load(text.cursor.y)));
    text.cursor.x = Store(AddMemory(FromInteger(advance), text.cursor.x));

    // The first comparison retains the unspilled right coordinate. The other
    // three comparisons consume the explicit float temporaries in the body.
    if (LessOrUnordered(extendedRight, Load(text.clip.left)) ||
        LessOrUnordered(Load(bottom), Load(text.clip.top)) ||
        Greater(Load(left), Load(text.clip.right)) ||
        Greater(Load(top), Load(text.clip.bottom))) {
        return;
    }

    const auto* textureIndices = reinterpret_cast<const std::int32_t*>(font.textureIndices.data);
    auto* const* textures = reinterpret_cast<dagor_native::dx9::TextureResourceRecord* const*>(font.font.textures.data);
    bindings.selectTexture(bindings.context, textureIndices[glyph.atlas], textures[glyph.atlas]);

    // The glyph's UV fields and current color are read after texture selection;
    // that callback may change them. Position temporaries were captured before.
    const auto color = text.draw.color;
    state.quad[0] = {left, top, color, glyph.u0, glyph.v0};
    state.quad[1] = {left, bottom, color, glyph.u0, glyph.v1};
    state.quad[2] = {right, bottom, color, glyph.u1, glyph.v1};
    state.quad[3] = {right, top, color, glyph.u1, glyph.v0};

    static std::int32_t indices[] = {0, 2, 1, 2, 0, 3}; // 009019E8
    if ((buffered & 0xff) != 0) {
        const auto firstVertex = text.vertices.count;
        AppendGlyphRecords(text.vertices, *state.vertexAllocator, state.quad, 4,
            sizeof(GuiTextVertex), 8);
        for (const auto relative : indices) {
            const auto index = AddWithWrap(firstVertex, relative);
            AppendGlyphRecords(text.indices, *state.indexAllocator, &index, 1,
                sizeof(index), 48);
        }
        return;
    }

    if (DegenerateClip(text)) {
        return;
    }
    text.boundsFlags |= 1;
    const auto maximum = std::numeric_limits<float>::max();
    text.bounds = {maximum, maximum, -maximum, -maximum};
    for (auto& vertex : state.quad) {
        text.bounds.left = Minimum(text.bounds.left, vertex.x);
        text.bounds.right = Maximum(text.bounds.right, vertex.x);
        text.bounds.top = Minimum(text.bounds.top, vertex.y);
        text.bounds.bottom = Maximum(text.bounds.bottom, vertex.y);
        vertex.x = Project(vertex.x, text.clip.left, text.clip.right, 2.0f, -1.0f);
        vertex.y = Project(vertex.y, text.clip.top, text.clip.bottom, -2.0f, 1.0f);
    }
    bindings.submit(bindings.context, text.draw, text.bounds, state.quad, 4, indices, 2);
    // Immediate drawing leaves any pre-existing buffered vertex/index counts.
}

} // namespace lrc::gui
