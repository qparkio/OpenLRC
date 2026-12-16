#pragma once
#include "UserInputBuffer.h"
#include "UserInputDrivers.h"
#include "RecoveredEvents.h"
#include "../recovery/foundation_global_names.h"

namespace lrc::input {
enum class InputEventName : std::uint32_t {
    Pc, MouseMove, MouseLeftDown, MouseRightDown, MouseMiddleDown,
    MouseLeftUp, MouseRightUp, MouseMiddleUp, MouseWheelUp, MouseWheelDown,
    MouseLeftDoubleDown, MouseRightDoubleDown, MouseMiddleDoubleDown,
    MouseLeftDoubleUp, MouseRightDoubleUp, MouseMiddleDoubleUp,
    KeyboardUp, KeyboardDown, KeyboardRepeat, JoystickButtonDown, JoystickButtonUp, Joystick,
    Count
};
struct InputEventTypes {
    std::array<std::int32_t, static_cast<unsigned>(InputEventName::Count)> ids{}; // 009A1970..009A19C4
    // Four additional PC event classes (009A1DEC/F0/FC/1E00) and one joystick
    // class (009A1E04) are registered by the event hierarchy, outside UserInput.
    std::array<std::int32_t, 4> otherPc{};
    std::int32_t otherJoystick = -1;
    std::int32_t operator[](InputEventName name) const {return ids[static_cast<unsigned>(name)];}
};
struct InputEvent : events::EventRecord {
    union {
        struct {ButtonState *mouse, *keyboard; std::uint32_t value; std::int32_t button;} pc;
        struct {ButtonState* state; std::uint32_t value; std::int32_t button, device;} joystick;
    } data;
    std::int32_t action;
    std::uint8_t ownsStates, scriptLifetimeFlag, tailPadding[2];
};
static_assert(sizeof(InputEvent) == 0x2c);
static_assert(offsetof(InputEvent, data) == 0x14);
static_assert(offsetof(InputEvent, action) == 0x24);
static_assert(offsetof(InputEvent, scriptLifetimeFlag) == 0x29);

struct InputEventRuntime {
    MessageBufferRuntime& messages;
    InputDeviceProviders& devices;
    foundation::GlobalNameMap& names;
    InputEventTypes& types;
    foundation::ContainerAllocator& events; // allocation uses native manager0
    foundation::ContainerAllocator& globalDeleteAllocator;
    void* diagnosticContext = nullptr;
    void (*unknownEvent)(void*, const char* source, std::int32_t line, std::int32_t type, const char* name) = nullptr;
};
InputEvent* ReadNextInputEvent(InputEventRuntime&); // 006C9558
bool ClassifyInputButton(const InputEvent&, const InputEventTypes&, const foundation::GlobalNameMap&,
    std::int32_t& device, std::int32_t& button); // 006C9E48
void DeletePcInputEvent(InputEvent*, std::uint32_t flags, InputEventRuntime&); // 005C9414
void DeleteJoystickInputEvent(InputEvent*, std::uint32_t flags, InputEventRuntime&); // 005C94EC
} // namespace lrc::input
