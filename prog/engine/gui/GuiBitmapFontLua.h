#pragma once
#include "GuiPictureResource.h"
#include "WidgetGeometry.h"
#include <array>
#include <string>
struct lua_State;
namespace lrc::gui {
// Native GuiBitmapFont (size 0x3890, registrar 0088D2C0): default glyph size and spacing as GuiDistance-style
// expressions, a name, and 256 character records (picture name + lazily resolved picture resource).
// The original keeps every font in one process-wide registry (count 009B8A20 / array 009B8A24) and never frees them.
struct GuiBitmapFontChar {
    std::string picture;       // record +0 String
    GuiPictureResource resource; // +0x10 id (-1 until resolved), +0x14 texture, +0x18.. uv[4]
};
class GuiBitmapFont {
public:
    explicit GuiBitmapFont(std::string fontName) : name(std::move(fontName)) {}
    std::string name;
    WidgetGeometryExpression defWidth{}, defHeight{}, spacing{}; // +4, +0x2C, +0x54
    std::array<GuiBitmapFontChar, 256> chars;
    // 0088A550: resolves the picture on first use; null when the character has no picture or the picture is unknown.
    const GuiPictureResource* resolve(unsigned char ch, GuiPictureResources&);
};
GuiBitmapFont* findGuiBitmapFont(const char* name);       // gui.getBitmapFont: first font with that exact name
GuiBitmapFont* createGuiBitmapFont(const char* name);     // gui.createBitmapFont
int registerGuiBitmapFontLuaBindings(lua_State*);         // 0088D2C0: gui.createBitmapFont/getBitmapFont + class GuiBitmapFont
GuiBitmapFont* readGuiBitmapFontLua(lua_State*, int);
}
