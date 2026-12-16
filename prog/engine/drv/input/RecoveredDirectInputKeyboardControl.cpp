#include "RecoveredDirectInputKeyboardControl.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace lrc::input {
struct Win32KeyboardWorkerPlatform::StartContext {
    void* context;
    KeyboardWorkerRoutine routine;
    DirectInputKeyboardClassRecord* record;
    static DWORD WINAPI Run(void* opaque) {
        auto& start = *static_cast<StartContext*>(opaque);
        return start.routine(start.context, *start.record);
    }
};
Win32KeyboardWorkerPlatform::Win32KeyboardWorkerPlatform(void* context, KeyboardWorkerRoutine routine)
    : context_(context), routine_(routine) {}
Win32KeyboardWorkerPlatform::~Win32KeyboardWorkerPlatform() = default;
std::uintptr_t Win32KeyboardWorkerPlatform::CreateControlEvent() {return platform_.CreateControlEvent();}
std::int32_t Win32KeyboardWorkerPlatform::SetEvent(std::uintptr_t event) {return platform_.SetEvent(event);}
std::int32_t Win32KeyboardWorkerPlatform::ResetEvent(std::uintptr_t event) {return ::ResetEvent(reinterpret_cast<HANDLE>(event));}
void Win32KeyboardWorkerPlatform::Sleep(std::uint32_t duration) {platform_.Sleep(duration);}
std::int32_t Win32KeyboardWorkerPlatform::ThreadExitCode(std::uintptr_t thread, std::uint32_t& code) {return platform_.ThreadExitCode(thread, code);}
std::int32_t Win32KeyboardWorkerPlatform::Close(std::uintptr_t handle) {return platform_.Close(handle);}
std::uintptr_t Win32KeyboardWorkerPlatform::CreateKeyboardThread(DirectInputKeyboardClassRecord& record, std::uint32_t stackBytes) {
    if (!routine_) throw foundation::StreamError("keyboard worker routine is not connected");
    auto start = std::make_unique<StartContext>(StartContext{context_, routine_, &record});
    auto* argument = start.get(); starts_.push_back(std::move(start));
    DWORD id = 0;
    return reinterpret_cast<std::uintptr_t>(::CreateThread(nullptr, stackBytes, StartContext::Run, argument, 0, &id));
}
namespace {
bool KeyboardWorkerRunning(const DirectInputKeyboardClassRecord& record, KeyboardWorkerPlatform& platform) {
    if (!record.workerThread) return false;
    std::uint32_t exitCode = STILL_ACTIVE;
    if (!platform.ThreadExitCode(record.workerThread, exitCode))
        throw foundation::StreamError("Cannot read DirectInput keyboard worker status");
    return exitCode == STILL_ACTIVE;
}
void PauseKeyboardWorker(DirectInputKeyboardClassRecord& record, KeyboardWorkerPlatform& platform) {
    if (!KeyboardWorkerRunning(record, platform)) return;
    record.workerCommand = 2;
    if (!platform.SetEvent(record.controlEvent))
        throw foundation::StreamError("Cannot signal DirectInput keyboard worker pause");
    while (record.workerCommand != 4) {
        // A terminated producer cannot acknowledge a new pause. Keep its
        // actual command and handle for the class owner's join/Close path.
        if (!KeyboardWorkerRunning(record, platform)) return;
        platform.Sleep(50);
    }
}
}
void RecreateKeyboardClassDevice(DirectInputKeyboardClassRecord& record, KeyboardClassControl& control) {
    PauseKeyboardWorker(record, control.platform);
    UnacquireKeyboardClass(record);
    if (record.device) DeleteDirectInputKeyboard(*record.device, 1, control.platform, control.globalDelete);
    const auto wasEnabled = record.enabled;
    record.device = nullptr;
    EnableKeyboardClass(record, control.status, 0);
    record.device = CreateDirectInputKeyboard(control.factory);
    if (record.device) {
        control.status.present = 1;
        EnableKeyboardClass(record, control.status, wasEnabled);
    } else {
        control.status.present = 0;
        control.status.enabled = 0;
    }
    SetKeyboardClassClient(record, record.client);
    AcquireKeyboardClass(record);
    if (record.workerThread && !KeyboardWorkerRunning(record, control.platform)) {
        // Device recreation needs a live producer. Release only a proven
        // terminated handle; the normal paused thread is resumed below.
        if (!control.platform.Close(record.workerThread))
            throw foundation::StreamError("Cannot close terminated DirectInput keyboard worker");
        record.workerThread = 0;
    }
    if (!record.workerThread) {
        control.platform.ResetEvent(record.controlEvent);
        record.workerThread = control.platform.CreateKeyboardThread(record, 0x4000);
    }
    // This also executes when CreateThread fails and leaves the handle zero.
    record.workerCommand = 1;
    control.platform.SetEvent(record.controlEvent);
    if (record.device) PollDirectInputKeyboard(*record.device, control.shared);
}
bool InitializeKeyboardClass(DirectInputKeyboardClassRecord& record, KeyboardClassControl& control) {
    control.status.enabled = 0;
    RecreateKeyboardClassDevice(record, control);
    if (record.device) EnableKeyboardClass(record, control.status, 1);
    return true; // Native returns one even when no keyboard could be created.
}
DirectInputKeyboardClassRecord* CreateKeyboardClass(KeyboardClassControl& control, bool directInputAvailable) {
    if (!directInputAvailable) return nullptr;
    InitializeKeyboardModifierTable(control.shared.modifierBits);
    control.shared.state = {};
    auto* record = static_cast<DirectInputKeyboardClassRecord*>(control.classObjects.allocate(control.classObjects.context, sizeof(DirectInputKeyboardClassRecord)));
    if (record) ConstructKeyboardClass(*record, control.platform);
    if (!record) throw foundation::StreamError("native keyboard class initialization dereferences null after allocation failure");
    if (!InitializeKeyboardClass(*record, control)) {
        DeleteKeyboardClass(*record, 1, control.platform, control.globalDelete);
        return nullptr;
    }
    return record;
}
void ShutdownKeyboardClass(DirectInputKeyboardClassRecord& record, KeyboardClassControl& control) {
    PauseKeyboardWorker(record, control.platform);
    UnacquireKeyboardClass(record);
    if (record.device) DeleteDirectInputKeyboard(*record.device, 1, control.platform, control.globalDelete);
    record.device = nullptr;
    control.status.present = 0;
    DeleteKeyboardClass(record, 1, control.platform, control.globalDelete);
}
} // namespace lrc::input
