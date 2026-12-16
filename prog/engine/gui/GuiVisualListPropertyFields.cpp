#include "GuiVisualListPropertyFields.h"
#include "WidgetProperties.h"

namespace lrc::gui {
namespace {
std::uint8_t* BooleanField(const GuiVisualListPropertyFields& fields, std::int32_t index) {
    switch (index) {
    case 14: return &fields.keepSelection;
    case 15: return &fields.multiselect;
    case 16: return &fields.enableDragOrdering;
    case 19: return &fields.vertical;
    case 20: return &fields.centerSelection;
    case 26: return &fields.disableSelection;
    default: return nullptr;
    }
}
float* RealField(const GuiVisualListPropertyFields& fields, std::int32_t index) {
    switch (index) {
    case 12: return &fields.delayTime;
    case 13: return &fields.stepScroll;
    case 21: return &fields.scrollSpeed;
    case 22: return &fields.scrollSpeedRangeFactor;
    case 23: return &fields.activationOnTime;
    case 24: return &fields.activationOffTime;
    case 25: return &fields.slowSelectThreshold;
    default: return nullptr;
    }
}
// Native LEA/INC wraps the x86 word; avoid signed-overflow UB in the host.
std::int32_t OffsetIndex(std::int32_t index, std::uint32_t offset) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(index) + offset);
}
}

std::int32_t GuiVisualListPropertyCount() { return 27; }
std::int32_t GuiVisualListPropertyType(std::int32_t index) {
    if (index < 8 || index > 26) return WidgetPropertyType(index);
    switch (index) {
    case 8: case 9: case 10: case 17: case 18: return 7;
    case 11: return 2;
    case 12: case 13: case 21: case 22: case 23: case 24: case 25: return 3;
    default: return 1;
    }
}
const char* GuiVisualListPropertyName(std::int32_t index) {
    static constexpr const char* names[]{
        "fixedItemHeight", "itemSpacing", "borderSize", "selectedItem", "delayTime",
        "stepScroll", "keepSelection", "multiselect", "enableDragOrdering", "selection",
        "items", "vertical", "centerSelection", "scrollSpeed", "scrollSpeedRangeFactor",
        "activationOnTime", "activationOffTime", "slowSelectThreshold", "disableSelection"
    };
    return index >= 8 && index <= 26 ? names[index - 8] : WidgetPropertyName(index);
}
std::uint32_t ReadGuiVisualListBooleanProperty(const GuiVisualListPropertyFields& fields,
    std::int32_t index) {
    const auto* field = BooleanField(fields, index);
    return field ? *field : 0;
}
bool WriteGuiVisualListBooleanProperty(GuiVisualListPropertyFields& fields, std::int32_t index,
    std::uint32_t value, GuiVisualListPropertyOperations& operations) {
    auto* field = BooleanField(fields, index);
    if (!field) return false;
    if (index == 15) {
        // 005EEEEC resets +200, unselects using the OLD multiselect byte,
        // then stores. Real callback failures leave the old byte intact.
        operations.resetSelectionAnchor();
        operations.unselectAll();
    }
    *field = static_cast<std::uint8_t>(value);
    if (index == 14) operations.resetSelectionAnchor(); // 005EEF14 stores before reset
    return true;
}
std::int32_t ReadGuiVisualListIntegerProperty(std::int32_t index,
    const GuiVisualListPropertyOperations& operations) {
    return index == 11 ? OffsetIndex(operations.selectedIndex(), 1) : 0;
}
bool WriteGuiVisualListIntegerProperty(std::int32_t index, std::int32_t value,
    GuiVisualListPropertyOperations& operations) {
    if (index != 11) return false;
    operations.unselectAll(); // 005EDD00 clears even if the subsequent index is invalid
    operations.selectIndex(OffsetIndex(value, 0xffffffffu), true);
    return true;
}
float ReadGuiVisualListRealProperty(const GuiVisualListPropertyFields& fields, std::int32_t index) {
    const auto* field = RealField(fields, index);
    return field ? *field : 0.0f;
}
bool WriteGuiVisualListRealProperty(GuiVisualListPropertyFields& fields, std::int32_t index,
    float value, GuiVisualListPropertyOperations& operations) {
    auto* field = RealField(fields, index);
    if (!field) return false;
    *field = value;
    if (index == 23 || index == 24) operations.refreshActivationState();
    return true;
}
WidgetGeometryExpression* GuiVisualListDistanceProperty(const GuiVisualListPropertyFields& fields,
    std::int32_t index) {
    switch (index) {
    case 8: return &fields.fixedItemHeight;
    case 9: return &fields.itemSpacing;
    case 10: return &fields.borderSize;
    default: return nullptr;
    }
}
}
