#pragma once
#include "RecoveredKeyboardDevice.h"

namespace lrc::input {
struct DirectInputEvent {
    std::uint32_t offset, value, timestamp, sequence, applicationData;
};
static_assert(sizeof(DirectInputEvent) == 20);
class DirectInputDeviceApi {
public:
    virtual ~DirectInputDeviceApi() = default;
    virtual std::uint32_t Release() = 0; // IUnknown +08
    virtual std::int32_t Acquire() = 0; // IDirectInputDevice8 +1C
    virtual std::int32_t Unacquire() = 0; // +20
    virtual std::int32_t GetBufferedData(std::uint32_t recordBytes, DirectInputEvent*,
        std::uint32_t& count, std::uint32_t flags) = 0; // +28
};
class InputEventHandles {
public:
    virtual ~InputEventHandles() = default;
    virtual std::int32_t Close(std::uintptr_t handle) = 0;
};
class Win32InputEventHandles final : public InputEventHandles {
public:
    std::int32_t Close(std::uintptr_t) override;
};
// Non-owning semantic adapter: Release is explicit and follows the native
// lifetime sequence. The host sidecar does not add a COM reference.
class Win32DirectInputDevice final : public DirectInputDeviceApi {
public:
    explicit Win32DirectInputDevice(void* device) : device_(device) {}
    void* NativeDevice() const noexcept {return device_;}
    std::uint32_t Release() override;
    std::int32_t Acquire() override;
    std::int32_t Unacquire() override;
    std::int32_t GetBufferedData(std::uint32_t, DirectInputEvent*, std::uint32_t&, std::uint32_t) override;
private:
    void* device_;
};
struct DirectInputKeyboardRecord {
    KeyboardDeviceRecord keyboard;
    DirectInputDeviceApi* device;
    std::uintptr_t notificationEvent;
};
static_assert(sizeof(DirectInputKeyboardRecord) == 52 && offsetof(DirectInputKeyboardRecord, device) == 44);
DirectInputKeyboardRecord& ConstructDirectInputKeyboard(DirectInputKeyboardRecord&, DirectInputDeviceApi*); // 007FE5F8
void DestroyDirectInputKeyboard(DirectInputKeyboardRecord&, InputEventHandles&); // 007FE61C
void DeleteDirectInputKeyboard(DirectInputKeyboardRecord&, std::uint32_t flags,
    InputEventHandles&, foundation::ContainerAllocator& globalDelete); // 007FDF44
const char* DirectInputKeyboardName(); // 007FE5F0
std::int32_t AcquireDirectInputKeyboard(const DirectInputKeyboardRecord&); // 007FE698
std::int32_t UnacquireDirectInputKeyboard(const DirectInputKeyboardRecord&); // 007FE6AC
void PollDirectInputKeyboard(DirectInputKeyboardRecord&, SharedKeyboardState&); // 007FE6BC
} // namespace lrc::input
