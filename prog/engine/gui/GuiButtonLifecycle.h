#pragma once
#include "GuiButtonControl.h"
#include "WidgetConstruction.h"
#include "WidgetDestruction.h"

namespace lrc::gui {
struct GuiButtonLifecycleContext {
    events::EventHubRuntime& hubs;
    foundation::GlobalNameMap*& eventNames; // current 009A1E24
    foundation::GlobalNameMap*& soundNames; // current 00933424
    std::int32_t& defaultPress; // 00933C00, reread for right-click
    std::int32_t& defaultDoubleClick; // 00933C04
    WidgetDestructionContext& destruction;
};
// Complete 0x1D4 record; construction leaves padding/script words untouched.
// Old-CRT constructor/destructor unwind and deleting-wrapper ABI are separate.
void ConstructGuiButtonRecord(GuiButtonControlRecord&, GuiButtonLifecycleContext&); // 00600EEC
void DestroyGuiButtonRecord(GuiButtonControlRecord&, GuiButtonLifecycleContext&); // 005FFE8C
void SetGuiButtonLuaWrapperFlag(GuiButtonControlRecord&, bool owned); // +1D0 low byte
}
