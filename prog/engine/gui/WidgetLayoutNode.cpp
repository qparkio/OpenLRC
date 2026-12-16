#include "WidgetLayoutNode.h"
#include <cstring>

namespace lrc::gui {
namespace {

WidgetLayoutNode** Children(WidgetLayoutNode& node) {
    return reinterpret_cast<WidgetLayoutNode**>(node.children.data);
}

void AppendChild(WidgetLayoutNode& node, WidgetLayoutNode* child) {
    auto& storage = node.children;
    if (storage.count + 1 > storage.capacity) {
        const auto capacity = ((storage.count + 20) / 20) * 20;
        auto* allocator = node.childAllocator;
        auto* replacement = static_cast<unsigned char*>(allocator->reallocate(
            allocator->context, storage.data, capacity * sizeof(child)));
        const auto bytes = allocator->getSize(allocator->context, replacement);
        if (!replacement) {
            // Unlike getSize, the full insertion captures the allocator again.
            foundation::InsertRecords(storage, *node.childAllocator,
                storage.count, 1, sizeof(child), &child, 20);
            return;
        }
        storage.capacity = static_cast<std::int32_t>(bytes / sizeof(child));
        storage.data = replacement;
    }
    Children(node)[storage.count] = child;
    ++storage.count;
}

void DrawChildren(WidgetLayoutNode& node, void* drawing,
    WidgetLayoutContext& context) {
    auto count = node.children.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto* child = Children(node)[index];
        if (child) {
            context.draw(context.context, *child, drawing);
            count = node.children.count;
        }
    }
}

} // namespace

void DetachWidgetLayoutNode(WidgetLayoutNode& node) {
    if (!node.parent) {
        return;
    }
    for (auto index = node.parent->children.count - 1; index >= 0; --index) {
        auto& storage = node.parent->children;
        auto** children = Children(*node.parent);
        if (children[index] != &node) {
            continue;
        }
        const auto trailing = storage.count - index - 1;
        if (trailing > 0) {
            std::memmove(children + index, children + index + 1,
                trailing * sizeof(WidgetLayoutNode*));
        }
        --storage.count;
    }
    node.parent = nullptr;
}

void AttachWidgetLayoutChild(WidgetLayoutNode& parent, WidgetLayoutNode* child,
    WidgetLayoutContext& context) {
    if (!child) {
        return;
    }
    context.detach(context.context, *child);
    AppendChild(parent, child);
    // Native stores the parent even if fallback insertion reports -1.
    child->parent = &parent;
}

void ReattachWidgetLayoutNode(WidgetLayoutNode& node, WidgetLayoutContext& context) {
    if (auto* parent = node.parent) {
        context.attach(context.context, *parent, &node);
    }
}

void UpdateWidgetLayoutNode(WidgetLayoutNode& node, const WidgetGeometryMetrics* metrics,
    const WidgetGeometryRectangle* parent, WidgetLayoutContext& context) {
    auto& geometry = node.properties.geometry;
    ComputeWidgetGeometry(geometry, metrics, parent);
    auto count = node.children.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto* child = Children(node)[index];
        if (child) {
            context.update(context.context, *child, metrics, &geometry.rectangle);
            count = node.children.count;
        }
    }
}

void DrawWidgetLayoutNode(WidgetLayoutNode& node, void* drawing,
    WidgetLayoutContext& context) {
    if (node.properties.flags & 1u) {
        return;
    }
    if (!node.scopedScale) {
        DrawChildren(node, drawing, context);
        return;
    }
    const auto previousScale = GetGuiRendererScale(context.renderer);
    context.endDrawing(context.context);
    const auto x = static_cast<std::int32_t>(node.drawingScale.x);
    const auto y = static_cast<std::int32_t>(node.drawingScale.y);
    context.beginDrawing(context.context, x, y);
    DrawChildren(node, drawing, context);
    context.endDrawing(context.context);
    context.beginDrawing(context.context,
        static_cast<std::int32_t>(previousScale.x),
        static_cast<std::int32_t>(previousScale.y));
}

WidgetLayoutNode* FindWidgetLayoutNode(WidgetLayoutNode& node, std::int32_t& requested,
    WidgetLayoutContext& context) {
    const auto* ownName = context.names->Name(node.properties.nameId);
    const auto* requestedName = context.names->Name(requested);
    if (ownName == requestedName) {
        return &node;
    }
    const auto count = node.children.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto* child = Children(node)[index];
        if (child) {
            if (auto* result = context.find(context.context, *child, requested)) {
                return result;
            }
        }
    }
    return nullptr;
}

WidgetLayoutNode* RequireWidgetLayoutNode(WidgetLayoutNode& node,
    std::int32_t& requested, WidgetLayoutContext& context) {
    auto* result = context.find(context.context, node, requested);
    if (result) {
        return result;
    }
    context.diagnosticContext(context.context,
        "../..\\prog/engine/gui\\gui.cpp", 1067);
    const auto* requestedName = context.names->Name(requested);
    const auto* ownName = context.names->Name(node.properties.nameId);
    context.missingObject(context.context,
        "Can't find GuiVisual '%s' in sub-tree of '%s'", requestedName, ownName);
    return result;
}

} // namespace lrc::gui
