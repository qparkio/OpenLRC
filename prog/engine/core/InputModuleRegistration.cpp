#include "InputModuleRegistration.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>

namespace lrc::input {
void ResetInputClassModulePointers(InputClassModules& modules) {modules.keyboard = nullptr; modules.mouse = nullptr;}
void Win32InputBootstrapPlatform::InitializeCpu() {core::InitializeCpuCapabilities(state_, files_, cpu_);}
void* Win32InputBootstrapPlatform::LoadApplicationIcon(std::uintptr_t instance, const char* resource) {
    return ::LoadIconA(reinterpret_cast<HINSTANCE>(instance), resource);
}
InputModuleRegistration::InputModuleRegistration(InputClassModules& modules, InputClassGlobals& classes,
        InputClassLifecycle& lifecycle, SharedMouseState& shared, foundation::IniFileReader& files,
        DirectInputRuntimeState& inputState, DirectInputModule& directInput, WindowModuleRegistry& windows,
        foundation::ContainerAllocator*& allocator, foundation::ModuleRegistry& registry, InputBootstrapPlatform& platform)
    : modules_(modules), classes_(classes), lifecycle_(lifecycle), shared_(shared), files_(files), inputState_(inputState),
      directInput_(directInput), windows_(windows), allocator_(allocator), registry_(registry), platform_(platform) {}
foundation::InitializationModule* InputModuleRegistration::Binding(foundation::ModuleRecord* record, bool mouse) {
    if (!record) return nullptr;
    auto& bindings = mouse ? mouseBindings_ : keyboardBindings_;
    for (auto& binding : bindings) if (&binding->record == record) return binding.get();
    auto binding = std::make_unique<foundation::InitializationModule>(foundation::InitializationModule{
        *record, this,
        mouse ? +[](foundation::InitializationModule&) {return MouseClassModuleName();}
              : +[](foundation::InitializationModule&) {return KeyboardClassModuleName();},
        mouse ? +[](foundation::InitializationModule& module) {auto& s=*static_cast<InputModuleRegistration*>(module.context); InitializeMouseClassModule(s.classes_,s.lifecycle_,s.shared_,s.files_);}
              : +[](foundation::InitializationModule& module) {auto& s=*static_cast<InputModuleRegistration*>(module.context); InitializeKeyboardClassModule(s.classes_,s.lifecycle_);},
        mouse ? +[](foundation::InitializationModule& module) {auto& s=*static_cast<InputModuleRegistration*>(module.context); ShutdownMouseClassModule(s.classes_,s.lifecycle_);}
              : +[](foundation::InitializationModule& module) {auto& s=*static_cast<InputModuleRegistration*>(module.context); ShutdownKeyboardClassModule(s.classes_,s.lifecycle_);}});
    auto* result = binding.get(); bindings.push_back(std::move(binding)); return result;
}
foundation::InitializationModule* InputModuleRegistration::KeyboardBinding(foundation::ModuleRecord* record) {return Binding(record,false);}
foundation::InitializationModule* InputModuleRegistration::MouseBinding(foundation::ModuleRecord* record) {return Binding(record,true);}
void InputModuleRegistration::Register(const char* configuration, const char* iconResource, const char* className,
        const char* title, std::int32_t showCommand, std::uint32_t unused) {
    (void)unused; // Original RET 10h consumes four stack arguments; only three are read.
    platform_.InitializeCpu();
    auto* icon = platform_.LoadApplicationIcon(inputState_.applicationInstance, iconResource);
    windows_.RegisterVideo(configuration, className, showCommand, icon, title, -1, nullptr);
    if (!modules_.keyboard) {
        auto& allocator = *allocator_;
        auto* record = static_cast<foundation::ModuleRecord*>(allocator.allocate(allocator.context, sizeof(foundation::ModuleRecord)));
        if (record) {foundation::ConstructMaskedModule(*record,5,100); record->virtualTable=0x00a00178;}
        modules_.keyboard = record;
    }
    if (!modules_.mouse) {
        auto& allocator = *allocator_;
        auto* record = static_cast<foundation::ModuleRecord*>(allocator.allocate(allocator.context, sizeof(foundation::ModuleRecord)));
        if (record) {foundation::ConstructMaskedModule(*record,5,100); record->virtualTable=0x00a00194;}
        modules_.mouse = record;
    }
    directInput_.Install();
    registry_.Register(KeyboardBinding(modules_.keyboard));
    registry_.Register(MouseBinding(modules_.mouse));
    windows_.RegisterRenderer();
}
} // namespace lrc::input
