#include "GuiSliderRendererLua.h"
#include "GuiVisualLua.h"
#include "../recovery/foundation_global_names.h"
#include <cmath>
#include <limits>
#include <cstdio>
#include "../ScriptSys/LuaUserdata.h"
#include <cstring>
#include <stdexcept>
#include <utility>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
char contextKey;
// Native setter only overwrites the owning pointer: no delete of the old
// visual, no AddRef/Release, and no clone. Replacing an attachment deliberately
// does not invent reclamation of the displaced pointer.
void Assign(GuiVisual*& slot, GuiVisual* value) {
    // The observed setter does not clear the ownership byte either. Native
    // class registrars have no deleting __gc, so a temporary Lua handle can
    // vanish without destroying this owned pointer. Only toLua clears the byte.
    if (value && !value->alive()) throw std::logic_error("deleted GuiVisual attachment");
    slot = value;
}
void Destroy(GuiVisual*& slot) {
    auto* old = slot; slot = nullptr;
    if (old) delete old; // native deleting-destructor call, flags=1
}
GuiSliderRendererLuaContext& Context(lua_State* L) {
    lua_pushlightuserdata(L, &contextKey); lua_rawget(L, LUA_REGISTRYINDEX);
    auto* context = static_cast<GuiSliderRendererLuaContext*>(lua_touserdata(L, -1));
    lua_pop(L, 1);
    if (!context) throw std::logic_error("GuiSliderRendererLuaContext is not bound");
    return *context;
}
GuiRendererFactory** Storage(lua_State* L, int index) {
    if (lua_isnil(L, index)) return nullptr;
    const int top = lua_gettop(L);
    bool family = false;
    if (lua_type(L,index) == LUA_TUSERDATA && lua_getmetatable(L,index)) {
        for (int depth = 0; depth < 64; ++depth) {
            lua_pushliteral(L,"__name"); lua_rawget(L,-2);
            const char* name = lua_tostring(L,-1);
            if (!name) break;
            luaL_getmetatable(L,name);
            const bool registered = lua_rawequal(L,-1,-3) != 0;
            lua_pop(L,1);
            if (!registered) break;
            family = name && std::strcmp(name,"GuiRenderer") == 0;
            lua_pop(L,1);
            if (family) break;
            lua_pushliteral(L,"__parent"); lua_rawget(L,-2);
            const char* parent = lua_tostring(L,-1);
            if (!parent || !*parent) break;
            luaL_getmetatable(L,parent);
            if (!lua_istable(L,-1)) break;
            lua_remove(L,-2); lua_remove(L,-2);
        }
    }
    lua_settop(L,top);
    if (!family) luaL_typerror(L,index,"GuiRenderer");
    return static_cast<GuiRendererFactory**>(lua_touserdata(L,index));
}
GuiRendererFactory* Self(lua_State* L) {
    auto* value = readGuiRendererFactoryLua(L,1);
    if (!value) luaL_error(L,"deleted GuiRenderer");
    return value;
}
GuiRendererLuaObject* SliderSelf(lua_State* L) {
    auto* value = readGuiRendererLua(L,1);
    if (!value || !value->IsSlider()) luaL_error(L,"StdGuiSliderRenderer receiver required");
    return value;
}
int GC(lua_State* L) {
    auto** storage = Storage(L,1);
    if (storage && *storage) { auto* old = *storage; *storage = nullptr; old->Release(); }
    return 0;
}
int Delete(lua_State* L) {
    // Native 0081D6BC clears this wrapper and calls +04 (00453994, ret).
    // Drop the semantic wrapper reference; registry/attachments keep their refs.
    return GC(L);
}
int Equal(lua_State* L) {
    auto** a = Storage(L,1);
    auto** b = Storage(L,2);
    lua_pushboolean(L, a == b || (a && b && *a == *b)); return 1;
}
template<bool slider> int ToString(lua_State* L) {
    auto** storage = Storage(L,1);
    const char* name = slider ? "StdGuiSliderRenderer" : "GuiRenderer";
    char text[96];
    if (storage && *storage)
        std::snprintf(text, sizeof(text), "<%s (%X)>", name,
            static_cast<unsigned>(reinterpret_cast<std::uintptr_t>(*storage)));
    else std::snprintf(text, sizeof(text), "<%s (NULL)>", name);
    lua_pushstring(L, text); return 1;
}
int NewBase(lua_State* L) {
    lua_remove(L, 1); // native constructor ignores remaining arguments
    pushGuiRendererLua(L, new GuiRendererLuaObject(Context(L).objects, false)); return 1;
}
int NewSlider(lua_State* L) {
    lua_remove(L, 1);
    pushGuiRendererLua(L, new GuiRendererLuaObject(Context(L).objects, true)); return 1;
}
template<int slot> int GetVisual(lua_State* L) {
    auto* object = Self(L);
    GuiVisual* visual;
    if constexpr (slot == 2) visual = SliderSelf(L)->KnobVisual();
    else visual = slot == 0 ? object->BackVisual() : object->FrontVisual();
    if (!visual) lua_pushnil(L); else Context(L).visuals.push(L, visual);
    return 1;
}
template<int slot> int SetVisual(lua_State* L) {
    auto* object = Self(L);
    auto* visual = lua_isnil(L, 2) ? nullptr : Context(L).visuals.read(L, 2);
    if constexpr (slot == 0) object->SetBackVisual(visual);
    if constexpr (slot == 1) object->SetFrontVisual(visual);
    if constexpr (slot == 2) SliderSelf(L)->SetKnobVisual(visual);
    return 0;
}
int Index(lua_State* L) {
    auto* object = Self(L);
    const char* key = lua_tostring(L, 2);
    if (key && std::strcmp(key, "__properties") == 0) {
        // Both native renderer vtables use 0048FDA8: no descriptor.
        lua_pushnil(L); return 1;
    }
    lua_getglobal(L, object->ClassName()); lua_pushvalue(L, 2); lua_gettable(L, -2);
    if (!lua_isnil(L, -1)) return 1;
    return luaL_error(L, "field or method '%s' in class '%s' does not exist!", key ? key : "", object->ClassName());
}
int NewIndex(lua_State* L) {
    auto* object = Self(L); const char* key = lua_tostring(L, 2);
    return luaL_error(L, "can't set '%s' in class '%s'!", key ? key : "", object->ClassName());
}
void Field(lua_State* L, int table, const char* key, lua_CFunction callback) {
    lua_pushstring(L, key); lua_pushcfunction(L, callback); lua_settable(L, table);
}
int Register(lua_State* L, bool slider) {
    (void)Context(L);
    const char* name = slider ? "StdGuiSliderRenderer" : "GuiRenderer";
    lua_newtable(L); const int methods = lua_gettop(L);
    lua_pushvalue(L, methods); lua_setglobal(L, name);
    if (slider) {
        lua_getglobal(L, "GuiRenderer");
        lua_pushnil(L);
        while (lua_next(L, -2)) {
            lua_pushvalue(L, -2); lua_pushvalue(L, -2); lua_settable(L, methods); lua_pop(L, 1);
        }
        lua_pop(L, 1);
    }
    luaL_newmetatable(L, name); const int meta = lua_gettop(L);
    lua_pushliteral(L, "__metatable"); lua_pushvalue(L, methods); lua_settable(L, meta);
    Field(L, meta, "__eq", Equal); Field(L, meta, "__index", Index);
    Field(L, meta, "__newindex", NewIndex);
    Field(L, meta, "__tostring", slider ? ToString<true> : ToString<false>);
    Field(L, meta, "__gc", GC);
    lua_pushliteral(L, "__name"); lua_pushstring(L, name); lua_settable(L, meta);
    lua_pushliteral(L, "__parent"); lua_pushstring(L, slider ? "GuiRenderer" : ""); lua_settable(L, meta);
    lua_newtable(L); Field(L, lua_gettop(L), "__call", slider ? NewSlider : NewBase);
    lua_setmetatable(L, methods);
    Field(L, methods, "new", slider ? NewSlider : NewBase); Field(L, methods, "delete", Delete);
    if (slider) {
        Field(L, methods, "getKnobVisual", GetVisual<2>); Field(L, methods, "setKnobVisual", SetVisual<2>);
    } else {
        Field(L, methods, "getBackVisual", GetVisual<0>); Field(L, methods, "getFrontVisual", GetVisual<1>);
        Field(L, methods, "setBackVisual", SetVisual<0>); Field(L, methods, "setFrontVisual", SetVisual<1>);
    }
    lua_pop(L, 2); return 0;
}
}
GuiRendererLuaObject::GuiRendererLuaObject(foundation::DObjectRegistry& registry, bool slider)
    : GuiRendererFactory(registry,slider ? 0x9ed2e0 : 0x9e7b60), slider_(slider) {}
GuiRendererLuaObject::~GuiRendererLuaObject() noexcept(false) {
    Destroy(knob_);
}
const char* GuiRendererLuaObject::ClassName() const { return slider_ ? "StdGuiSliderRenderer" : "GuiRenderer"; }
void GuiRendererLuaObject::SetKnobVisual(GuiVisual* value) {
    if (!slider_) throw std::logic_error("GuiRenderer has no knob visual");
    Assign(knob_, value);
}
void GuiRendererLuaObject::Draw(WidgetEventFallbackRecord& widget,
    events::EventRecord& event, WidgetEventFallbackContext& services) {
    if (slider_) throw std::logic_error("StdGuiSliderRenderer draw 00609FD4 is not recovered");
    GuiRendererFactory::Draw(widget,event,services);
}
namespace {
struct Mutation {
    bool& active;
    explicit Mutation(bool& flag) : active(flag) {
        if (active) throw std::logic_error("recursive renderer registry mutation is unsupported");
        active = true;
    }
    ~Mutation() { active = false; }
};
}
GuiRendererFactory* GuiRendererLuaRegistry::Owner(const WidgetHookFactoryEntry& entry) {
    // Entries are private and only accept tokens embedded in actual semantic
    // renderer objects. No arbitrary native prefix can enter this conversion.
    static_assert(offsetof(GuiRendererFactory::Token,record) == 0);
    return entry.factory ? reinterpret_cast<GuiRendererFactory::Token*>(entry.factory)->owner : nullptr;
}
void GuiRendererLuaRegistry::RefreshView() noexcept {
    view_.capacity = static_cast<std::int32_t>(entries_.capacity());
    view_.count = static_cast<std::int32_t>(entries_.size());
    view_.data = reinterpret_cast<unsigned char*>(entries_.data());
}
GuiRendererLuaRegistry::~GuiRendererLuaRegistry() noexcept(false) { Clear(); }
void GuiRendererLuaRegistry::Add(const char* name, GuiRendererFactory* value) {
    const auto id = names_.Acquire(name);
    try { AddId(id,value); }
    catch (...) { if (id != -1) names_.Release(id); throw; }
    if (id != -1) names_.Release(id);
}
void GuiRendererLuaRegistry::AddId(std::int32_t id, GuiRendererFactory* value) {
    if (!value) return;
    Mutation mutation(mutating_);
    for (auto& entry : entries_) if (entry.name == id) {
        value->AddRef();
        auto* old = Owner(entry); entry.factory = &value->token_.record;
        value->AddRef();
        if (old) old->Release();
        value->Release(); return;
    }
    if (entries_.size() >= static_cast<std::size_t>(INT32_MAX))
        throw std::length_error("renderer registry exceeds int32 record count");
    // Preserve temporary/local/stored ownership sequence, with a refreshed
    // borrowed view BEFORE stored-reference callbacks can inspect the array.
    value->AddRef(); value->AddRef(); value->Release(); names_.AddRef(id);
    try { entries_.push_back({&value->token_.record,id}); }
    catch (...) { if (id != -1) names_.Release(id); value->Release(); throw; }
    RefreshView(); value->AddRef(); names_.AddRef(id);
    if (id != -1) names_.Release(id);
    value->Release();
}
void GuiRendererLuaRegistry::Remove(const char* name) {
    const auto id = names_.Acquire(name);
    try { RemoveId(id); }
    catch (...) { if (id != -1) names_.Release(id); throw; }
    if (id != -1) names_.Release(id);
}
void GuiRendererLuaRegistry::RemoveId(std::int32_t id) {
    Mutation mutation(mutating_);
    for (auto it = entries_.begin(); it != entries_.end(); ++it) if (it->name == id) {
        auto* old = Owner(*it);
        if (id != -1) names_.Release(id);
        it->factory = nullptr; // 005D43C1, BEFORE object Release and compaction
        if (old) old->Release();
        entries_.erase(it); RefreshView(); return;
    }
}
void GuiRendererLuaRegistry::Clear() {
    Mutation mutation(mutating_);
    for (auto& entry : entries_) {
        auto* old = Owner(entry);
        if (entry.name != -1) names_.Release(entry.name);
        entry.factory = nullptr;
        if (old) old->Release();
    }
    entries_.clear(); RefreshView();
}
GuiRendererFactory* GuiRendererLuaRegistry::FindFactory(const char* name) const {
    for (const auto& entry : entries_)
        if (entry.name != -1 && std::strcmp(names_.Name(entry.name),name ? name : "") == 0)
            return Owner(entry);
    return nullptr;
}
GuiRendererFactory* GuiRendererLuaRegistry::FindFactoryId(std::int32_t id) const {
    for (const auto& entry : entries_) if (entry.name == id) return Owner(entry);
    return nullptr;
}
GuiRendererLuaObject* GuiRendererLuaRegistry::Find(const char* name) const {
    return dynamic_cast<GuiRendererLuaObject*>(FindFactory(name));
}
GuiRendererLuaObject* GuiRendererLuaRegistry::FindId(std::int32_t id) const {
    return dynamic_cast<GuiRendererLuaObject*>(FindFactoryId(id));
}
foundation::DObject* GuiRendererLuaRegistry::CreateHook(void* context,
    WidgetHookFactoryRecord& token, WidgetEventFallbackRecord& widget) {
    if (!context) throw std::invalid_argument("renderer factory registry is null");
    auto& registry = *static_cast<GuiRendererLuaRegistry*>(context);
    for (const auto& entry : registry.entries_)
        if (entry.factory == &token) return Owner(entry)->Create(widget);
    throw std::invalid_argument("renderer factory token is not registered");
}
void bindGuiSliderRendererLuaContext(lua_State* L, GuiSliderRendererLuaContext& context) {
    if (!context.visuals.read || !context.visuals.push) throw std::invalid_argument("live GuiVisual bridge required");
    lua_pushlightuserdata(L, &contextKey); lua_pushlightuserdata(L, &context); lua_rawset(L, LUA_REGISTRYINDEX);
}
GuiRendererFactory* readGuiRendererFactoryLua(lua_State* L, int index) {
    auto** storage = Storage(L,index); return storage ? *storage : nullptr;
}
GuiRendererLuaObject* readGuiRendererLua(lua_State* L, int index) {
    auto* base = readGuiRendererFactoryLua(L,index);
    if (!base) return nullptr;
    auto* value = dynamic_cast<GuiRendererLuaObject*>(base);
    if (!value) luaL_typerror(L,index,"base/slider GuiRenderer");
    return value;
}
void pushGuiRendererFactoryLua(lua_State* L, GuiRendererFactory* value) {
    if (!value) { lua_pushnil(L); return; }
    luaL_getmetatable(L,value->ClassName());
    const bool registered = lua_istable(L,-1); lua_pop(L,1);
    if (!registered) throw std::invalid_argument("renderer Lua family is not registered");
    auto** storage = static_cast<GuiRendererFactory**>(lua_newuserdata(L,sizeof(value)));
    *storage = value; value->AddRef();
    luaL_getmetatable(L,value->ClassName()); lua_setmetatable(L,-2);
}
void pushGuiRendererLua(lua_State* L, GuiRendererLuaObject* value) { pushGuiRendererFactoryLua(L,value); }
namespace {
struct NameArgument {
    foundation::GlobalNameMap& map;
    std::int32_t id = -1;
    NameArgument(lua_State* L, foundation::GlobalNameMap& names) : map(names) {
        if (lua_type(L, 1) == LUA_TSTRING) id = map.Acquire(lua_tostring(L, 1));
        else if (lua_type(L, 1) == LUA_TNUMBER) {
            const double rounded = std::nearbyint(lua_tonumber(L, 1));
            if (std::isfinite(rounded) && rounded >= std::numeric_limits<std::int32_t>::min()
                && rounded <= std::numeric_limits<std::int32_t>::max()) {
                const auto candidate = static_cast<std::int32_t>(rounded);
                if (map.ReferenceCount(candidate) > 0) { id = candidate; map.AddRef(id); }
            }
        }
    }
    ~NameArgument() { if (id != -1) map.Release(id); }
};
}
int guiAddRendererLua(lua_State* L) {
    auto& registry = Context(L).renderers;
    NameArgument name(L, registry.Names());
    auto* value = readGuiRendererFactoryLua(L, 2);
    registry.AddId(name.id, value); return 0;
}
int guiRemoveRendererLua(lua_State* L) {
    auto& registry = Context(L).renderers;
    NameArgument name(L, registry.Names());
    registry.RemoveId(name.id); return 0;
}
int registerGuiRendererLuaBindings(lua_State* L) { return Register(L, false); }
int registerStdGuiSliderRendererLuaBindings(lua_State* L) { return Register(L, true); }
int registerGuiSliderRendererLuaBindings(lua_State* L) {
    registerGuiRendererLuaBindings(L); return registerStdGuiSliderRendererLuaBindings(L);
}
int registerGuiSliderRendererLuaBindings(lua_State* L, GuiSliderRendererLuaContext& context) {
    bindGuiSliderRendererLuaContext(L, context); return registerGuiSliderRendererLuaBindings(L);
}
}
