#pragma once
#include "../../recovery/foundation_lifecycle.h"
#include <memory>
#include <vector>

namespace lrc::input {
// The original globals are discontiguous; this is their semantic owner, not
// an ABI overlay. The COM pointer can be shared with keyboard/mouse setup.
struct DirectInputRuntimeState {
    foundation::ModuleRecord* module = nullptr; // 00932CC0
    void* directInput = nullptr;                // 00932CC4
    std::uintptr_t applicationInstance = 0;     // 009A19F8, HINSTANCE
};
class DirectInputRuntimePlatform {
public:
    virtual ~DirectInputRuntimePlatform() = default;
    virtual std::int32_t Create(std::uintptr_t instance, void*& output) = 0;
    virtual std::uint32_t Release(void*) = 0;
    virtual std::uint32_t FormatSystemMessage(std::uint32_t error, char*& output) = 0;
    virtual void FreeSystemMessage(char*) = 0;
};
class Win32DirectInputRuntimePlatform final : public DirectInputRuntimePlatform {
public:
    std::int32_t Create(std::uintptr_t, void*&) override;
    std::uint32_t Release(void*) override;
    std::uint32_t FormatSystemMessage(std::uint32_t, char*&) override;
    void FreeSystemMessage(char*) override;
};
std::uintptr_t CurrentInputApplicationInstance(const DirectInputRuntimeState&); // 006D0794
void DiscardSystemInputError(std::uint32_t, DirectInputRuntimePlatform&); // 00592524
std::int32_t InitializeDirectInput(DirectInputRuntimeState&, std::uintptr_t, DirectInputRuntimePlatform&); // 0059254C
void ReleaseDirectInput(DirectInputRuntimeState&, DirectInputRuntimePlatform&); // 005924B0
void ResetDirectInputModulePointer(DirectInputRuntimeState&); // 00592518
const char* DirectInputModuleName(); // 00592490
void DeleteDirectInputModule(foundation::ModuleRecord&, std::uint32_t flags,
    foundation::ContainerAllocator& globalDelete); // 00592424

class DirectInputModule {
public:
    DirectInputModule(DirectInputRuntimeState&, DirectInputRuntimePlatform&,
        foundation::ContainerAllocator*& currentAllocator, foundation::ModuleRegistry&);
    void Install(); // 005924CC; an existing global skips even registry insertion
    void Initialize(); // 00592498
    void Shutdown(); // 005924A8
    foundation::InitializationModule* Binding(foundation::ModuleRecord*);
private:
    DirectInputRuntimeState& state_;
    DirectInputRuntimePlatform& platform_;
    foundation::ContainerAllocator*& allocator_;
    foundation::ModuleRegistry& registry_;
    // Stable host callbacks do not add fields to the 16-byte native module.
    std::vector<std::unique_ptr<foundation::InitializationModule>> bindings_;
};
} // namespace lrc::input
