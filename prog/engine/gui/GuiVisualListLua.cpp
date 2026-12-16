#include "GuiVisualListLua.h"
#include "GuiDistanceLua.h"
#include "GuiVisualListInstantSelection.h"
#include "GuiVisualListControl.h"
#include <cstring>
#include <stdexcept>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
char contextKey;
GuiVisualList& Self(lua_State* s) {
    auto* list = readGuiVisualListLua(s, 1);
    if (!list) { luaL_error(s, "null GuiVisualList"); throw std::logic_error("Lua error returned"); }
    lua_remove(s, 1);
    return *list;
}
int New(lua_State* s) {
    lua_remove(s, 1);
    pushOwnedGuiNodeLua(s, new GuiVisualList(guiVisualListLuaContext(s)));
    return 1;
}
template<bool last> int AddItem(lua_State* s) {
    auto& list = Self(s);
    auto* item = readGuiVisualLua(s, 1);
    list.core().InsertItem(item, last ? list.listRecord().items.storage.count : 0);
    return 0;
}
int Clear(lua_State* s) { Self(s).core().ClearItems(); return 0; }
int UnselectAll(lua_State* s) { Self(s).core().UnselectAll(); return 0; }
int Count(lua_State* s) { lua_pushnumber(s, Self(s).listRecord().items.storage.count); return 1; }
int SelectedIndex(lua_State* s) {
    const auto index = Self(s).core().SelectedIndex();
    lua_pushnumber(s, static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u));
    return 1;
}
int SelectedItem(lua_State* s) {
    auto& list = Self(s);
    pushGuiVisualLua(s, list.core().Item(list.core().SelectedIndex()));
    return 1;
}
// Native getItem adds -1 in x87 BEFORE truncating, with the caller's control
// word restored. This differs from truncating first for fractional arguments.
std::int32_t ItemIndex(lua_State* s) {
    const double value = luaL_checknumber(s, 1), delta = -1.0;
    std::uint16_t saved, truncated;
    std::int32_t index;
    __asm fnstcw saved
    truncated = static_cast<std::uint16_t>(saved | 0x0c00);
    __asm fld value
    __asm fadd delta
    __asm fldcw truncated
    __asm fistp index
    __asm fldcw saved
    return index;
}
int GetItem(lua_State* s) {
    auto& list = Self(s);
    const auto index = ItemIndex(s);
    pushGuiVisualLua(s, list.core().Item(index));
    return 1;
}
std::int32_t Truncate(lua_State* s, int argument) {
    const double value = luaL_checknumber(s, argument);
    std::uint16_t saved, truncated;
    std::int32_t index;
    __asm fnstcw saved
    truncated = static_cast<std::uint16_t>(saved | 0x0c00);
    __asm fld value
    __asm fldcw truncated
    __asm fistp index
    __asm fldcw saved
    return index;
}
std::int32_t SelectionArgument(lua_State* s, GuiVisualList& list) {
    // The native selection/removal wrappers truncate THEN decrement, unlike
    // getItem. Preserve numeric strings accepted by Lua's isnumber endpoint.
    if (lua_isnumber(s, 1))
        return static_cast<std::int32_t>(static_cast<std::uint32_t>(Truncate(s, 1)) - 1u);
    auto* visual = readGuiVisualLua(s, 1);
    if (!visual) { luaL_error(s, "GuiVisual or index required!"); throw std::logic_error("Lua error returned"); }
    return list.core().ItemIndex(visual);
}
int Insert(lua_State* s) {
    auto& list = Self(s);
    auto* item = readGuiVisualLua(s, 1);
    const auto index = static_cast<std::int32_t>(static_cast<std::uint32_t>(Truncate(s, 2)) - 1u);
    list.core().InsertItem(item, index);
    return 0;
}
template<bool last> int RemoveEdge(lua_State* s) {
    auto& list = Self(s);
    const auto index = last ? list.listRecord().items.storage.count - 1 : 0;
    lua_pushboolean(s, list.core().RemoveItem(index)); return 1;
}
int Remove(lua_State* s) {
    auto& list = Self(s);
    const auto index = SelectionArgument(s, list);
    lua_pushboolean(s, list.core().RemoveItem(index)); return 1;
}
int Select(lua_State* s) {
    auto& list = Self(s);
    const auto index = SelectionArgument(s, list);
    const bool scroll = lua_gettop(s) <= 1 || lua_toboolean(s, 2) != 0;
    list.core().SelectIndex(index, scroll); return 0;
}
int Unselect(lua_State* s) {
    auto& list = Self(s);
    const auto index = SelectionArgument(s, list);
    list.core().UnselectIndex(index); return 0;
}
int InstantSelect(lua_State* s) {
    auto& list = Self(s);
    struct Selection { lua_State* state; GuiVisualList& list; } selection{s, list};
    InstantSelectGuiVisualList(list.core(), list.listContext().core, &selection,
        [](void* p, GuiVisualListCore& core) {
            auto& args = *static_cast<Selection*>(p);
            const auto index = SelectionArgument(args.state, args.list);
            const bool scroll = lua_gettop(args.state) <= 1 || lua_toboolean(args.state, 2) != 0;
            core.SelectIndex(index, scroll);
        });
    return 0;
}
int IsSelected(lua_State* s) {
    auto& list = Self(s);
    const auto index = SelectionArgument(s, list);
    lua_pushboolean(s, list.core().IsSelected(index)); return 1;
}
int GetItemIndex(lua_State* s) {
    auto& list = Self(s);
    const auto index = list.core().ItemIndex(readGuiVisualLua(s, 1));
    lua_pushnumber(s, static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + 1u));
    return 1;
}
int ScrollTop(lua_State* s) { Self(s).scroll().Begin(); return 0; }
int ScrollBottom(lua_State* s) { Self(s).scroll().End(); return 0; }
int ScrollItem(lua_State* s) {
    auto& list = Self(s);
    // 005F5AA7 forwards the truncated argument unchanged to +C8.
    list.scroll().Item(Truncate(s, 1)); return 0;
}
template<bool up> int ScrollDistance(lua_State* s) {
    auto& list = Self(s);
    auto* distance = readGuiDistanceLua(s, 1);
    if (!distance) return luaL_error(s, "GuiDistance required for List scrolling");
    if constexpr (up) list.scroll().BackwardDistance(*distance);
    else list.scroll().ForwardDistance(*distance);
    return 0;
}
template<bool step> int GetTiming(lua_State* s) {
    auto& r = Self(s).listRecord();
    lua_pushnumber(s, step ? r.stepScroll : r.delayTime);
    return 1;
}
template<bool step> int SetTiming(lua_State* s) {
    auto& r = Self(s).listRecord();
    const auto value = static_cast<float>(luaL_checknumber(s, 1));
    (step ? r.stepScroll : r.delayTime) = value;
    return 0;
}
void Field(lua_State* s, int table, const char* name, lua_CFunction function) {
    lua_pushstring(s, name); lua_pushcfunction(s, function); lua_rawset(s, table);
}
void CopyTable(lua_State* s, int target) {
    lua_pushnil(s);
    while (lua_next(s, -2)) { lua_pushvalue(s, -2); lua_pushvalue(s, -2); lua_rawset(s, target); lua_pop(s, 1); }
    lua_pop(s, 1);
}
}
struct GuiVisualList::Storage {
    GuiVisualListRecord record;
    GuiVisualListLuaContext& context;
    GuiVisualListPropertyFields fields;
    GuiVisualListCoreContext coreContext;
    std::unique_ptr<GuiVisualListCore> core;
    std::unique_ptr<GuiVisualListScroll> scrolling;
    std::unique_ptr<GuiVisualListControl> control;
    explicit Storage(GuiVisualListLuaContext& c) : context(c), fields(GuiVisualListFields(record)), coreContext(c.core) {
        ConstructGuiVisualListRecord(record, c.core.lifecycle);
        coreContext.services = this;
        coreContext.dispatch = [](void* p, GuiVisualListRecord& r, events::EventRecord& e) {
            auto& owner = *static_cast<Storage*>(p);
            if (!owner.context.core.dispatch) throw std::logic_error("GuiVisualList event dispatch is not bound");
            return owner.context.core.dispatch(owner.context.core.services, r, e);
        };
        coreContext.scrollItem = [](void* p, GuiVisualListRecord& r, std::int32_t index) {
            auto& owner = *static_cast<Storage*>(p);
            if (owner.scrolling) { ScrollGuiVisualListItem(owner.scrolling.get(), r, index); return; }
            if (!owner.context.core.scrollItem) throw std::logic_error("GuiVisualList scrolling is not bound");
            owner.context.core.scrollItem(owner.context.core.services, r, index);
        };
        try {
            core = std::make_unique<GuiVisualListCore>(record, coreContext);
            if (c.scroll) scrolling = std::make_unique<GuiVisualListScroll>(*core, *c.scroll);
            if (c.control) control = std::make_unique<GuiVisualListControl>(*core, *c.control);
        }
        catch (...) { DestroyGuiVisualListRecord(record, c.core.lifecycle); throw; }
    }
};
GuiVisualList::GuiVisualList(GuiVisualListLuaContext& c) : GuiVisualList(c, std::make_shared<Storage>(c)) {}
GuiVisualList::GuiVisualList(GuiVisualListLuaContext& c, std::shared_ptr<Storage> storage) :
    GuiNode(c.node, std::shared_ptr<WidgetEventFallbackRecord>(storage, &storage->record.node),
        [](WidgetEventFallbackRecord& r, void* p) {
            auto& ownerContext = *static_cast<GuiVisualListLuaContext*>(p);
            DestroyGuiVisualListRecord(reinterpret_cast<GuiVisualListRecord&>(r), ownerContext.core.lifecycle);
        }, &c), storage_(storage.get()) {}
GuiVisualList::~GuiVisualList() noexcept(false) { propertyCache().reset(nullptr, nullptr); }
GuiVisualListRecord& GuiVisualList::listRecord() noexcept { return storage_->record; }
GuiVisualListCore& GuiVisualList::core() noexcept { return *storage_->core; }
GuiVisualListScroll& GuiVisualList::scroll() {
    if (!storage_->scrolling) throw std::logic_error("GuiVisualList scrolling is not bound");
    return *storage_->scrolling;
}
GuiVisualListLuaContext& GuiVisualList::listContext() noexcept { return storage_->context; }
dagor::script::PropertyAccess& GuiVisualList::properties() {
    auto& cache = propertyCache();
    if (!cache.get()) {
        const auto descriptor = createGuiVisualListPropertyDescriptor(*this);
        if (!descriptor.access || !descriptor.owner) throw std::logic_error("GuiVisualList property factory failed");
        cache.reset(descriptor.access, descriptor.owner);
    }
    return *cache.get();
}
void GuiVisualList::initControlHandlers() {
    if (storage_->control) { storage_->control->InitializeHandlers(); return; }
    auto& c = listContext();
    if (!c.initializeHandlers) throw std::logic_error("actual GuiVisualList input/time handlers are not bound");
    c.initializeHandlers(c.services, *this);
}
void GuiVisualList::setLuaWrapperOwned(bool owned) { SetGuiVisualListLuaWrapperFlag(listRecord(), owned); }
std::int32_t GuiVisualList::acquireHandlerClass() {
    auto& c = listContext(); c.node.handlerNames->AddRef(c.listClass); return c.listClass;
}
bool GuiVisualList::isHandlerClass(std::int32_t consumed) {
    auto& c = listContext(); auto& names = *c.node.handlerNames;
    const auto* candidate = names.Name(consumed);
    const auto ownClass = c.listClass;
    names.AddRef(ownClass);
    bool match = candidate == names.Name(ownClass);
    if (!match) { names.AddRef(consumed); match = GuiNode::isHandlerClass(consumed); }
    if (ownClass != -1) names.Release(ownClass);
    if (consumed != -1) names.Release(consumed);
    return match;
}
GuiVisual* GuiVisualList::findVisual(std::int32_t& requested, bool required) {
    auto& lookup = context().lookup;
    if (required) return static_cast<GuiVisual*>(RequireWidgetVisual(record(), requested, lookup));
    if (auto* found = FindWidgetVisual(record(), requested, lookup)) return static_cast<GuiVisual*>(found);
    auto count = listRecord().items.storage.count;
    for (std::int32_t index = 0; index < count; ++index) {
        if (auto* item = core().Item(index)) {
            if (auto* found = lookup.findVisual(lookup.context, item, requested)) return static_cast<GuiVisual*>(found);
            count = listRecord().items.storage.count;
        }
    }
    return nullptr;
}
GuiVisualListPropertyFields& GuiVisualList::propertyFields() { return storage_->fields; }
foundation::RawStorage& GuiVisualList::propertyItems() { return listRecord().items.storage; }
foundation::RawStorage& GuiVisualList::propertySelection() { return listRecord().selection.storage; }
dagor::script::PropertyAccess& GuiVisualList::visualProperties(GuiVisual& visual) { return visual.properties(); }
void GuiVisualList::pushPropertyOwnerLua(lua_State* s) { pushGuiVisualListLua(s, this); }
std::int32_t GuiVisualList::selectedIndex() const { return storage_->core->SelectedIndex(); }
void GuiVisualList::resetSelectionAnchor() { core().resetSelectionAnchor(); }
void GuiVisualList::unselectAll() { core().UnselectAll(); }
void GuiVisualList::selectIndex(std::int32_t index, bool scroll) { core().SelectIndex(index, scroll); }
void GuiVisualList::refreshActivationState() { core().refreshActivationState(); }
void bindGuiVisualListLuaContext(lua_State* s, GuiVisualListLuaContext& c) {
    if (&guiNodeLuaContext(s) != &c.node || !c.node.handlerNames ||
        std::strcmp(c.node.handlerNames->Name(c.listClass), "CLSID_GuiVisualList") ||
        &c.core.lifecycle.hubs != &c.node.events || &c.core.lifecycle.destruction != &c.node.destruction)
        throw std::invalid_argument("GuiVisualList requires shared Node/core/lifecycle providers and real class ID");
    lua_pushlightuserdata(s, &contextKey); lua_pushlightuserdata(s, &c); lua_rawset(s, LUA_REGISTRYINDEX);
}
GuiVisualListLuaContext& guiVisualListLuaContext(lua_State* s) {
    lua_pushlightuserdata(s, &contextKey); lua_rawget(s, LUA_REGISTRYINDEX);
    auto* c = static_cast<GuiVisualListLuaContext*>(lua_touserdata(s, -1)); lua_pop(s, 1);
    if (!c) throw std::logic_error("GuiVisualList context missing"); return *c;
}
GuiVisualList* readGuiVisualListLua(lua_State* s, int index) {
    auto* node = readGuiNodeLua(s, index); if (!node) return nullptr;
    auto* list = dynamic_cast<GuiVisualList*>(node);
    if (!list) luaL_typerror(s, index, "GuiVisualList"); return list;
}
void pushGuiVisualListLua(lua_State* s, GuiVisualList* list) { pushGuiNodeLua(s, list); }
int registerGuiVisualListLuaBindings(lua_State* s, GuiVisualListLuaContext& c) {
    bindGuiVisualListLuaContext(s, c);
    lua_getglobal(s, "GuiNode"); if (!lua_istable(s, -1)) return luaL_error(s, "GuiNode must precede GuiVisualList"); lua_pop(s, 1);
    lua_newtable(s); const int methods = lua_gettop(s); lua_pushvalue(s, methods); lua_setglobal(s, "GuiVisualList");
    lua_getglobal(s, "GuiNode"); CopyTable(s, methods);
    luaL_newmetatable(s, "GuiVisualList"); const int meta = lua_gettop(s);
    luaL_getmetatable(s, "GuiNode"); CopyTable(s, meta);
    lua_pushliteral(s, "__name"); lua_pushliteral(s, "GuiVisualList"); lua_rawset(s, meta);
    lua_pushliteral(s, "__parent"); lua_pushliteral(s, "GuiNode"); lua_rawset(s, meta);
    lua_pushliteral(s, "__metatable"); lua_pushvalue(s, methods); lua_rawset(s, meta);
    Field(s, methods, "new", New);
    const luaL_reg entries[]{
        {"addItemFirst", AddItem<false>}, {"addItemLast", AddItem<true>}, {"clearItems", Clear},
        {"unselectAll", UnselectAll}, {"itemCount", Count}, {"getItem", GetItem},
        {"getSelectedIndex", SelectedIndex}, {"getSelectedItem", SelectedItem},
        {"addItem", Insert}, {"removeItemFirst", RemoveEdge<false>}, {"removeItemLast", RemoveEdge<true>},
        {"removeItem", Remove}, {"selectItem", Select}, {"unselectItem", Unselect},
        {"isSelected", IsSelected}, {"getItemIndex", GetItemIndex},
        {"scrollTop", ScrollTop}, {"scrollBottom", ScrollBottom}, {"scrollItem", ScrollItem},
        {"scrollUp", ScrollDistance<true>}, {"scrollDown", ScrollDistance<false>},
        {"instantSelectItem", InstantSelect},
        {"getDelayTime", GetTiming<false>}, {"setDelayTime", SetTiming<false>},
        {"getStepScroll", GetTiming<true>}, {"setStepScroll", SetTiming<true>}, {nullptr, nullptr}};
    for (auto* e = entries; e->name; ++e) Field(s, methods, e->name, e->func);
    lua_newtable(s); Field(s, lua_gettop(s), "__call", New); lua_setmetatable(s, methods);
    lua_pop(s, 2); return 0;
}
}
