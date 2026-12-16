#include "RecoveredDirectInputMouseFactory.h"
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
// Original GUID_SysMouse and the three axis GUIDs used by 00926E0C.
constexpr GUID SystemMouse{0x6f1d2b60, 0xd5a0, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0, 0}};
constexpr GUID MouseAxes[3] = {
    {0xa36d02e0, 0xc9f3, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0, 0}},
    {0xa36d02e1, 0xc9f3, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0, 0}},
    {0xa36d02e2, 0xc9f3, 0x11cf, {0xbf, 0xc7, 0x44, 0x45, 0x53, 0x54, 0, 0}}
};
}
std::int32_t Win32DirectInputMouseSetup::CreateSystemMouse(DirectInputDeviceApi*& output) {
    IDirectInputDevice8A* device = nullptr;
    const auto result = static_cast<IDirectInput8A*>(input_)->CreateDevice(SystemMouse, &device, nullptr);
    if (device) {adapters_.push_back(std::make_unique<Win32DirectInputDevice>(device)); output = adapters_.back().get();}
    return result;
}
std::int32_t Win32DirectInputMouseSetup::SetMouseDataFormat(DirectInputDeviceApi& device) {
    std::array<DIOBJECTDATAFORMAT, 11> objects{};
    for (std::uint32_t axis = 0; axis < 3; ++axis)
        objects[axis] = {&MouseAxes[axis], axis * 4, axis == 2 ? 0x80ffff03u : 0x00ffff03u, 0};
    for (std::uint32_t button = 0; button < 8; ++button)
        objects[button + 3] = {nullptr, button + 12, button >= 2 ? 0x80ffff0cu : 0x00ffff0cu, 0};
    const DIDATAFORMAT format{24, 16, 2, 20, 11, objects.data()};
    return NativeDevice(device).SetDataFormat(&format);
}
std::int32_t GetDirectInputMouseButtonCount(DirectInputDeviceApi& device,std::uint32_t& buttons) {
    DIDEVCAPS capabilities{};
    capabilities.dwSize=sizeof(capabilities);
    const auto result=NativeDevice(device).GetCapabilities(&capabilities);
    if(SUCCEEDED(result))buttons=capabilities.dwButtons;
    return result;
}
std::int32_t SetAxisOnlyDirectInputMouseFormat(DirectInputDeviceApi& device) {
    std::array<DIOBJECTDATAFORMAT,11> objects{};
    for(std::uint32_t axis=0;axis<3;++axis)
        objects[axis]={&MouseAxes[axis],axis*4,axis==2?0x80ffff03u:0x00ffff03u,0};
    for(std::uint32_t button=0;button<8;++button)
        objects[button+3]={nullptr,button+12,0x80ffff0cu,0};
    const DIDATAFORMAT format{24,16,2,20,11,objects.data()};
    return NativeDevice(device).SetDataFormat(&format);
}
std::int32_t Win32DirectInputMouseSetup::SetCooperativeLevel(DirectInputDeviceApi& device, std::uintptr_t window, std::uint32_t flags) {
    return NativeDevice(device).SetCooperativeLevel(reinterpret_cast<HWND>(window), flags);
}
std::int32_t Win32DirectInputMouseSetup::SetBufferSize(DirectInputDeviceApi& device, std::uint32_t entries) {
    DIPROPDWORD property{{20, 16, 0, 0}, entries};
    return NativeDevice(device).SetProperty(DIPROP_BUFFERSIZE, &property.diph);
}
std::int32_t Win32DirectInputMouseSetup::SetEventNotification(DirectInputDeviceApi& device, std::uintptr_t event) {
    return NativeDevice(device).SetEventNotification(reinterpret_cast<HANDLE>(event));
}
DirectInputMouseRecord* CreateDirectInputMouse(DirectInputMouseFactory& factory) {
    DirectInputDeviceApi* device = nullptr;
    auto failed = [&](std::int32_t result) {
        if (result >= 0) return false;
        factory.platform.DiscardErrorText(static_cast<std::uint32_t>(result));
        return true;
    };
    if (failed(factory.setup.CreateSystemMouse(device))) return nullptr;
    if (!device) throw foundation::StreamError("successful DirectInput creation returned no mouse device");
    if (failed(factory.setup.SetMouseDataFormat(*device))) return nullptr;
    const auto window = factory.currentWindow(factory.windowContext);
    if (failed(factory.setup.SetCooperativeLevel(*device, window, 5))) return nullptr;
    if (failed(factory.setup.SetBufferSize(*device, 32))) return nullptr;
    auto* record = static_cast<DirectInputMouseRecord*>(factory.objects.allocate(factory.objects.context, sizeof(DirectInputMouseRecord)));
    if (record) ConstructDirectInputMouse(*record, device);
    const auto event = factory.platform.CreateNotificationEvent();
    if (event) {
        const auto result = factory.setup.SetEventNotification(*device, event);
        if (result >= 0) {
            if (!record) throw foundation::StreamError("native DirectInput mouse factory writes through null after allocation failure");
            record->notificationEvent = event;
            return record;
        }
        factory.platform.DiscardErrorText(static_cast<std::uint32_t>(result));
        factory.platform.Close(event);
    } else factory.platform.DiscardErrorText(factory.platform.LastError());
    if (record) DeleteDirectInputMouse(*record, 1, factory.platform, factory.globalDelete);
    return nullptr;
}
} // namespace lrc::input
