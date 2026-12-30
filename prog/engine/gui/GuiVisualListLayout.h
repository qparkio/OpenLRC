#pragma once
#include "WidgetGeometry.h"
#include "GuiTextArithmetic.h"
#include "GuiVisualListCore.h"
namespace lrc::gui {
// Actual 005EF0E4 +C4 layout with helpers 005EF954 / 005EFA08.
// Receives the registered full-record core, never a tag-recast base Node.
// Callbacks use real GuiVisual::update and canonical DObject cache references.
void UpdateGuiVisualListLayout(GuiVisualListCore&);
text_arithmetic::Extended GuiVisualListContentExtent(GuiVisualListCore&);
// Native 005EFA08 shared by +C4 layout and +C8 scroll. All four arguments
// are native float stores; extent is intentionally ignored by this endpoint.
// Recomputes target/current unless hidden, then computes first/last range.
// No visual update, event dispatch, activation or ownership change.
void UpdateGuiVisualListRange(GuiVisualListCore&, float extent,
    float available, float item, float spacing);
// Renderer adapter callback: services must point to THIS same live core.
void UpdateGuiVisualListLayoutForRenderer(void* services,GuiVisualListRecord&);
}

