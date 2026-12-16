#include "WidgetDestruction.h"

#include <cstring>

namespace lrc::gui {
namespace {

void ReleasePointerWord(std::uint8_t* storage, WidgetDestructionContext& context) {
    void* resource;
    static_assert(sizeof(resource) == 4);
    std::memcpy(&resource, storage, sizeof(resource));
    std::memset(storage, 0, sizeof(resource));
    if (resource) {
        context.releaseResource(context.context, resource);
    }
}

void ReleasePointer(void*& resource, WidgetDestructionContext& context) {
    auto* previous = resource;
    resource = nullptr;
    if (previous) {
        context.releaseResource(context.context, previous);
    }
}

} // namespace

void ReleaseSemanticWidgetResource(void*, void* object) {
    static_cast<foundation::DObject*>(object)->Release();
}

void DestroyBaseWidget(WidgetEventFallbackRecord& widget,
    WidgetDestructionContext& context) {
    widget.virtualTable = 0x9e7b00;
    if (widget.inhibit1A8 && widget.metrics) {
        context.globalDelete.release(context.globalDelete.context, widget.metrics);
        widget.metrics = nullptr;
    }

    DetachWidgetFromParent(reinterpret_cast<WidgetHierarchyRecord&>(widget),
        context.hierarchy);
    auto* consoleWidget = reinterpret_cast<ConsoleWidgetRecord*>(&widget);
    if (CapturedWidget(context.capture) == consoleWidget) {
        SetCapturedWidget(nullptr, context.capture);
    }
    if (FocusedWidget(context.focus) == consoleWidget) {
        SetFocusedWidget(nullptr, context.focus);
    }

    // A child destructor may replace the backing array or change its count.
    // The original refreshes count after each non-null callback only.
    auto count = widget.children.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto** children = reinterpret_cast<void**>(widget.children.data);
        auto* child = children[index];
        if (child) {
            children[index] = nullptr;
            context.deletePolymorphic(context.context, child, 1);
            count = widget.children.count;
        }
    }

    for (auto** visual : {&widget.firstVisual, &widget.secondVisual}) {
        if (*visual) {
            context.deletePolymorphic(context.context, *visual, 1);
            *visual = nullptr;
        }
    }
    ReleasePointerWord(widget.opaque19C.data(), context);
    if (widget.opaque190 != 0xffffffff) {
        context.objectNames->Release(static_cast<std::int32_t>(widget.opaque190));
    }

    events::DestroyEventHub(widget.downward.hub, 0, context.events);
    events::DestroyEventHub(widget.upward.hub, 0, context.events);
    if (widget.children.data) {
        widget.childAllocator->release(widget.childAllocator->context, widget.children.data);
    }

    for (auto* expression : {&widget.geometry.height, &widget.geometry.width,
            &widget.geometry.y, &widget.geometry.x}) {
        ReleasePointerWord(expression->opaque20.data(), context);
    }
    ReleasePointer(widget.hitTester, context);
    ReleasePointer(widget.drawDelegate, context);
    events::DestroyEventHub(reinterpret_cast<events::EventHubStorage&>(widget),
        0, context.events);
}

void DeleteBaseWidget(WidgetEventFallbackRecord& widget, std::uint32_t flags,
    WidgetDestructionContext& context) {
    DestroyBaseWidget(widget, context);
    if (flags & 1) {
        context.globalDelete.release(context.globalDelete.context, &widget);
    }
}

} // namespace lrc::gui
