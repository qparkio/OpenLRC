#include "RecoveredDirectInputWorkers.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace lrc::input {
std::uint32_t Win32InputWorkerWaitPlatform::WaitControl(std::uintptr_t event, std::uint32_t milliseconds) {
    return ::WaitForSingleObject(reinterpret_cast<HANDLE>(event), milliseconds);
}
std::uint32_t Win32InputWorkerWaitPlatform::WaitInput(std::uintptr_t control, std::uintptr_t input, std::uint32_t milliseconds) {
    const HANDLE events[]{reinterpret_cast<HANDLE>(control), reinterpret_cast<HANDLE>(input)};
    return ::WaitForMultipleObjects(2, events, FALSE, milliseconds);
}
std::int32_t Win32InputWorkerWaitPlatform::ResetControl(std::uintptr_t event) {
    return ::ResetEvent(reinterpret_cast<HANDLE>(event));
}
namespace {
template<class Runtime, class Record, class Poll, class Acquire>
std::uint32_t RunWorker(Runtime& runtime, Record& record, const char* name, Poll poll, Acquire acquire) {
    const auto slot = runtime.contexts.Register(name);
    try {
        bool active = false;
        for (;;) {
            const auto controlEvent = record.controlEvent;
            // Native007FEE09/007FE3E9 reads the device even while paused.
            // The class owner deletes/replaces it after pause acknowledgement,
            // and native factory failure also starts a disabled worker. Read
            // the notification handle only while its live owner is enabled.
            auto result = std::uint32_t{};
            if (active && record.enabled) {
                auto* device = record.device;
                if (!device) throw foundation::StreamError("active DirectInput worker has no device");
                result = runtime.platform.WaitInput(controlEvent, device->notificationEvent, 500);
            } else result = runtime.platform.WaitControl(controlEvent, 500);
            if (result == WAIT_OBJECT_0) {
                const auto command = record.workerCommand;
                if (command == 3) {
                    runtime.contexts.Unregister(slot);
                    runtime.platform.ResetControl(record.controlEvent);
                    record.workerCommand = 4;
                    return 0;
                }
                if (command == 1 || command == 2) {
                    active = command == 1;
                    runtime.platform.ResetControl(record.controlEvent);
                    record.workerCommand = 4;
                }
            }
            if (active && record.enabled) {
                // Callbacks and waits may have replaced the current device.
                if (auto* current = record.device) {
                    if (result == WAIT_OBJECT_0 + 1) poll(*current, runtime.shared);
                    else acquire(*current); // Also on timeout, failed wait and resume.
                }
            }
        }
    } catch (const diagnostics::ThreadException& error) {
        diagnostics::ReportThreadException(runtime.exceptions, error.Storage(), 1);
    }
    // The caught String is released before unregistering the thread name.
    runtime.contexts.Unregister(slot);
    return 0;
}
}
std::uint32_t RunKeyboardInputWorker(KeyboardWorkerRuntime& runtime, DirectInputKeyboardClassRecord& record) {
    return RunWorker(runtime, record, "keyboard_thread", PollDirectInputKeyboard, AcquireDirectInputKeyboard);
}
std::uint32_t RunMouseInputWorker(MouseWorkerRuntime& runtime, DirectInputMouseClassRecord& record) {
    return RunWorker(runtime, record, "mouse_thread", PollDirectInputMouse, AcquireDirectInputMouse);
}
std::uint32_t KeyboardWorkerEntry(void* context, DirectInputKeyboardClassRecord& record) {
    return RunKeyboardInputWorker(*static_cast<KeyboardWorkerRuntime*>(context), record);
}
std::uint32_t MouseWorkerEntry(void* context, DirectInputMouseClassRecord& record) {
    return RunMouseInputWorker(*static_cast<MouseWorkerRuntime*>(context), record);
}
} // namespace lrc::input
