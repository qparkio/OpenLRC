#include "WidgetCapture.h"

namespace lrc::gui {
namespace {

void SendCaptureEvent(WidgetCaptureContainer& container,
    ConsoleWidgetRecord* requested, std::int32_t eventClass,
    WidgetCaptureContext& context) {
    events::EventRecord event;
    event.virtualTable = 0x9d6218;
    event.handler = requested;
    event.propagation = 0;
    event.eventClass = eventClass;
    context.names->AddRef(eventClass);
    context.dispatch(context.context, container, event, nullptr);
    // Dispatch can change both the event class and the global provider.
    if (event.eventClass != -1) context.names->Release(event.eventClass);
}

} // namespace

void SetCapturedWidget(ConsoleWidgetRecord* requested,
    WidgetCaptureContext& context) {
    auto* previous = context.selected;
    if (previous) SendCaptureEvent(*previous, requested, context.lostClass, context);

    if (!requested) {
        context.selected = nullptr;
        return;
    }

    auto* root = requested;
    while (root->parentFC) root = root->parentFC;
    WidgetCaptureContainer* selected = nullptr;
    const auto count = context.containers.count;
    auto** containers = reinterpret_cast<WidgetCaptureContainer**>(context.containers.data);
    for (std::int32_t index = 0; index < count; ++index) {
        auto* container = containers[index];
        if (container && container->root == root) {
            selected = container;
            break;
        }
    }
    context.selected = selected;
    if (selected) SendCaptureEvent(*selected, requested, context.gainedClass, context);
}

ConsoleWidgetRecord* CapturedWidget(const WidgetCaptureContext& context) {
    return context.selected ? context.selected->captured : nullptr;
}

} // namespace lrc::gui
