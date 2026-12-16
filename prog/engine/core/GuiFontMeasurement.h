#pragma once
#include "GuiFonts.h"
namespace lrc::fonts {
struct FontBounds {float left,top,right,bottom;};
void MeasureGuiGlyph(const GuiFontState&,std::uint32_t character,FontBounds&); // 006952CC
// Accumulate into the caller's existing bounds, then convert all four values
// to logical coordinates. These functions do not reset an existing box.
void AccumulateGuiTextBounds(const GuiFontState&,const char*,FontBounds&); // 00695380
void AccumulateGuiTextBounds(const GuiFontState&,const char*,std::int32_t maximumBytes,
    FontBounds&); // 006955D8
}
