#include "RecoveredDirectInputMouseClass.h"

namespace lrc::input {
DirectInputMouseClassRecord& ConstructMouseClass(DirectInputMouseClassRecord& record, InputClassPlatform& platform) {
    record.virtualTable = 0x00a12af8;
    record.device = nullptr;
    record.enabled = 0;
    record.client = nullptr;
    record.controlEvent = 0;
    record.workerCommand = 0;
    record.controlEvent = platform.CreateControlEvent();
    record.workerThread = 0;
    return record;
}
void EnableMouseClass(DirectInputMouseClassRecord& record, MouseClassStatus& status, std::uint8_t enabled) {
    record.enabled = enabled;
    status.enabled = enabled;
}
void AcquireMouseClass(const DirectInputMouseClassRecord& record) {if (record.device) AcquireDirectInputMouse(*record.device);}
void UnacquireMouseClass(const DirectInputMouseClassRecord& record) {if (record.device) UnacquireDirectInputMouse(*record.device);}
std::int32_t MouseClassDeviceCount(const DirectInputMouseClassRecord& record) {return record.device ? 1 : 0;}
DirectInputMouseRecord* MouseClassDevice(const DirectInputMouseClassRecord& record, std::int32_t index) {return index == 0 ? record.device : nullptr;}
void SetMouseClassClient(DirectInputMouseClassRecord& record, MouseDeviceClient* client) {
    record.client = client;
    if (record.device) SetMouseDeviceClient(record.device->mouse, client);
}
void DestroyMouseClass(DirectInputMouseClassRecord& record, InputClassPlatform& platform, foundation::ContainerAllocator& globalDelete) {
    record.virtualTable = 0x00a12af8;
    if (record.workerThread) {
        record.workerCommand = 3;
        platform.SetEvent(record.controlEvent);
        std::uint32_t exitCode = 0;
        while (platform.ThreadExitCode(record.workerThread, exitCode) && exitCode == 259) platform.Sleep(50);
        platform.Close(record.workerThread);
        record.workerThread = 0;
    }
    // 007FEA2D has the same unreachable EAX-based pause branch as keyboard.
    UnacquireMouseClass(record);
    if (record.device) DeleteDirectInputMouse(*record.device, 1, platform, globalDelete);
    record.device = nullptr;
    platform.Close(record.controlEvent);
    record.controlEvent = 0;
}
void DeleteMouseClass(DirectInputMouseClassRecord& record, std::uint32_t flags, InputClassPlatform& platform, foundation::ContainerAllocator& globalDelete) {
    DestroyMouseClass(record, platform, globalDelete);
    if (flags & 1) globalDelete.release(globalDelete.context, &record);
}
} // namespace lrc::input
