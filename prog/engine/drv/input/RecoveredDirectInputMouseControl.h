#pragma once
#include "RecoveredDirectInputMouseClass.h"
#include "RecoveredDirectInputMouseFactory.h"

namespace lrc::input {
class MouseWorkerPlatform : public InputClassPlatform {
public:
    virtual std::int32_t ResetEvent(std::uintptr_t) = 0;
    virtual std::uintptr_t CreateMouseThread(DirectInputMouseClassRecord&, std::uint32_t stackBytes) = 0;
};
using MouseWorkerRoutine = std::uint32_t (*)(void*, DirectInputMouseClassRecord&);
// The runtime and this adapter must outlive all created threads. The class
// destructor joins and closes those threads before releasing class storage.
class Win32MouseWorkerPlatform final : public MouseWorkerPlatform {
public:
    Win32MouseWorkerPlatform(void* context, MouseWorkerRoutine routine);
    ~Win32MouseWorkerPlatform();
    std::uintptr_t CreateControlEvent() override;
    std::int32_t SetEvent(std::uintptr_t) override;
    std::int32_t ResetEvent(std::uintptr_t) override;
    void Sleep(std::uint32_t) override;
    std::int32_t ThreadExitCode(std::uintptr_t, std::uint32_t&) override;
    std::int32_t Close(std::uintptr_t) override;
    std::uintptr_t CreateMouseThread(DirectInputMouseClassRecord&, std::uint32_t) override;
private:
    struct StartContext;
    void* context_;
    MouseWorkerRoutine routine_;
    Win32InputClassPlatform platform_;
    std::vector<std::unique_ptr<StartContext>> starts_;
};
struct MouseClassControl {
    MouseClassStatus& status;
    SharedMouseState& shared;
    MouseWorkerPlatform& platform;
    DirectInputMouseFactory& factory;
    foundation::ContainerAllocator& classObjects;
    foundation::ContainerAllocator& globalDelete;
};
DirectInputMouseClassRecord* CreateMouseClass(MouseClassControl&, bool directInputAvailable); // 007FE910
bool InitializeMouseClass(DirectInputMouseClassRecord&, MouseClassControl&); // 007FEFA8
void RecreateMouseClassDevice(DirectInputMouseClassRecord&, MouseClassControl&); // 007FEB54
void ShutdownMouseClass(DirectInputMouseClassRecord&, MouseClassControl&); // 007FEAF4
} // namespace lrc::input
