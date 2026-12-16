#include "GuiInputDevices.h"
#include <cmath>
#include <cstring>
#include <limits>

namespace lrc::input {
namespace {
GuiKeyboardBackend& Keyboard(const GuiInputDriverRecord& driver) {
    return *static_cast<GuiKeyboardBackend*>(driver.backend);
}
GuiMouseBackend& Mouse(const GuiInputDriverRecord& driver) {
    return *static_cast<GuiMouseBackend*>(driver.backend);
}
std::int32_t TruncateCoordinate(float value) {
    // FISTP under temporary round-toward-zero returns integer indefinite for
    // NaN, infinity or out-of-range values, and restores the caller's mode.
    const double truncated = std::trunc(static_cast<double>(value));
    if (!std::isfinite(truncated) || truncated < -2147483648.0 || truncated > 2147483647.0)
        return std::numeric_limits<std::int32_t>::min();
    return static_cast<std::int32_t>(truncated);
}
}

std::uint8_t EnableGuiKeyboard(std::int32_t mode) {return mode == 1;}
std::uint8_t EnableGuiMouse(std::int32_t mode) {return mode == 1 || mode == 2;}
const char* GuiInputButtonName(const GuiInputDriverRecord& driver, std::int32_t code) {
    return driver.backend ? driver.backend->ButtonName(code) : nullptr;
}
void WriteGuiKeyboardState(const GuiInputDriverRecord& driver,
        const std::array<std::uint32_t, 8>& pressedKeys, foundation::ByteOutput& output) {
    if (!driver.backend) return;
    const auto flags = Keyboard(driver).State().flags;
    output.Write(&flags, sizeof(flags));
    // Native reads the separate global key bitmap again after each output
    // callback. It does not serialize the bitmap returned by backend State().
    for (unsigned word = 0; word < pressedKeys.size(); ++word) {
        if (!pressedKeys[word]) continue;
        for (unsigned bit = 0; bit < 32; ++bit) {
            if (pressedKeys[word] & (std::uint32_t(1) << bit)) {
                const auto key = static_cast<std::uint8_t>(word * 32 + bit);
                output.Write(&key, 1);
            }
        }
    }
    const std::uint8_t terminator = 255;
    output.Write(&terminator, 1);
}
void WriteGuiMouseState(const GuiInputDriverRecord& driver, foundation::ByteOutput& output) {
    if (driver.backend) {
        const auto& state = Mouse(driver).State();
        output.Write(&state, sizeof(state));
    }
}
std::uint32_t GuiKeyboardFlags(const GuiInputDriverRecord& driver) {
    return driver.backend ? Keyboard(driver).State().flags : 0;
}
std::uint32_t GuiKeyboardButton(const GuiInputDriverRecord& driver, std::int32_t key) {
    if (!driver.backend) return 0;
    const auto& state = Keyboard(driver).State();
    if (key < 0 || key >= 256) throw foundation::StreamError("native GUI keyboard query indexes outside 256 keys");
    return (state.keys[static_cast<unsigned>(key) >> 5] & (std::uint32_t(1) << (key & 31))) != 0;
}
std::uint32_t GuiMouseButtons(const GuiInputDriverRecord& driver) {
    return driver.backend ? Mouse(driver).State().buttons : 0;
}
std::uint32_t GuiMouseButton(const GuiInputDriverRecord& driver, std::int32_t button) {
    return driver.backend ? (Mouse(driver).State().buttons & (std::uint32_t(1) << (std::uint32_t(button) & 31))) != 0 : 0;
}
GuiMouseCoordinates& GuiMousePosition(const GuiInputDriverRecord& driver, GuiMouseCoordinates& output) {
    if (!driver.backend) {
        output.x = output.y = 0;
        return output;
    }
    const auto& first = Mouse(driver).State();
    // The first callback may replace the provider. Both state calls precede
    // the coordinate loads, so the second call can also mutate the first state.
    if (!driver.backend) throw foundation::StreamError("native GUI mouse callback cleared its backend");
    const auto& second = Mouse(driver).State();
    std::uint32_t x, y;
    std::memcpy(&x, &first.x, 4);
    std::memcpy(&y, &second.y, 4);
    std::memcpy(&output.x, &x, 4);
    std::memcpy(&output.y, &y, 4);
    return output;
}
void SetGuiMousePosition(const GuiInputDriverRecord& driver, const GuiMouseCoordinates& position) {
    if (!driver.backend) return;
    auto& backend = Mouse(driver); // native caches this before converting both coordinates
    const auto x = TruncateCoordinate(position.x);
    const auto y = TruncateCoordinate(position.y);
    backend.SetPosition(x, y);
}
void SendGuiMouseCommand(const GuiInputDriverRecord& driver, std::int32_t value) {
    if (driver.backend) Mouse(driver).Command(value);
}
void ResetGuiMouseBackend(const GuiInputDriverRecord& driver) {
    if (driver.backend) Mouse(driver).Reset();
}
std::int32_t QueryGuiMouseBackend(const GuiInputDriverRecord& driver) {
    return driver.backend ? Mouse(driver).Query() : 0;
}
void DeleteGuiInputDriver(GuiInputDriverRecord& driver, std::uint32_t flags, foundation::ContainerAllocator& allocator) {
    driver.stateVirtualTable = 0x009d8798;
    driver.virtualTable = 0x009d8778;
    if (flags & 1) allocator.release(allocator.context, &driver);
}
void DeleteGuiInputDriverFromState(std::uint32_t* stateView, std::uint32_t flags, foundation::ContainerAllocator& allocator) {
    auto& driver = *reinterpret_cast<GuiInputDriverRecord*>(reinterpret_cast<unsigned char*>(stateView) - 4);
    DeleteGuiInputDriver(driver, flags, allocator);
}
} // namespace lrc::input
