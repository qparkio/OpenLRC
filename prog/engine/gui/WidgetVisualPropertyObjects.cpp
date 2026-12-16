#include "WidgetVisualPropertyObjects.h"
#include <memory>
#include <new>
extern "C" {
#include "../ScriptSys/vendor/lua-5.0.2/include/lua.h"
}

namespace lrc::gui {
namespace {
using foundation::DObject;
struct ReferenceCleanup {
    DObject*& reference;
    bool armed = true;
    ~ReferenceCleanup() noexcept(false) {
        if (armed) Release();
    }
    void Release() {
        armed = false;
        DObject* previous = reference;
        reference = nullptr;
        if (previous) previous->Release();
    }
};

template<class Object> struct HostOwner {
    void* reservation;
    void* deleteContext;
    void (*globalDelete)(void*, void*);
    alignas(Object) unsigned char storage[sizeof(Object)];
};
template<class Object> void DeleteOwnedObject(void* context, Object& object) {
    std::unique_ptr<HostOwner<Object>> owner(static_cast<HostOwner<Object>*>(context));
    object.~Object();
    owner->globalDelete(owner->deleteContext, owner->reservation);
}
template<class Object, class Capture> Object* CreateObject(Capture capture,
    unsigned nativeSize, WidgetVisualRuntime& bindings) {
    auto* allocator = bindings.currentObjects;
    void* reservation = allocator->allocate(allocator->context, nativeSize);
    if (!reservation) return nullptr;
    HostOwner<Object>* owner = nullptr;
    try {
        owner = new HostOwner<Object>;
        owner->reservation = reservation;
        owner->deleteContext = bindings.deleteContext;
        owner->globalDelete = bindings.globalDelete;
        Object* object = new (owner->storage) Object(bindings.objects, capture());
        object->BindHostDeletion(owner, DeleteOwnedObject<Object>);
        return object;
    } catch (...) {
        // The original conditional constructor cleanup only deletes when the
        // constructor did not return. No completed semantic owner is released.
        bindings.globalDelete(bindings.deleteContext, reservation);
        delete owner;
        throw;
    }
}
DObject* TransferReference(DObject*& destination, DObject* temporary) {
    if (temporary) temporary->AddRef();
    ReferenceCleanup cleanup{temporary};
    DObject* previous = destination;
    destination = temporary;
    if (temporary) temporary->AddRef();
    if (previous) previous->Release();
    DObject* result = destination;
    cleanup.Release();
    return result;
}
}

GeometryPropertiesAccess::GeometryPropertiesAccess(foundation::DObjectRegistry& registry,
    WidgetGeometryRecord& record) : DObject(registry), geometry(&record) {}
GeometryPropertiesAccess::~GeometryPropertiesAccess() noexcept(false) {
    ReferenceCleanup x{expressions[0]};
    ReferenceCleanup y{expressions[1]};
    ReferenceCleanup width{expressions[2]};
    ReferenceCleanup height{expressions[3]};
    height.Release();
    width.Release();
    y.Release();
    x.Release();
}
const char* GeometryPropertiesAccess::ClassName() const {
    return "PropertiesAccess";
}
void GeometryPropertiesAccess::BindHostDeletion(void* context,
    void (*callback)(void*, GeometryPropertiesAccess&)) {
    deletionContext_ = context;
    deleteObject_ = callback;
}
void GeometryPropertiesAccess::DeleteThis() {
    if (deleteObject_) deleteObject_(deletionContext_, *this);
    else delete this;
}
ChildPropertiesAccess::ChildPropertiesAccess(foundation::DObjectRegistry& registry,
    foundation::RawStorage& storage) : DObject(registry), children(&storage) {}
const char* ChildPropertiesAccess::ClassName() const {
    return "PropertiesAccess";
}
void ChildPropertiesAccess::BindHostDeletion(void* context,
    void (*callback)(void*, ChildPropertiesAccess&)) {
    deletionContext_ = context;
    deleteObject_ = callback;
}
void ChildPropertiesAccess::DeleteThis() {
    if (deleteObject_) deleteObject_(deletionContext_, *this);
    else delete this;
}
DObject* GetWidgetVisualObjectProperty(WidgetPropertiesAccess& access, std::int32_t index,
    WidgetObjectPropertyRuntime& bindings) {
    if (index == 2) {
        auto* parent = access.owner->parent;
        return parent ? bindings.properties(bindings.context, *parent) : nullptr;
    }
    if (index == 1) {
        if (access.firstReference) return access.firstReference;
        // Read the current owner after the allocation callback, matching the
        // original constructor argument capture at 005E0671.
        auto* temporary = CreateObject<GeometryPropertiesAccess>(
            [&access]() -> WidgetGeometryRecord& { return access.owner->properties.geometry; },
            36, bindings.visual);
        return TransferReference(access.firstReference, temporary);
    }
    if (index == 3) {
        if (access.secondReference) return access.secondReference;
        auto* temporary = CreateObject<ChildPropertiesAccess>(
            [&access]() -> foundation::RawStorage& { return access.owner->children; },
            20, bindings.visual);
        return TransferReference(access.secondReference, temporary);
    }
    return nullptr;
}
DObject* GetChildObjectProperty(ChildPropertiesAccess& access, std::int32_t index,
    WidgetObjectPropertyRuntime& bindings) {
    if (index < 0 || index >= access.children->count) return nullptr;
    auto** children = reinterpret_cast<WidgetLayoutNode**>(access.children->data);
    auto* child = children[index];
    return child ? bindings.properties(bindings.context, *child) : nullptr;
}
void DestroyGeometryPropertiesAccess(GeometryPropertiesAccess& access, std::uint32_t flags) {
    if (flags & 1) access.DeleteThis();
    else access.~GeometryPropertiesAccess();
}
void DestroyChildPropertiesAccess(ChildPropertiesAccess& access, std::uint32_t flags) {
    if (flags & 1) access.DeleteThis();
    else access.~ChildPropertiesAccess();
}
void PushVisualOwnerLua(WidgetPropertiesAccess& access, lua_State* state,
    WidgetObjectPropertyRuntime& bindings) {
    auto* owner = access.owner;
    if (owner) bindings.lua.apply(bindings.lua.context, *owner, state);
    else lua_pushnil(state);
}
int UnlinkWidgetLua(WidgetLayoutNode& node, lua_State*, WidgetObjectPropertyRuntime& bindings) {
    bindings.visual.layout.detach(bindings.visual.layout.context, node);
    return 0;
}
int MoveWidgetLuaToFront(WidgetLayoutNode& node, lua_State*, WidgetObjectPropertyRuntime& bindings) {
    bindings.moveToFront(bindings.context, node);
    return 0;
}
}
