#include "GuiButtonLifecycle.h"
#include <initializer_list>
#include <stdexcept>

namespace lrc::gui {
void ConstructGuiButtonRecord(GuiButtonControlRecord& button, GuiButtonLifecycleContext& context) {
    if (!context.eventNames || !context.soundNames)
        throw std::invalid_argument("GuiButton name providers are absent");
    ConstructBaseWidget(button.node, 0.0f, 0.0f, 5, context.hubs);
    button.node.virtualTable = 0x009ec4a0;
    button.upVisual = button.downVisual = button.hiliteVisual = button.grayedVisual = nullptr;
    button.properties.pressEventNameId = context.defaultPress;
    context.eventNames->AddRef(button.properties.pressEventNameId);
    button.properties.rclickEventNameId = context.defaultPress;
    context.eventNames->AddRef(button.properties.rclickEventNameId);
    button.properties.dblclickEventNameId = context.defaultDoubleClick;
    context.eventNames->AddRef(button.properties.dblclickEventNameId);
    button.properties.checked = 0;
    button.clickSound = -1;
    button.clickSound = context.soundNames->Acquire("ButtonClick");
}
void DestroyGuiButtonRecord(GuiButtonControlRecord& button, GuiButtonLifecycleContext& context) {
    button.node.virtualTable = 0x009ec4a0;
    for (auto** slot : {&button.upVisual, &button.downVisual, &button.hiliteVisual, &button.grayedVisual}) {
        if (*slot) {
            context.destruction.deletePolymorphic(context.destruction.context, *slot, 1);
            *slot = nullptr; // native clears after the deleting call
        }
    }
    if (button.clickSound != -1) context.soundNames->Release(button.clickSound);
    for (auto* id : {&button.properties.dblclickEventNameId, &button.properties.rclickEventNameId,
                    &button.properties.pressEventNameId}) {
        if (*id != -1) context.eventNames->Release(*id);
    }
    DestroyBaseWidget(button.node, context.destruction);
}
void SetGuiButtonLuaWrapperFlag(GuiButtonControlRecord& button, bool owned) {
    *reinterpret_cast<unsigned char*>(&button.untouchedScriptWord) = owned ? 1u : 0u;
}
}
