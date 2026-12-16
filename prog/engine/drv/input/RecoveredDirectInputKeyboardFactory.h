#pragma once
#include "RecoveredDirectInputKeyboard.h"
#include <memory>
#include <vector>

namespace lrc::input {
// Semantic COM setup surface. Calls retain their native order and HRESULTs;
// device lifetime remains with the returned keyboard, not this adapter.
class DirectInputKeyboardSetup {
public:
    virtual ~DirectInputKeyboardSetup() = default;
    virtual std::int32_t CreateSystemKeyboard(DirectInputDeviceApi*&) = 0;
    virtual std::int32_t SetKeyboardDataFormat(DirectInputDeviceApi&) = 0;
    virtual std::int32_t SetCooperativeLevel(DirectInputDeviceApi&, std::uintptr_t window, std::uint32_t flags) = 0;
    virtual std::int32_t SetBufferSize(DirectInputDeviceApi&, std::uint32_t entries) = 0;
    virtual std::int32_t SetEventNotification(DirectInputDeviceApi&, std::uintptr_t event) = 0;
};
class Win32DirectInputKeyboardSetup final : public DirectInputKeyboardSetup {
public:
    explicit Win32DirectInputKeyboardSetup(void* input) : input_(input) {}
    std::int32_t CreateSystemKeyboard(DirectInputDeviceApi*&) override;
    std::int32_t SetKeyboardDataFormat(DirectInputDeviceApi&) override;
    std::int32_t SetCooperativeLevel(DirectInputDeviceApi&, std::uintptr_t, std::uint32_t) override;
    std::int32_t SetBufferSize(DirectInputDeviceApi&, std::uint32_t) override;
    std::int32_t SetEventNotification(DirectInputDeviceApi&, std::uintptr_t) override;
private:
    void* input_;
    // Stable host adapters contain no owning COM reference. Native Release is
    // explicit, including the original early-failure paths that omit Release.
    std::vector<std::unique_ptr<Win32DirectInputDevice>> adapters_;
};
class InputDeviceCreationPlatform : public InputEventHandles {
public:
    virtual std::uintptr_t CreateNotificationEvent() = 0; // CreateEventA(NULL,FALSE,FALSE,NULL)
    virtual std::uint32_t LastError() = 0;
    virtual void DiscardErrorText(std::uint32_t error) = 0; // 00592524 dependency
};
class Win32InputDeviceCreationPlatform final : public InputDeviceCreationPlatform {
public:
    std::uintptr_t CreateNotificationEvent() override;
    std::uint32_t LastError() override;
    void DiscardErrorText(std::uint32_t) override;
    std::int32_t Close(std::uintptr_t) override;
};
struct DirectInputKeyboardFactory {
    DirectInputKeyboardSetup& setup;
    InputDeviceCreationPlatform& platform;
    foundation::ContainerAllocator& objects;
    foundation::ContainerAllocator& globalDelete;
    void* windowContext;
    std::uintptr_t (*currentWindow)(void*); // 006D079C; read after SetDataFormat
};
DirectInputKeyboardRecord* CreateDirectInputKeyboard(DirectInputKeyboardFactory&); // 007FE208
} // namespace lrc::input
