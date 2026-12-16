#pragma once
#include "GuiNodeProperties.h"
#include "GuiButtonPropertyFields.h"

namespace lrc::gui {
class GuiButton;
// Fresh DObject descriptor with reference count zero. The actual Button owner
// caches this pair via PropertyCache and clears it before tail/prefix teardown.
// Metadata borrows descriptor storage; object-value pushes borrow the Button.
GuiNodePropertyDescriptor createGuiButtonPropertyDescriptor(GuiButton&);
}
