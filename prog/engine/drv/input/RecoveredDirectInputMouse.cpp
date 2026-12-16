#include "RecoveredDirectInputMouse.h"
#include "../../anim_v20/ExtendedFloat.h"
#include <cmath>
#include <cstring>
#include <limits>
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace lrc::input {
namespace {
using dagor::animation::detail::ExtendedFloat;
float AsFloat(std::uint32_t bits) {float value; std::memcpy(&value, &bits, 4); return value;}
std::uint32_t Bits(float value) {std::uint32_t bits; std::memcpy(&bits, &value, 4); return bits;}
ExtendedFloat ScaledInteger(std::int32_t value, float scale) {
    // FILD gives an exact 32-bit integer, while converting directly to float
    // would discard low bits. Each same-sign part is exactly binary32; their
    // products and sum require at most 55 significant bits, fitting x87's 64.
    const auto high = value / 65536 * 65536;
    const auto low = value - high;
    if (!high) return ExtendedFloat::productMemory(static_cast<float>(low), scale);
    auto product = ExtendedFloat::productMemory(static_cast<float>(high), scale);
    return low ? product.add(ExtendedFloat::productMemory(static_cast<float>(low), scale)) : product;
}
std::int32_t TruncateToInteger(float value) {
    // FISTP with RC=truncate returns integer-indefinite when out of range.
    if (!std::isfinite(value) || static_cast<double>(value) >= 2147483648.0 || value < -2147483648.0)
        return std::numeric_limits<std::int32_t>::min();
    return static_cast<std::int32_t>(value);
}
DirectInputDeviceApi& CurrentDevice(const DirectInputMouseRecord& record) {
    if (!record.device) throw foundation::StreamError("native DirectInput mouse polling requires a device");
    return *record.device;
}
}
std::uintptr_t Win32MouseCapture::SetCapture(std::uintptr_t window) {
    return reinterpret_cast<std::uintptr_t>(::SetCapture(reinterpret_cast<HWND>(window)));
}
std::int32_t Win32MouseCapture::ReleaseCapture() {return ::ReleaseCapture();}
MouseDeviceRecord& ConstructMouseDevice(MouseDeviceRecord& record) {
    record.virtualTable = 0x00a12b9c;
    record.client = nullptr;
    record.state = {};
    record.minimumX = record.minimumY = 0;
    record.maximumX = record.maximumY = 1024;
    return record;
}
void DestroyMouseDevice(MouseDeviceRecord& record) {
    record.virtualTable = 0x00a12b9c;
    if (record.client) {record.client->Detached(record); record.client = nullptr;}
}
void SetMouseDeviceClient(MouseDeviceRecord& record, MouseDeviceClient* client) {
    if (record.client == client) return;
    if (record.client) record.client->Detached(record);
    record.client = client;
    if (client) client->Attached(record);
}
const char* MouseButtonName(std::int32_t index) {
    static const char* const names[]{"MouseLB", "MouseRB", "MouseMB", "MWheelUp", "MWheelDown"};
    return index >= 0 && index < 5 ? names[index] : nullptr;
}
bool ClampMousePosition(MouseDeviceRecord& record) {
    // Keep exact integers after the first clamp even if FST32 rounded a limit.
    // The native comparison still uses that unrounded value in the x87 stack.
    double x = record.state.x, y = record.state.y;
    bool changed = false;
    if (record.minimumX > x) {x = record.minimumX; record.state.x = static_cast<float>(x); changed = true;}
    if (record.minimumY > y) {y = record.minimumY; record.state.y = static_cast<float>(y); changed = true;}
    if (x > record.maximumX) {record.state.x = static_cast<float>(record.maximumX); changed = true;}
    if (y > record.maximumY) {record.state.y = static_cast<float>(record.maximumY); changed = true;}
    return changed;
}
void SetMouseLimits(MouseDeviceRecord& record, std::int32_t minimumX, std::int32_t minimumY,
        std::int32_t maximumX, std::int32_t maximumY, MousePositionDispatch position) {
    record.minimumX = minimumX; record.minimumY = minimumY;
    record.maximumX = maximumX; record.maximumY = maximumY;
    if (ClampMousePosition(record)) position.set(position.context, record,
        TruncateToInteger(record.state.x), TruncateToInteger(record.state.y));
}
std::uintptr_t CaptureMouseWindow(MouseCaptureApi& capture, std::uintptr_t window) {return capture.SetCapture(window);}
std::int32_t ReleaseMouseCapture(MouseCaptureApi& capture) {return capture.ReleaseCapture();}
void MoveMouse(MouseDeviceRecord& record, SharedMouseState& shared, std::int32_t deltaX, std::int32_t deltaY) {
    const auto x = ScaledInteger(deltaX, shared.scaleX), y = ScaledInteger(deltaY, shared.scaleY);
    const float storedX = x.toFloat(), storedY = y.toFloat();
    shared.state.additional[0] = Bits(ExtendedFloat::fromFloat(AsFloat(shared.state.additional[0])).add(x).toFloat());
    shared.state.additional[1] = Bits(ExtendedFloat::fromFloat(AsFloat(shared.state.additional[1])).add(y).toFloat());
    record.state.additional[0] = Bits(storedX); record.state.additional[1] = Bits(storedY);
    record.state.x = ExtendedFloat::fromFloat(record.state.x).add(x).toFloat();
    record.state.y = ExtendedFloat::fromFloat(record.state.y).add(y).toFloat();
    ClampMousePosition(record);
    shared.state.x = record.state.x; shared.state.y = record.state.y;
    // Native FCOMP/JE treats unordered as equal for this notification gate.
    if (record.client && ((!std::isnan(storedX) && storedX != 0) || (!std::isnan(storedY) && storedY != 0)))
        record.client->Moved(record, storedX, storedY);
}
void MouseButtonDown(MouseDeviceRecord& record, SharedMouseState& shared, std::int32_t button) {
    const auto mask = std::uint32_t{1} << (static_cast<std::uint32_t>(button) & 31);
    record.state.buttons |= mask; shared.state.buttons |= mask;
    if (record.client) record.client->Pressed(record, button);
}
void MouseButtonUp(MouseDeviceRecord& record, SharedMouseState& shared, std::int32_t button) {
    const auto mask = std::uint32_t{1} << (static_cast<std::uint32_t>(button) & 31);
    record.state.buttons &= ~mask; shared.state.buttons &= ~mask;
    if (record.client) record.client->Released(record, button);
}
void MouseWheel(MouseDeviceRecord& record, SharedMouseState& shared, std::int32_t delta) {
    shared.state.additional[2] = Bits(ScaledInteger(delta, shared.scaleWheel)
        .addMemory(AsFloat(shared.state.additional[2])).toFloat());
    if (record.client) record.client->Wheel(record, delta);
}
DirectInputMouseRecord& ConstructDirectInputMouse(DirectInputMouseRecord& record, DirectInputDeviceApi* device) {
    ConstructMouseDevice(record.mouse);
    record.mouse.virtualTable = 0x00a12b58;
    record.device = device;
    record.notificationEvent = 0;
    record.mode = 1;
    return record;
}
void DestroyDirectInputMouse(DirectInputMouseRecord& record, InputEventHandles& handles) {
    record.mouse.virtualTable = 0x00a12b58;
    if (record.notificationEvent) handles.Close(record.notificationEvent);
    if (record.device) record.device->Release();
    record.device = nullptr;
    DestroyMouseDevice(record.mouse);
}
void DeleteDirectInputMouse(DirectInputMouseRecord& record, std::uint32_t flags,
        InputEventHandles& handles, foundation::ContainerAllocator& globalDelete) {
    DestroyDirectInputMouse(record, handles);
    if (flags & 1) globalDelete.release(globalDelete.context, &record);
}
const char* DirectInputMouseName() {return "Mouse @ dinput8";}
std::uint8_t DirectInputMouseMode(const DirectInputMouseRecord& record) {return record.mode;}
void SetDirectInputMouseMode(DirectInputMouseRecord& record, std::uint32_t mode) {record.mode = static_cast<std::uint8_t>(mode);}
std::int32_t AcquireDirectInputMouse(const DirectInputMouseRecord& record) {return record.device ? record.device->Acquire() : 0;}
std::int32_t UnacquireDirectInputMouse(const DirectInputMouseRecord& record) {return record.device ? record.device->Unacquire() : 0;}
void SetDirectInputMousePosition(MouseDeviceRecord& record, SharedMouseState& shared, std::int32_t x, std::int32_t y) {
    record.state.x = static_cast<float>(x); record.state.y = static_cast<float>(y);
    ClampMousePosition(record);
    shared.state.x = record.state.x; shared.state.y = record.state.y;
    if (record.client) record.client->Moved(record, 0.0f, 0.0f);
}
MousePositionDispatch DirectInputMousePositionDispatch(SharedMouseState& shared) {
    return {&shared, [](void* context, MouseDeviceRecord& record, std::int32_t x, std::int32_t y) {
        SetDirectInputMousePosition(record, *static_cast<SharedMouseState*>(context), x, y);
    }};
}
void PollDirectInputMouse(DirectInputMouseRecord& record, SharedMouseState& shared) {
    std::array<DirectInputEvent, 32> events;
    std::uint32_t count, deltaX = 0, deltaY = 0, timestamp = 0;
    bool pending = false;
    auto flush = [&] {MoveMouse(record.mouse, shared, static_cast<std::int32_t>(deltaX), static_cast<std::int32_t>(deltaY));};
    do {
        count = static_cast<std::uint32_t>(events.size());
        if (CurrentDevice(record).GetBufferedData(sizeof(DirectInputEvent), events.data(), count, 0) < 0) {
            std::int32_t result;
            do {result = CurrentDevice(record).Acquire();} while (result == static_cast<std::int32_t>(0x8007001eu));
            if (result < 0) break;
            count = static_cast<std::uint32_t>(events.size());
            // Retry HRESULT is ignored, exactly as for the native keyboard.
            CurrentDevice(record).GetBufferedData(sizeof(DirectInputEvent), events.data(), count, 0);
        }
        for (std::uint32_t index = 0; index < count; ++index) {
            if (index >= events.size()) throw foundation::StreamError("native DirectInput mouse batch exceeds its stack buffer");
            const auto& event = events[index];
            if (event.offset == 0 || event.offset == 4) {
                if (!pending) {pending = true; deltaX = deltaY = 0; timestamp = event.timestamp;}
                else if (timestamp != event.timestamp) {flush(); deltaX = deltaY = 0; timestamp = event.timestamp;}
                if (!event.offset) deltaX += event.value; else deltaY += event.value;
            } else {
                if (pending) {pending = false; flush();}
                if (event.offset >= 12 && event.offset <= 14) {
                    const auto button = static_cast<std::int32_t>(event.offset - 12);
                    if (event.value & 0x80) MouseButtonDown(record.mouse, shared, button);
                    else MouseButtonUp(record.mouse, shared, button);
                } else if (event.offset == 8) {
                    MouseWheel(record.mouse, shared, static_cast<std::int32_t>(event.value));
                }
            }
        }
    } while (count);
    if (pending) flush();
}
} // namespace lrc::input
