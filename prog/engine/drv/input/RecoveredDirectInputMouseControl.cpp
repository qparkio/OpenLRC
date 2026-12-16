#include "RecoveredDirectInputMouseControl.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace lrc::input {
struct Win32MouseWorkerPlatform::StartContext {
    void* context;
    MouseWorkerRoutine routine;
    DirectInputMouseClassRecord* record;
    static DWORD WINAPI Run(void* opaque) {
        auto& start = *static_cast<StartContext*>(opaque);
        return start.routine(start.context, *start.record);
    }
};
Win32MouseWorkerPlatform::Win32MouseWorkerPlatform(void* context, MouseWorkerRoutine routine)
    : context_(context), routine_(routine) {}
Win32MouseWorkerPlatform::~Win32MouseWorkerPlatform() = default;
std::uintptr_t Win32MouseWorkerPlatform::CreateControlEvent() {return platform_.CreateControlEvent();}
std::int32_t Win32MouseWorkerPlatform::SetEvent(std::uintptr_t event) {return platform_.SetEvent(event);}
std::int32_t Win32MouseWorkerPlatform::ResetEvent(std::uintptr_t event) {return ::ResetEvent(reinterpret_cast<HANDLE>(event));}
void Win32MouseWorkerPlatform::Sleep(std::uint32_t duration) {platform_.Sleep(duration);}
std::int32_t Win32MouseWorkerPlatform::ThreadExitCode(std::uintptr_t thread, std::uint32_t& code) {return platform_.ThreadExitCode(thread, code);}
std::int32_t Win32MouseWorkerPlatform::Close(std::uintptr_t handle) {return platform_.Close(handle);}
std::uintptr_t Win32MouseWorkerPlatform::CreateMouseThread(DirectInputMouseClassRecord& record, std::uint32_t stackBytes) {
    if (!routine_) throw foundation::StreamError("mouse worker routine is not connected");
    auto start = std::make_unique<StartContext>(StartContext{context_, routine_, &record});
    auto* argument = start.get(); starts_.push_back(std::move(start));
    DWORD id = 0;
    return reinterpret_cast<std::uintptr_t>(::CreateThread(nullptr, stackBytes, StartContext::Run, argument, 0, &id));
}
namespace {
bool MouseWorkerRunning(const DirectInputMouseClassRecord& record, MouseWorkerPlatform& platform) {
    if (!record.workerThread) return false;
    std::uint32_t exitCode = STILL_ACTIVE;
    if (!platform.ThreadExitCode(record.workerThread, exitCode))
        throw foundation::StreamError("Cannot read DirectInput mouse worker status");
    return exitCode == STILL_ACTIVE;
}
void PauseMouseWorker(DirectInputMouseClassRecord& record, MouseWorkerPlatform& platform) {
    if (!MouseWorkerRunning(record, platform)) return;
    record.workerCommand = 2;
    if (!platform.SetEvent(record.controlEvent))
        throw foundation::StreamError("Cannot signal DirectInput mouse worker pause");
    while (record.workerCommand != 4) {
        // A terminated producer cannot acknowledge a new pause. Keep its
        // actual command and handle for the class owner's join/Close path.
        if (!MouseWorkerRunning(record, platform)) return;
        platform.Sleep(50);
    }
}
}
void RecreateMouseClassDevice(DirectInputMouseClassRecord& record, MouseClassControl& control) {
    PauseMouseWorker(record, control.platform);
    UnacquireMouseClass(record);
    if (record.device) DeleteDirectInputMouse(*record.device, 1, control.platform, control.globalDelete);
    const auto wasEnabled = record.enabled;
    record.device = nullptr;
    EnableMouseClass(record, control.status, 0);
    record.device = CreateDirectInputMouse(control.factory);
    if (record.device) {
        control.status.present = 1;
        EnableMouseClass(record, control.status, wasEnabled);
    } else {
        control.status.present = 0;
        control.status.enabled = 0;
    }
    SetMouseClassClient(record, record.client);
    AcquireMouseClass(record);
    if (record.workerThread && !MouseWorkerRunning(record, control.platform)) {
        // Device recreation needs a live producer. Release only a proven
        // terminated handle; the normal paused thread is resumed below.
        if (!control.platform.Close(record.workerThread))
            throw foundation::StreamError("Cannot close terminated DirectInput mouse worker");
        record.workerThread = 0;
    }
    if (!record.workerThread) {
        control.platform.ResetEvent(record.controlEvent);
        record.workerThread = control.platform.CreateMouseThread(record, 0x4000);
    }
    // This also executes when CreateThread fails and leaves the handle zero.
    record.workerCommand = 1;
    control.platform.SetEvent(record.controlEvent);
    if (record.device) PollDirectInputMouse(*record.device, control.shared);
}
bool InitializeMouseClass(DirectInputMouseClassRecord& record, MouseClassControl& control) {
    control.status.enabled = 0;
    RecreateMouseClassDevice(record, control);
    if (record.device) EnableMouseClass(record, control.status, 1);
    return true; // Native returns one even when no mouse could be created.
}
DirectInputMouseClassRecord* CreateMouseClass(MouseClassControl& control, bool directInputAvailable) {
    if (!directInputAvailable) return nullptr;
    control.shared.state = {};
    auto* record = static_cast<DirectInputMouseClassRecord*>(control.classObjects.allocate(control.classObjects.context, sizeof(DirectInputMouseClassRecord)));
    if (record) ConstructMouseClass(*record, control.platform);
    if (!record) throw foundation::StreamError("native mouse class initialization dereferences null after allocation failure");
    if (!InitializeMouseClass(*record, control)) {
        DeleteMouseClass(*record, 1, control.platform, control.globalDelete);
        return nullptr;
    }
    return record;
}
void ShutdownMouseClass(DirectInputMouseClassRecord& record, MouseClassControl& control) {
    PauseMouseWorker(record, control.platform);
    UnacquireMouseClass(record);
    if (record.device) DeleteDirectInputMouse(*record.device, 1, control.platform, control.globalDelete);
    record.device = nullptr;
    control.status.present = 0;
    DeleteMouseClass(record, 1, control.platform, control.globalDelete);
}
} // namespace lrc::input
