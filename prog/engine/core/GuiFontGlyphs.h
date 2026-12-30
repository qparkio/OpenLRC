#pragma once
#include "GuiFontDrawing.h"

namespace lrc::fonts {
// Native 32-byte timing records. Their initialization belongs to 00696058,
// outside this group; callers retain the raw reset/stopped bytes.
struct GuiFontCycleCounter {
    std::uint64_t start,end,accumulated;
    std::int32_t divisor;
    std::uint8_t reset,stopped;
    std::uint16_t reserved;
};
static_assert(sizeof(GuiFontCycleCounter)==32);
struct GuiFontTimestampSource {
    void* context;
    std::uint64_t (*read)(void*);
};
// Platform adapter for the original inline RDTSC instructions, not a separate
// recovered engine entry. Tests can supply a deterministic timestamp source.
std::uint64_t ReadGuiFontTimestamp(void*);
struct GuiFontGlyphContext {
    GuiFontDrawContext& drawing;
    GuiFontDiagnostics diagnostics;
    std::uint8_t& profilingStopped; // 009A138D, controls starting each interval
    GuiFontCycleCounter& drawCounter; // 009A13B0
    GuiFontCycleCounter& lockCounter; // 009A13D0
    GuiFontCycleCounter& unlockCounter; // 009A13F0
    GuiFontTimestampSource clock;
};
struct GuiFontVertex {
    float x,y,z,reciprocalW;
    std::uint32_t color;
    float u,v;
};
static_assert(sizeof(GuiFontVertex)==28);
class GuiFontGlyphUnsafeInput final : public std::runtime_error {
public: using std::runtime_error::runtime_error;
};

void UnlockGuiFontVertices(GuiFontState&,GuiFontGlyphContext&); // 00693D2C
void DrawGuiFontTextureQuad(GuiFontState& s, GuiFontDrawState& draw, GuiFontGlyphContext& c,
    dagor_native::dx9::TextureResourceRecord* texture, float left, float top, float right, float bottom,
    float baseU, float baseV, float axisXU, float axisXV, float axisYU, float axisYV); // 00694ca0
void DrawGuiGlyph(GuiFontState&,GuiFontDrawState&,GuiFontGlyphContext&,
    std::uint32_t character); // 00695838, low unsigned byte
void DrawGuiText(GuiFontState&,GuiFontDrawState&,GuiFontGlyphContext&,
    const char* text); // 006957F4
void DrawGuiText(GuiFontState&,GuiFontDrawState&,GuiFontGlyphContext&,
    const char* text,std::int32_t count); // 00695D84

// Native callbacks may return from the diagnostic handler. Rendering then
// continues without a retry. A null lock destination or zero timing divisor
// is an explicit fault boundary instead of a successful no-op.
}
