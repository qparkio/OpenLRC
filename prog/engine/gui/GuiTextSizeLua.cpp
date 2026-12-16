#include "GuiTextSizeLua.h"
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
char contextKey;
std::int32_t Truncate(double value) {
    std::uint16_t saved,truncated;
    std::int32_t result;
    __asm fnstcw saved
    truncated=static_cast<std::uint16_t>(saved|0x0c00);
    __asm fld value
    __asm fldcw truncated
    __asm fistp result
    __asm fldcw saved
    return result;
}
void RequireServices(GuiTextSizeLuaContext& context) {
    if(!context.comparison.compare || context.measurement.fonts.catalog.count<=0 ||
       !context.measurement.fonts.catalog.data)
        throw std::logic_error("gui.getTextSize requires a real GUI font catalog and name comparison");
}
}
void bindGuiTextSizeLuaContext(lua_State* state,GuiTextSizeLuaContext& context) {
    RequireServices(context);
    lua_pushlightuserdata(state,&contextKey);lua_pushlightuserdata(state,&context);
    lua_rawset(state,LUA_REGISTRYINDEX);
}
GuiTextSizeLuaContext& guiTextSizeLuaContext(lua_State* state) {
    lua_pushlightuserdata(state,&contextKey);lua_rawget(state,LUA_REGISTRYINDEX);
    auto* context=static_cast<GuiTextSizeLuaContext*>(lua_touserdata(state,-1));lua_pop(state,1);
    if(!context)throw std::logic_error("GuiTextSizeLuaContext is not bound");
    return *context;
}
int guiGetTextSizeLua(lua_State* state) {
    // Native uses toString/toNumber, not checkString/checkNumber. Numeric
    // strings and absent/non-numeric kern therefore retain Lua 5 conversion.
    const char* name=lua_tostring(state,1);
    const char* text=lua_tostring(state,2);
    const auto kern=Truncate(lua_tonumber(state,3));
    auto& context=guiTextSizeLuaContext(state);RequireServices(context);
    // Native passes null to CRT name comparison on this invalid boundary.
    // Reject unsafe input explicitly; do not claim native invalid-name parity.
    if(!name)return luaL_error(state,"gui.getTextSize font name must convert to a string");
    auto fonts=context.measurement.fonts;
    const auto index=FindGuiTextFont(fonts,context.comparison,name);
    const auto previousKern=GetGuiTextCharacterSpacing(fonts);
    // Native selects index zero when lookup misses. Check the selected real
    // storage before mutation; no empty/fabricated glyph fallback is supplied.
    const auto chosen=index<0 || index>=fonts.catalog.count ? 0:index;
    const auto& font=reinterpret_cast<const GuiTextFont*>(fonts.catalog.data)[chosen];
    if(text && *text && (!font.font.glyphs.data || font.font.glyphs.count<256))
        throw std::logic_error("gui.getTextSize requires the selected font's 256-byte glyph catalog");
    const auto previousIndex=SelectGuiTextFont(fonts,index,kern);
    const auto rectangle=MeasureGuiText(context.measurement,text,-1);
    // Native copies all four float endpoints before either Lua push and spills
    // each extended subtraction to double, never to float.
    lua_pushnumber(state,static_cast<double>(rectangle.right)-static_cast<double>(rectangle.left));
    lua_pushnumber(state,static_cast<double>(rectangle.bottom)-static_cast<double>(rectangle.top));
    SelectGuiTextFont(fonts,previousIndex,previousKern);
    return 2;
}
int registerGuiTextSizeLuaBindings(lua_State* state,GuiTextSizeLuaContext& context) {
    bindGuiTextSizeLuaContext(state,context);
    lua_getglobal(state,"gui");
    if(lua_isnil(state,-1)){lua_pop(state,1);lua_newtable(state);lua_pushvalue(state,-1);lua_setglobal(state,"gui");}
    if(!lua_istable(state,-1))return luaL_error(state,"gui.getTextSize requires a gui table");
    lua_pushliteral(state,"getTextSize");lua_pushcfunction(state,guiGetTextSizeLua);lua_rawset(state,-3);
    lua_pop(state,1);return 0;
}
}
