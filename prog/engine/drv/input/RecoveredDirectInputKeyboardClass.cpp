#include "RecoveredDirectInputKeyboardClass.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace lrc::input {
std::uintptr_t Win32InputClassPlatform::CreateControlEvent() {
    return reinterpret_cast<std::uintptr_t>(::CreateEventA(nullptr, TRUE, FALSE, nullptr));
}
std::int32_t Win32InputClassPlatform::SetEvent(std::uintptr_t event) {return ::SetEvent(reinterpret_cast<HANDLE>(event));}
void Win32InputClassPlatform::Sleep(std::uint32_t time) {::Sleep(time);}
std::int32_t Win32InputClassPlatform::ThreadExitCode(std::uintptr_t thread, std::uint32_t& code) {
    DWORD value = code; const auto result = ::GetExitCodeThread(reinterpret_cast<HANDLE>(thread), &value); code = value; return result;
}
std::int32_t Win32InputClassPlatform::Close(std::uintptr_t handle) {return ::CloseHandle(reinterpret_cast<HANDLE>(handle));}
DirectInputKeyboardClassRecord& ConstructKeyboardClass(DirectInputKeyboardClassRecord& record, InputClassPlatform& platform) {
    record.virtualTable = 0x00a12790;
    record.device = nullptr;
    record.enabled = 0;
    record.client = nullptr;
    record.controlEvent = 0;
    record.workerCommand = 0;
    record.controlEvent = platform.CreateControlEvent();
    record.workerThread = 0;
    return record;
}
void EnableKeyboardClass(DirectInputKeyboardClassRecord& record, KeyboardClassStatus& status, std::uint8_t enabled) {
    record.enabled = enabled;
    status.enabled = enabled;
}
void AcquireKeyboardClass(const DirectInputKeyboardClassRecord& record) {
    if (record.device) AcquireDirectInputKeyboard(*record.device);
}
void UnacquireKeyboardClass(const DirectInputKeyboardClassRecord& record) {
    if (record.device) UnacquireDirectInputKeyboard(*record.device);
}
std::int32_t KeyboardClassDeviceCount(const DirectInputKeyboardClassRecord& record) {return record.device ? 1 : 0;}
DirectInputKeyboardRecord* KeyboardClassDevice(const DirectInputKeyboardClassRecord& record, std::int32_t index) {
    return index == 0 ? record.device : nullptr;
}
void SetKeyboardClassClient(DirectInputKeyboardClassRecord& record, KeyboardDeviceClient* client) {
    record.client = client;
    if (record.device) SetKeyboardDeviceClient(record.device->keyboard, client);
}
void DestroyKeyboardClass(DirectInputKeyboardClassRecord& record, InputClassPlatform& platform,
        foundation::ContainerAllocator& globalDelete) {
    record.virtualTable = 0x00a12790;
    if (record.workerThread) {
        record.workerCommand = 3;
        platform.SetEvent(record.controlEvent);
        std::uint32_t exitCode = 0;
        while (platform.ThreadExitCode(record.workerThread, exitCode) && exitCode == 259) platform.Sleep(50);
        platform.Close(record.workerThread);
        record.workerThread = 0;
    }
    // Native also contains an inlined pause branch after its thread-close
    // branch. EAX is zero on both incoming paths, so that branch is unreachable.
    UnacquireKeyboardClass(record);
    if (record.device) DeleteDirectInputKeyboard(*record.device, 1, platform, globalDelete);
    record.device = nullptr;
    platform.Close(record.controlEvent);
    record.controlEvent = 0;
}
void DeleteKeyboardClass(DirectInputKeyboardClassRecord& record, std::uint32_t flags,
        InputClassPlatform& platform, foundation::ContainerAllocator& globalDelete) {
    DestroyKeyboardClass(record, platform, globalDelete);
    if (flags & 1) globalDelete.release(globalDelete.context, &record);
}
} // namespace lrc::input
