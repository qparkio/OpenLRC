#pragma once

#include "WidgetEventFallback.h"
#include "WidgetVisibility.h"
#include <stdexcept>

namespace lrc::gui {

// Fixed Win32 views compose inherited base event endpoints. Node 009E7B00 and
// Button 009EC4A0 and VisualList 009EB5C0 have +04=00701304 and +1C=005E111C. Derived
// control, property, class and visual-search overrides remain separate adapters.
class BaseWidgetEventComposition {
public:
    BaseWidgetEventComposition(WidgetEventFallbackContext& host,
        foundation::ContainerAllocator*& records,
        foundation::ContainerAllocator& globalDelete, events::EventHubBindings allocation)
        : host_(host), records_(records), globalDelete_(globalDelete), allocation_(allocation),
          fallback_{host.names, host.classes, host.focus, host.capture, this,
              DispatchHubCallback, DispatchWidgetCallback, UpdateVisualCallback,
              DrawVisualCallback, DrawDelegateCallback, HitTestCallback} {
        if (!allocation_.allocationHasCapacity) {
            throw std::invalid_argument("widget allocator capacity endpoint is required");
        }
    }

    void InitializeBase(WidgetEventFallbackRecord& widget) {
        auto runtime = Runtime(WidgetFallback);
        events::ConstructEventHub(Hub(widget), runtime);
        events::ConstructEventHub(widget.upward.hub, runtime);
        events::ConstructEventHub(widget.downward.hub, runtime);
        widget.virtualTable = 0x9e7b00;
        widget.upward.hub.virtualTable = 0x9e7c20;
        widget.downward.hub.virtualTable = 0x9e7c40;
        widget.upward.owner = widget.downward.owner =
            reinterpret_cast<WidgetHierarchyRecord*>(&widget);
    }

    void DestroyBase(WidgetEventFallbackRecord& widget) {
        RequireBase(widget);
        auto runtime = Runtime(WidgetFallback);
        events::DestroyEventHub(widget.downward.hub, 0, runtime);
        events::DestroyEventHub(widget.upward.hub, 0, runtime);
        events::DestroyEventHub(Hub(widget), 0, runtime);
    }

    std::int32_t DispatchWidget(WidgetEventFallbackRecord& widget,
        events::EventRecord& event) {
        RequireBase(widget);
        auto runtime = Runtime(WidgetFallback);
        ActiveFrame frame(*this);
        return events::DispatchEvent(Hub(widget), event, runtime);
    }

    std::int32_t DispatchHub(WidgetRouteHub& hub, events::EventRecord& event) {
        if (hub.hub.virtualTable != 0x9e7c20 && hub.hub.virtualTable != 0x9e7c40) {
            throw std::invalid_argument("unsupported widget route vtable");
        }
        auto runtime = Runtime(RouteFallback);
        ActiveFrame frame(*this);
        return events::DispatchEvent(hub.hub, event, runtime);
    }

    void SetVisible(WidgetEventFallbackRecord& widget, std::uint32_t visible,
        std::int32_t& shownClass) {
        RequireBase(widget);
        auto handlerBindings = events::EventHubBindings{this, Capacity, nullptr};
        WidgetVisibilityContext context{host_.names, shownClass,
            host_.classes.hidden, handlerBindings, HiddenFilter, this, VisibilityDispatch};
        SetWidgetVisible(reinterpret_cast<WidgetVisibilityRecord&>(widget), visible, context);
    }

private:
    WidgetEventFallbackContext& host_;
    foundation::ContainerAllocator*& records_;
    foundation::ContainerAllocator& globalDelete_;
    events::EventHubBindings allocation_;
    WidgetEventFallbackContext fallback_;
    static inline thread_local BaseWidgetEventComposition* active_ = nullptr;

    // Native 005DA634 reads global providers and ignores the callback object.
    // Its host binding uses the current dispatch frame, preserving the actual
    // widget object stored by SetWidgetVisible and nesting correctly.
    struct ActiveFrame {
        BaseWidgetEventComposition* previous;
        explicit ActiveFrame(BaseWidgetEventComposition& current) : previous(active_) {
            active_ = &current;
        }
        ~ActiveFrame() { active_ = previous; }
    };

    static void RequireBase(const WidgetEventFallbackRecord& widget) {
        if (widget.virtualTable != 0x9e7b00 && widget.virtualTable != 0x9ec4a0 &&
            widget.virtualTable != 0x9eb5c0 && widget.virtualTable != 0x9ecac0) {
            throw std::invalid_argument("unsupported derived widget vtable");
        }
    }

    static events::EventHubStorage& Hub(WidgetEventFallbackRecord& widget) {
        return reinterpret_cast<events::EventHubStorage&>(widget);
    }

    events::EventHubRuntime Runtime(decltype(events::EventHubBindings::fallback) fallback) {
        return {*host_.names, records_, globalDelete_, {this, Capacity, fallback}, &host_.names};
    }

    static bool Capacity(void* p, void* block, std::uint32_t bytes) {
        auto& self = *static_cast<BaseWidgetEventComposition*>(p);
        return self.allocation_.allocationHasCapacity(self.allocation_.context, block, bytes);
    }

    static std::int32_t WidgetFallback(void* p, events::EventHubStorage& hub,
        events::EventRecord& event) {
        auto& self = *static_cast<BaseWidgetEventComposition*>(p);
        auto& widget = reinterpret_cast<WidgetEventFallbackRecord&>(hub);
        RequireBase(widget);
        return HandleWidgetFallback(widget, event, self.fallback_);
    }

    static std::int32_t RouteFallback(void* p, events::EventHubStorage& hub,
        events::EventRecord& event) {
        auto& self = *static_cast<BaseWidgetEventComposition*>(p);
        auto& route = reinterpret_cast<WidgetRouteHub&>(hub);
        WidgetRoutingBindings bindings{&self, RoutedWidgetDispatch};
        if (hub.virtualTable == 0x9e7c20) return ForwardWidgetParent(route, event, bindings);
        if (hub.virtualTable == 0x9e7c40) return ForwardWidgetChildren(route, event, bindings);
        throw std::invalid_argument("unsupported widget route fallback");
    }

    static std::int32_t RoutedWidgetDispatch(void* p, WidgetHierarchyRecord& widget,
        events::EventRecord& event, events::EventHubStorage*) {
        return static_cast<BaseWidgetEventComposition*>(p)->DispatchWidget(
            reinterpret_cast<WidgetEventFallbackRecord&>(widget), event);
    }

    static std::int32_t DispatchHubCallback(void* p, WidgetRouteHub& hub,
        events::EventRecord& event) {
        return static_cast<BaseWidgetEventComposition*>(p)->DispatchHub(hub, event);
    }

    static std::int32_t DispatchWidgetCallback(void* p, WidgetEventFallbackRecord& widget,
        events::EventRecord& event, void*) {
        return static_cast<BaseWidgetEventComposition*>(p)->DispatchWidget(widget, event);
    }

    static void UpdateVisualCallback(void* p, void* visual, WidgetGeometryMetrics* metrics,
        WidgetGeometryRecord& geometry) {
        auto& host = static_cast<BaseWidgetEventComposition*>(p)->host_;
        host.updateVisual(host.context, visual, metrics, geometry);
    }

    static void DrawVisualCallback(void* p, void* visual, events::EventRecord& event) {
        auto& host = static_cast<BaseWidgetEventComposition*>(p)->host_;
        host.drawVisual(host.context, visual, event);
    }

    static void DrawDelegateCallback(void* p, void* delegate,
        WidgetEventFallbackRecord& widget, events::EventRecord& event) {
        auto& host = static_cast<BaseWidgetEventComposition*>(p)->host_;
        host.drawDelegate(host.context, delegate, widget, event);
    }

    static bool HitTestCallback(void* p, void* tester, WidgetEventFallbackRecord& widget,
        const std::array<float, 2>& position, std::int32_t recursive) {
        auto& host = static_cast<BaseWidgetEventComposition*>(p)->host_;
        return host.hitTest(host.context, tester, widget, position, recursive);
    }

    static std::int32_t HiddenFilter(void*, events::EventRecord& event,
        events::EventHubStorage&) {
        if (!active_) throw std::logic_error("hidden filter requires its dispatch context");
        auto& self = *active_;
        return FilterHiddenWidgetEvent(event, self.host_.names, self.host_.classes.coordinate);
    }

    static void VisibilityDispatch(void* p, WidgetVisibilityRecord& widget,
        events::EventRecord& event, void*) {
        static_cast<BaseWidgetEventComposition*>(p)->DispatchWidget(
            reinterpret_cast<WidgetEventFallbackRecord&>(widget), event);
    }
};

} // namespace lrc::gui
