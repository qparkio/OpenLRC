#pragma once
#include "../ScriptSys/PropertyAccess.h"
#include "../recovery/foundation_dobject.h"

namespace lrc::gui {
class GuiNode;
struct GuiNodePropertyDescriptor {
    dagor::script::PropertyAccess* access;
    foundation::DObject* owner;
};
// Fresh host facade, reference count zero: cache the pair with PropertyCache.
// Node and context must outlive every borrowed Lua property wrapper. Native
// WidgetPropertyCache storage remains owned by the record's +19C slot.
GuiNodePropertyDescriptor createGuiNodePropertyDescriptor(GuiNode&);
}
