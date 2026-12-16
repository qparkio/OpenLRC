#include "UserInputEvents.h"

namespace lrc::input {
namespace {
class MessageReadLock {
public:
    explicit MessageReadLock(MessageBufferRuntime& runtime) : runtime_(runtime), cell_(runtime.lockCell) {
        if (cell_) foundation::EnterEngineCriticalSection(*cell_, *runtime_.locks, runtime_.diagnostics);
    }
    ~MessageReadLock() {
        if (cell_) foundation::LeaveEngineCriticalSection(*cell_, *runtime_.locks, runtime_.diagnostics);
    }
private:
    MessageBufferRuntime& runtime_;
    void** cell_;
};
class MessageReadProgress {
public:
    explicit MessageReadProgress(MessageBufferRuntime& runtime)
        :runtime_(runtime),before_(runtime.buffer->data.available) {}
    ~MessageReadProgress() {
        const auto consumed = before_ - runtime_.buffer->data.available;
        if (consumed > 0) runtime_.consumedBytes += static_cast<std::uint32_t>(consumed);
    }
private:
    MessageBufferRuntime& runtime_;
    std::int32_t before_;
};
std::uint32_t ReadWord(MessageBufferRuntime& runtime) {
    std::uint32_t value;
    ReadMessageBytes(runtime.buffer->data, &value, 4);
    if (runtime.buffer->data.readFailed)
        throw foundation::StreamError("native input event contains an uninitialized payload word");
    return value;
}
ButtonState* ReadDeviceState(InputDeviceDriver& driver, MessageBufferRuntime& runtime) {
    if (!runtime.buffer) return driver.ReadState(nullptr);
    MessageBufferIo stream(runtime.buffer->data);
    return driver.ReadState(&stream);
}
void ConstructEventBase(InputEvent& event, std::int32_t eventClass, foundation::GlobalNameMap& names) {
    event.virtualTable = 0x9d6218;
    event.handler = nullptr;
    event.propagation = 0;
    event.eventClass = eventClass;
    names.AddRef(eventClass);
}
void DestroyEventBase(InputEvent& event, foundation::GlobalNameMap& names) {
    event.virtualTable = 0x9d6218;
    if (event.eventClass != -1) names.Release(event.eventClass);
}
}
InputEvent* ReadNextInputEvent(InputEventRuntime& runtime) {
    auto& messages = runtime.messages;
    MessageReadLock lock(messages);
    // Account for all native consumers, including transition-time drains that
    // intentionally do not dispatch input through the GUI host.
    MessageReadProgress progress(messages);
    auto& names = runtime.names;
    messages.buffer->data.readFailed = 0;
    std::int32_t eventType;
    ReadMessageBytes(messages.buffer->data, &eventType, 4);
    if (messages.buffer->data.readFailed) return nullptr;
    const auto payloadLength = static_cast<std::int32_t>(ReadWord(messages));
    if (eventType == runtime.types[InputEventName::Pc]) {
        auto* mouse = runtime.devices.mouse(runtime.devices.context);
        auto* keyboard = runtime.devices.keyboard(runtime.devices.context);
        if (!mouse && !keyboard) {
            SkipMessageBytes(messages.buffer->data, payloadLength);
            return nullptr;
        }
        // Native dereferences both when either is present. A single null
        // provider is an invalid native device configuration.
        if (!mouse || !keyboard) throw foundation::StreamError("native PC events require both input drivers");
        const auto action = static_cast<std::int32_t>(ReadWord(messages));
        const auto button = static_cast<std::int32_t>(ReadWord(messages));
        const auto value = ReadWord(messages);
        auto* mouseState = ReadDeviceState(*mouse, messages);
        auto* keyboardState = ReadDeviceState(*keyboard, messages);
        auto* event = static_cast<InputEvent*>(runtime.events.allocate(runtime.events.context, sizeof(InputEvent)));
        if (!event) return nullptr; // native also leaves the decoded states unreleased here
        const auto activeAction = names.ReferenceCount(action) > 0 ? action : -1;
        if (activeAction != -1) names.AddRef(activeAction);
        const auto eventClass = runtime.types[InputEventName::Pc];
        names.AddRef(eventClass);
        ConstructEventBase(*event, eventClass, names);
        event->virtualTable = 0x9e5500;
        event->data.pc = {mouseState, keyboardState, value, button};
        event->action = activeAction;
        names.AddRef(activeAction);
        event->ownsStates = 1;
        if (eventClass != -1) names.Release(eventClass);
        if (activeAction != -1) names.Release(activeAction);
        return event;
    }
    if (eventType == runtime.types[InputEventName::Joystick]) {
        const auto device = static_cast<std::int32_t>(ReadWord(messages));
        auto* driver = GetInputDevice(runtime.devices, device);
        if (!driver) {
            // Original skips the complete payload length after already
            // consuming its device word, including the four-byte overshoot.
            SkipMessageBytes(messages.buffer->data, payloadLength);
            return nullptr;
        }
        driver->SelectDevice(static_cast<std::int32_t>(std::uint32_t(device) - 3));
        const auto action = static_cast<std::int32_t>(ReadWord(messages));
        const auto button = static_cast<std::int32_t>(ReadWord(messages));
        const auto value = ReadWord(messages);
        auto* state = ReadDeviceState(*driver, messages);
        auto* event = static_cast<InputEvent*>(runtime.events.allocate(runtime.events.context, sizeof(InputEvent)));
        if (!event) return nullptr;
        const auto eventClass = runtime.types[InputEventName::Joystick];
        names.AddRef(eventClass);
        const auto activeAction = names.ReferenceCount(action) > 0 ? action : -1;
        if (activeAction != -1) names.AddRef(activeAction);
        ConstructEventBase(*event, eventClass, names);
        event->virtualTable = 0x9e5510;
        event->data.joystick = {state, value, button, device};
        event->action = activeAction;
        names.AddRef(activeAction);
        event->ownsStates = 1;
        if (activeAction != -1) names.Release(activeAction);
        if (eventClass != -1) names.Release(eventClass);
        return event;
    }
    if (runtime.unknownEvent)
        runtime.unknownEvent(runtime.diagnosticContext, "../..\\prog/engine/core\\UserInput.cpp", 0x189, eventType, names.Name(eventType));
    return nullptr;
}

bool ClassifyInputButton(const InputEvent& event, const InputEventTypes& types,
    const foundation::GlobalNameMap& names, std::int32_t& device, std::int32_t& button) {
    // This compares interned string pointers, including the shared empty
    // fallback of inactive IDs. Replacing it with numeric ID comparison would
    // change the original behavior for released/invalid event names.
    auto is = [&](std::int32_t left, std::int32_t right) {return names.Name(left) == names.Name(right);};
    bool pc = is(event.eventClass, types[InputEventName::Pc]);
    for (const auto type : types.otherPc) if (!pc) pc = is(event.eventClass, type);
    if (!pc) {
        if (is(event.eventClass, types[InputEventName::Joystick]) || is(event.eventClass, types.otherJoystick)) {
            const bool pressed = !is(event.action, types[InputEventName::JoystickButtonUp]);
            device = event.data.joystick.device;
            button = event.data.joystick.button;
            return pressed;
        }
        device = button = 0;
        return false;
    }
    if (is(event.action, types[InputEventName::KeyboardUp])) {
        device = 2; button = event.data.pc.button; return false;
    }
    if (is(event.action, types[InputEventName::KeyboardDown]) || is(event.action, types[InputEventName::KeyboardRepeat])) {
        device = 2; button = event.data.pc.button; return true;
    }
    if (is(event.action, types[InputEventName::MouseLeftDown]) || is(event.action, types[InputEventName::MouseRightDown]) ||
        is(event.action, types[InputEventName::MouseMiddleDown])) {
        device = 1; button = event.data.pc.button; return true;
    }
    for (auto type : {InputEventName::MouseLeftUp, InputEventName::MouseRightUp, InputEventName::MouseMiddleUp,
        InputEventName::MouseWheelUp, InputEventName::MouseWheelDown}) {
        if (is(event.action, types[type])) {device = 1; button = event.data.pc.button; return false;}
    }
    device = button = 0;
    return false;
}
void DeletePcInputEvent(InputEvent* event, std::uint32_t flags, InputEventRuntime& runtime) {
    event->virtualTable = 0x9e5500;
    if (event->ownsStates) {
        if (event->data.pc.mouse) event->data.pc.mouse->Destroy();
        if (event->data.pc.keyboard) event->data.pc.keyboard->Destroy();
    }
    if (event->action != -1) runtime.names.Release(event->action);
    DestroyEventBase(*event, runtime.names);
    if (flags & 1) runtime.globalDeleteAllocator.release(runtime.globalDeleteAllocator.context, event);
}
void DeleteJoystickInputEvent(InputEvent* event, std::uint32_t flags, InputEventRuntime& runtime) {
    event->virtualTable = 0x9e5510;
    if (event->ownsStates && event->data.joystick.state) event->data.joystick.state->Destroy();
    if (event->action != -1) runtime.names.Release(event->action);
    DestroyEventBase(*event, runtime.names);
    if (flags & 1) runtime.globalDeleteAllocator.release(runtime.globalDeleteAllocator.context, event);
}
} // namespace lrc::input
