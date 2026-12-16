#include "GuiTextMeasurement.h"
#include "GuiTextArithmetic.h"
#include "../core/RecoveredBinaryFont.h"
#include <cfloat>
#include <cstring>

namespace lrc::gui {
namespace {
std::int32_t SignedBits(std::uint32_t bits) {
    std::int32_t value;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}
}
GuiTextRectangle& MeasureGuiText(GuiTextMeasurementState state, const char* text,
    std::int32_t length) {
    namespace a = text_arithmetic;
    state.outputFlags |= 1;
    state.output = {FLT_MAX, FLT_MAX, -FLT_MAX, -FLT_MAX};
    float pen = state.reference.x;
    if (!text) return state.output;
    for (;;) {
        const auto byte = static_cast<unsigned char>(*text);
        if (!byte || !length) break;
        if (length > 0) --length;
        ++text;
        const auto* glyphs = reinterpret_cast<const fonts::Glyph*>(state.fonts.selected->font.glyphs.data);
        const std::int32_t advance = glyphs[byte].advance;
        const auto height = state.fonts.selected->font.metrics[2];
        state.scratchFlags |= 1;
        state.scratch = {0.0f, a::Store(a::FromInteger(SignedBits(0u - height))),
            a::Store(a::FromInteger(advance)), 0.0f};
        const auto left = a::AddMemory(a::Load(state.scratch.left), pen);
        const auto right = a::AddMemory(a::Load(state.scratch.right), pen);
        const float top = a::Store(a::AddMemory(a::Load(state.scratch.top), state.reference.y));
        const float bottom = a::Store(a::AddMemory(a::Load(state.scratch.bottom), state.reference.y));
        if (!a::Greater(left, right) && !a::Greater(a::Load(top), a::Load(bottom))) {
            const auto oldLeft = a::Load(state.output.left);
            const auto oldRight = a::Load(state.output.right);
            state.output.left = a::Store(a::Greater(oldLeft, left) ? left : oldLeft);
            state.output.right = a::Store(a::LessOrUnordered(oldRight, right) ? right : oldRight);
            state.output.top = a::Minimum(state.output.top, top);
            state.output.bottom = a::Maximum(state.output.bottom, bottom);
        }
        const auto step = SignedBits(static_cast<std::uint32_t>(advance)
            + static_cast<std::uint32_t>(state.fonts.characterSpacing));
        pen = a::Store(a::AddMemory(a::FromInteger(step), pen));
    }
    return state.output;
}
GuiTextFontNameCache::~GuiTextFontNameCache() {
    if (storage_.data) allocator_->release(allocator_->context, storage_.data);
}
const foundation::RawStorage& GuiTextFontNameCache::Empty(foundation::ContainerAllocator& current) {
    if (!initialized_) {
        initialized_ = true;
        allocator_ = &current;
        foundation::AssignStringStorage(storage_, current, "");
    }
    return storage_;
}
const foundation::RawStorage& GetGuiTextFontName(GuiTextFontState state,
    GuiTextFontNameCache& cache, foundation::ContainerAllocator& current, std::int32_t index) {
    if (index >= 0 && index < state.catalog.count)
        return reinterpret_cast<const GuiTextFont*>(state.catalog.data)[index].name;
    return cache.Empty(current);
}
const char* GuiTextFontNameCStr(const foundation::RawStorage& name) noexcept {
    return name.data && name.count > 0 ? reinterpret_cast<const char*>(name.data) : "";
}
}
