#include "GuiNodeProperties.h"
#include "GuiNodeLua.h"
#include "GuiDistanceLua.h"
#include "WidgetProperties.h"
#include "WidgetPropertyCache.h"
#include "ScriptSys/LuaProperties.h"
#include <cstdlib>
#include <stdexcept>

namespace lrc::gui {
namespace {
using dagor::script::PropertyAccess;
using dagor::script::PropertyCache;
using dagor::script::PropertyType;
using foundation::DObject;

GuiNode& Resolve(GuiNodeLuaContext& context, WidgetEventFallbackRecord& record) {
    const auto found = context.nodes.find(&record);
    if (found == context.nodes.end() || !found->second)
        throw std::logic_error("GuiNode property graph contains an unmapped node");
    return *found->second;
}
DObject* NodeProperties(void* context, WidgetEventFallbackRecord& record) {
    auto& access = Resolve(*static_cast<GuiNodeLuaContext*>(context), record).properties();
    auto* owner = dynamic_cast<DObject*>(&access);
    if (!owner) throw std::logic_error("GuiNode properties lack a DObject descriptor owner");
    return owner;
}
void PushNode(void* context, WidgetEventFallbackRecord& record, lua_State* lua) {
    pushGuiNodeLua(lua, &Resolve(*static_cast<GuiNodeLuaContext*>(context), record));
}
void DeleteReservation(void* context, void* reservation) {
    auto& allocator = *static_cast<foundation::ContainerAllocator*>(context);
    allocator.release(allocator.context, reservation);
}

// Each semantic adapter owns only itself. Native cache owners retain their
// borrowed record/expression pointers and are released by DestroyBaseWidget.
class DistanceAccess final : public DObject, public PropertyAccess {
public:
    DistanceAccess(foundation::DObjectRegistry& registry, WidgetGeometryExpression& value)
        : DObject(registry), value_(value) {}
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return 7; }
    PropertyType type(int i) const override { return i >= 0 && i < 7 ? PropertyType::Real : PropertyType::Missing; }
    const char* name(int i) const override { return i >= 0 && i < 7 ? GuiDistanceFields[i].name : nullptr; }
    float getReal(int i) const override {
        if (i < 0 || i >= 7) throw std::out_of_range("GuiNode embedded distance index");
        return value_.*GuiDistanceFields[i].member;
    }
    bool setReal(int i, float value) override {
        if (i < 0 || i >= 7) return false;
        value_.*GuiDistanceFields[i].member = value;
        return true;
    }
private:
    WidgetGeometryExpression& value_;
};

class RectangleAccess final : public DObject, public PropertyAccess {
public:
    RectangleAccess(foundation::DObjectRegistry& registry, GeometryPropertiesAccess& native)
        : DObject(registry), registry_(registry), native_(native) {}
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return 10; }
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
        if (!native_.expressions[i]) {
            auto& geometry = *native_.geometry;
            WidgetGeometryExpression* values[]{&geometry.x, &geometry.y, &geometry.width, &geometry.height};
            auto* access = new DistanceAccess(registry_, *values[i]);
            access->AddRef();
            native_.expressions[i] = access;
        }
        auto* access = dynamic_cast<PropertyAccess*>(native_.expressions[i]);
        if (!access) throw std::logic_error("GuiNode embedded distance descriptor has no PropertyAccess facade");
        return access;
    }
    int getInteger(int i) const override {
        if (i != 4 && i != 5) throw std::out_of_range("GuiNode rectangle alignment index");
        const auto mode = (native_.geometry->anchorFlags >> (i == 4 ? 0 : 2)) & 3;
        return mode == 0 ? -1 : mode == 2 ? 1 : 0;
    }
    bool setInteger(int i, int value) override {
        if (i != 4 && i != 5) return false;
        const unsigned shift = i == 4 ? 0 : 2;
        const unsigned mode = value < 0 ? 0 : value == 0 ? 1 : 2;
        auto& flags = native_.geometry->anchorFlags;
        flags = (flags & ~(3u << shift)) | (mode << shift);
        return true;
    }
    float getReal(int i) const override {
        const auto& rect = native_.geometry->rectangle;
        switch (i) { case 6: return rect.x; case 7: return rect.y;
            case 8: return rect.width; case 9: return rect.height; }
        throw std::out_of_range("GuiNode measured rectangle index");
    }
private:
    foundation::DObjectRegistry& registry_;
    GeometryPropertiesAccess& native_;
};

class ChildrenAccess final : public DObject, public PropertyAccess {
public:
    ChildrenAccess(foundation::DObjectRegistry& registry, ChildPropertiesAccess& native,
        WidgetPropertyCacheRuntime& runtime) : DObject(registry), native_(native), runtime_(runtime) {}
    const char* ClassName() const override { return "PropertiesAccess"; }
    bool isArray() const override { return true; } // 00525288
    bool readLua(lua_State* state, dagor::script::LuaPropertyCodec* codec) override {
        return dagor::script::readArrayProperty(state, *this, codec); // 00707210: count before element lookup
    }
    bool writeLua(lua_State* state, dagor::script::LuaPropertyCodec* codec) override {
        return dagor::script::writeArrayProperty(state, *this, codec); // 00707A8C: count is read-only
    }
    int count() const override { return native_.children->count; } // 00806A7C
    PropertyType type(int) const override { return PropertyType::Object; } // 00806A84
    const char* name(int) const override { return nullptr; }
    int find(const char* text) const override { // 007071CC: decimal index, no bounds check
        if (!text || !*text) return -1;
        char* end = nullptr;
        const auto index = std::strtol(text, &end, 10);
        return *end ? -1 : static_cast<int>(index);
    }
    PropertyAccess* getObject(int i) const override {
        auto* owner = GetWidgetChildObjectProperty(native_, i, runtime_);
        if (!owner) return nullptr;
        auto* access = dynamic_cast<PropertyAccess*>(owner);
        if (!access) throw std::logic_error("GuiNode child descriptor has no PropertyAccess facade");
        return access;
    }
private:
    ChildPropertiesAccess& native_;
    WidgetPropertyCacheRuntime& runtime_;
};

class NodeAccess final : public DObject, public PropertyAccess {
public:
    explicit NodeAccess(GuiNode& node) : DObject(node.context().descriptors), node_(node),
        objects_(&node.context().destruction.globalDelete), runtime_{node.context().descriptors,
            objects_, node.context().strings, objects_, DeleteReservation,
            &node.context(), NodeProperties, PushNode} {
        // The published context supplies one explicit host object allocator via
        // destruction.globalDelete. Native current allocator/global-delete
        // replacement and original x86 descriptor layout are not asserted here.
        if (!objects_->allocate || !objects_->release)
            throw std::logic_error("GuiNode descriptor allocator services are missing");
        cache_ = dynamic_cast<WidgetPropertyCache*>(AcquireWidgetPropertyCache(node.record(), runtime_));
        if (!cache_) throw std::runtime_error("GuiNode property cache allocation/type failure");
    }
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return 8; }
    PropertyType type(int i) const override { return static_cast<PropertyType>(WidgetPropertyType(i)); }
    const char* name(int i) const override { return WidgetPropertyName(i); }
    bool getBoolean(int i) const override { return ReadWidgetBooleanProperty(node_.record(), i) != 0; }
    bool setBoolean(int i, bool value) override { return WriteWidgetBooleanProperty(node_.record(), i, value); }
    const char* getString(int i) const override {
        return ReadWidgetNameProperty(node_.record(), i, node_.context().destruction.objectNames);
    }
    bool setString(int i, const char* value) override {
        return WriteWidgetNameProperty(node_.record(), i, value, node_.context().destruction.objectNames);
    }
    PropertyAccess* getObject(int i) const override {
        auto* object = GetCachedWidgetObjectProperty(*cache_, i, runtime_);
        if (!object) return nullptr;
        if (i == 2) {
            auto* access = dynamic_cast<PropertyAccess*>(object);
            if (!access) throw std::logic_error("GuiNode parent descriptor has no PropertyAccess facade");
            return access;
        }
        if (i == 1 && !rectangle_.get()) {
            auto* native = dynamic_cast<GeometryPropertiesAccess*>(object);
            if (!native) throw std::logic_error("GuiNode rectangle cache type mismatch");
            auto* access = new RectangleAccess(node_.context().descriptors, *native);
            rectangle_.reset(access, access);
        }
        if (i == 3 && !children_.get()) {
            auto* native = dynamic_cast<ChildPropertiesAccess*>(object);
            if (!native) throw std::logic_error("GuiNode child cache type mismatch");
            auto* access = new ChildrenAccess(node_.context().descriptors, *native, runtime_);
            children_.reset(access, access);
        }
        return i == 1 ? rectangle_.get() : i == 3 ? children_.get() : nullptr;
    }
    // Native +70 keeps the descriptor metadata wrapper (005D35A0).
    // Only object-value +7C pushes its borrowed node owner (005E03A4).
    void pushObjectLua(lua_State* lua) override { PushCachedWidgetOwnerLua(*cache_, lua, runtime_); }
private:
    GuiNode& node_;
    foundation::ContainerAllocator* objects_;
    mutable WidgetPropertyCacheRuntime runtime_;
    WidgetPropertyCache* cache_ = nullptr; // borrowed from record +19C, not a node reference
    mutable PropertyCache rectangle_, children_;
};
}
GuiNodePropertyDescriptor createGuiNodePropertyDescriptor(GuiNode& node) {
    auto* access = new NodeAccess(node);
    return {access, access};
}
}
