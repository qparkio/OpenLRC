#pragma once
#include "RecoveredDirectInputKeyboardClass.h"
#include "RecoveredDirectInputKeyboardFactory.h"

namespace lrc::input {
class KeyboardWorkerPlatform : public InputClassPlatform {
public:
    virtual std::int32_t ResetEvent(std::uintptr_t) = 0;
    virtual std::uintptr_t CreateKeyboardThread(DirectInputKeyboardClassRecord&, std::uint32_t stackBytes) = 0;
};
using KeyboardWorkerRoutine = std::uint32_t (*)(void*, DirectInputKeyboardClassRecord&);
// The runtime and this adapter must outlive all created threads. The class
// destructor joins and closes those threads before releasing class storage.
class Win32KeyboardWorkerPlatform final : public KeyboardWorkerPlatform {
public:
    Win32KeyboardWorkerPlatform(void* context, KeyboardWorkerRoutine routine);
    ~Win32KeyboardWorkerPlatform();
    std::uintptr_t CreateControlEvent() override;
    std::int32_t SetEvent(std::uintptr_t) override;
    std::int32_t ResetEvent(std::uintptr_t) override;
    void Sleep(std::uint32_t) override;
    std::int32_t ThreadExitCode(std::uintptr_t, std::uint32_t&) override;
    std::int32_t Close(std::uintptr_t) override;
    std::uintptr_t CreateKeyboardThread(DirectInputKeyboardClassRecord&, std::uint32_t) override;
private:
    struct StartContext;
    void* context_;
    KeyboardWorkerRoutine routine_;
    Win32InputClassPlatform platform_;
    std::vector<std::unique_ptr<StartContext>> starts_;
};
struct KeyboardClassControl {
    KeyboardClassStatus& status;
    SharedKeyboardState& shared;
    KeyboardWorkerPlatform& platform;
    DirectInputKeyboardFactory& factory;
    foundation::ContainerAllocator& classObjects;
    foundation::ContainerAllocator& globalDelete;
};
DirectInputKeyboardClassRecord* CreateKeyboardClass(KeyboardClassControl&, bool directInputAvailable); // 007FDED0
bool InitializeKeyboardClass(DirectInputKeyboardClassRecord&, KeyboardClassControl&); // 007FE588
void RecreateKeyboardClassDevice(DirectInputKeyboardClassRecord&, KeyboardClassControl&); // 007FE120
void ShutdownKeyboardClass(DirectInputKeyboardClassRecord&, KeyboardClassControl&); // 007FE0C0
} // namespace lrc::input
