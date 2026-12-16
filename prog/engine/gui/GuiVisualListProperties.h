#pragma once
#include "GuiNodeProperties.h"
#include "GuiVisualListPropertyFields.h"
#include "../recovery/foundation_containers.h"

namespace lrc::gui {
class GuiVisual;
// Core integration contract. The concrete GuiVisualList facade implements this
// against its live full-record owner; no independent owning widget is created.
class GuiVisualListPropertyOwner : public GuiVisualListPropertyOperations {
public:
    virtual GuiNode& propertyNode() = 0;
    virtual GuiVisualListPropertyFields& propertyFields() = 0;
    // Host pointer-size arrays of GuiVisual*, with native DWORD/signed count.
    // Header addresses stay stable for the owner's lifetime. items owns visuals;
    // selection aliases them. The property facade owns neither storage nor items.
    virtual foundation::RawStorage& propertyItems() = 0;
    virtual foundation::RawStorage& propertySelection() = 0;
    virtual dagor::script::PropertyAccess& visualProperties(GuiVisual&) = 0; // actual visual +24
    virtual void pushPropertyOwnerLua(lua_State*) = 0; // +7C: genuine derived owner
};

// Fresh descriptor with DObject refcount zero. Actual facade caches this pair
// using PropertyCache. Node, fields, arrays and visual metadata are borrowed;
// descriptor references never retain the non-DObject widget or visuals.
// +70 remains metadata; +7C calls pushPropertyOwnerLua. Embedded distances are
// metadata adapters, never standalone pushGuiDistanceLua/delete owners.
GuiNodePropertyDescriptor createGuiVisualListPropertyDescriptor(GuiVisualListPropertyOwner&);
}
