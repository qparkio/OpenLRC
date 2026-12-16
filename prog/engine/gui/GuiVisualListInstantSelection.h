#pragma once
#include "GuiVisualListCore.h"
namespace lrc::gui {
// Native 005F6304: virtual clear -> snapshot -> original selection wrapper.
// Callback must perform real selectItem argument decoding/selection, including
// its optional scroll argument. Errors propagate; tail runs only on return.
using GuiVisualListSelectionDelegate = void (*)(void*, GuiVisualListCore&);
void InstantSelectGuiVisualList(GuiVisualListCore&, GuiVisualListCoreContext&,
    void* selectionServices, GuiVisualListSelectionDelegate);
}
