#include "RecoveredDirectInputKeyboard.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>

namespace lrc::input {
std::int32_t Win32InputEventHandles::Close(std::uintptr_t handle) {return ::CloseHandle(reinterpret_cast<HANDLE>(handle));}
std::uint32_t Win32DirectInputDevice::Release() {return static_cast<IDirectInputDevice8A*>(device_)->Release();}
std::int32_t Win32DirectInputDevice::Acquire() {return static_cast<IDirectInputDevice8A*>(device_)->Acquire();}
std::int32_t Win32DirectInputDevice::Unacquire() {return static_cast<IDirectInputDevice8A*>(device_)->Unacquire();}
std::int32_t Win32DirectInputDevice::GetBufferedData(std::uint32_t bytes, DirectInputEvent* events,
        std::uint32_t& count, std::uint32_t flags) {
    static_assert(sizeof(DIDEVICEOBJECTDATA) == sizeof(DirectInputEvent));
    static_assert(sizeof(DWORD) == sizeof(count));
    return static_cast<IDirectInputDevice8A*>(device_)->GetDeviceData(bytes,
        reinterpret_cast<DIDEVICEOBJECTDATA*>(events), reinterpret_cast<DWORD*>(&count), flags);
}
DirectInputKeyboardRecord& ConstructDirectInputKeyboard(DirectInputKeyboardRecord& record, DirectInputDeviceApi* device) {
    ConstructKeyboardDevice(record.keyboard);
    record.keyboard.virtualTable = 0x00a127f0;
    record.device = device;
    record.notificationEvent = 0;
    return record;
}
void DestroyDirectInputKeyboard(DirectInputKeyboardRecord& record, InputEventHandles& handles) {
    record.keyboard.virtualTable = 0x00a127f0;
    if (record.notificationEvent) handles.Close(record.notificationEvent);
    if (record.device) record.device->Release();
    record.device = nullptr;
    DestroyKeyboardDevice(record.keyboard);
}
void DeleteDirectInputKeyboard(DirectInputKeyboardRecord& record, std::uint32_t flags,
        InputEventHandles& handles, foundation::ContainerAllocator& globalDelete) {
    DestroyDirectInputKeyboard(record, handles);
    if (flags & 1) globalDelete.release(globalDelete.context, &record);
}
const char* DirectInputKeyboardName() {return "Keyboard @ dinput8";}
std::int32_t AcquireDirectInputKeyboard(const DirectInputKeyboardRecord& record) {
    return record.device ? record.device->Acquire() : 0;
}
std::int32_t UnacquireDirectInputKeyboard(const DirectInputKeyboardRecord& record) {
    return record.device ? record.device->Unacquire() : 0;
}
namespace {
DirectInputDeviceApi& CurrentDevice(const DirectInputKeyboardRecord& record) {
    if (!record.device) throw foundation::StreamError("native DirectInput keyboard polling requires a device");
    return *record.device;
}
}
void PollDirectInputKeyboard(DirectInputKeyboardRecord& record, SharedKeyboardState& shared) {
    std::array<DirectInputEvent, 8> events;
    std::uint32_t count;
    do {
        count = static_cast<std::uint32_t>(events.size());
        if (CurrentDevice(record).GetBufferedData(sizeof(DirectInputEvent), events.data(), count, 0) < 0) {
            std::int32_t result;
            do {result = CurrentDevice(record).Acquire();}
            while (result == static_cast<std::int32_t>(0x8007001eu));
            if (result < 0) return;
            count = static_cast<std::uint32_t>(events.size());
            // The original ignores the retry HRESULT and processes its count.
            // Provider output must describe initialized records, even on that
            // retry failure; otherwise the native stack reads are indeterminate.
            CurrentDevice(record).GetBufferedData(sizeof(DirectInputEvent), events.data(), count, 0);
        }
        for (std::uint32_t index = 0; index < count; ++index) {
            if (index >= events.size()) throw foundation::StreamError("native DirectInput keyboard batch exceeds its stack buffer");
            if (events[index].value & 0x80) KeyboardKeyDown(record.keyboard, shared, static_cast<std::int32_t>(events[index].offset));
            else KeyboardKeyUp(record.keyboard, shared, static_cast<std::int32_t>(events[index].offset));
        }
    } while (count);
}
} // namespace lrc::input
