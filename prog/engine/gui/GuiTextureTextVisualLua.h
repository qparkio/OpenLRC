#pragma once
#include "GuiVisualLua.h"
#include "GuiBitmapFontLua.h"
#include "GuiPictureResource.h"
#include <string>
#include <vector>
namespace lrc::gui {
// Native GuiTextureTextVisual (vtable 00A20D0C, ctor 0088C770, size 0x148, registrar 008747F4): renders a string with a
// GuiBitmapFont, one textured quad per character. Glyph quads are laid out in update() and drawn in reverse order in draw().
class GuiTextureTextVisual final : public GuiVisual {
public:
    GuiTextureTextVisual(GuiVisualLuaContext&, GuiPictureResources&, GuiPictureDrawing&);
    ~GuiTextureTextVisual() noexcept(false) override;
    const char* ClassName() const override;
    dagor::script::PropertyAccess& properties() override;
    void update(const WidgetGeometryMetrics*, const WidgetGeometryRectangle*) override; // 0088C400
    void draw(void*) override;                                                          // 0088C178
    void setFontName(const char*); // 0088CCBC: exact name, else the font named "default", else none
    const std::string& fontName() const noexcept { return fontName_; }
    std::string text;
    std::uint32_t textColor = 0xffffffffu;
    WidgetGeometryExpression spacing{};
    float alignX = 0, alignY = 0;
private:
    struct Glyph { GuiPicturePoint position[4]; unsigned char ch; };
    GuiPictureResources& resources_;
    GuiPictureDrawing& drawing_;
    GuiBitmapFont* font_ = nullptr;
    std::string fontName_;
    std::vector<Glyph> glyphs_;
    float textWidth_ = 0, textHeight_ = 0;
    dagor::script::PropertyCache textProperties_;
};
int registerGuiTextureTextVisualLuaBindings(lua_State*); // 008747F4
}
