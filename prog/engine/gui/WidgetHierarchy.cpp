#include "WidgetHierarchy.h"

#include <cstring>
#include <limits>
#include <stdexcept>

namespace lrc::gui {
namespace {

WidgetHierarchyRecord** Children(WidgetHierarchyRecord& parent) {
    return reinterpret_cast<WidgetHierarchyRecord**>(parent.children.data);
}

void AppendChildPointer(WidgetHierarchyRecord& parent, WidgetHierarchyRecord* child) {
    auto& storage = parent.children;
    if (storage.count == std::numeric_limits<std::int32_t>::max()) {
        throw std::runtime_error("native widget child count overflow");
    }
    if (storage.count + 1 <= storage.capacity) {
        Children(parent)[storage.count++] = child;
        return;
    }

    const auto wanted = ((std::int64_t(storage.count) + 20) / 20) * 20;
    if (wanted < 0 || wanted > std::numeric_limits<std::uint32_t>::max() / 4) {
        throw std::runtime_error("native widget child allocation byte overflow");
    }
    auto& allocator = *parent.childAllocator;
    auto* block = allocator.reallocate(allocator.context, storage.data,
        static_cast<std::uint32_t>(wanted * 4));
    const auto bytes = allocator.getSize(allocator.context, block);
    if (block) {
        storage.capacity = static_cast<std::int32_t>(bytes >> 2);
        storage.data = static_cast<unsigned char*>(block);
        Children(parent)[storage.count++] = child;
        return;
    }

    // The native caller continues with parent assignment and event dispatch
    // even when this fallback insertion returns -1.
    foundation::InsertRecords(storage, allocator, storage.count, 1, 4, &child, 20);
}

} // namespace

void AppendWidgetChild(WidgetHierarchyRecord& parent, WidgetHierarchyRecord* child,
    WidgetHierarchyContext& context) {
    if (!child) {
        return;
    }

    context.detach(context.virtualContext, *child);
    AppendChildPointer(parent, child);
    child->widget.parentFC = &parent.widget;
    context.propagate(context.virtualContext, *child, parent.value1A4);

    events::EventRecord event; // Native leaves padding and +10 untouched.
    event.virtualTable = 0x009d6218;
    event.handler = &child->widget;
    event.propagation = 0;
    event.eventClass = context.coordinateClass;
    context.names->AddRef(event.eventClass);
    context.dispatch(context.context, *child, event, &child->widget);
    if (event.eventClass != -1) {
        context.names->Release(event.eventClass);
    }
}

void DetachWidgetFromParent(WidgetHierarchyRecord& child, WidgetHierarchyContext& context) {
    auto* parent = reinterpret_cast<WidgetHierarchyRecord*>(child.widget.parentFC);
    if (parent) {
        context.remove(context.virtualContext, *parent, &child);
        child.widget.parentFC = nullptr;
    }
}

void RemoveWidgetChild(WidgetHierarchyRecord& parent, WidgetHierarchyRecord* child) {
    auto& storage = parent.children;
    for (auto index = storage.count - 1; index >= 0; --index) {
        auto** children = Children(parent);
        if (children[index] != child) {
            continue;
        }
        const auto trailing = storage.count - index - 1;
        if (trailing > 0) {
            std::memmove(children + index, children + index + 1,
                static_cast<std::size_t>(trailing) * 4);
        }
        --storage.count;
    }
}

void PropagateWidgetValue(WidgetHierarchyRecord& widget, std::uint32_t value,
    WidgetHierarchyContext& context) {
    if (widget.inhibit1A8) {
        return;
    }
    widget.value1A4 = value;
    auto count = widget.children.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto* child = Children(widget)[index];
        if (child) {
            context.propagate(context.virtualContext, *child, value);
            count = widget.children.count;
        }
    }
}

void BindBaseWidgetHierarchy(WidgetHierarchyContext& context) {
    // Each thunk uses the same context, preserving recursively recovered base
    // virtual calls. The caller binds dispatch to its actual widget host.
    context.virtualContext = &context;
    context.detach = [](void* p, WidgetHierarchyRecord& child) {
        DetachWidgetFromParent(child, *static_cast<WidgetHierarchyContext*>(p));
    };
    context.remove = [](void*, WidgetHierarchyRecord& parent, WidgetHierarchyRecord* child) {
        RemoveWidgetChild(parent, child);
    };
    context.propagate = [](void* p, WidgetHierarchyRecord& child, std::uint32_t value) {
        PropagateWidgetValue(child, value, *static_cast<WidgetHierarchyContext*>(p));
    };
}

} // namespace lrc::gui
