#pragma once
#include "CpuStartup.h"
#include "RecoveredInputClassModules.h"
#include "RecoveredWindowModules.h"

namespace lrc::input {
struct InputClassModules {
    foundation::ModuleRecord* keyboard = nullptr; // 009A1B60
    foundation::ModuleRecord* mouse = nullptr; // 009A1B64
};
void ResetInputClassModulePointers(InputClassModules&); // 006DC50C
class InputBootstrapPlatform {
public:
    virtual ~InputBootstrapPlatform() = default;
    virtual void InitializeCpu() = 0; // 00702D14
    virtual void* LoadApplicationIcon(std::uintptr_t instance, const char* resource) = 0;
};
class Win32InputBootstrapPlatform final : public InputBootstrapPlatform {
public:
    Win32InputBootstrapPlatform(core::CpuStartupState& state, foundation::IniFileReader& files, core::CpuInstructions& cpu)
        : state_(state), files_(files), cpu_(cpu) {}
    void InitializeCpu() override;
    void* LoadApplicationIcon(std::uintptr_t, const char*) override;
private:
    core::CpuStartupState& state_;
    foundation::IniFileReader& files_;
    core::CpuInstructions& cpu_;
};
class InputModuleRegistration {
public:
    InputModuleRegistration(InputClassModules&, InputClassGlobals&, InputClassLifecycle&, SharedMouseState&,
        foundation::IniFileReader&, DirectInputRuntimeState&, DirectInputModule&, WindowModuleRegistry&,
        foundation::ContainerAllocator*&, foundation::ModuleRegistry&, InputBootstrapPlatform&);
    void Register(const char* configuration, const char* iconResource, const char* className,
        const char* title, std::int32_t showCommand, std::uint32_t unused); // 006DC440
    foundation::InitializationModule* KeyboardBinding(foundation::ModuleRecord*);
    foundation::InitializationModule* MouseBinding(foundation::ModuleRecord*);
private:
    foundation::InitializationModule* Binding(foundation::ModuleRecord*, bool mouse);
    InputClassModules& modules_;
    InputClassGlobals& classes_;
    InputClassLifecycle& lifecycle_;
    SharedMouseState& shared_;
    foundation::IniFileReader& files_;
    DirectInputRuntimeState& inputState_;
    DirectInputModule& directInput_;
    WindowModuleRegistry& windows_;
    foundation::ContainerAllocator*& allocator_;
    foundation::ModuleRegistry& registry_;
    InputBootstrapPlatform& platform_;
    std::vector<std::unique_ptr<foundation::InitializationModule>> keyboardBindings_, mouseBindings_;
};
} // namespace lrc::input
