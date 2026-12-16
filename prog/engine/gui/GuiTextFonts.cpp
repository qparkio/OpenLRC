#include "GuiTextFonts.h"
#include <cstring>

namespace lrc::gui {
namespace {
GuiTextFont* CatalogFont(GuiTextFontState state, std::int32_t index) {
    if (index < 0 || index >= state.catalog.count)
        index = 0;
    auto* first = reinterpret_cast<GuiTextFont*>(state.catalog.data);
    return index == 0 ? first : first + index;
}
GuiTextFont& MetricsFont(GuiTextFontState state, std::int32_t index) {
    return index < 0 ? *state.selected : *CatalogFont(state, index);
}
std::int32_t SignedMetric(std::uint32_t value) {
    std::int32_t result;
    std::memcpy(&result, &value, sizeof(result));
    return result;
}
}

std::int32_t SelectGuiTextFont(GuiTextFontState state, std::int32_t index,
    std::int32_t characterSpacing) {
    const auto previous = state.selectedIndex;
    if (index < 0 || index >= state.catalog.count)
        index = 0;
    state.selectedIndex = index;
    state.selected = CatalogFont(state, index);
    state.characterSpacing = characterSpacing;
    return previous;
}

GuiTextPoint& GetGuiTextFontMetrics(GuiTextFontState state, GuiTextPoint& output,
    std::int32_t index) {
    const auto& font = MetricsFont(state, index).font;
    // Glyph 32 is the space character. 32 * sizeof(Glyph) + advance = 0398h.
    const auto* glyphs = reinterpret_cast<const fonts::Glyph*>(font.glyphs.data);
    const auto spaceAdvance = glyphs[32].advance;
    const auto height = SignedMetric(font.metrics[2]);
    output.x = static_cast<float>(spaceAdvance);
    output.y = static_cast<float>(height);
    return output;
}

double GetGuiTextFontMetric30(GuiTextFontState state, std::int32_t index) {
    // The original returns this signed integer in ST(0), without a float spill.
    return static_cast<double>(SignedMetric(MetricsFont(state, index).font.metrics[4]));
}

std::int32_t FindGuiTextFont(GuiTextFontState state,
    const GuiTextNameComparison& comparison, const char* name) {
    auto* entry = reinterpret_cast<GuiTextFont*>(state.catalog.data);
    for (std::int32_t index = 0; index < state.catalog.count; ++index) {
        // Like the native String accessor, count <= 0 or null data means "".
        const auto& stored = entry[index].name;
        const char* candidate = stored.data && stored.count > 0
            ? reinterpret_cast<const char*>(stored.data) : "";
        if (comparison.compare(comparison.context, candidate, name) == 0)
            return index;
        // CRT does not mutate the catalog in the real process. Preserve the
        // observed reload for adapters which replace that external boundary.
        entry = reinterpret_cast<GuiTextFont*>(state.catalog.data);
    }
    return -1;
}

void SetGuiTextCursor(GuiTextPoint& cursor, const GuiTextPoint& position) {
    // Sequential integer copies preserve NaN payloads and native alias order.
    std::memcpy(&cursor.x, &position.x, sizeof(float));
    std::memcpy(&cursor.y, &position.y, sizeof(float));
}

std::int32_t GetGuiTextCharacterSpacing(GuiTextFontState state) {
    return state.characterSpacing;
}
}
