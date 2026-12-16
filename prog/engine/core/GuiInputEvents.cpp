#include "GuiInputEvents.h"

namespace lrc::input {
GuiWindowHandle CurrentGuiInputWindow(const GuiInputSources& sources) {return sources.currentWindow;}
GuiInputSourceRecord* FindGuiInputSource(const GuiInputSources& sources, GuiWindowHandle window) {
    auto* const* records = reinterpret_cast<GuiInputSourceRecord* const*>(sources.records.data);
    for (std::int32_t index = 0; index < sources.records.count; ++index)
        if (records[index] && records[index]->windowHandle == window) return records[index];
    return nullptr;
}
namespace {
enum class Kind {KeyDown, KeyUp, MouseMove, MouseDown, MouseUp, Wheel};
void Emit(GuiInputEventRuntime& runtime, Kind kind, std::int32_t argument) {
    auto* message = BeginInputEvent(runtime.messages, runtime.types.ids[static_cast<unsigned>(InputEventName::Pc)]);
    if (!message) throw foundation::StreamError("native GUI producer dereferences its missing message buffer");
    MessageBufferIo output(message->data);
    const auto source = reinterpret_cast<std::uintptr_t>(FindGuiInputSource(runtime.sources, CurrentGuiInputWindow(runtime.sources)));
    std::int32_t action, button = argument;
    switch (kind) {
    case Kind::KeyDown: action = runtime.types[InputEventName::KeyboardDown]; break;
    case Kind::KeyUp: action = runtime.types[InputEventName::KeyboardUp]; break;
    case Kind::MouseMove: action = runtime.types[InputEventName::MouseMove]; button = -1; break;
    case Kind::MouseDown:
        action = argument >= 0 && argument <= 2 ? runtime.types.ids[static_cast<unsigned>(InputEventName::MouseLeftDown) + argument] : 0;
        break;
    case Kind::MouseUp:
        action = argument >= 0 && argument <= 2 ? runtime.types.ids[static_cast<unsigned>(InputEventName::MouseLeftUp) + argument] : 0;
        break;
    case Kind::Wheel: action = runtime.types[argument < 0 ? InputEventName::MouseWheelDown : InputEventName::MouseWheelUp]; break;
    default: throw foundation::StreamError("invalid GUI producer kind");
    }
    output.Write(&action, 4);
    if (kind == Kind::Wheel) button = argument < 0 ? 4 : 3;
    output.Write(&button, 4);
    output.Write(&source, 4);
    // Native takes a keyboard pointer before the mouse pointer, but serializes
    // mouse first. A mouse callback can change the registry without changing
    // the already captured keyboard object.
    auto* keyboard = GetKeyboardDriver(runtime.drivers);
    auto* mouse = GetMouseDriver(runtime.drivers);
    if (mouse) mouse->WriteState(output);
    if (keyboard) keyboard->WriteState(output);
    EndInputEvent(runtime.messages);
}
}
void EmitGuiKeyboardDown(GuiInputEventRuntime& runtime, GuiKeyboardBackend& backend, std::int32_t key, std::int32_t repeatFlag) {
    (void)repeatFlag;
    backend.State();
    Emit(runtime, Kind::KeyDown, key);
}
void EmitGuiKeyboardUp(GuiInputEventRuntime& runtime, GuiKeyboardBackend& backend, std::int32_t key) {
    backend.State();
    Emit(runtime, Kind::KeyUp, key);
}
void EmitGuiMouseMove(GuiInputEventRuntime& runtime, GuiMouseBackend& backend, std::int32_t deltaX, std::int32_t deltaY) {
    (void)deltaX; (void)deltaY;
    backend.State();
    Emit(runtime, Kind::MouseMove, -1);
}
void EmitGuiMouseDown(GuiInputEventRuntime& runtime, GuiMouseBackend& backend, std::int32_t button) {
    backend.State();
    Emit(runtime, Kind::MouseDown, button);
}
void EmitGuiMouseUp(GuiInputEventRuntime& runtime, GuiMouseBackend& backend, std::int32_t button) {
    backend.State();
    Emit(runtime, Kind::MouseUp, button);
}
void EmitGuiMouseWheel(GuiInputEventRuntime& runtime, GuiMouseBackend& backend, std::int32_t delta) {
    backend.State();
    Emit(runtime, Kind::Wheel, delta);
}
} // namespace lrc::input
