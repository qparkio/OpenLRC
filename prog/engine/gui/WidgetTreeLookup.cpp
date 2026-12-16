#include "WidgetTreeLookup.h"

namespace lrc::gui {
namespace {

constexpr const char* kSourceFile = "../..\\prog/engine/gui\\gui.cpp";
constexpr const char* kMissingVisual = "Can't find GuiVisual '%s' in sub-tree of '%s'";
constexpr const char* kMissingWidget = "Can't find GuiNode '%s' in sub-tree of '%s'";

void ReportMissing(WidgetEventFallbackRecord& widget, std::int32_t& requested,
    std::int32_t line, const char* format, WidgetTreeLookupContext& context) {
    context.diagnosticContext(context.context, kSourceFile, line);
    const auto* requestedName = context.objectNames->Name(requested);
    const auto* ownerName = context.objectNames->Name(static_cast<std::int32_t>(widget.opaque190));
    context.missingObject(context.context, format, requestedName, ownerName);
}

} // namespace

void* FindWidgetVisual(WidgetEventFallbackRecord& widget, std::int32_t& requested,
    WidgetTreeLookupContext& context) {
    if (widget.firstVisual) {
        if (auto* found = context.findVisual(context.context, widget.firstVisual, requested)) {
            return found;
        }
    }
    if (widget.secondVisual) {
        if (auto* found = context.findVisual(context.context, widget.secondVisual, requested)) {
            return found;
        }
    }

    // Unlike the named-node lookup, this loop retains its initial child count.
    // The pointer array is still reread after each virtual callback.
    const auto count = widget.children.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto** children = reinterpret_cast<WidgetEventFallbackRecord**>(widget.children.data);
        if (auto* child = children[index]) {
            if (auto* found = context.findWidgetVisual(context.context, *child, requested)) {
                return found;
            }
        }
    }
    return nullptr;
}

WidgetEventFallbackRecord* FindNamedWidget(WidgetEventFallbackRecord& widget,
    std::int32_t& requested, WidgetTreeLookupContext& context) {
    const auto* ownerName = context.objectNames->Name(static_cast<std::int32_t>(widget.opaque190));
    const auto* requestedName = context.objectNames->Name(requested);
    // Native compares stored string pointers. It does not compare IDs or text.
    // Invalid/dead IDs share the NameMap's empty-name sentinel.
    if (ownerName == requestedName) {
        return &widget;
    }

    auto count = widget.children.count;
    for (std::int32_t index = 0; index < count; ++index) {
        auto** children = reinterpret_cast<WidgetEventFallbackRecord**>(widget.children.data);
        if (auto* child = children[index]) {
            if (auto* found = context.findWidget(context.context, *child, requested)) {
                return found;
            }
            count = widget.children.count;
        }
    }
    return nullptr;
}

void* RequireWidgetVisual(WidgetEventFallbackRecord& widget, std::int32_t& requested,
    WidgetTreeLookupContext& context) {
    auto* found = context.findWidgetVisual(context.context, widget, requested);
    if (!found) {
        ReportMissing(widget, requested, 0x1bd, kMissingVisual, context);
    }
    return found;
}

WidgetEventFallbackRecord* RequireNamedWidget(WidgetEventFallbackRecord& widget,
    std::int32_t& requested, WidgetTreeLookupContext& context) {
    auto* found = context.findWidget(context.context, widget, requested);
    if (!found) {
        ReportMissing(widget, requested, 0x1a8, kMissingWidget, context);
    }
    return found;
}

} // namespace lrc::gui
