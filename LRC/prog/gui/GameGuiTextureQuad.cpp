#include "GameGuiTextureQuad.h"
#include "include/native_dx9_texture_objects.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameGuiTextureQuadServices* activeTextureQuads;
}
GameGuiTextureQuadServices::GameGuiTextureQuadServices(GameFoundationBridge& f,
    fonts::GuiFontState& fonts,fonts::GuiFontDrawState& draw,fonts::GuiFontGlyphContext& glyphs)
    :foundation(f),fonts(fonts),fontDraw(draw),glyphs(glyphs) {}
GameGuiTextureQuadServices::~GameGuiTextureQuadServices(){Deactivate();}
void GameGuiTextureQuadServices::Activate() {
    if(activeTextureQuads&&activeTextureQuads!=this)
        throw std::logic_error("Font texture-quad adapter already composed");
    activeTextureQuads=this;
}
void GameGuiTextureQuadServices::Deactivate() noexcept {
    if (activeTextureQuads == this) activeTextureQuads = nullptr;
}
GameGuiTextureQuadServices& GameGuiTextureQuadServices::Required() {
    if(!activeTextureQuads)throw std::logic_error("Font texture-quad adapter must be composed");
    return *activeTextureQuads;
}
void __fastcall DrawGameFontTextureQuad(dagor_native::dx9::Texture2DRecord* texture, void*,
    float left, float top, float right, float bottom, float baseU, float baseV,
    float axisXU, float axisXV, float axisYU, float axisYV) {
    auto& q = GameGuiTextureQuadServices::Required();
    fonts::DrawGuiFontTextureQuad(q.fonts, q.fontDraw, q.glyphs, texture, left, top, right, bottom,
        baseU, baseV, axisXU, axisXV, axisYU, axisYV);
}
}
