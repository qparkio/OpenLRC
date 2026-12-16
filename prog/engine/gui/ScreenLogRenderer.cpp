#include "ScreenLogRenderer.h"
#include <cmath>
#include <limits>

namespace lrc::gui {
namespace {
std::int32_t TruncateCoordinate(double value) {
    // The masked x87 FISTP invalid result is the signed integer minimum.
    if (!(value >= -2147483648.0 && value < 2147483648.0)) return INT32_MIN;
    return static_cast<std::int32_t>(value);
}

std::uint8_t OpacityByte(float opacity) {
    // Native threshold is 0.75, not 1.0: retain its discontinuity.
    const double value = double(opacity > 0.75f ? 1.0f : opacity) * 255.0;
    if (!(value >= -9223372036854775808.0 && value < 9223372036854775808.0)) return 0;
    return static_cast<std::uint8_t>(static_cast<std::int64_t>(value));
}

std::int32_t NextCoordinate(std::int32_t value) {
    return static_cast<std::int32_t>(std::uint32_t(value) + 1u);
}

const char* Text(const ScreenLogEntry& entry) {
    return entry.text.data && entry.text.count > 0 ? reinterpret_cast<const char*>(entry.text.data) : "";
}
}

void RenderScreenLog(ScreenLogState state, const ScreenLogDrawBindings& draw) {
    if (state.entries.count == 0) return;
    const bool beginHere = static_cast<std::uint8_t>(draw.isDrawing(draw.context)) == 0;
    if (beginHere) draw.beginDrawing(draw.context, 0, 0);
    draw.selectFont(draw.context, state.font, 0);
    const auto metrics = draw.fontMetrics(draw.context, -1);
    const float lineHeight = static_cast<float>(double(metrics.y) * 1.5);
    for (std::int32_t line = 0; line < state.entries.count; ++line) {
        // Entries can move between lines; a line retains its captured entry
        // across both draw calls, exactly as the original EBP register does.
        const auto& entry = reinterpret_cast<const ScreenLogEntry*>(state.entries.data)[line];
        if (entry.text.count <= 1) continue;
        const auto x = TruncateCoordinate(state.originX);
        const auto y = TruncateCoordinate(double(line) * double(lineHeight) + double(state.originY));
        const auto color = entry.color;
        const auto alpha = std::uint32_t(OpacityByte(entry.opacity)) << 24;
        draw.setCursor(draw.context, {float(NextCoordinate(x)), float(NextCoordinate(y))});
        draw.setColor(draw.context, alpha);
        draw.drawText(draw.context, Text(entry), -1);
        draw.setCursor(draw.context, {float(x), float(y)});
        draw.setColor(draw.context, (color & 0x00ffffffu) | alpha);
        draw.drawText(draw.context, Text(entry), -1);
    }
    if (beginHere) draw.endDrawing(draw.context);
}

void SelectScreenLogFont(ScreenLogState state, const ScreenLogDrawBindings& draw, const char* name) {
    const auto index = draw.findFont(draw.context, name);
    state.font = index < 0 ? 0 : index;
}
}
