#include "RecoveredDirectInputKeyboardFactory.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>

namespace lrc::input {
namespace {
IDirectInputDevice8A& NativeDevice(DirectInputDeviceApi& device) {
    auto* adapter = dynamic_cast<Win32DirectInputDevice*>(&device);
    if (!adapter || !adapter->NativeDevice()) throw foundation::StreamError("DirectInput setup requires its Win32 device adapter");
    return *static_cast<IDirectInputDevice8A*>(adapter->NativeDevice());
}
// GUID_SysKeyboard, GUID_Key and the 256 entries at native 007FF640. Keeping
// this descriptor local avoids assuming a different SDK's data-format table.
constexpr GUID SystemKeyboard{0x6f1d2b61, 0xd5a0, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};
constexpr GUID KeyboardKey{0x55728220, 0xd33c, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00}};
}
std::int32_t Win32DirectInputKeyboardSetup::CreateSystemKeyboard(DirectInputDeviceApi*& output) {
    IDirectInputDevice8A* device = nullptr;
    const auto result = static_cast<IDirectInput8A*>(input_)->CreateDevice(SystemKeyboard, &device, nullptr);
    if (device) {adapters_.push_back(std::make_unique<Win32DirectInputDevice>(device)); output = adapters_.back().get();}
    return result;
}
std::int32_t Win32DirectInputKeyboardSetup::SetKeyboardDataFormat(DirectInputDeviceApi& device) {
    std::array<DIOBJECTDATAFORMAT, 256> objects;
    for (std::uint32_t key = 0; key < objects.size(); ++key) objects[key] = {&KeyboardKey, key, 0x8000000cu | (key << 8), 0};
    const DIDATAFORMAT format{24, 16, 2, 256, 256, objects.data()};
    return NativeDevice(device).SetDataFormat(&format);
}
std::int32_t Win32DirectInputKeyboardSetup::SetCooperativeLevel(DirectInputDeviceApi& device, std::uintptr_t window, std::uint32_t flags) {
    return NativeDevice(device).SetCooperativeLevel(reinterpret_cast<HWND>(window), flags);
}
std::int32_t Win32DirectInputKeyboardSetup::SetBufferSize(DirectInputDeviceApi& device, std::uint32_t entries) {
    DIPROPDWORD property{{20, 16, 0, 0}, entries};
    return NativeDevice(device).SetProperty(DIPROP_BUFFERSIZE, &property.diph);
}
std::int32_t Win32DirectInputKeyboardSetup::SetEventNotification(DirectInputDeviceApi& device, std::uintptr_t event) {
    return NativeDevice(device).SetEventNotification(reinterpret_cast<HANDLE>(event));
}
std::uintptr_t Win32InputDeviceCreationPlatform::CreateNotificationEvent() {return reinterpret_cast<std::uintptr_t>(::CreateEventA(nullptr, FALSE, FALSE, nullptr));}
std::uint32_t Win32InputDeviceCreationPlatform::LastError() {return ::GetLastError();}
void Win32InputDeviceCreationPlatform::DiscardErrorText(std::uint32_t error) {
    char* text = nullptr;
    ::FormatMessageA(0x1300, nullptr, error, 0x400, reinterpret_cast<char*>(&text), 0, nullptr);
    ::LocalFree(text);
    // The original helper leaves this pointer indeterminate when FormatMessage
    // fails without assigning it. Null initialization defines that invalid
    // original branch safely; this wrapper does not claim its native parity.
}
std::int32_t Win32InputDeviceCreationPlatform::Close(std::uintptr_t handle) {return ::CloseHandle(reinterpret_cast<HANDLE>(handle));}
DirectInputKeyboardRecord* CreateDirectInputKeyboard(DirectInputKeyboardFactory& factory) {
    DirectInputDeviceApi* device = nullptr;
    auto failed = [&](std::int32_t result) {
        if (result >= 0) return false;
        factory.platform.DiscardErrorText(static_cast<std::uint32_t>(result));
        return true;
    };
    if (failed(factory.setup.CreateSystemKeyboard(device))) return nullptr;
    if (!device) throw foundation::StreamError("successful DirectInput creation returned no keyboard device");
    if (failed(factory.setup.SetKeyboardDataFormat(*device))) return nullptr;
    const auto window = factory.currentWindow(factory.windowContext);
    if (failed(factory.setup.SetCooperativeLevel(*device, window, 0x16))) return nullptr;
    if (failed(factory.setup.SetBufferSize(*device, 8))) return nullptr;
    auto* record = static_cast<DirectInputKeyboardRecord*>(factory.objects.allocate(factory.objects.context, sizeof(DirectInputKeyboardRecord)));
    if (record) ConstructDirectInputKeyboard(*record, device);
    const auto event = factory.platform.CreateNotificationEvent();
    if (event) {
        const auto result = factory.setup.SetEventNotification(*device, event);
        if (result >= 0) {
            if (!record) throw foundation::StreamError("native DirectInput keyboard factory writes through null after allocation failure");
            record->notificationEvent = event;
            return record;
        }
        factory.platform.DiscardErrorText(static_cast<std::uint32_t>(result));
        factory.platform.Close(event);
    } else factory.platform.DiscardErrorText(factory.platform.LastError());
    if (record) DeleteDirectInputKeyboard(*record, 1, factory.platform, factory.globalDelete);
    return nullptr;
}
} // namespace lrc::input
