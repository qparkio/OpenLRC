#include "GuiButtonPropertyFields.h"
#include "WidgetProperties.h"

namespace lrc::gui {
namespace {
std::int32_t* EventNameField(GuiButtonPropertyFields& fields, std::int32_t index) {
    switch (index) {
    case 8: return &fields.pressEventNameId;
    case 9: return &fields.rclickEventNameId;
    case 10: return &fields.dblclickEventNameId;
    default: return nullptr;
    }
}
const std::int32_t* EventNameField(const GuiButtonPropertyFields& fields, std::int32_t index) {
    switch (index) {
    case 8: return &fields.pressEventNameId;
    case 9: return &fields.rclickEventNameId;
    case 10: return &fields.dblclickEventNameId;
    default: return nullptr;
    }
}
}

std::int32_t GuiButtonPropertyCount() { return 12; }
std::int32_t GuiButtonPropertyType(std::int32_t index) {
    if (index >= 8 && index <= 10) return 6; // String
    if (index == 11) return 1; // Boolean
    return WidgetPropertyType(index);
}
const char* GuiButtonPropertyName(std::int32_t index) {
    switch (index) {
    case 8: return "pressEventName";
    case 9: return "rclickEventName";
    case 10: return "dblclickEventName";
    case 11: return "checked";
    default: return WidgetPropertyName(index);
    }
}
const char* ReadGuiButtonEventNameProperty(const GuiButtonPropertyFields& fields,
    std::int32_t index, foundation::GlobalNameMap*& eventNames) {
    const auto* field = EventNameField(fields, index);
    return field ? eventNames->Name(*field) : nullptr;
}
bool WriteGuiButtonEventNameProperty(GuiButtonPropertyFields& fields,
    std::int32_t index, const char* value, foundation::GlobalNameMap*& eventNames) {
    auto* field = EventNameField(fields, index);
    if (!field) return false;
    const auto previous = *field;
    const auto acquired = eventNames->Acquire(value);
    *field = acquired;
    // Native captures the old ID before Acquire, then reloads 009A1E24 after
    // the new ID is stored. Do not pin the earlier provider or reread old ID.
    if (previous != -1) eventNames->Release(previous);
    return true;
}
std::uint32_t ReadGuiButtonCheckedProperty(const GuiButtonPropertyFields& fields,
    std::int32_t index) {
    return index == 11 ? fields.checked : 0;
}
bool WriteGuiButtonCheckedProperty(GuiButtonPropertyFields& fields,
    std::int32_t index, std::uint32_t value) {
    if (index != 11) return false;
    fields.checked = static_cast<std::uint8_t>(value);
    return true;
}
}
