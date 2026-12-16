#pragma once
#include "GameProcessFoundation.h"
#include "core/InputModuleRegistration.h"
#include "core/GuiInputModules.h"
#include "core/UserInputRegistration.h"
#include "core/RecoveredEventRegistration.h"
#include "core/RecoveredEvents.h"
#include <memory>

namespace lrc::game {
//One process owns the actual DirectInput module, device classes and live
//keyboard/mouse records. GUI wrappers and events borrow these same devices.
class GameProcessInput final {
public:
    GameProcessInput(GameProcessFoundation&,input::WindowModuleCallbacks);
    ~GameProcessInput();
    void PumpAcquisitions(bool active);
    bool WindowInputAllowed() const noexcept;
    // Consume the original serialized queue and identify pre-cancellation events.
    input::InputEvent* ReadNextBufferedEvent(bool& dispatchAllowed);
    void SetMouseViewport(std::int32_t width, std::int32_t height);
    // Windowed mice use absolute client coordinates and original GUI producers.
    // Returns true when the original logical GUI capture also needs cancelling.
    bool HandleWindowInputMessage(void* window, std::uint32_t message,
        std::uint32_t wparam, std::int32_t lparam, bool windowed);
    // Pause native event producers before their shared GUI windows are freed.
    // Module shutdown still owns joining threads and releasing the devices.
    void DetachGuiClients();
    GameProcessInput(const GameProcessInput&)=delete;
    GameProcessInput& operator=(const GameProcessInput&)=delete;
    input::DirectInputRuntimeState& DirectInput() noexcept;
    input::DirectInputModule& DirectInputModule() noexcept;
    input::InputClassGlobals& Classes() noexcept;
    input::InputClassLifecycle& ClassLifetime() noexcept;
    input::SharedKeyboardState& Keyboard() noexcept;
    input::SharedMouseState& Mouse() noexcept;
    input::GuiInputSources& Windows() noexcept;
    input::WindowModuleRegistry& WindowModules() noexcept;
    input::InputModuleRegistration& Registration() noexcept;
    input::GuiInputModule& GuiKeyboardModule() noexcept;
    input::GuiInputModule& GuiMouseModule() noexcept;
    input::GuiInputModuleGlobals& GuiKeyboardGlobals() noexcept;
    input::GuiInputModuleGlobals& GuiMouseGlobals() noexcept;
    input::InputDeviceRegistry& Drivers() noexcept;
    input::InputDeviceProviders& Providers() noexcept;
    input::MessageBufferRuntime& Messages() noexcept;
    input::InputEventRuntime& Events() noexcept;
    input::InputEventTypes& EventTypes() noexcept;
    input::InputEventNameMap& NameOwner() noexcept;
    foundation::GlobalNameMap& Names(); //same009a1e24
    foundation::GlobalNameMap*& NameCell() noexcept;
    foundation::GlobalNameMap& GuiNames(); //same009a1e2c
    events::EventHierarchyState& EventHierarchy() noexcept;
    events::EventHubRuntime& EventHub() noexcept;
    core::CpuStartupState& Cpu() noexcept;
    void*& DeviceWindow() noexcept; //009a11e4
    input::VideoModuleRecord*& VideoModuleCell() noexcept; //009a19e8
    foundation::ModuleRecord*& RendererModuleCell() noexcept; //009a19ec
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
