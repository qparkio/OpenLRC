#include "RecoveredDirectInputRuntime.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#define DIRECTINPUT_VERSION 0x0800
#include <dinput.h>

namespace lrc::input {
std::int32_t Win32DirectInputRuntimePlatform::Create(std::uintptr_t instance, void*& output) {
    // Exact IID_IDirectInput8A bytes at original 00900AC8.
    constexpr GUID interfaceId{0xbf798030, 0x483a, 0x4da2, {0xaa, 0x99, 0x5d, 0x64, 0xed, 0x36, 0x97, 0x00}};
    return ::DirectInput8Create(reinterpret_cast<HINSTANCE>(instance), 0x800, interfaceId, &output, nullptr);
}
std::uint32_t Win32DirectInputRuntimePlatform::Release(void* input) {return static_cast<IDirectInput8A*>(input)->Release();}
std::uint32_t Win32DirectInputRuntimePlatform::FormatSystemMessage(std::uint32_t error, char*& output) {
    return ::FormatMessageA(0x1300, nullptr, error, 0x400, reinterpret_cast<char*>(&output), 0, nullptr);
}
void Win32DirectInputRuntimePlatform::FreeSystemMessage(char* text) {::LocalFree(text);}

std::uintptr_t CurrentInputApplicationInstance(const DirectInputRuntimeState& state) {return state.applicationInstance;}
void DiscardSystemInputError(std::uint32_t error, DirectInputRuntimePlatform& platform) {
    // Native leaves this local uninitialized if FormatMessage fails without
    // assigning it. That invalid path is safely defined here, outside parity.
    char* text = nullptr;
    platform.FormatSystemMessage(error, text);
    platform.FreeSystemMessage(text);
}
std::int32_t InitializeDirectInput(DirectInputRuntimeState& state, std::uintptr_t instance,
        DirectInputRuntimePlatform& platform) {
    if (state.directInput) return 0;
    const auto result = platform.Create(instance, state.directInput);
    if (result >= 0) return 0;
    DiscardSystemInputError(static_cast<std::uint32_t>(result), platform);
    return result;
}
void ReleaseDirectInput(DirectInputRuntimeState& state, DirectInputRuntimePlatform& platform) {
    if (!state.directInput) return;
    platform.Release(state.directInput);
    // Release may mutate the global; original overwrites it unconditionally.
    state.directInput = nullptr;
}
void ResetDirectInputModulePointer(DirectInputRuntimeState& state) {state.module = nullptr;}
const char* DirectInputModuleName() {return "DINPUT8";}
void DeleteDirectInputModule(foundation::ModuleRecord& record, std::uint32_t flags,
        foundation::ContainerAllocator& globalDelete) {
    foundation::DestroyModuleBase(record);
    if (flags & 1) globalDelete.release(globalDelete.context, &record);
}
DirectInputModule::DirectInputModule(DirectInputRuntimeState& state, DirectInputRuntimePlatform& platform,
        foundation::ContainerAllocator*& allocator, foundation::ModuleRegistry& registry)
    : state_(state), platform_(platform), allocator_(allocator), registry_(registry) {}
foundation::InitializationModule* DirectInputModule::Binding(foundation::ModuleRecord* record) {
    if (!record) return nullptr;
    for (auto& binding : bindings_) if (&binding->record == record) return binding.get();
    auto binding = std::make_unique<foundation::InitializationModule>(foundation::InitializationModule{
        *record, this,
        [](foundation::InitializationModule&) {return DirectInputModuleName();},
        [](foundation::InitializationModule& m) {static_cast<DirectInputModule*>(m.context)->Initialize();},
        [](foundation::InitializationModule& m) {static_cast<DirectInputModule*>(m.context)->Shutdown();}});
    auto* result = binding.get();
    bindings_.push_back(std::move(binding));
    return result;
}
void DirectInputModule::Install() {
    if (state_.module) return;
    auto& allocator = *allocator_;
    auto* record = static_cast<foundation::ModuleRecord*>(allocator.allocate(allocator.context, sizeof(foundation::ModuleRecord)));
    if (record) {
        foundation::ConstructMaskedModule(*record, 5, 100);
        record->virtualTable = 0x009dfb70;
    }
    state_.module = record;
    registry_.Register(Binding(record));
}
void DirectInputModule::Initialize() {InitializeDirectInput(state_, CurrentInputApplicationInstance(state_), platform_);}
void DirectInputModule::Shutdown() {ReleaseDirectInput(state_, platform_);}
} // namespace lrc::input
