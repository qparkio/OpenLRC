#pragma once
#include "RecoveredDirectInputMouse.h"
#include "RecoveredDirectInputKeyboardClass.h" // Shared Win32 class-event interface.

namespace lrc::input {
struct DirectInputMouseClassRecord {
    std::uint32_t virtualTable;
    DirectInputMouseRecord* device;
    MouseDeviceClient* client;
    std::uint8_t enabled;
    std::array<std::uint8_t, 3> retainedPadding;
    std::uintptr_t controlEvent;
    volatile std::int32_t workerCommand;
    std::uintptr_t workerThread;
};
static_assert(sizeof(DirectInputMouseClassRecord) == 28);
static_assert(offsetof(DirectInputMouseClassRecord, enabled) == 12 && offsetof(DirectInputMouseClassRecord, workerThread) == 24);
struct MouseClassStatus {std::uint8_t present, enabled;}; // 0092FFE0/0092FFE1
DirectInputMouseClassRecord& ConstructMouseClass(DirectInputMouseClassRecord&, InputClassPlatform&); // 007FEA8C
void EnableMouseClass(DirectInputMouseClassRecord&, MouseClassStatus&, std::uint8_t); // 007FEAC4
void AcquireMouseClass(const DirectInputMouseClassRecord&); // 007FEAD4
void UnacquireMouseClass(const DirectInputMouseClassRecord&); // 007FEAE4
void DestroyMouseClass(DirectInputMouseClassRecord&, InputClassPlatform&, foundation::ContainerAllocator&); // 007FE998
void DeleteMouseClass(DirectInputMouseClassRecord&, std::uint32_t flags, InputClassPlatform&, foundation::ContainerAllocator&); // 007FE8F0
// Typed compositions of canonically shared keyboard-class addresses. They do
// not add claims or reinterpret a mouse record as a keyboard C++ object.
std::int32_t MouseClassDeviceCount(const DirectInputMouseClassRecord&); // shared 007FE380
DirectInputMouseRecord* MouseClassDevice(const DirectInputMouseClassRecord&, std::int32_t); // shared 007FEDB4
void SetMouseClassClient(DirectInputMouseClassRecord&, MouseDeviceClient*); // shared 007FE390
} // namespace lrc::input
