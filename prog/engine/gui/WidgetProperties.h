#pragma once
#include "WidgetEventFallback.h"

namespace lrc::gui {

// Prefix of the geometry-node object addressed by the geometry property
// adapters. This is separate from a base Widget's geometry at +44.
struct WidgetGeometryPropertyRecord {
    std::uint32_t virtualTable;
    WidgetGeometryRecord geometry;
    std::uint32_t flags;
    std::int32_t nameId;
};
static_assert(offsetof(WidgetGeometryPropertyRecord, flags) == 0xb8);
static_assert(offsetof(WidgetGeometryPropertyRecord, nameId) == 0xbc);

// Tags are the exact native property protocol values, not host variant types.
std::int32_t WidgetPropertyType(std::int32_t index); // 005DF7E4
const char* WidgetPropertyName(std::int32_t index); // 005DF81C
std::uint32_t ReadWidgetBooleanProperty(const WidgetEventFallbackRecord&,
    std::int32_t index); // 005DF874
const char* ReadWidgetNameProperty(const WidgetEventFallbackRecord&,
    std::int32_t index, foundation::GlobalNameMap*& names); // 005DF8E0
bool WriteWidgetBooleanProperty(WidgetEventFallbackRecord&,
    std::int32_t index, std::uint32_t value); // 005DFC0C
bool WriteWidgetNameProperty(WidgetEventFallbackRecord&,
    std::int32_t index, const char* value,
    foundation::GlobalNameMap*& names); // 005DFCF0

std::int32_t WidgetGeometryPropertyType(std::int32_t index); // 005E040C
const char* WidgetGeometryPropertyName(std::int32_t index); // 005E0444
std::uint32_t ReadWidgetGeometryBooleanProperty(const WidgetGeometryPropertyRecord&,
    std::int32_t index); // 005E0490
const char* ReadWidgetGeometryNameProperty(const WidgetGeometryPropertyRecord&,
    std::int32_t index, foundation::GlobalNameMap*& names); // 005E04B0
bool WriteWidgetGeometryBooleanProperty(WidgetGeometryPropertyRecord&,
    std::int32_t index, std::uint32_t value); // 005E0738
bool WriteWidgetGeometryNameProperty(WidgetGeometryPropertyRecord&,
    std::int32_t index, const char* value,
    foundation::GlobalNameMap*& names); // 005E077C
void SetWidgetGeometryVisible(WidgetGeometryPropertyRecord&,
    std::uint32_t visible); // 005DA22C

} // namespace lrc::gui
