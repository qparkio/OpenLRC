#pragma once

#include "WidgetMetricsUpdate.h"
#include "BaseWidgetEventComposition.h"
#include <stdexcept>

namespace lrc::gui {

class BaseWidgetMetricsComposition {
public:
    BaseWidgetMetricsComposition(foundation::ContainerAllocator*& temporary,
        foundation::ContainerAllocator& globalDelete, foundation::GlobalNameMap*& names,
        std::int32_t& coordinate, GuiTextFontState fonts,
        WidgetHierarchyContext& hierarchy, BaseWidgetEventComposition& events)
        : hierarchy_(hierarchy), events_(events), context_{temporary, globalDelete,
              names, coordinate, fonts, this, PropagateCallback, DispatchCallback} {
        hierarchy_.virtualContext = this;
        hierarchy_.propagate = HierarchyPropagationCallback;
    }

    void Update(WidgetEventFallbackRecord& widget, std::int32_t width, std::int32_t height) {
        RequireBase(widget);
        UpdateWidgetMetrics(widget, width, height, context_);
    }

    void Propagate(WidgetEventFallbackRecord& widget, WidgetGeometryMetrics* metrics) {
        RequireBase(widget);
        PropagateWidgetValue(reinterpret_cast<WidgetHierarchyRecord&>(widget),
            static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(metrics)), hierarchy_);
    }

    std::int32_t Dispatch(WidgetEventFallbackRecord& widget, events::EventRecord& event,
        WidgetEventFallbackRecord* sender) {
        RequireBase(widget);
        if (sender != &widget) {
            throw std::invalid_argument("widget metrics coordinate sender must be the widget");
        }
        return events_.DispatchWidget(widget, event);
    }

private:
    WidgetHierarchyContext hierarchy_;
    BaseWidgetEventComposition& events_;
    WidgetMetricsUpdateContext context_;

    static void RequireBase(const WidgetEventFallbackRecord& widget) {
        // Node, Button and VisualList inherit +30=005DA8C8 and +58=005E0F78.
        if (widget.virtualTable != 0x9e7b00 && widget.virtualTable != 0x9ec4a0 &&
            widget.virtualTable != 0x9eb5c0 && widget.virtualTable != 0x9ecac0) {
            throw std::invalid_argument("unsupported metrics widget vtable");
        }
    }
    static void PropagateCallback(void* context, WidgetEventFallbackRecord& widget,
        WidgetGeometryMetrics* metrics) {
        static_cast<BaseWidgetMetricsComposition*>(context)->Propagate(widget, metrics);
    }
    static void HierarchyPropagationCallback(void* context, WidgetHierarchyRecord& widget,
        std::uint32_t value) {
        auto* metrics = reinterpret_cast<WidgetGeometryMetrics*>(static_cast<std::uintptr_t>(value));
        static_cast<BaseWidgetMetricsComposition*>(context)->Propagate(
            reinterpret_cast<WidgetEventFallbackRecord&>(widget), metrics);
    }
    static std::int32_t DispatchCallback(void* context, WidgetEventFallbackRecord& widget,
        events::EventRecord& event, WidgetEventFallbackRecord* sender) {
        return static_cast<BaseWidgetMetricsComposition*>(context)->Dispatch(widget, event, sender);
    }
};

} // namespace lrc::gui
