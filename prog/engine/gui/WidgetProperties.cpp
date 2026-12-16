#include "WidgetProperties.h"

namespace lrc::gui {

std::int32_t WidgetPropertyType(std::int32_t index) {
    switch (index) {
    case 0:
        return 6;
    case 1:
    case 2:
    case 3:
        return 7;
    case 4:
    case 5:
    case 6:
    case 7:
        return 1;
    default:
        return 0;
    }
}

const char* WidgetPropertyName(std::int32_t index) {
    constexpr const char* names[]{
        "name", "rect", "parent", "child", "hidden", "pressed", "hilited", "grayed"
    };
    return index >= 0 && index < 8 ? names[index] : nullptr;
}

std::uint32_t ReadWidgetBooleanProperty(const WidgetEventFallbackRecord& widget,
    std::int32_t index) {
    if (index < 4 || index > 7) {
        return 0;
    }
    return (widget.flagsF8 & (1u << (index - 4))) != 0;
}

const char* ReadWidgetNameProperty(const WidgetEventFallbackRecord& widget,
    std::int32_t index, foundation::GlobalNameMap*& names) {
    return index == 0 ? names->Name(static_cast<std::int32_t>(widget.opaque190)) : nullptr;
}

bool WriteWidgetBooleanProperty(WidgetEventFallbackRecord& widget,
    std::int32_t index, std::uint32_t value) {
    if (index < 4 || index > 7) {
        return false;
    }
    const auto mask = 1u << (index - 4);
    if (static_cast<std::uint8_t>(value)) {
        widget.flagsF8 |= mask;
    } else {
        widget.flagsF8 &= ~mask;
    }
    // This property writes flags directly, without visibility/event callbacks.
    return true;
}

bool WriteWidgetNameProperty(WidgetEventFallbackRecord& widget,
    std::int32_t index, const char* value, foundation::GlobalNameMap*& names) {
    if (index != 0) {
        return false;
    }
    const auto oldId = static_cast<std::int32_t>(widget.opaque190);
    widget.opaque190 = static_cast<std::uint32_t>(names->Acquire(value));
    if (oldId != -1) {
        // The native global map is read again after Acquire callbacks.
        names->Release(oldId);
    }
    return true;
}

std::int32_t WidgetGeometryPropertyType(std::int32_t index) {
    switch (index) {
    case 0:
        return 6;
    case 1:
    case 2:
    case 3:
        return 7;
    case 4:
        return 1;
    default:
        return 0;
    }
}

const char* WidgetGeometryPropertyName(std::int32_t index) {
    constexpr const char* names[]{"name", "rect", "parent", "child", "hidden"};
    return index >= 0 && index < 5 ? names[index] : nullptr;
}

std::uint32_t ReadWidgetGeometryBooleanProperty(const WidgetGeometryPropertyRecord& geometry,
    std::int32_t index) {
    return index == 4 ? geometry.flags & 1u : 0;
}

const char* ReadWidgetGeometryNameProperty(const WidgetGeometryPropertyRecord& geometry,
    std::int32_t index, foundation::GlobalNameMap*& names) {
    return index == 0 ? names->Name(geometry.nameId) : nullptr;
}

bool WriteWidgetGeometryBooleanProperty(WidgetGeometryPropertyRecord& geometry,
    std::int32_t index, std::uint32_t value) {
    if (index != 4) {
        return false;
    }
    if (static_cast<std::uint8_t>(value)) {
        geometry.flags |= 1u;
    } else {
        geometry.flags &= ~1u;
    }
    return true;
}

bool WriteWidgetGeometryNameProperty(WidgetGeometryPropertyRecord& geometry,
    std::int32_t index, const char* value, foundation::GlobalNameMap*& names) {
    if (index != 0) {
        return false;
    }
    const auto oldId = geometry.nameId;
    geometry.nameId = names->Acquire(value);
    if (oldId != -1) {
        names->Release(oldId);
    }
    return true;
}

void SetWidgetGeometryVisible(WidgetGeometryPropertyRecord& geometry,
    std::uint32_t visible) {
    if (static_cast<std::uint8_t>(visible)) {
        geometry.flags &= ~1u;
    } else {
        geometry.flags |= 1u;
    }
}

} // namespace lrc::gui
