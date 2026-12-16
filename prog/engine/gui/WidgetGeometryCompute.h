#pragma once
#include "WidgetGeometry.h"
#include <cstddef>

namespace lrc::gui {

struct WidgetGeometryRecord {
    WidgetGeometryRectangle rectangle;
    std::uint32_t anchorFlags;
    WidgetGeometryExpression x, y, width, height;
};

static_assert(offsetof(WidgetGeometryRecord, x) == 0x14);
static_assert(offsetof(WidgetGeometryRecord, height) == 0x8c);
static_assert(sizeof(WidgetGeometryRecord) == 0xb4);

void ComputeWidgetGeometry(WidgetGeometryRecord&, const WidgetGeometryMetrics*,
    const WidgetGeometryRectangle* parent); // 005D938C

} // namespace lrc::gui
