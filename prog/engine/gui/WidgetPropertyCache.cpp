#include "WidgetPropertyCache.h"
#include <cstring>
#include <memory>
#include <new>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lua.h"
#include "../ScriptSys/vendor/lua-5.0.2/include/lauxlib.h"
}

namespace lrc::gui {
namespace {
using foundation::DObject;

struct ReferenceCleanup {
    DObject*& reference;
    bool armed = true;
    ~ReferenceCleanup() noexcept(false) {
        if (armed) {
            Release();
        }
    }
    void Release() {
        armed = false;
        DObject* previous = reference;
        reference = nullptr;
        if (previous) {
            previous->Release();
        }
    }
};

template<class Object>
struct HostOwner {
    void* reservation;
    void* deleteContext;
    void (*globalDelete)(void*, void*);
    alignas(Object) unsigned char storage[sizeof(Object)];
};

template<class Object>
void DeleteOwnedObject(void* context, Object& object) {
    std::unique_ptr<HostOwner<Object>> owner(static_cast<HostOwner<Object>*>(context));
    object.~Object();
    owner->globalDelete(owner->deleteContext, owner->reservation);
}

template<class Object, class Capture>
Object* CreateObject(Capture capture, std::uint32_t nativeSize,
    WidgetPropertyCacheRuntime& state) {
    auto* allocator = state.currentObjects;
    void* reservation = allocator->allocate(allocator->context, nativeSize);
    if (!reservation) {
        return nullptr;
    }
    HostOwner<Object>* owner = nullptr;
    try {
        owner = new HostOwner<Object>;
        owner->reservation = reservation;
        owner->deleteContext = state.deleteContext;
        owner->globalDelete = state.globalDelete;
        Object* object = new (owner->storage) Object(state.objects, capture());
        object->BindHostDeletion(owner, DeleteOwnedObject<Object>);
        return object;
    } catch (...) {
        state.globalDelete(state.deleteContext, reservation);
        delete owner;
        throw;
    }
}

DObject* TransferReference(DObject*& destination, DObject* temporary) {
    if (temporary) {
        temporary->AddRef();
    }
    ReferenceCleanup cleanup{temporary};
    DObject* previous = destination;
    destination = temporary;
    if (temporary) {
        temporary->AddRef();
    }
    if (previous) {
        previous->Release();
    }
    DObject* result = destination;
    cleanup.Release();
    return result;
}
}

foundation::DObject* WidgetPropertyOwnerView::CachedProperties() const {
    static_assert(sizeof(foundation::DObject*) == 4, "Widget native slot requires the Win32 target");
    foundation::DObject* result;
    std::memcpy(&result, record_.opaque19C.data(), sizeof(result));
    return result;
}
void WidgetPropertyOwnerView::SetCachedProperties(foundation::DObject* value) {
    std::memcpy(record_.opaque19C.data(), &value, sizeof(value));
}
std::uint8_t WidgetPropertyOwnerView::LuaWrapperFlag() const {
    return record_.opaque19C[4];
}
void WidgetPropertyOwnerView::SetLuaWrapperFlag(std::uint8_t value) {
    record_.opaque19C[4] = value;
}

WidgetPropertyCache::WidgetPropertyCache(foundation::DObjectRegistry& registry,
    WidgetEventFallbackRecord* record) : DObject(registry), owner(record) {}
WidgetPropertyCache::~WidgetPropertyCache() noexcept(false) {
    ReferenceCleanup geometry{geometryProperties};
    ReferenceCleanup children{childProperties};
    children.Release();
    geometry.Release();
}
const char* WidgetPropertyCache::ClassName() const {
    return "PropertiesAccess";
}
void WidgetPropertyCache::BindHostDeletion(void* context,
    void (*callback)(void*, WidgetPropertyCache&)) {
    deletionContext_ = context;
    deleteObject_ = callback;
}
void WidgetPropertyCache::DeleteThis() {
    if (deleteObject_) {
        deleteObject_(deletionContext_, *this);
    } else {
        delete this;
    }
}

foundation::DObject* AcquireWidgetPropertyCache(WidgetEventFallbackRecord& widget,
    WidgetPropertyCacheRuntime& state) {
    WidgetPropertyOwnerView view(widget);
    if (auto* cached = view.CachedProperties()) {
        return cached;
    }
    auto* temporary = CreateObject<WidgetPropertyCache>(
        [&widget]() -> WidgetEventFallbackRecord* { return &widget; }, 28, state);
    if (temporary) {
        temporary->AddRef();
    }
    DObject* reference = temporary;
    ReferenceCleanup cleanup{reference};
    DObject* previous = view.CachedProperties();
    view.SetCachedProperties(temporary);
    if (temporary) {
        temporary->AddRef();
    }
    if (previous) {
        previous->Release();
    }
    DObject* result = view.CachedProperties();
    cleanup.Release();
    return result;
}
void DestroyWidgetPropertyCache(WidgetPropertyCache& access, std::uint32_t flags) {
    if (flags & 1) {
        access.DeleteThis();
    } else {
        access.~WidgetPropertyCache();
    }
}
foundation::DObject* GetCachedWidgetObjectProperty(WidgetPropertyCache& access,
    std::int32_t index, WidgetPropertyCacheRuntime& state) {
    if (index == 1) {
        if (access.geometryProperties) {
            return access.geometryProperties;
        }
        auto* temporary = CreateObject<GeometryPropertiesAccess>(
            [&access]() -> WidgetGeometryRecord& { return access.owner->geometry; },
            36, state);
        return TransferReference(access.geometryProperties, temporary);
    }
    if (index == 2) {
        auto* parent = access.owner->parent;
        return parent ? state.properties(state.context, *parent) : nullptr;
    }
    if (index == 3) {
        if (access.childProperties) {
            return access.childProperties;
        }
        auto* temporary = CreateObject<ChildPropertiesAccess>(
            [&access]() -> foundation::RawStorage& { return access.owner->children; },
            20, state);
        return TransferReference(access.childProperties, temporary);
    }
    return nullptr;
}
void ConstructWidgetChildProperties(void* storage, foundation::DObjectRegistry& objects,
    foundation::RawStorage& children) {
    new (storage) ChildPropertiesAccess(objects, children);
}
void DestroyWidgetChildProperties(ChildPropertiesAccess& access, std::uint32_t flags) {
    DestroyChildPropertiesAccess(access, flags);
}
foundation::DObject* GetWidgetChildObjectProperty(ChildPropertiesAccess& access,
    std::int32_t index, WidgetPropertyCacheRuntime& state) {
    if (index < 0 || index >= access.children->count) {
        return nullptr;
    }
    auto** children = reinterpret_cast<WidgetEventFallbackRecord**>(access.children->data);
    auto* child = children[index];
    return child ? state.properties(state.context, *child) : nullptr;
}
void PushCachedWidgetOwnerLua(WidgetPropertyCache& access, lua_State* lua,
    WidgetPropertyCacheRuntime& state) {
    if (auto* owner = access.owner) {
        state.pushOwner(state.context, *owner, lua);
    } else {
        lua_pushnil(lua);
    }
}
void PushWidgetLuaUserdata(WidgetEventFallbackRecord* widget, lua_State* lua,
    foundation::ContainerAllocator*& currentStrings) {
    if (!widget) {
        lua_pushnil(lua);
        return;
    }
    auto** payload = static_cast<WidgetEventFallbackRecord**>(lua_newuserdata(lua, 4));
    *payload = widget;
    {
        foundation::StringBuffer type(*currentStrings);
        type.Assign("GuiNode");
        luaL_getmetatable(lua, type.CStr());
    }
    lua_setmetatable(lua, -2);
    WidgetPropertyOwnerView(*widget).SetLuaWrapperFlag(0);
}

} // namespace lrc::gui
