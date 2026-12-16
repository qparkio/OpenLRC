#pragma once
#include "RecoveredInputClassModules.h"
#include "GuiInputEvents.h"
#include "../include/native_dx9_driver_dispatch.h"

namespace lrc::input {
struct WindowMessageHook {
    void* context;
    // The original virtual method returns 2 to consume the message, 1 to stop
    // the hook chain without consuming, and any other value to continue.
    std::int32_t (*process)(void*, GuiWindowHandle, std::uint32_t message,
        std::uint32_t wparam, std::uint32_t lparam, std::int32_t& result);
};
struct WindowMessageHooks {
    std::int32_t count = 0; // 009B2B84; callbacks may change count and the array
    WindowMessageHook** entries = nullptr; // 009B2B88, borrowed
};
bool DispatchWindowMessageHooks(WindowMessageHooks&, GuiWindowHandle, std::uint32_t,
    std::uint32_t, std::uint32_t, std::int32_t&); // 007539F8

struct WindowInputAcquisition {
    InputClassGlobals& classes;
    void*& additionalClass; // 009A226C; its concrete class is recovered separately
    void* context;
    void (*keyboard)(void*, DirectInputKeyboardClassRecord&) =
        [](void*, DirectInputKeyboardClassRecord& r) { AcquireKeyboardClass(r); };
    void (*mouse)(void*, DirectInputMouseClassRecord&) =
        [](void*, DirectInputMouseClassRecord& r) { AcquireMouseClass(r); };
    void (*additional)(void*, void*); // virtual slot +04
};
void AcquireApplicationInput(WindowInputAcquisition&); // 00703064

struct WindowCloseClient {
    void* context;
    std::uint32_t (*canClose)(void*); // global 009A1244, slot +18; low byte only
};
struct ApplicationWindowState {
    std::uint8_t windowed = 0;    // 009A1234
    std::uint8_t preventMove = 0; // 009A19F4
    std::uint8_t closing = 0;     // 009A19D0
    std::uint8_t initializing = 0;// 0092D2E0
    std::uint8_t active = 0;      // 0092D184
    std::uint8_t highPriority = 0;// 009A2260
    std::uint8_t focusLost = 0;   // 009A1230
    float scaleX = 0, scaleY = 0; // 009A19D4 / 009A19D8
};
struct ApplicationWindowPosition {
    void* window;
    void* insertAfter;
    std::int32_t x, y, width, height;
    std::uint32_t flags;
};
static_assert(sizeof(ApplicationWindowPosition) == 28);
class ApplicationWindowPlatform {
public:
    virtual ~ApplicationWindowPlatform() = default;
    virtual void* CurrentProcess() = 0;
    virtual void SetPriority(void*, std::uint32_t) = 0;
    virtual void SetCursor(void*) = 0;
    virtual void GetClientRectangle(GuiWindowHandle, dagor_native::dx9::WindowRectangle&) = 0;
    virtual std::int32_t DefaultProcedure(GuiWindowHandle, std::uint32_t, std::uint32_t, std::uint32_t) = 0;
    virtual void ResetFloatingPoint() = 0;
};
class Win32ApplicationWindowPlatform final : public ApplicationWindowPlatform {
public:
    void* CurrentProcess() override;
    void SetPriority(void*, std::uint32_t) override;
    void SetCursor(void*) override;
    void GetClientRectangle(GuiWindowHandle, dagor_native::dx9::WindowRectangle&) override;
    std::int32_t DefaultProcedure(GuiWindowHandle, std::uint32_t, std::uint32_t, std::uint32_t) override;
    void ResetFloatingPoint() override;
};
struct ApplicationWindowRuntime {
    ApplicationWindowState& state;
    GuiInputSources& sources;
    WindowMessageHooks& hooks;
    WindowInputAcquisition& input;
    dagor_native::dx9::InitializingDriver*& driver; // 009B560C, reloaded after hooks
    WindowCloseClient*& closeClient;
    foundation::EngineClock& clock;
    foundation::EngineTimeState& time;
    ApplicationWindowPlatform& platform;
    void* exitContext;
    void (*exitEngine)(void*, std::int32_t); // composed EngineDiagnostics::Exit, 00794574
};
std::int32_t DispatchApplicationWindowMessage(ApplicationWindowRuntime&, GuiWindowHandle,
    std::uint32_t message, std::uint32_t wparam, std::uint32_t lparam); // 006D0370
} // namespace lrc::input
