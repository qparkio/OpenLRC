#pragma once
#include "GuiInputSnapshots.h"

namespace lrc::input {
struct GuiKeyboardState {
    std::array<std::uint32_t, 8> keys;
    std::uint32_t flags;
};
static_assert(sizeof(GuiKeyboardState) == 36);

// Typed boundaries for the GUI hardware provider. These host interfaces do not
// reuse the original provider's vtable as a C++ vtable.
class GuiDeviceBackend {
public:
    virtual ~GuiDeviceBackend() = default;
    virtual const char* ButtonName(std::int32_t code) = 0; // native +14
};
class GuiKeyboardBackend : public GuiDeviceBackend {
public:
    virtual const GuiKeyboardState& State() = 0; // native +04
};
class GuiMouseBackend : public GuiDeviceBackend {
public:
    virtual const GuiMousePayload& State() = 0; // native +04
    virtual void SetPosition(std::int32_t x, std::int32_t y) = 0; // native +24
    // The wrapper proves the argument/return contracts. The meanings of these
    // three provider operations must be established in that provider's recovery.
    virtual void Command(std::int32_t value) = 0; // native +28
    virtual void Reset() = 0; // native +2C
    virtual std::int32_t Query() = 0; // native +30
};
struct GuiInputDriverRecord {
    std::uint32_t virtualTable, stateVirtualTable;
    GuiDeviceBackend* backend;
};
static_assert(sizeof(GuiInputDriverRecord) == 12);
static_assert(offsetof(GuiInputDriverRecord, stateVirtualTable) == 4);

std::uint8_t EnableGuiKeyboard(std::int32_t mode); // 006D6E00
std::uint8_t EnableGuiMouse(std::int32_t mode); // 00761E04
const char* GuiInputButtonName(const GuiInputDriverRecord&, std::int32_t code); // 00761AA8
void WriteGuiKeyboardState(const GuiInputDriverRecord&, const std::array<std::uint32_t, 8>& pressedKeys,
    foundation::ByteOutput&); // 0076186C, pressedKeys = original 009B8700
void WriteGuiMouseState(const GuiInputDriverRecord&, foundation::ByteOutput&); // 00761E20
std::uint32_t GuiKeyboardFlags(const GuiInputDriverRecord&); // 00761A58
std::uint32_t GuiKeyboardButton(const GuiInputDriverRecord&, std::int32_t); // 00761A6C
std::uint32_t GuiMouseButtons(const GuiInputDriverRecord&); // 00761F64
std::uint32_t GuiMouseButton(const GuiInputDriverRecord&, std::int32_t); // 00761F78
GuiMouseCoordinates& GuiMousePosition(const GuiInputDriverRecord&, GuiMouseCoordinates&); // 00761FA4
void SetGuiMousePosition(const GuiInputDriverRecord&, const GuiMouseCoordinates&); // 00761ECC
void SendGuiMouseCommand(const GuiInputDriverRecord&, std::int32_t); // 00761F30
void ResetGuiMouseBackend(const GuiInputDriverRecord&); // 00761F44
std::int32_t QueryGuiMouseBackend(const GuiInputDriverRecord&); // 00761F54
void DeleteGuiInputDriver(GuiInputDriverRecord&, std::uint32_t flags,
    foundation::ContainerAllocator& globalDelete); // 00761D48
void DeleteGuiInputDriverFromState(std::uint32_t* stateView, std::uint32_t flags,
    foundation::ContainerAllocator& globalDelete); // 00761D1C
} // namespace lrc::input
