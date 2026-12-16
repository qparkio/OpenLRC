#include "WidgetEventFallback.h"

namespace lrc::gui {
namespace {

bool Matches(std::int32_t eventClass, std::int32_t expected,
    WidgetEventFallbackContext& context) {
    const auto* eventName = context.names->Name(eventClass);
    return eventName == context.names->Name(expected);
}

void Release(std::int32_t eventClass, WidgetEventFallbackContext& context) {
    if (eventClass != -1) context.names->Release(eventClass);
}

void DestroyTemporaryPc(input::InputEvent& event, WidgetEventFallbackContext& context) {
    event.virtualTable = 0x9e5500;
    if (event.ownsStates) {
        if (event.data.pc.mouse) event.data.pc.mouse->Destroy();
        if (event.data.pc.keyboard) event.data.pc.keyboard->Destroy();
    }
    Release(event.action, context);
    event.virtualTable = 0x9d6218;
    Release(event.eventClass, context);
}

} // namespace

std::int32_t HandleWidgetFallback(WidgetEventFallbackRecord& widget,
    events::EventRecord& event, WidgetEventFallbackContext& context) {
    const auto eventClass = event.eventClass;
    context.names->AddRef(eventClass);
    bool retained = true;
    auto finish = [&](std::int32_t result) {
        retained = false;
        Release(eventClass, context);
        return result;
    };

    try {
    if (Matches(eventClass, context.classes.coordinate, context)) {
        ComputeWidgetGeometry(widget.geometry, widget.metrics,
            widget.parent ? &widget.parent->geometry.rectangle : nullptr);
        if (widget.firstVisual) {
            context.updateVisual(context.context, widget.firstVisual,
                widget.metrics, widget.geometry);
        }
        if (widget.secondVisual) {
            context.updateVisual(context.context, widget.secondVisual,
                widget.metrics, widget.geometry);
        }
        return finish(context.dispatchHub(context.context, widget.downward, event));
    }

    if (Matches(eventClass, context.classes.hidden, context)) {
        auto* identity = reinterpret_cast<ConsoleWidgetRecord*>(&widget);
        if (FocusedWidget(context.focus) == identity) SetFocusedWidget(nullptr, context.focus);
        if (CapturedWidget(context.capture) == identity) SetCapturedWidget(nullptr, context.capture);
        // Hidden handling continues into ordinary directional propagation.
    } else if (Matches(eventClass, context.classes.draw, context)) {
        if (widget.drawDelegate) {
            context.drawDelegate(context.context, widget.drawDelegate, widget, event);
        } else {
            if (widget.firstVisual) context.drawVisual(context.context, widget.firstVisual, event);
            auto count = widget.children.count;
            for (std::int32_t index = 0; index < count; ++index) {
                auto** children = reinterpret_cast<WidgetEventFallbackRecord**>(widget.children.data);
                if (children[index]) {
                    context.dispatchWidget(context.context, *children[index], event, nullptr);
                    count = widget.children.count;
                }
            }
            if (widget.secondVisual) context.drawVisual(context.context, widget.secondVisual, event);
        }
        return finish(0);
    } else {
        if (widget.flagsF8 & 8) return finish(0);

        if (Matches(eventClass, context.classes.input, context)) {
            const auto childResult = context.dispatchHub(context.context, widget.downward, event);
            if (childResult) return finish(childResult);
            if (!widget.hitTester) return finish(0);

            auto& inputEvent = static_cast<input::InputEvent&>(event);
            std::array<float, 2> position;
            inputEvent.data.pc.mouse->Position(position[0], position[1]);
            if (!context.hitTest(context.context, widget.hitTester, widget, position, 1)) {
                return finish(0);
            }

            input::InputEvent converted;
            converted.virtualTable = 0x9e5500;
            converted.handler = &widget;
            converted.propagation = 0;
            converted.eventClass = context.classes.rootPc;
            context.names->AddRef(converted.eventClass);
            converted.data.pc = inputEvent.data.pc;
            converted.action = inputEvent.action;
            context.names->AddRef(converted.action);
            converted.ownsStates = 0;
            std::int32_t result;
            try { result = context.dispatchWidget(context.context, widget, converted, nullptr); }
            catch (...) { DestroyTemporaryPc(converted, context); throw; }
            DestroyTemporaryPc(converted, context);
            return finish(result);
        }

        if (Matches(eventClass, context.classes.rootPc, context)) {
            auto& inputEvent = static_cast<input::InputEvent&>(event);
            if (!Matches(inputEvent.action, context.classes.wheelDown, context)
                && !Matches(inputEvent.action, context.classes.wheelUp, context)) {
                return finish(1);
            }
        }
    }

    return finish(context.dispatchHub(context.context,
        event.propagation ? widget.upward : widget.downward, event));
    } catch (...) {
        if (retained) Release(eventClass, context);
        throw;
    }
}

} // namespace lrc::gui
