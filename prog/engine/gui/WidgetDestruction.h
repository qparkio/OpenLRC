#pragma once

#include "WidgetEventFallback.h"
#include "WidgetHierarchy.h"
#include "../recovery/foundation_dobject.h"

namespace lrc::gui {

struct WidgetDestructionContext {
    foundation::GlobalNameMap*& objectNames; // current 009A1E2C
    WidgetHierarchyContext& hierarchy;
    WidgetFocusContext& focus;
    WidgetCaptureContext& capture;
    events::EventHubRuntime& events;
    foundation::ContainerAllocator& globalDelete;
    void* context;
    void (*deletePolymorphic)(void*, void* object, std::uint32_t flags); // virtual +00
    // Host objects use the recovered semantic DObject layout. Native raw ABI
    // hosts can supply an adapter for this existing 00688104 implementation.
    void (*releaseResource)(void*, void* object);
};

void ReleaseSemanticWidgetResource(void*, void* object);
void DestroyBaseWidget(WidgetEventFallbackRecord&, WidgetDestructionContext&); // 005D1A64
void DeleteBaseWidget(WidgetEventFallbackRecord&, std::uint32_t flags,
    WidgetDestructionContext&); // 005D1A44

} // namespace lrc::gui
