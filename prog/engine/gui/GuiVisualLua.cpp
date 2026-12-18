#include "GuiVisualLua.h"
#include "GuiDistanceLua.h"
#include "WidgetLayoutLuaBridge.h"
#include "../ScriptSys/LuaUserdata.h"
#include <cstring>
#include <stdexcept>
#include <string>
#include <vector>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
using dagor::script::PropertyAccess;
using dagor::script::PropertyType;
char contextKey;
// Embedded distances are native 005DF72C PropertiesAccess wrappers over the
// expression, not the standalone 005D3708 GuiDistance transfer wrapper.
class EmbeddedDistanceProperties final : public foundation::DObject, public PropertyAccess {
public:
    EmbeddedDistanceProperties(foundation::DObjectRegistry& registry, WidgetGeometryExpression& value) : DObject(registry), value_(value) {}
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return 7; }
    PropertyType type(int i) const override { return i >= 0 && i < 7 ? PropertyType::Real : PropertyType::Missing; }
    const char* name(int i) const override { return i >= 0 && i < 7 ? GuiDistanceFields[i].name : nullptr; }
    float getReal(int i) const override {
        if (i < 0 || i >= 7) throw std::out_of_range("embedded distance property");
        return value_.*GuiDistanceFields[i].member;
    }
    bool setReal(int i, float v) override {
        if (i < 0 || i >= 7) return false;
        value_.*GuiDistanceFields[i].member = v; return true;
    }
private:
    WidgetGeometryExpression& value_;
};
class VisualRectangleProperties final : public foundation::DObject, public PropertyAccess {
public:
    VisualRectangleProperties(foundation::DObjectRegistry& registry, WidgetGeometryRecord& value)
        : DObject(registry), registry_(registry), value_(value) {}
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return 10; } // 005DF22C
    PropertyType type(int i) const override {
        if (i >= 0 && i < 4) return PropertyType::Object;
        if (i == 4 || i == 5) return PropertyType::Integer;
        return i >= 6 && i < 10 ? PropertyType::Real : PropertyType::Missing;
    }
    const char* name(int i) const override {
        static constexpr const char* names[]{"xOffset", "yOffset", "xSize", "ySize",
            "alignX", "alignY", "left", "top", "width", "height"};
        return i >= 0 && i < 10 ? names[i] : nullptr;
    }
    PropertyAccess* getObject(int i) const override {
        if (i < 0 || i >= 4) return nullptr;
        if (!expressions_[i].get()) {
            WidgetGeometryExpression* values[]{&value_.x, &value_.y, &value_.width, &value_.height};
            auto* descriptor = new EmbeddedDistanceProperties(registry_, *values[i]);
            expressions_[i].reset(descriptor, descriptor);
        }
        return expressions_[i].get();
    }
    int getInteger(int i) const override {
        if (i != 4 && i != 5) throw std::out_of_range("rectangle alignment");
        const auto mode = (value_.anchorFlags >> (i == 4 ? 0 : 2)) & 3;
        return mode == 0 ? -1 : mode == 2 ? 1 : 0;
    }
    bool setInteger(int i, int v) override {
        if (i != 4 && i != 5) return false;
        const unsigned shift = i == 4 ? 0 : 2;
        const unsigned mode = v < 0 ? 0 : v == 0 ? 1 : 2;
        value_.anchorFlags = (value_.anchorFlags & ~(3u << shift)) | (mode << shift);
        return true;
    }
    float getReal(int i) const override {
        switch (i) { case 6: return value_.rectangle.x; case 7: return value_.rectangle.y;
            case 8: return value_.rectangle.width; case 9: return value_.rectangle.height; }
        throw std::out_of_range("rectangle measured property");
    }
private:
    WidgetGeometryRecord& value_;
    foundation::DObjectRegistry& registry_;
    mutable dagor::script::PropertyCache expressions_[4];
};
// Native descriptors borrow their owner and are invalid after owner deletion.
// Host descriptor storage is separate from native +D4; never cast its vtable.
class VisualProperties final : public foundation::DObject, public PropertyAccess {
public:
    explicit VisualProperties(GuiVisual& owner) : DObject(owner.context().visual.objects), owner_(owner) {}
    void pushObjectLua(lua_State* state) override { pushGuiVisualLua(state, &owner_); }
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return 5; }
    PropertyType type(int i) const override { return static_cast<PropertyType>(WidgetGeometryPropertyType(i)); }
    const char* name(int i) const override { return WidgetGeometryPropertyName(i); }
    bool getBoolean(int i) const override { return ReadWidgetGeometryBooleanProperty(owner_.layout().properties, i) != 0; }
    bool setBoolean(int i, bool v) override { return WriteWidgetGeometryBooleanProperty(owner_.layout().properties, i, v); }
    const char* getString(int i) const override { return ReadWidgetGeometryNameProperty(owner_.layout().properties, i, owner_.context().visual.names); }
    bool setString(int i, const char* v) override { return WriteWidgetGeometryNameProperty(owner_.layout().properties, i, v, owner_.context().visual.names); }
    PropertyAccess* getObject(int i) const override {
        if (i == 1) {
            if (!rect_.get()) {
                auto* descriptor = new VisualRectangleProperties(owner_.context().visual.objects, owner_.layout().properties.geometry);
                rect_.reset(descriptor, descriptor);
            }
            return rect_.get();
        }
        if (i == 2) {
            auto* parent = owner_.layout().parent;
            if (!parent) return nullptr;
            auto callback = owner_.context().visualForLayout;
            if (!callback) throw std::logic_error("visualForLayout service is not bound");
            auto* visual = callback(owner_.context().services, parent);
            if (!visual) throw std::logic_error("host did not map visual parent");
            return &visual->properties();
        }
        if (i == 3) {
            auto callback = owner_.context().childProperties;
            if (!callback) throw std::logic_error("visual child descriptor service is not bound");
            auto* result = callback(owner_.context().services, owner_);
            if (!result) throw std::logic_error("host did not supply visual child descriptor");
            return result;
        }
        return nullptr;
    }
private:
    GuiVisual& owner_;
    mutable dagor::script::PropertyCache rect_;
};
struct VisualUserdata { std::shared_ptr<GuiVisual::LuaHandle> handle; bool owns; };
bool IsVisualDescendant(lua_State* s, const char* actual,
                        foundation::ContainerAllocator*& strings) {
    std::vector<std::string> visited;
    foundation::StringBuffer current(*strings);
    current.Assign(actual);
    while (current.Length()) {
        // GuiTilerVisual retains the legacy pointer-sized userdata. Its
        // __parent describes Lua inheritance, not VisualUserdata storage.
        if (std::strcmp(current.CStr(), "GuiTilerVisual") == 0) return false;
        if (std::strcmp(current.CStr(), "GuiVisual") == 0) return true;
        for (const auto& name : visited)
            if (name == current.CStr()) return false; // malformed cyclic metadata
        visited.emplace_back(current.CStr());
        luaL_getmetatable(s, current.CStr());
        if (!lua_istable(s, -1)) { lua_pop(s, 1); return false; }
        lua_pushliteral(s, "__parent"); lua_gettable(s, -2);
        // Capture the current String allocator after Lua table access, as in
        // the generated parent traversal. Never interpret userdata here.
        foundation::StringBuffer parent(*strings);
        parent.Assign(lua_type(s, -1) == LUA_TSTRING ? lua_tostring(s, -1) : "");
        lua_pop(s, 2);
        current.Assign(parent.CStr());
    }
    return false;
}
VisualUserdata* Storage(lua_State* s, int index) {
    if (lua_isnil(s, index)) return nullptr;
    auto& context = guiVisualLuaContext(s);
    void* storage = luaL_checkudata(s, index, "GuiVisual");
    if (!storage && lua_getmetatable(s, index)) {
        lua_pushliteral(s, "__name"); lua_gettable(s, -2);
        foundation::StringBuffer actual(*context.visual.currentStrings);
        actual.Assign(lua_type(s, -1) == LUA_TSTRING ? lua_tostring(s, -1) : ""); lua_pop(s, 2);
        // findUserdata accepts the actual class immediately; it does not prove
        // that class belongs to the expected visual family. Prove ancestry
        // before accepting its storage as this host family's payload.
        if (IsVisualDescendant(s, actual.CStr(), context.visual.currentStrings))
            storage = luaL_checkudata(s, index, actual.CStr());
    }
    if (!storage) luaL_typerror(s, index, "GuiVisual");
    return static_cast<VisualUserdata*>(storage);
}
GuiVisual& Self(lua_State* s) {
    auto* value = readGuiVisualLua(s, 1);
    if (!value || !value->alive()) { luaL_error(s, "null GuiVisual"); throw std::logic_error("Lua error returned"); }
    lua_remove(s, 1); return *value;
}
int Index(lua_State* s) {
    auto& value = Self(s);
    return dagor::script::LuaObjectBinding(value.ClassName(), false).dispatch(s, value.properties(), &value.context().codec, false);
}
int NewIndex(lua_State* s) {
    auto& value = Self(s);
    return dagor::script::LuaObjectBinding(value.ClassName(), false).dispatch(s, value.properties(), &value.context().codec, true);
}
int Equal(lua_State* s) { lua_pushboolean(s, readGuiVisualLua(s, 1) == readGuiVisualLua(s, 2)); return 1; }
int String(lua_State* s) {
    auto* value = readGuiVisualLua(s, 1);
    if (!value) lua_pushliteral(s, "<GuiVisual (NULL)>");
    else lua_pushfstring(s, "<%s (%p) '%s'>", value->ClassName(), value,
        value->context().visual.names->Name(value->layout().properties.nameId));
    return 1;
}
int Delete(lua_State* s) {
    auto* wrapper = Storage(s, 1);
    auto* value = wrapper && wrapper->handle ? wrapper->handle->visual : nullptr;
    lua_remove(s, 1);
    if (value) delete value;
    if (wrapper) wrapper->owns = false;
    return 0;
}
int GarbageCollect(lua_State* s) {
    auto* wrapper = static_cast<VisualUserdata*>(lua_touserdata(s, 1));
    // Native registrars do not install visual __gc. This host-only callback
    // destroys the shared invalidation handle, never the native visual owner.
    wrapper->~VisualUserdata(); return 0;
}
int Unlink(lua_State* s) { auto& value = Self(s); DetachWidgetLayoutNode(value.layout()); return 0; }
int AddChild(lua_State* s) {
    auto& parent = Self(s);
    auto* child = readGuiVisualLua(s, 1);
    if (child) {
        parent.context().visual.layout.attach(parent.context().visual.layout.context, parent.layout(), &child->layout());
    }
    return 0;
}
int DeleteChildren(lua_State* s) { auto& value = Self(s); return DeleteWidgetLuaChildren(value.layout(), s, value.context().visual); }
int MoveToFront(lua_State* s) {
    auto& value = Self(s); auto& node = value.layout();
    ReattachWidgetLayoutNode(node, value.context().visual.layout); return 0;
}
int OverrideResolution(lua_State* s) {
    auto& value = Self(s);
    // 005E176C stores two Lua numbers as float and enables scoped drawing.
    // No integer coercion or external screen-resolution change occurs.
    value.layout().scopedScale = 1;
    value.layout().drawingScale = {static_cast<float>(lua_tonumber(s, -2)),
                                  static_cast<float>(lua_tonumber(s, -1))};
    return 0;
}
template<bool required> int Lookup(lua_State* s) {
    auto& value = Self(s); auto& runtime = value.context().visual;
    auto* callback = value.context().visualForLayout;
    if (!callback) return luaL_error(s, "GuiVisual lookup service is not bound");
    std::int32_t id;
    if (lua_type(s, 1) == LUA_TSTRING) id = runtime.names->Acquire(lua_tostring(s, 1));
    else id = luaL_checkint(s, 1);
    auto* node = required ? value.require(id) : value.find(id);
    if (lua_type(s, 1) == LUA_TSTRING) runtime.names->Release(id);
    if (!node && required) return luaL_error(s, "required GuiVisual was not found");
    auto* visual = node ? callback(value.context().services, node) : nullptr;
    if (node && !visual) return luaL_error(s, "host did not map found GuiVisual");
    pushGuiVisualLua(s, visual); return 1;
}
int New(lua_State* s) {
    lua_remove(s, 1);
    auto* value = new GuiVisual(guiVisualLuaContext(s));
    pushOwnedGuiVisualLua(s, value); return 1;
}
void Field(lua_State* s, int table, const char* name, lua_CFunction f) {
    lua_pushstring(s, name); lua_pushcfunction(s, f); lua_settable(s, table);
}
void Wrap(lua_State* s, GuiVisual* value, bool owned) {
    if (!value) { lua_pushnil(s); return; }
    auto* wrapper = new(lua_newuserdata(s, sizeof(VisualUserdata))) VisualUserdata{value->handle(), owned};
    (void)wrapper;
    luaL_getmetatable(s, value->ClassName());
    if (lua_isnil(s, -1)) luaL_error(s, "visual class must be registered before wrapping");
    lua_setmetatable(s, -2);
    if (owned) value->layout().opaqueD8 = 1;
    else value->layout().opaqueD8 = 0;
}
}
GuiVisual::GuiVisual(GuiVisualLuaContext& context) : context_(context),
    handle_(std::make_shared<LuaHandle>(LuaHandle{this})) {
    ConstructWidgetVisual(layout_, context.visual);
}
GuiVisual::~GuiVisual() noexcept(false) { dispose(); }
const char* GuiVisual::ClassName() const { return "GuiVisual"; }
void GuiVisual::dispose() {
    if (!alive_) return;
    alive_ = false; handle_->visual = nullptr;
    properties_.reset(nullptr, nullptr); DestroyWidgetVisual(layout_, context_.visual);
}
void GuiVisual::adopt() {
    if (!alive_) throw std::logic_error("cannot adopt deleted GuiVisual");
    layout_.opaqueD8 = 0;
}
PropertyAccess& GuiVisual::properties() {
    if (!alive_) throw std::logic_error("deleted GuiVisual properties");
    if (!properties_.get()) { auto* descriptor = new VisualProperties(*this); properties_.reset(descriptor, descriptor); }
    return *properties_.get();
}
void GuiVisual::draw(void* context) {
    if (!alive_) throw std::logic_error("cannot draw deleted GuiVisual");
    DrawWidgetLayoutNode(layout_, context, context_.visual.layout);
}
void GuiVisual::update(const WidgetGeometryMetrics* metrics, const WidgetGeometryRectangle* parent) {
    if (!alive()) throw std::logic_error("cannot update deleted GuiVisual");
    UpdateWidgetLayoutNode(layout_, metrics, parent, context_.visual.layout);
}
WidgetLayoutNode* GuiVisual::find(std::int32_t& id) {
    if (!alive()) throw std::logic_error("cannot find in deleted GuiVisual");
    return FindWidgetLayoutNode(layout_, id, context_.visual.layout);
}
WidgetLayoutNode* GuiVisual::require(std::int32_t& id) {
    if (!alive()) throw std::logic_error("cannot require in deleted GuiVisual");
    return RequireWidgetLayoutNode(layout_, id, context_.visual.layout);
}
void bindGuiVisualLuaContext(lua_State* s, GuiVisualLuaContext& context) {
    if (!context.visual.currentRecords || !context.visual.currentObjects || !context.visual.currentStrings ||
        !context.visual.names || !context.visual.globalDelete)
        throw std::invalid_argument("GuiVisual requires stable explicit runtime services");
    lua_pushlightuserdata(s, &contextKey); lua_pushlightuserdata(s, &context); lua_rawset(s, LUA_REGISTRYINDEX);
}
GuiVisualLuaContext& guiVisualLuaContext(lua_State* s) {
    lua_pushlightuserdata(s, &contextKey); lua_rawget(s, LUA_REGISTRYINDEX);
    auto* context = static_cast<GuiVisualLuaContext*>(lua_touserdata(s, -1)); lua_pop(s, 1);
    if (!context) throw std::logic_error("GuiVisual Lua context is not bound");
    return *context;
}
GuiVisual* readGuiVisualLua(lua_State* s, int i) {
    auto* wrapper = Storage(s, i);
    return wrapper && wrapper->handle ? wrapper->handle->visual : nullptr;
}
void pushGuiVisualLua(lua_State* s, GuiVisual* value) { Wrap(s, value, false); }
void pushOwnedGuiVisualLua(lua_State* s, GuiVisual* value) { Wrap(s, value, true); }
void registerGuiVisualLuaClass(lua_State* s, const char* name, const char* parent, lua_CFunction constructor) {
    (void)guiVisualLuaContext(s);
    lua_newtable(s); const int methods = lua_gettop(s);
    lua_pushvalue(s, methods); lua_setglobal(s, name);
    luaL_newmetatable(s, name); const int meta = lua_gettop(s);
    lua_pushliteral(s, "__name"); lua_pushstring(s, name); lua_settable(s, meta);
    lua_pushliteral(s, "__parent"); lua_pushstring(s, parent); lua_settable(s, meta);
    lua_pushliteral(s, "__metatable"); lua_pushvalue(s, methods); lua_settable(s, meta);
    Field(s, meta, "__index", Index); Field(s, meta, "__newindex", NewIndex);
    Field(s, meta, "__eq", Equal); Field(s, meta, "__tostring", String); Field(s, meta, "__gc", GarbageCollect);
    Field(s, methods, "new", constructor); Field(s, methods, "delete", Delete);
    Field(s, methods, "unlink", Unlink); Field(s, methods, "addChild", AddChild);
    Field(s, methods, "deleteChildren", DeleteChildren);
    if (!*parent) {
        Field(s, methods, "moveToFront", MoveToFront); Field(s, methods, "overrideRes", OverrideResolution);
        Field(s, methods, "findVisual", Lookup<false>); Field(s, methods, "getVisual", Lookup<true>);
        Field(s, methods, "hide", [](lua_State* state) { auto& v = Self(state); return SetWidgetLuaHidden(v.layout(), state); });
        Field(s, methods, "show", [](lua_State* state) { auto& v = Self(state); return SetWidgetLuaVisible(v.layout(), state); });
    } else {
        // Native registrar copies parent method entries before derived entries.
        lua_getglobal(s, parent); lua_pushnil(s);
        while (lua_next(s, -2)) {
            lua_pushvalue(s, -2); lua_gettable(s, methods); const bool missing = lua_isnil(s, -1); lua_pop(s, 1);
            if (missing) { lua_pushvalue(s, -2); lua_pushvalue(s, -2); lua_settable(s, methods); }
            lua_pop(s, 1);
        }
        lua_pop(s, 1);
    }
    lua_newtable(s); Field(s, lua_gettop(s), "__call", constructor); lua_setmetatable(s, methods);
    lua_pop(s, 2);
}
int registerGuiVisualLuaBindings(lua_State* s) { registerGuiVisualLuaClass(s, "GuiVisual", "", New); return 0; }
int registerGuiVisualLuaBindings(lua_State* s, GuiVisualLuaContext& c) { bindGuiVisualLuaContext(s, c); return registerGuiVisualLuaBindings(s); }
}
