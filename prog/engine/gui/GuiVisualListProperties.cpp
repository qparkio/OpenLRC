#include "GuiVisualListProperties.h"
#include "GuiNodeLua.h"
#include "GuiVisualLua.h"
#include "GuiDistanceLua.h"
#include <array>
#include <cstdlib>
#include <cstring>
#include <stdexcept>

namespace lrc::gui {
namespace {
using dagor::script::PropertyAccess;
using dagor::script::PropertyCache;
using dagor::script::PropertyType;
using foundation::DObject;

// 005DF72C: metadata retains a borrowed embedded expression, not its owner.
// Do not call standalone pushGuiDistanceLua: that wrapper deletes expressions.
class DistanceAccess final : public DObject, public PropertyAccess {
public:
    DistanceAccess(foundation::DObjectRegistry& registry, WidgetGeometryExpression& value)
        : DObject(registry), value_(value) {}
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return 7; }
    PropertyType type(int index) const override {
        return index >= 0 && index < 7 ? PropertyType::Real : PropertyType::Missing;
    }
    const char* name(int index) const override {
        return index >= 0 && index < 7 ? GuiDistanceFields[index].name : nullptr;
    }
    float getReal(int index) const override {
        if (index < 0 || index >= 7) throw std::out_of_range("GuiVisualList distance property index");
        return value_.*GuiDistanceFields[index].member;
    }
    bool setReal(int index, float value) override {
        if (index < 0 || index >= 7) return false;
        value_.*GuiDistanceFields[index].member = value;
        return true;
    }
private:
    WidgetGeometryExpression& value_;
};

// 005E03EC / 005E03C4: stable live array-header borrow, then actual visual +24.
// Host storage contains host pointers; its count remains a full signed DWORD.
class VisualArrayAccess final : public DObject, public PropertyAccess {
public:
    VisualArrayAccess(foundation::DObjectRegistry& registry, foundation::RawStorage& values,
        GuiVisualListPropertyOwner& owner) : DObject(registry), values_(values), owner_(owner) {}
    const char* ClassName() const override { return "PropertiesAccess"; }
    bool isArray() const override { return true; }
    int count() const override { return values_.count; }
    PropertyType type(int) const override { return PropertyType::Object; }
    const char* name(int) const override { return nullptr; }
    int find(const char* text) const override {
        if (!text || !*text) return -1;
        char* end = nullptr;
        const auto index = std::strtol(text, &end, 10);
        return *end ? -1 : static_cast<int>(index);
    }
    PropertyAccess* getObject(int index) const override {
        if (index < 0 || index >= values_.count) return nullptr;
        if (!values_.data) throw std::logic_error("GuiVisualList nonempty property array has no storage");
        GuiVisual* visual = nullptr;
        std::memcpy(&visual, values_.data + static_cast<std::size_t>(index) * sizeof(visual), sizeof(visual));
        return visual ? &owner_.visualProperties(*visual) : nullptr;
    }
private:
    foundation::RawStorage& values_;
    GuiVisualListPropertyOwner& owner_;
};

// Portable semantic composition: native descriptor reservation is 0x34, not
// sizeof(this). Node supplies its real property graph/cache; this owns only the
// five tail metadata caches, in native teardown order 30,2C,28,24,20.
class ListAccess final : public DObject, public PropertyAccess {
public:
    explicit ListAccess(GuiVisualListPropertyOwner& owner)
        : DObject(owner.propertyNode().context().descriptors), owner_(owner) {
        const auto inherited = createGuiNodePropertyDescriptor(owner.propertyNode());
        if (!inherited.access || !inherited.owner)
            throw std::logic_error("GuiVisualList inherited property factory returned no descriptor");
        base_.reset(inherited.access, inherited.owner);
    }
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return GuiVisualListPropertyCount(); }
    PropertyType type(int index) const override {
        return static_cast<PropertyType>(GuiVisualListPropertyType(index));
    }
    const char* name(int index) const override { return GuiVisualListPropertyName(index); }
    bool getBoolean(int index) const override {
        return index >= 8 ? ReadGuiVisualListBooleanProperty(owner_.propertyFields(), index) != 0
                          : base_.get()->getBoolean(index);
    }
    bool setBoolean(int index, bool value) override {
        return index >= 8 ? WriteGuiVisualListBooleanProperty(owner_.propertyFields(), index, value, owner_)
                          : base_.get()->setBoolean(index, value);
    }
    int getInteger(int index) const override {
        return index >= 8 ? ReadGuiVisualListIntegerProperty(index, owner_) : base_.get()->getInteger(index);
    }
    bool setInteger(int index, int value) override {
        return index >= 8 ? WriteGuiVisualListIntegerProperty(index, value, owner_)
                          : base_.get()->setInteger(index, value);
    }
    float getReal(int index) const override {
        return index >= 8 ? ReadGuiVisualListRealProperty(owner_.propertyFields(), index)
                          : base_.get()->getReal(index);
    }
    bool setReal(int index, float value) override {
        return index >= 8 ? WriteGuiVisualListRealProperty(owner_.propertyFields(), index, value, owner_)
                          : base_.get()->setReal(index, value);
    }
    const char* getString(int index) const override { return base_.get()->getString(index); }
    bool setString(int index, const char* value) override { return base_.get()->setString(index, value); }
    PropertyAccess* getObject(int index) const override {
        if (index < 8) return base_.get()->getObject(index);
        int slot = -1;
        switch (index) {
        case 18: slot = 0; break; // descriptor +20
        case 17: slot = 1; break; // +24
        case 8: slot = 2; break;  // +28
        case 9: slot = 3; break;  // +2C
        case 10: slot = 4; break; // +30
        default: return nullptr;
        }
        auto& cache = tail_[slot];
        if (!cache.get()) {
            auto& registry = owner_.propertyNode().context().descriptors;
            if (index == 17 || index == 18) {
                auto& values = index == 18 ? owner_.propertyItems() : owner_.propertySelection();
                auto* access = new VisualArrayAccess(registry, values, owner_);
                cache.reset(access, access);
            } else {
                auto* distance = GuiVisualListDistanceProperty(owner_.propertyFields(), index);
                if (!distance) throw std::logic_error("GuiVisualList embedded distance mapping failed");
                auto* access = new DistanceAccess(registry, *distance);
                cache.reset(access, access);
            }
        }
        return cache.get();
    }
    // Inherit +70 metadata push. Only +7C dispatches the genuine derived owner
    // wrapper; native 00602E48 borrows descriptor +1C, never AddRefs the widget.
    void pushObjectLua(lua_State* state) override { owner_.pushPropertyOwnerLua(state); }
private:
    GuiVisualListPropertyOwner& owner_;
    PropertyCache base_;
    mutable std::array<PropertyCache, 5> tail_;
};
}

GuiNodePropertyDescriptor createGuiVisualListPropertyDescriptor(GuiVisualListPropertyOwner& owner) {
    auto* descriptor = new ListAccess(owner);
    return {descriptor, descriptor};
}
}
