#pragma once
#include "RecoveredDirectInputKeyboard.h"

namespace lrc::input {
struct DirectInputKeyboardClassRecord {
    std::uint32_t virtualTable;
    DirectInputKeyboardRecord* device;
    KeyboardDeviceClient* client;
    std::uint8_t enabled;
    std::array<std::uint8_t, 3> retainedPadding;
    std::uintptr_t controlEvent;
    volatile std::int32_t workerCommand;
    std::uintptr_t workerThread;
};
static_assert(sizeof(DirectInputKeyboardClassRecord) == 28);
static_assert(offsetof(DirectInputKeyboardClassRecord, enabled) == 12 && offsetof(DirectInputKeyboardClassRecord, workerThread) == 24);
struct KeyboardClassStatus {std::uint8_t present, enabled;}; // 0092FBC0/0092FBC1
class InputClassPlatform : public InputEventHandles {
public:
    virtual std::uintptr_t CreateControlEvent() = 0; // CreateEventA(null,TRUE,FALSE,null)
    virtual std::int32_t SetEvent(std::uintptr_t) = 0;
    virtual void Sleep(std::uint32_t milliseconds) = 0;
    virtual std::int32_t ThreadExitCode(std::uintptr_t thread, std::uint32_t& code) = 0;
};
class Win32InputClassPlatform final : public InputClassPlatform {
public:
    std::uintptr_t CreateControlEvent() override;
    std::int32_t SetEvent(std::uintptr_t) override;
    void Sleep(std::uint32_t) override;
    std::int32_t ThreadExitCode(std::uintptr_t, std::uint32_t&) override;
    std::int32_t Close(std::uintptr_t) override;
};
DirectInputKeyboardClassRecord& ConstructKeyboardClass(DirectInputKeyboardClassRecord&, InputClassPlatform&); // 007FE058
void EnableKeyboardClass(DirectInputKeyboardClassRecord&, KeyboardClassStatus&, std::uint8_t); // 007FE090
void AcquireKeyboardClass(const DirectInputKeyboardClassRecord&); // 007FE0A0
void UnacquireKeyboardClass(const DirectInputKeyboardClassRecord&); // 007FE0B0
std::int32_t KeyboardClassDeviceCount(const DirectInputKeyboardClassRecord&); // 007FE380
DirectInputKeyboardRecord* KeyboardClassDevice(const DirectInputKeyboardClassRecord&, std::int32_t index); // 007FEDB4
void SetKeyboardClassClient(DirectInputKeyboardClassRecord&, KeyboardDeviceClient*); // 007FE390
void DestroyKeyboardClass(DirectInputKeyboardClassRecord&, InputClassPlatform&,
    foundation::ContainerAllocator& globalDelete); // 007FDF64
void DeleteKeyboardClass(DirectInputKeyboardClassRecord&, std::uint32_t flags,
    InputClassPlatform&, foundation::ContainerAllocator& globalDelete); // 007FDEB0
} // namespace lrc::input
