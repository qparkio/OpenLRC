#pragma once
#include "GuiVisualListCore.h"
#include "WidgetCapture.h"
#include "WidgetFocus.h"
#include "../core/UserInputEvents.h"
#include "../core/RecoveredDerivedEvents.h"

namespace lrc::gui {
struct GuiVisualListControlClasses {
    std::int32_t& timeStep;       // 009A1E18
    std::int32_t& keyboard;       // 009A1E00
    std::int32_t& mouse;          // 009A1DF0
    std::int32_t& hidden;         // 009A1DE4
    std::int32_t& itemChosen;     // 00933BCC
    std::int32_t& itemClicked;    // 00933BD0
    std::int32_t& itemDoubleClicked; // 00933BD4
};
// Borrowed services for the SAME complete 0x380 owner used by core/layout.
// Callbacks represent actual native virtual operations; an absent endpoint
// throws when its branch is reached. Native proven RET-only visual slots are
// admitted only by an explicit adapter for that exact family.
struct GuiVisualListControlContext {
    GuiVisualListCoreContext& events;
    input::InputEventTypes& inputClasses;
    WidgetCaptureContext& capture;
    WidgetFocusContext& focus;
    GuiVisualListControlClasses classes;
    void* services;
    std::uint32_t (*keyboardButtons)(void*, input::ButtonState&); // snapshot +08
    bool (*hitTest)(void*, void* tester, GuiVisualListRecord&,
                    const std::array<float, 2>& position, std::int32_t recursive);
    void (*setActivation)(void*, GuiVisual&, float); // visual +20, actual operation
    void (*scrollUp)(void*, GuiVisualListRecord&, float); // list +60
    void (*scrollDown)(void*, GuiVisualListRecord&, float); // list +64
};
// Stable semantic callback endpoint, not a native vtable overlay. Must remain
// alive through DestroyGuiVisualListRecord, including its base hub teardown.
class GuiVisualListControl {
public:
    GuiVisualListControl(GuiVisualListCore&, GuiVisualListControlContext&);
    GuiVisualListControl(const GuiVisualListControl&) = delete;
    GuiVisualListControl& operator=(const GuiVisualListControl&) = delete;
    void InitializeHandlers(); // 005FFA30: four ordered appends, repeats duplicate
    std::int32_t HandleTimeStep(events::TimeStepEventRecord&); // 005F1ACC
    std::int32_t HandleKeyboard(input::InputEvent&); // 005EFF58
    std::int32_t HandleMouse(input::InputEvent&); // 005F0688
    std::int32_t HandleHidden(events::EventRecord&); // 005F21B0
    void ExecuteKey(); // 005F0110, uses stored key/modifier snapshot
    void SelectRange(std::int32_t first, std::int32_t last); // +9C/005EE54C
private:
    GuiVisualListCore& core_;
    GuiVisualListRecord& record_;
    GuiVisualListControlContext& context_;
    bool IsAction(const input::InputEvent&, input::InputEventName) const;
    std::uint32_t KeyboardButtons(input::InputEvent&);
    bool Hit(input::InputEvent&);
    void Emit(std::int32_t, GuiVisual*, std::int32_t);
    void Scroll(bool up, float amount);
    float ScrollTarget();
    void UpdateScroll(float dt);
    static std::int32_t TimeCallback(void*, events::EventRecord&, events::EventHubStorage&);
    static std::int32_t KeyboardCallback(void*, events::EventRecord&, events::EventHubStorage&);
    static std::int32_t MouseCallback(void*, events::EventRecord&, events::EventHubStorage&);
    static std::int32_t HiddenCallback(void*, events::EventRecord&, events::EventHubStorage&);
};
// StdGuiBoxVisual 009E9060 +20 = 004010C4, a genuine RET 4 operation.
// Rejects every other visual family; does not fabricate a generic activation.
void ApplyGuiVisualListBoxActivation(void*, GuiVisual&, float);
}
