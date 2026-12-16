#include "WidgetEventRouting.h"

namespace lrc::gui {

std::int32_t ForwardWidgetChildren(WidgetRouteHub& hub, events::EventRecord& event,
    const WidgetRoutingBindings& bindings) {
    // The starting index is fixed. Both the owner and its data pointer are
    // reread after each callback, matching the mutable native embedded hub.
    auto index = hub.owner->children.count - 1;
    for (; index >= 0; --index) {
        auto** children = reinterpret_cast<WidgetHierarchyRecord**>(
            hub.owner->children.data);
        auto* child = children[index];
        if (!child) {
            continue;
        }
        const auto result = bindings.dispatch(bindings.context, *child, event, &hub.hub);
        if (result) {
            return result;
        }
    }
    return 0;
}

std::int32_t ForwardWidgetParent(WidgetRouteHub& hub, events::EventRecord& event,
    const WidgetRoutingBindings& bindings) {
    auto* parent = reinterpret_cast<WidgetHierarchyRecord*>(hub.owner->widget.parentFC);
    if (!parent) {
        return 0;
    }
    return bindings.dispatch(bindings.context, *parent, event, &hub.hub);
}

} // namespace lrc::gui
