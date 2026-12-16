#pragma once
#include "../recovery/foundation_global_names.h"
#include <cstdint>

namespace lrc::gui {
// Explicit semantic tail, not an x86 record overlay. The actual Button owner
// initializes/retains these IDs from live defaults and releases them at teardown.
// This adapter neither owns a node nor constructs controls, visuals or sounds.
struct GuiButtonPropertyFields {
    std::int32_t pressEventNameId;     // native +1BC
    std::int32_t rclickEventNameId;    // native +1C0
    std::int32_t dblclickEventNameId;  // native +1C4
    std::uint8_t checked;             // native +1C8
};

std::int32_t GuiButtonPropertyCount(); // 00602C48
std::int32_t GuiButtonPropertyType(std::int32_t index); // 00602C50; WidgetProperties for 0..7
const char* GuiButtonPropertyName(std::int32_t index); // 00602C7C

// Tail-only accessors. Other indices return nullptr/zero/false; the eventual
// facade delegates those indices to the genuine inherited WidgetProperties.
// eventNames is the live event-name slot 009A1E24, not object/sound/handler names.
// Its provider must remain valid. Acquire/store/Release deliberately rereads the
// slot after Acquire; callbacks may replace the current provider.
const char* ReadGuiButtonEventNameProperty(const GuiButtonPropertyFields&,
    std::int32_t index, foundation::GlobalNameMap*& eventNames); // 00602CC0 tail
bool WriteGuiButtonEventNameProperty(GuiButtonPropertyFields&,
    std::int32_t index, const char* value,
    foundation::GlobalNameMap*& eventNames); // 00602D24 tail
std::uint32_t ReadGuiButtonCheckedProperty(const GuiButtonPropertyFields&,
    std::int32_t index); // 00602DFC tail; raw byte, not normalization
bool WriteGuiButtonCheckedProperty(GuiButtonPropertyFields&,
    std::int32_t index, std::uint32_t value); // 00602E1C tail; truncates to low byte
}
