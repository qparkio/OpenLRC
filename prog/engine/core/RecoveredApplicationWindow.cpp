#include "RecoveredApplicationWindow.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <float.h>

namespace lrc::input {
bool DispatchWindowMessageHooks(WindowMessageHooks& hooks, GuiWindowHandle window, std::uint32_t message,
        std::uint32_t wparam, std::uint32_t lparam, std::int32_t& result) {
    for (std::int32_t i = 0; i < hooks.count; ++i) {
        auto& hook = *hooks.entries[i];
        const auto disposition = hook.process(hook.context, window, message, wparam, lparam, result);
        if (disposition == 2) return true;
        if (disposition == 1) return false;
    }
    return false;
}
void AcquireApplicationInput(WindowInputAcquisition& input) {
    if (auto* keyboard = input.classes.keyboard) input.keyboard(input.context, *keyboard);
    if (auto* mouse = input.classes.mouse) input.mouse(input.context, *mouse);
    if (auto* additional = input.additionalClass) input.additional(input.context, additional);
}
void* Win32ApplicationWindowPlatform::CurrentProcess() { return ::GetCurrentProcess(); }
void Win32ApplicationWindowPlatform::SetPriority(void* process, std::uint32_t priority) { ::SetPriorityClass(process, priority); }
void Win32ApplicationWindowPlatform::SetCursor(void* cursor) { ::SetCursor(static_cast<HCURSOR>(cursor)); }
void Win32ApplicationWindowPlatform::GetClientRectangle(GuiWindowHandle window, dagor_native::dx9::WindowRectangle& rectangle) {
    ::GetClientRect(static_cast<HWND>(window), reinterpret_cast<RECT*>(&rectangle));
}
std::int32_t Win32ApplicationWindowPlatform::DefaultProcedure(GuiWindowHandle window, std::uint32_t message,
        std::uint32_t wparam, std::uint32_t lparam) {
    return ::DefWindowProcA(static_cast<HWND>(window), message, wparam, static_cast<LPARAM>(lparam));
}
void Win32ApplicationWindowPlatform::ResetFloatingPoint() { ::_fpreset(); }

std::int32_t DispatchApplicationWindowMessage(ApplicationWindowRuntime& runtime, GuiWindowHandle window,
        std::uint32_t message, std::uint32_t wparam, std::uint32_t lparam) {
    std::int32_t result;
    if (DispatchWindowMessageHooks(runtime.hooks, window, message, wparam, lparam, result)) return result;
    auto& state = runtime.state;
    auto& platform = runtime.platform;
    const auto setActivePriority = [&] {
        auto* process = platform.CurrentProcess();
        platform.SetPriority(process, state.highPriority ? HIGH_PRIORITY_CLASS : NORMAL_PRIORITY_CLASS);
    };
    const auto activate = [&] {
        if (state.initializing || state.active) return;
        setActivePriority();
        platform.SetCursor(nullptr);
        state.active = 1;
        platform.ResetFloatingPoint();
    };
    const auto deactivate = [&] {
        if (state.initializing || !state.active) return;
        auto* process = platform.CurrentProcess();
        platform.SetPriority(process, IDLE_PRIORITY_CLASS);
        state.focusLost = 1;
        state.active = 0;
    };
    switch (message) {
    case WM_ACTIVATE:
        // This initial test deliberately uses the complete DWORD, before the
        // low-word activation code. The high word contains the minimized flag.
        if (wparam) AcquireApplicationInput(runtime.input);
        switch (wparam & 0xffff) {
        case WA_ACTIVE: case WA_CLICKACTIVE: activate(); break;
        case WA_INACTIVE: deactivate(); break;
        }
        break;
    case WM_SETFOCUS:
        platform.SetCursor(nullptr);
        foundation::ResetEngineTime(runtime.time, runtime.clock);
        setActivePriority();
        break;
    case WM_SYSCOMMAND:
        // The original compares the complete value, without masking 0xFFF0.
        if (wparam == SC_KEYMENU || wparam == SC_MOUSEMENU) return 0;
        break;
    case WM_ACTIVATEAPP:
        if (wparam & 0xffff) activate(); else deactivate();
        break;
    case WM_CREATE: {
        dagor_native::dx9::WindowRectangle rectangle;
        platform.GetClientRectangle(window, rectangle);
        // Native uses right/bottom directly, not right-left or bottom-top.
        state.scaleX = static_cast<float>(640.0 / static_cast<double>(rectangle.right));
        state.scaleY = static_cast<float>(480.0 / static_cast<double>(rectangle.bottom));
        break;
    }
    case WM_SIZE:
        if (wparam != SIZE_MINIMIZED) {
            state.scaleX = static_cast<float>(640.0 / static_cast<double>(lparam & 0xffff));
            state.scaleY = static_cast<float>(480.0 / static_cast<double>(lparam >> 16));
        }
        break;
    case WM_CLOSE:
        if (auto* client = runtime.closeClient) {
            if (!(client->canClose(client->context) & 0xff)) return 0;
        }
        state.closing = 1;
        break;
    case WM_DESTROY:
        runtime.sources.currentWindow = nullptr;
        if (auto* driver = runtime.driver) {
            auto* methods = reinterpret_cast<const dagor_native::dx9::DriverMethods*>(driver->methods);
            methods->DetachDriverWindow(driver, window);
        }
        if (state.closing) runtime.exitEngine(runtime.exitContext, 0);
        break;
    case WM_SETCURSOR:
        if (!state.windowed || (lparam & 0xffff) == HTCLIENT) {
            platform.SetCursor(nullptr);
            return 1;
        }
        break;
    case WM_WINDOWPOSCHANGING:
        if (state.preventMove) reinterpret_cast<ApplicationWindowPosition*>(lparam)->flags |= SWP_NOMOVE;
        return 0;
    }
    return platform.DefaultProcedure(window, message, wparam, lparam);
}
} // namespace lrc::input
