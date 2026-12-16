#pragma once
#include "RecoveredDirectInputMouse.h"
#include "RecoveredDirectInputKeyboardFactory.h" // Shared event/error platform.
#include <memory>
#include <vector>

namespace lrc::input {
// Semantic COM setup surface. Calls retain their native order and HRESULTs;
// device lifetime remains with the returned mouse, not this adapter.
class DirectInputMouseSetup {
public:
    virtual ~DirectInputMouseSetup() = default;
    virtual std::int32_t CreateSystemMouse(DirectInputDeviceApi*&) = 0;
    virtual std::int32_t SetMouseDataFormat(DirectInputDeviceApi&) = 0;
    virtual std::int32_t SetCooperativeLevel(DirectInputDeviceApi&, std::uintptr_t window, std::uint32_t flags) = 0;
    virtual std::int32_t SetBufferSize(DirectInputDeviceApi&, std::uint32_t entries) = 0;
    virtual std::int32_t SetEventNotification(DirectInputDeviceApi&, std::uintptr_t event) = 0;
};
class Win32DirectInputMouseSetup final : public DirectInputMouseSetup {
public:
    explicit Win32DirectInputMouseSetup(void* input) : input_(input) {}
    std::int32_t CreateSystemMouse(DirectInputDeviceApi*&) override;
    std::int32_t SetMouseDataFormat(DirectInputDeviceApi&) override;
    std::int32_t SetCooperativeLevel(DirectInputDeviceApi&, std::uintptr_t, std::uint32_t) override;
    std::int32_t SetBufferSize(DirectInputDeviceApi&, std::uint32_t) override;
    std::int32_t SetEventNotification(DirectInputDeviceApi&, std::uintptr_t) override;
private:
    void* input_;
    // Stable host adapters contain no owning COM reference. Native Release is
    // explicit, including the original early-failure paths that omit Release.
    std::vector<std::unique_ptr<Win32DirectInputDevice>> adapters_;
};
// Host compatibility endpoints. They preserve HRESULTs and require the same
// real Win32 adapter as normal setup. Use the axis-only format only after a
// successful capability query reports no buttons; it keeps all 11 original
// offsets and marks button matching optional. It supplies no button events.
std::int32_t GetDirectInputMouseButtonCount(DirectInputDeviceApi&,std::uint32_t&);
std::int32_t SetAxisOnlyDirectInputMouseFormat(DirectInputDeviceApi&);
struct DirectInputMouseFactory {
    DirectInputMouseSetup& setup;
    InputDeviceCreationPlatform& platform;
    foundation::ContainerAllocator& objects;
    foundation::ContainerAllocator& globalDelete;
    void* windowContext;
    std::uintptr_t (*currentWindow)(void*); // 006D079C; read after SetDataFormat
};
DirectInputMouseRecord* CreateDirectInputMouse(DirectInputMouseFactory&); // 007FEC3C
} // namespace lrc::input
