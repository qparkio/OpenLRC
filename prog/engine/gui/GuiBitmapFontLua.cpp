#include "GuiBitmapFontLua.h"
#include "GuiDistanceLua.h"
#include "StdGuiPictureVisualLua.h"
#include "../ScriptSys/ScriptRuntime.h"
#include "LrcLog.h"
#include <cstring>
#include <memory>
#include <stdexcept>
#include <vector>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
// 009B8A20/009B8A24: process-wide, never freed.
std::vector<std::unique_ptr<GuiBitmapFont>>& Registry() {
    static std::vector<std::unique_ptr<GuiBitmapFont>> fonts;
    return fonts;
}
constexpr const char* kClass = "GuiBitmapFont";
void PushFont(lua_State* s, GuiBitmapFont* font) {
    if (!font) { lua_pushnil(s); return; }
    *static_cast<GuiBitmapFont**>(lua_newuserdata(s, sizeof(GuiBitmapFont*))) = font;
    luaL_getmetatable(s, kClass);
    lua_setmetatable(s, -2);
}
GuiBitmapFont& Self(lua_State* s) {
    auto* font = readGuiBitmapFontLua(s, 1);
    if (!font) { luaL_error(s, "null GuiBitmapFont"); throw std::logic_error("Lua error returned"); }
    return *font;
}
// A font expression keeps only the numeric terms of the script's GuiDistance (the +20 resource word is not shared).
void CopyDistance(WidgetGeometryExpression& to, const WidgetGeometryExpression* from) {
    if (!from) { to = WidgetGeometryExpression{}; to.opaque00 = 0x009e7ac0; return; }
    to.opaque00 = 0x009e7ac0;
    to.constant = from->constant;
    to.metric2 = from->metric2; to.metric3 = from->metric3;
    to.metric0Percent = from->metric0Percent; to.metric1Percent = from->metric1Percent;
    to.parentWidthPercent = from->parentWidthPercent; to.parentHeightPercent = from->parentHeightPercent;
}
int CreateFont(lua_State* s) { // gui.createBitmapFont(name)
    PushFont(s, createGuiBitmapFont(luaL_checkstring(s, 1)));
    return 1;
}
int GetFont(lua_State* s) { // gui.getBitmapFont(name): nil when absent
    PushFont(s, findGuiBitmapFont(luaL_checkstring(s, 1)));
    return 1;
}
int SetCharTex(lua_State* s) { // 0088A58C
    auto& font = Self(s);
    const char* ch = luaL_checkstring(s, 2);
    const char* tex = luaL_checkstring(s, 3);
    if (!*ch) return luaL_error(s, "no character for BitmapFont(%s)", font.name.c_str());
    if (ch[1]) return luaL_error(s, "illegal character '%s' for BitmapFont(%s)", ch, font.name.c_str());
    auto& record = font.chars[static_cast<unsigned char>(*ch)];
    record.picture = tex;
    record.resource = GuiPictureResource{}; // id -1: resolved lazily on first draw/measure
    return 0;
}
int GetName(lua_State* s) { lua_pushstring(s, Self(s).name.c_str()); return 1; } // 0088A8D8
int SetDefSize(lua_State* s) { // 0088A904(GuiDistance width, GuiDistance height)
    auto& font = Self(s);
    CopyDistance(font.defWidth, readGuiDistanceLua(s, 2));
    CopyDistance(font.defHeight, readGuiDistanceLua(s, 3));
    return 0;
}
int GetDefWidth(lua_State* s) { lua_pushnumber(s, Self(s).defWidth.constant); return 1; }   // 0088B848
int GetDefHeight(lua_State* s) { lua_pushnumber(s, Self(s).defHeight.constant); return 1; } // 0088B864
int SetSpacing(lua_State* s) { CopyDistance(Self(s).spacing, readGuiDistanceLua(s, 2)); return 0; } // 0088B880
int GetSpacing(lua_State* s) { // 0088BF9C allocates a 0x28 GuiDistance copy and returns it as an object (scripts index .pixels)
    const auto spacing = Self(s).spacing;
    lua_getglobal(s, "GuiDistance");
    lua_call(s, 0, 1); // GuiDistance(): the class constructor owns allocation/deletion of the copy
    CopyDistance(*readGuiDistanceLua(s, -1), &spacing);
    return 1;
}
}
const GuiPictureResource* GuiBitmapFont::resolve(unsigned char ch, GuiPictureResources& resources) {
    auto& record = chars[ch];
    if (record.resource.id == -1) {
        if (record.picture.empty()) return nullptr;
        record.resource = resources.acquire(record.picture.c_str());
    }
    return record.resource.id == -1 ? nullptr : &record.resource;
}
GuiBitmapFont* findGuiBitmapFont(const char* name) {
    for (auto& font : Registry()) if (std::strcmp(font->name.c_str(), name) == 0) return font.get();
    return nullptr;
}
GuiBitmapFont* createGuiBitmapFont(const char* name) {
    Registry().push_back(std::make_unique<GuiBitmapFont>(name));
    auto* font = Registry().back().get();
    CopyDistance(font->defWidth, nullptr); CopyDistance(font->defHeight, nullptr); CopyDistance(font->spacing, nullptr);
    return font;
}
GuiBitmapFont* readGuiBitmapFontLua(lua_State* s, int index) {
    if (lua_isnil(s, index)) return nullptr;
    void* storage = luaL_checkudata(s, index, kClass);
    if (!storage) luaL_typerror(s, index, kClass);
    return *static_cast<GuiBitmapFont**>(storage);
}
int registerGuiBitmapFontLuaBindings(lua_State* s) {
    LrcLog("[BITMAPFONT_REG] state=%p\n", static_cast<void*>(s)); // TEMP
    dagor::script::registerTableFunction(s, "gui", "createBitmapFont", CreateFont);
    dagor::script::registerTableFunction(s, "gui", "getBitmapFont", GetFont);
    lua_newtable(s); const int methods = lua_gettop(s);
    lua_pushvalue(s, methods); lua_setglobal(s, kClass);
    luaL_newmetatable(s, kClass); const int meta = lua_gettop(s);
    lua_pushliteral(s, "__name"); lua_pushstring(s, kClass); lua_settable(s, meta);
    lua_pushliteral(s, "__parent"); lua_pushstring(s, ""); lua_settable(s, meta);
    lua_pushliteral(s, "__index"); lua_pushvalue(s, methods); lua_settable(s, meta);
    struct Entry { const char* name; lua_CFunction function; };
    for (const Entry& e : {Entry{"setCharTex", SetCharTex}, Entry{"getName", GetName}, Entry{"setDefSize", SetDefSize},
                           Entry{"getDefWidth", GetDefWidth}, Entry{"getDefHeight", GetDefHeight},
                           Entry{"setSpacing", SetSpacing}, Entry{"getSpacing", GetSpacing}}) {
        lua_pushstring(s, e.name); lua_pushcfunction(s, e.function); lua_settable(s, methods);
    }
    lua_pop(s, 2);
    return 0;
}
}
