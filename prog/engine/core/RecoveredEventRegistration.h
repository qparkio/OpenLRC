#pragma once
#include "UserInputRegistration.h"

namespace lrc::events {
enum class HierarchyEventName : std::uint32_t {
    RecalculateGuiRectangle, RenderGuiNode, GuiHide, GuiUnhide,
    GuiMouse, GuiProcessMouse, SetMouseCapture, ReleaseMouseCapture,
    GuiKeyboard, GuiProcessKeyboard, GuiJoystick, SetKeyboardFocus,
    ReleaseKeyboardFocus, GuiHiliteOn, GuiHiliteOff, TimeStep, HubPreList, HubOtherList, Count
};
struct EventHierarchyState {
    std::uint32_t initializationWords[2]{}; // 009A1DCC / 009A1DD0
    std::array<std::int32_t, static_cast<unsigned>(HierarchyEventName::Count)> ids{}; // 009A1DDC..009A1E20
    foundation::GlobalNameStorage* guiNames = nullptr; // actual 36-byte 009A1E2C record
    foundation::ContainerAllocator* guiRecordOwner = nullptr;
    input::InputEventNameMap& eventNames; // shared actual 009A1E24 record, also used by UserInput
    input::InputNameAllocators allocators;
    input::DriverExitRegistration exitRegistration;
    struct ExitBinding {EventHierarchyState* state; HierarchyEventName name;};
    std::array<ExitBinding, static_cast<unsigned>(HierarchyEventName::Count)> exits{};
};
const char* HierarchyEventClassName(HierarchyEventName);
void InitializeEventHierarchy(EventHierarchyState&); // 006E62F0
void ReleaseHierarchyEventType(EventHierarchyState&, HierarchyEventName); // 006E6F8C..006E7124, stride24
// Host owner cleanup, composed from recovered entry destruction and allocator
// release. Native static class destructors do not delete either singleton map.
void DestroyHierarchyGuiNames(EventHierarchyState&);
} // namespace lrc::events
