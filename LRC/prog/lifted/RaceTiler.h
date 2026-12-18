#pragma once
#include "RacePropertyDispatch.h"
#include "RaceWidgetLayout.h"
#include "gui/GuiTextDrawing.h"
#include <cstdio>

namespace {
void deleteVisualChildren(Layout* visual) {
    for (int i = 0; i < visual->children.count; ++i) {
        auto** slots = reinterpret_cast<void**>(visual->children.data);
        if (auto* child = slots[i]) {
            slots[i] = nullptr;
            guiMethod<void (__thiscall*)(void*, unsigned)>(child, 0)(child, 1);
        }
    }
}
void releaseVisual(Layout* visual) {
    visual->properties.virtualTable = reinterpret_cast<Word>(lrcVt_009e7ac4);
    detachVisual(visual);
    deleteVisualChildren(visual);
    auto* properties = readMember<void*>(visual, 0xd4);
    visual->opaqueD4 = 0;
    if (properties) releaseObject(properties);
    const auto children = readMember<ScoreNativeTable<void*>>(visual, 0xc4);
    if (children.entries) children.allocator->methods->release(children.allocator, children.entries);
    if (visual->properties.nameId != -1)
        lrcGlobalNameRelease(guiObjectNames(), nullptr, visual->properties.nameId);
    auto& g = visual->properties.geometry;
    for (auto* term : {&g.height, &g.width, &g.y, &g.x}) {
        auto* cached = readMember<void*>(term, 0x20);
        writeMember(term, 0x20, Word{0});
        if (cached) releaseObject(cached);
    }
}
void __fastcall destroyVisual(Layout* visual, void*, unsigned flags) {
    releaseVisual(visual);
    if (flags & 1) lrc_score_host::releaseAnyMemory(visual);
}

struct RaceTiler {
    Layout layout;
    ScoreNativeTable<char> picture;
    int texture, material;
    lrc::gui::GuiTextPoint uv[4];
    float tileWidth, tileHeight;
    Word field124;
    Word color;
    Byte dirty, reserved[3];
    ScoreNativeTable<lrc::gui::GuiTextVertex> vertices;
    ScoreNativeTable<int> indices;
    Byte state, luaOwned, tail[6];
};
static_assert(offsetof(RaceTiler, picture) == 0xe4);
static_assert(offsetof(RaceTiler, dirty) == 0x12c);
static_assert(offsetof(RaceTiler, luaOwned) == 0x151);
static_assert(sizeof(RaceTiler) == 0x158);
void __fastcall destroyTiler(RaceTiler* self, void*, unsigned flags) {
    self->indices.release();
    self->vertices.release();
    self->picture.release();
    destroyVisual(&self->layout, nullptr, flags);
}
void __fastcall updateTiler(RaceTiler* self, void*, const Metrics* metrics, const Rectangle* parent) {
    updateVisual(&self->layout, nullptr, metrics, parent);
    self->dirty = 1;
}
void initializeTiler(RaceTiler& visual, NativeScoreAllocator* allocator, NativeScoreAllocator* strings) {
    constructVisual(&visual.layout);
    visual.layout.properties.virtualTable = reinterpret_cast<Word>(lrcVt_00a1f09c);
    visual.picture.initialize(strings);
    visual.vertices.initialize(allocator);
    visual.indices.initialize(allocator);
    auto* data = static_cast<char*>(strings->methods->reallocate(strings, nullptr, 1));
    const auto capacity = strings->methods->blockSize(strings, data);
    if (data) {
        data[0] = 0;
        visual.picture.entries = data;
        visual.picture.count = 1;
        visual.picture.capacity = capacity;
    }
    visual.texture = visual.material = -1;
    visual.color = 0xffffffffu;
    visual.state = visual.dirty = 0;
    for (auto& point : visual.uv) point = {};
    visual.tileWidth = visual.tileHeight = 0;
    visual.field124 = 0;
}
int newTiler(lua_State* state) {
    if (lua_gettop(state)) lua_remove(state, 1);
    auto* memory = raceEditor.get<NativeScoreAllocator*, 0x4428>();
    auto* strings = raceEditor.get<NativeScoreAllocator*, 0x4434>();
    if (!strings) strings = lrc::game::GameFoundationBridge::Required().RequiredStringAllocator();
    auto* self = static_cast<RaceTiler*>(memory->methods->allocate(memory, sizeof(RaceTiler)));
    if (!self) { lua_pushnil(state); return 1; }
    initializeTiler(*self, memory, strings);
    pushRaceObject<raceText_GuiTilerVisual, 0x151>(self, nullptr, state);
    self->luaOwned = 1;
    return 1;
}
RaceTiler** tilerStorage(lua_State* state) {
    auto** storage = static_cast<RaceTiler**>(
        luaL_checkudata(state, 1, raceText_GuiTilerVisual));
    if (!storage) luaL_typerror(state, 1, raceText_GuiTilerVisual);
    return storage;
}

RaceTiler* liveTiler(lua_State* state) {
    auto* self = *tilerStorage(state);
    if (!self) luaL_error(state, "deleted GuiTilerVisual");
    lua_remove(state, 1);
    return self;
}
int unlinkTiler(lua_State* state) {
    detachVisual(&liveTiler(state)->layout);
    return 0;
}
int frontTiler(lua_State* state) {
    reattachGuiChild<0xc0, 8>(liveTiler(state));
    return 0;
}
int addTilerChild(lua_State* state) {
    auto* self = liveTiler(state);
    if (lua_isnoneornil(state, 1)) return 0;
    auto* child = *tilerStorage(state);
    for (auto* p = &self->layout; p; p = p->parent)
        if (p == reinterpret_cast<Layout*>(child)) return luaL_error(state, "cyclic visual hierarchy");
    attachVisual(reinterpret_cast<Byte*>(self), nullptr, child);
    return 0;
}
int deleteTilerChildren(lua_State* state) {
    auto& visual = liveTiler(state)->layout;
    deleteVisualChildren(&visual);
    auto children = readMember<ScoreNativeTable<void*>>(&visual, 0xc4);
    children.release();
    writeMember(&visual, 0xc4, children);
    return 0;
}
int setTilerResolution(lua_State* state) {
    auto& visual = liveTiler(state)->layout;
    visual.scopedScale = 1;
    visual.drawingScale = {static_cast<float>(lua_tonumber(state, -2)),
                           static_cast<float>(lua_tonumber(state, -1))};
    return 0;
}
template<bool Show>
int setTilerVisibility(lua_State* state) {
    auto& flags = liveTiler(state)->layout.properties.flags;
    const bool enabled = lua_gettop(state) == 0 || lua_toboolean(state, 1);
    flags = enabled == Show ? flags & ~1u : flags | 1u;
    return 0;
}
template<bool Required>
int lookupTiler(lua_State* state) {
    auto* self = liveTiler(state);
    const bool text = lua_type(state, 1) == LUA_TSTRING;
    int id = text ? lrcGlobalNameAcquire(guiObjectNames(), nullptr, lua_tostring(state, 1))
                  : luaL_checkint(state, 1);
    auto* result = Required ? requireVisual(self, nullptr, &id) : findVisual(self, nullptr, &id);
    if (text && id != -1) lrcGlobalNameRelease(guiObjectNames(), nullptr, id);
    if (!result) lua_pushnil(state);
    else guiMethod<void (__thiscall*)(void*, lua_State*)>(result, 0x34)(result, state);
    return 1;
}

int deleteTiler(lua_State* state) {
    auto** storage = tilerStorage(state);
    auto* self = *storage;
    *storage = nullptr;
    lua_remove(state, 1);
    if (self) guiMethod<void (__thiscall*)(RaceTiler*, unsigned)>(self, 0)(self, 1);
    return 0;
}
int equalTilers(lua_State* state) {
    const auto* a = static_cast<RaceTiler**>(lua_touserdata(state, 1));
    const auto* b = static_cast<RaceTiler**>(lua_touserdata(state, 2));
    lua_pushboolean(state, a == b || (a && b && *a == *b));
    return 1;
}
int tilerString(lua_State* state) {
    auto* self = *tilerStorage(state);
    if (!self) {
        lua_pushliteral(state, "<GuiTilerVisual (NULL)>");
    } else {
        char address[16];
        std::snprintf(address, sizeof address, "%X", reinterpret_cast<Word>(self));
        const auto* name = guiNameForId(self->layout.properties.nameId);
        lua_pushfstring(state, "<GuiTilerVisual (%s) '%s'>", address, name ? name : "");
    }
    return 1;
}
RaceProperties* tilerProperties(lua_State* state) {
    auto* self = *tilerStorage(state);
    if (!self) luaL_error(state, "deleted GuiTilerVisual");
    lua_remove(state, 1);
    return guiMethod<RaceProperties* (__thiscall*)(RaceTiler*)>(self, 0x24)(self);
}
int readTiler(lua_State* state) {
    auto* properties = tilerProperties(state);
    if (properties && properties->methods->read(properties, state)) return 1;
    const auto* key = lua_tostring(state, 1);
    lua_getglobal(state, raceText_GuiTilerVisual);
    lua_pushvalue(state, 1);
    lua_gettable(state, -2);
    if (!lua_isnil(state, -1)) return 1;
    return luaL_error(state, "field or method '%s' in class 'GuiTilerVisual' does not exist!", key ? key : "");
}
int writeTiler(lua_State* state) {
    auto* properties = tilerProperties(state);
    if (properties && properties->methods->write(properties, state)) return 0;
    const auto* key = lua_tostring(state, 1);
    return luaL_error(state, "can't set '%s' in class 'GuiTilerVisual'!", key ? key : "");
}
} // namespace

// This class uses a borrowed Win32 layout, unlike the portable GuiVisual
// objects. Preserve the original explicit delete method and method lookup.
int RegisterRaceTiler(lua_State* state) {
    lua_newtable(state);
    const auto methods = lua_gettop(state);
    lua_pushvalue(state, methods);
    lua_setglobal(state, raceText_GuiTilerVisual);
    luaL_newmetatable(state, raceText_GuiTilerVisual);
    const auto meta = lua_gettop(state);
    // GuiVisual methods take a shared LuaHandle. This legacy class stores a
    // single Win32 object pointer and needs its own method implementations.
    const auto field = [state](int table, const char* name, lua_CFunction function) {
        lua_pushstring(state, name);
        lua_pushcfunction(state, function);
        lua_settable(state, table);
    };
    lua_pushliteral(state, "__metatable"); lua_pushvalue(state, methods); lua_settable(state, meta);
    lua_pushliteral(state, "__name"); lua_pushstring(state, raceText_GuiTilerVisual); lua_settable(state, meta);
    lua_pushliteral(state, "__parent"); lua_pushliteral(state, "GuiVisual"); lua_settable(state, meta);
    field(meta, "__eq", equalTilers);
    field(meta, "__index", readTiler);
    field(meta, "__newindex", writeTiler);
    field(meta, "__tostring", tilerString);
    field(methods, "new", newTiler);
    field(methods, "delete", deleteTiler);
    field(methods, "unlink", unlinkTiler);
    field(methods, "moveToFront", frontTiler);
    field(methods, "addChild", addTilerChild);
    field(methods, "deleteChildren", deleteTilerChildren);
    field(methods, "overrideRes", setTilerResolution);
    field(methods, "show", setTilerVisibility<true>);
    field(methods, "hide", setTilerVisibility<false>);
    field(methods, "findVisual", lookupTiler<false>);
    field(methods, "getVisual", lookupTiler<true>);
    lua_newtable(state);
    field(lua_gettop(state), "__call", newTiler);
    lua_setmetatable(state, methods);
    lua_pop(state, 2);
    return 0;
}
