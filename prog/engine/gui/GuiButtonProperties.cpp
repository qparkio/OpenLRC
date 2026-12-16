#include "GuiButtonProperties.h"
#include "GuiButtonLua.h"
#include <stdexcept>

namespace lrc::gui {
namespace {
using dagor::script::PropertyAccess;
using dagor::script::PropertyCache;
using dagor::script::PropertyType;

// Host facade over the actual full-record owner. Native 00600ECC derives one
// descriptor from the Node cache; this composition retains a private semantic
// Node facade instead. Native descriptor size/vtable allocation parity is not
// asserted: the reused cache retains its existing 28-byte reservation policy.
class ButtonAccess final : public foundation::DObject, public PropertyAccess {
public:
    explicit ButtonAccess(GuiButton& owner)
        : DObject(owner.context().descriptors), owner_(owner) {
        // Construct the inherited facade directly. Calling owner.properties()
        // here would recurse into this derived descriptor factory.
        const auto inherited = createGuiNodePropertyDescriptor(static_cast<GuiNode&>(owner));
        if (!inherited.access || !inherited.owner)
            throw std::logic_error("GuiButton inherited property factory returned no descriptor");
        base_.reset(inherited.access, inherited.owner);
    }
    const char* ClassName() const override { return "PropertiesAccess"; }
    int count() const override { return GuiButtonPropertyCount(); }
    PropertyType type(int index) const override {
        return static_cast<PropertyType>(GuiButtonPropertyType(index));
    }
    const char* name(int index) const override { return GuiButtonPropertyName(index); }

    bool getBoolean(int index) const override {
        if (index == 11) return ReadGuiButtonCheckedProperty(fields(), index) != 0;
        return base_.get()->getBoolean(index);
    }
    bool setBoolean(int index, bool value) override {
        if (index == 11) return WriteGuiButtonCheckedProperty(fields(), index, value);
        return base_.get()->setBoolean(index, value);
    }
    const char* getString(int index) const override {
        if (index >= 8 && index <= 10)
            return ReadGuiButtonEventNameProperty(fields(), index, eventNames());
        return base_.get()->getString(index);
    }
    bool setString(int index, const char* value) override {
        if (index >= 8 && index <= 10)
            return WriteGuiButtonEventNameProperty(fields(), index, value, eventNames());
        return base_.get()->setString(index, value);
    }
    PropertyAccess* getObject(int index) const override {
        // Cached rectangle/embedded distances/children remain genuinely owned
        // by Node cache composition; parent/child mapping uses virtual properties
        // on the actual GuiNode/GuiButton facades in the bound context.
        return base_.get()->getObject(index);
    }
    // Inherited pushLua is native +70 metadata (005D35A0), not the Button.
    // Only +7C returns the borrowed derived owner (00602E48 -> owner +18).
    void pushObjectLua(lua_State* state) override { pushGuiButtonLua(state, &owner_); }
private:
    GuiButtonPropertyFields& fields() const noexcept {
        return owner_.buttonRecord().properties;
    }
    foundation::GlobalNameMap*& eventNames() const noexcept {
        // Use the owner lifecycle's current event-name slot: construction and
        // final name release use this same configured provider, not sound names.
        return owner_.buttonContext().lifecycle.eventNames;
    }
    GuiButton& owner_; // borrowed; never AddRef the non-DObject widget
    PropertyCache base_; // destroyed before the owner destroys its native cache
};
}

GuiNodePropertyDescriptor createGuiButtonPropertyDescriptor(GuiButton& owner) {
    auto* descriptor = new ButtonAccess(owner);
    return {descriptor, descriptor}; // fresh DObject count zero; owner caches pair
}
}
