#pragma once
#include "RecoveredDirectInputKeyboardControl.h"
#include "RecoveredDirectInputMouseControl.h"
#include "../../core/RecoveredThreadExceptions.h"

namespace lrc::input {
class InputWorkerWaitPlatform {
public:
    virtual ~InputWorkerWaitPlatform() = default;
    virtual std::uint32_t WaitControl(std::uintptr_t event, std::uint32_t milliseconds) = 0;
    virtual std::uint32_t WaitInput(std::uintptr_t control, std::uintptr_t input, std::uint32_t milliseconds) = 0;
    virtual std::int32_t ResetControl(std::uintptr_t event) = 0;
};
class Win32InputWorkerWaitPlatform final : public InputWorkerWaitPlatform {
public:
    std::uint32_t WaitControl(std::uintptr_t, std::uint32_t) override;
    std::uint32_t WaitInput(std::uintptr_t, std::uintptr_t, std::uint32_t) override;
    std::int32_t ResetControl(std::uintptr_t) override;
};
struct KeyboardWorkerRuntime {
    SharedKeyboardState& shared;
    diagnostics::ThreadContextRegistry& contexts;
    diagnostics::ThreadExceptionRuntime& exceptions;
    InputWorkerWaitPlatform& platform;
};
struct MouseWorkerRuntime {
    SharedMouseState& shared;
    diagnostics::ThreadContextRegistry& contexts;
    diagnostics::ThreadExceptionRuntime& exceptions;
    InputWorkerWaitPlatform& platform;
};
std::uint32_t RunKeyboardInputWorker(KeyboardWorkerRuntime&, DirectInputKeyboardClassRecord&); // 007FE3A8
std::uint32_t RunMouseInputWorker(MouseWorkerRuntime&, DirectInputMouseClassRecord&); // 007FEDC8
// Typed start adapters for the already recovered Win32 worker creation classes.
std::uint32_t KeyboardWorkerEntry(void*, DirectInputKeyboardClassRecord&);
std::uint32_t MouseWorkerEntry(void*, DirectInputMouseClassRecord&);
} // namespace lrc::input
