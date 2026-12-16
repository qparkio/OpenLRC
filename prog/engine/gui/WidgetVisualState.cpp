#include "WidgetVisualState.h"
#include "WidgetConstruction.h"
#include "../ScriptSys/LuaUserdata.h"
#include "../ScriptSys/GameLuaRuntime.h"
#include <cstring>
#include <new>
#include <memory>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}
namespace lrc::gui {
namespace {
using foundation::DObject;
struct ReferenceCleanup {
    DObject*& slot;
    bool armed = true;
    ~ReferenceCleanup() noexcept(false) { if (armed) Release(); }
    void Release() {
        armed = false;
        DObject* old = slot;
        slot = nullptr;
        if (old) old->Release();
    }
};
DObject*& GeometryReference(WidgetGeometryExpression& expression) {
    return *reinterpret_cast<DObject**>(expression.opaque20.data());
}
DObject*& PropertiesSlot(WidgetLayoutNode& node) {
    return *reinterpret_cast<DObject**>(&node.opaqueD4);
}
struct ArrayCleanup {
    WidgetLayoutNode& node;
    bool armed = true;
    ~ArrayCleanup() { if (armed) Release(); }
    void Release() {
        armed = false;
        auto* data = node.children.data;
        if (data) {
            auto* allocator = node.childAllocator;
            allocator->release(allocator->context, data);
        }
    }
};
struct NameCleanup {
    WidgetLayoutNode& node;
    foundation::GlobalNameMap*& names;
    bool armed = true;
    ~NameCleanup() { if (armed) Release(); }
    void Release() {
        armed = false;
        if (node.properties.nameId != -1) names->Release(node.properties.nameId);
    }
};
struct PropertiesHostOwner {
    void* reservation;
    void* deleteContext;
    void (*globalDelete)(void*, void*);
    alignas(WidgetPropertiesAccess) unsigned char storage[sizeof(WidgetPropertiesAccess)];
};
void DeleteOwnedProperties(void* context, WidgetPropertiesAccess& object) {
    std::unique_ptr<PropertiesHostOwner> owner(static_cast<PropertiesHostOwner*>(context));
    object.~WidgetPropertiesAccess();
    owner->globalDelete(owner->deleteContext, owner->reservation);
}
WidgetPropertiesAccess* CreateProperties(WidgetLayoutNode& node, WidgetVisualRuntime& bindings) {
    auto* allocator = bindings.currentObjects;
    void* reservation = allocator->allocate(allocator->context, 28);
    if (!reservation) return nullptr;
    PropertiesHostOwner* owner = nullptr;
    try {
        owner = new PropertiesHostOwner;
    } catch (...) {
        bindings.globalDelete(bindings.deleteContext, reservation);
        throw;
    }
    owner->reservation = reservation;
    owner->deleteContext = bindings.deleteContext;
    owner->globalDelete = bindings.globalDelete;
    WidgetPropertiesAccess* object;
    try {
        object = new (owner->storage) WidgetPropertiesAccess(bindings.objects, node);
    } catch (...) {
        // 008C5617 deletes the reservation when its constructor did not finish.
        bindings.globalDelete(bindings.deleteContext, reservation);
        delete owner;
        throw;
    }
    object->BindHostDeletion(owner, DeleteOwnedProperties);
    return object;
}
}
WidgetPropertiesAccess::WidgetPropertiesAccess(foundation::DObjectRegistry& registry,
    WidgetLayoutNode& node) : DObject(registry), owner(&node), firstReference(nullptr),
    secondReference(nullptr) {}
WidgetPropertiesAccess::~WidgetPropertiesAccess() noexcept(false) {
    ReferenceCleanup first{firstReference};
    ReferenceCleanup second{secondReference};
    second.Release();
    first.Release();
}
const char* WidgetPropertiesAccess::ClassName() const { return "PropertiesAccess"; }
void WidgetPropertiesAccess::BindHostDeletion(void* context,
    void (*callback)(void*, WidgetPropertiesAccess&)) {
    deletionContext_ = context;
    deleteObject_ = callback;
}
void* WidgetPropertiesAccess::HostDeletionContext() const noexcept { return deletionContext_; }
void WidgetPropertiesAccess::DeleteThis() {
    if (deleteObject_) deleteObject_(deletionContext_, *this);
    else delete this;
}
void ConstructWidgetVisual(WidgetLayoutNode& node, WidgetVisualRuntime& bindings) {
    node.properties.virtualTable = 0x9e7ac4;
    ConstructWidgetGeometry(node.properties.geometry, 0.0f, 0.0f, 5);
    node.properties.flags = 0;
    node.properties.nameId = -1;
    node.parent = nullptr;
    node.children = {};
    node.childAllocator = bindings.currentRecords;
    node.opaqueD4 = 0;
    node.scopedScale = 0;
    node.drawingScale = {0.0f, 0.0f};
}
void ConstructWidgetVisualWithUnusedArgument(WidgetLayoutNode& node, const void*,
    WidgetVisualRuntime& bindings) {
    ConstructWidgetVisual(node, bindings);
}
WidgetPropertiesAccess* AcquireWidgetPropertiesAccess(WidgetLayoutNode& node,
    WidgetVisualRuntime& bindings) {
    if (auto* existing = PropertiesSlot(node)) {
        return static_cast<WidgetPropertiesAccess*>(existing);
    }
    DObject* temporary = CreateProperties(node, bindings);
    if (temporary) temporary->AddRef();
    ReferenceCleanup cleanup{temporary};
    DObject* old = PropertiesSlot(node);
    PropertiesSlot(node) = temporary;
    if (temporary) temporary->AddRef();
    if (old) old->Release();
    DObject* result = PropertiesSlot(node);
    cleanup.Release();
    return static_cast<WidgetPropertiesAccess*>(result);
}
void DestroyWidgetVisual(WidgetLayoutNode& node, WidgetVisualRuntime& bindings) {
    node.properties.virtualTable = 0x9e7ac4;
    auto& geometry = node.properties.geometry;
    ReferenceCleanup x{GeometryReference(geometry.x)};
    ReferenceCleanup y{GeometryReference(geometry.y)};
    ReferenceCleanup width{GeometryReference(geometry.width)};
    ReferenceCleanup height{GeometryReference(geometry.height)};
    NameCleanup name{node, bindings.names};
    ArrayCleanup storage{node};
    ReferenceCleanup properties{PropertiesSlot(node)};
    DetachWidgetLayoutNode(node);
    auto count = node.children.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto** children = reinterpret_cast<WidgetLayoutNode**>(node.children.data);
        auto* child = children[index];
        if (child) {
            children[index] = nullptr;
            bindings.deleteChild(bindings.context, *child, 1);
            count = node.children.count;
        }
    }
    properties.Release();
    storage.Release();
    name.Release();
    height.Release();
    width.Release();
    y.Release();
    x.Release();
}
void DestroyWidgetPropertiesAccess(WidgetPropertiesAccess& object, std::uint32_t flags) {
    if (flags & 1) {
        // DeleteThis uses the host reservation adapter, including real member
        // destruction and DObject unregister before native global-delete.
        object.DeleteThis();
    } else {
        object.~WidgetPropertiesAccess();
    }
}
int DeleteWidgetLuaChildren(WidgetLayoutNode& node, lua_State*, WidgetVisualRuntime& bindings) {
    auto count = node.children.count;
    auto** children = reinterpret_cast<WidgetLayoutNode**>(node.children.data);
    for (std::int32_t index = 0; index < count; ++index) {
        auto* child = children[index];
        if (child) {
            children[index] = nullptr;
            bindings.deleteChild(bindings.context, *child, 1);
            count = node.children.count;
            children = reinterpret_cast<WidgetLayoutNode**>(node.children.data);
        }
    }
    if (children) {
        auto* allocator = node.childAllocator;
        allocator->release(allocator->context, children);
    }
    node.children = {};
    return 0;
}
namespace {
void ThrowVisualArgumentError(lua_State* state, const char* expected,
    WidgetVisualRuntime& bindings) {
    const char* detail = lua_pushfstring(state, "%s expected, got %s", expected,
        lua_typename(state, lua_type(state, 1)));
    lua_Debug frame{};
    lua_getstack(state, 0, &frame);
    lua_getinfo(state, "n", &frame);
    int argument = 1;
    const bool method = frame.namewhat && !std::strcmp(frame.namewhat, "method");
    if (method) --argument;
    const char* function = frame.name ? frame.name : "?";
    const char* format = method && argument == 0
        ? "calling `%s' on bad self (%s)" : "bad argument #%d to `%s' (%s)";
    {
        foundation::StringBuffer diagnostic(*bindings.currentStrings);
        if (method && argument == 0) {
            foundation::StringPrintf(diagnostic, bindings.formatting, 200,
                format, function, detail);
        } else {
            foundation::StringPrintf(diagnostic, bindings.formatting, 200,
                format, argument, function, detail);
        }
    }
    luaL_where(state, 1);
    if (method && argument == 0) lua_pushfstring(state, format, function, detail);
    else lua_pushfstring(state, format, argument, function, detail);
    lua_concat(state, 2);
    throw dagor::script::GameLuaError(state, LUA_ERRRUN);
}
WidgetLayoutNode* ReadVisualArgument(lua_State* state, WidgetVisualRuntime& bindings) {
    if (lua_type(state, 1) == LUA_TNIL) return nullptr;
    void* storage = nullptr;
    {
        foundation::StringBuffer expected(*bindings.currentStrings);
        expected.Assign("GuiVisual");
        storage = luaL_checkudata(state, 1, expected.CStr());
    }
    if (storage) return *static_cast<WidgetLayoutNode**>(storage);
    if (lua_getmetatable(state, 1)) {
        const int top = lua_gettop(state);
        lua_pushliteral(state, "__name");
        lua_gettable(state, top);
        foundation::StringBuffer actual(*bindings.currentStrings);
        actual.Assign("");
        if (lua_type(state, -1) != LUA_TNIL) actual.Assign(lua_tostring(state, -1));
        lua_pop(state, 2);
        if (actual.Length() != 0) {
            storage = luaL_checkudata(state, 1, actual.CStr());
            if (!storage) {
                const int before = lua_gettop(state);
                luaL_getmetatable(state, actual.CStr());
                const int after = lua_gettop(state);
                if (after != before) {
                    lua_pushliteral(state, "__parent");
                    lua_gettable(state, after);
                    foundation::StringBuffer parent(*bindings.currentStrings);
                    parent.Assign("");
                    if (lua_type(state, -1) != LUA_TNIL) parent.Assign(lua_tostring(state, -1));
                    lua_pop(state, 2);
                    if (parent.Length() != 0) {
                        storage = dagor::script::findUserdata(state, 1,
                            parent.CStr(), bindings.currentStrings);
                    }
                }
            }
        }
    }
    if (!storage) {
        foundation::StringBuffer expected(*bindings.currentStrings);
        expected.Assign("GuiVisual");
        ThrowVisualArgumentError(state, expected.CStr(), bindings);
    }
    return *static_cast<WidgetLayoutNode**>(storage);
}
}
int AddWidgetLuaChild(WidgetLayoutNode& node, lua_State* state,
    WidgetVisualRuntime& bindings) {
    auto* child = ReadVisualArgument(state, bindings);
    bindings.layout.attach(bindings.layout.context, node, child);
    return 0;
}

}
