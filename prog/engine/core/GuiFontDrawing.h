#pragma once
#include "GuiFonts.h"
namespace lrc::fonts {
struct GuiFontDrawState {
    dagor_native::dx9::TextureResourceRecord* texture; // 009A1434
    std::uint8_t blendingDisabled; // 009A1438, preserve raw byte
    std::uint32_t color,vertexColor; // 009A145C/60
};
struct GuiFontDrawContext {
    dagor_native::dx9::InitializingDriver*& driver; // same current driver as font resources
    std::uint8_t& swapColorBytes; // shared VideoModuleGlobals::capabilityFlags2Bit3, 009B5610
};
void PrepareGuiFontDrawing(GuiFontState&,GuiFontDrawState&,GuiFontDrawContext&); // 006935C8
void SetGuiFontColor(GuiFontDrawState&,GuiFontDrawContext&,std::uint32_t); // 00693810
void BindGuiFontTexture(GuiFontDrawState&,GuiFontDrawContext&,
    dagor_native::dx9::TextureResourceRecord*); // 00695238
}
