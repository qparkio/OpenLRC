#pragma once
#include "core/GuiFontGlyphs.h"

namespace lrc::game {
class GameFoundationBridge;
// The quad694ca0 uses the SAME font, vertex-buffer, timing and driver cells
// as the recovered Engine font renderer. This adapter owns no duplicate state.
class GameGuiTextureQuadServices {
public:
    GameGuiTextureQuadServices(GameFoundationBridge&, fonts::GuiFontState&,
        fonts::GuiFontDrawState&, fonts::GuiFontGlyphContext&);
    ~GameGuiTextureQuadServices();
    void Activate();
    void Deactivate() noexcept;
    static GameGuiTextureQuadServices& Required();
    GameFoundationBridge& foundation;
    fonts::GuiFontState& fonts;
    fonts::GuiFontDrawState& fontDraw;
    fonts::GuiFontGlyphContext& glyphs;
};
//00694ca0: ECX=texture, EDX unread, ten raw float words, callee RET28.
void __fastcall DrawGameFontTextureQuad(dagor_native::dx9::Texture2DRecord*,void*,
    float left,float top,float right,float bottom,float baseU,float baseV,
    float axisXU,float axisXV,float axisYU,float axisYV);
}
