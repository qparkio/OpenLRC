#pragma once
#include "WidgetProperties.h"
#include "GuiRendererParameters.h"

namespace lrc::gui {

struct WidgetLayoutNode {
    WidgetGeometryPropertyRecord properties;
    WidgetLayoutNode* parent;
    foundation::RawStorage children;
    foundation::ContainerAllocator* childAllocator;
    std::uint32_t opaqueD4;
    std::uint8_t opaqueD8;
    std::uint8_t scopedScale;
    std::uint8_t paddingDA[2];
    GuiTextPoint drawingScale;
};
static_assert(offsetof(WidgetLayoutNode, parent) == 0xc0);
static_assert(offsetof(WidgetLayoutNode, children) == 0xc4);
static_assert(offsetof(WidgetLayoutNode, scopedScale) == 0xd9);
static_assert(offsetof(WidgetLayoutNode, drawingScale) == 0xdc);
static_assert(sizeof(WidgetLayoutNode) == 0xe4);

struct WidgetLayoutContext {
    foundation::GlobalNameMap*& names;
    GuiRendererParameters renderer;
    void* context;
    void (*detach)(void*, WidgetLayoutNode&); // child virtual +04
    void (*attach)(void*, WidgetLayoutNode&, WidgetLayoutNode*); // parent +08
    void (*update)(void*, WidgetLayoutNode&, const WidgetGeometryMetrics*,
        const WidgetGeometryRectangle*); // child +10
    void (*draw)(void*, WidgetLayoutNode&, void*); // child +14
    WidgetLayoutNode* (*find)(void*, WidgetLayoutNode&, std::int32_t&); // +18
    void (*endDrawing)(void*); // 005CDDC4
    void (*beginDrawing)(void*, std::int32_t, std::int32_t); // 005CDB28
    void (*diagnosticContext)(void*, const char*, std::int32_t); // 0079455C
    void (*missingObject)(void*, const char*, const char*, const char*); // 0079429C
};

void DetachWidgetLayoutNode(WidgetLayoutNode&); // 005D9154
void AttachWidgetLayoutChild(WidgetLayoutNode&, WidgetLayoutNode*,
    WidgetLayoutContext&); // 005D9210
void ReattachWidgetLayoutNode(WidgetLayoutNode&, WidgetLayoutContext&); // 005D9314
void UpdateWidgetLayoutNode(WidgetLayoutNode&, const WidgetGeometryMetrics*,
    const WidgetGeometryRectangle*, WidgetLayoutContext&); // 005D9328
void DrawWidgetLayoutNode(WidgetLayoutNode&, void*, WidgetLayoutContext&); // 005D9594
WidgetLayoutNode* FindWidgetLayoutNode(WidgetLayoutNode&, std::int32_t&,
    WidgetLayoutContext&); // 005D9700
WidgetLayoutNode* RequireWidgetLayoutNode(WidgetLayoutNode&, std::int32_t&,
    WidgetLayoutContext&); // 005D9770

// Base virtual slots map to the seven complete bodies above. Derived endpoints
// must be supplied explicitly. Counts/spans/lifetimes must remain valid, and
// numeric scale conversion requires finite signed-int-representable values.
// No local EH cleanup is present: throwing draw callbacks do not restore scale.

} // namespace lrc::gui
