#pragma once
#include "GuiInputDevices.h"
#include "UserInputEvents.h"

namespace lrc::input {
using GuiWindowHandle = void*; // HWND; proven by DirectInput SetCooperativeLevel.
// Only the pointer at +58 is read by this lookup. The surrounding GUI object
// has its own recovery; these bytes are retained rather than assigned names
// without evidence from that object's constructor and virtual methods.
struct GuiInputSourceRecord {
    std::array<std::uint8_t, 0x58> precedingFields;
    GuiWindowHandle windowHandle;
};
static_assert(offsetof(GuiInputSourceRecord, windowHandle) == 0x58);
struct GuiInputSources {
    GuiWindowHandle currentWindow = nullptr; // native 009A11E0
    foundation::RawStorage records; // 00933BA8 capacity, +04 count, +08 pointer array
};
GuiWindowHandle CurrentGuiInputWindow(const GuiInputSources&); // 006D079C
GuiInputSourceRecord* FindGuiInputSource(const GuiInputSources&, GuiWindowHandle); // 005EAFA8

struct GuiInputEventRuntime {
    MessageBufferRuntime& messages;
    InputDeviceRegistry& drivers;
    InputEventTypes& types;
    GuiInputSources& sources;
};
void EmitGuiKeyboardDown(GuiInputEventRuntime&, GuiKeyboardBackend&, std::int32_t key,
    std::int32_t repeatFlag); // 00761AC0, repeatFlag is ignored by the original
void EmitGuiKeyboardUp(GuiInputEventRuntime&, GuiKeyboardBackend&, std::int32_t key); // 00761B60
void EmitGuiMouseMove(GuiInputEventRuntime&, GuiMouseBackend&, std::int32_t deltaX,
    std::int32_t deltaY); // 00761FE4, movement arguments ignored; snapshot contains coordinates
void EmitGuiMouseDown(GuiInputEventRuntime&, GuiMouseBackend&, std::int32_t button); // 00762084
void EmitGuiMouseUp(GuiInputEventRuntime&, GuiMouseBackend&, std::int32_t button); // 00762194
void EmitGuiMouseWheel(GuiInputEventRuntime&, GuiMouseBackend&, std::int32_t delta); // 007622A4
} // namespace lrc::input
