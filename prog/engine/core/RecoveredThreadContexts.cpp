#include "RecoveredThreadContexts.h"
#include "../recovery/foundation.h"
#include <eh.h>

namespace lrc::diagnostics {
std::int32_t ThreadContextRegistry::Register(const char* name) {
    const std::lock_guard<std::recursive_mutex> lock(mutex_);
    for (std::int32_t slot = 0; slot < static_cast<std::int32_t>(names_.size()); ++slot) {
        if (names_[slot]) continue;
        // DuplicateString captures the allocator before its callback executes.
        auto* allocator = strings_;
        names_[slot] = foundation::DuplicateString(name ? name : "", {allocator,
            [](void* context, std::size_t bytes) {
                auto& value = *static_cast<foundation::ContainerAllocator*>(context);
                return value.allocate(value.context, static_cast<std::uint32_t>(bytes));
            }});
        // Even allocation failure installs this slot and returns its index.
        platform_.InstallSlot(slot);
        return slot;
    }
    platform_.InstallSlot(-1);
    return -1;
}
void ThreadContextRegistry::Unregister(std::int32_t slot) {
    const std::lock_guard<std::recursive_mutex> lock(mutex_);
    if (slot < 0 || slot >= static_cast<std::int32_t>(names_.size()) || !names_[slot]) return;
    auto* allocator = strings_;
    allocator->release(allocator->context, names_[slot]);
    names_[slot] = nullptr; // After callback, including reentrant slot writes.
}

thread_local Win32ThreadTranslators* Win32ThreadTranslators::active_ = nullptr;
template<unsigned Slot>
void __cdecl Win32ThreadTranslators::Forward(unsigned code, _EXCEPTION_POINTERS* pointers) {
    auto& runtime = *active_;
    runtime.handler_.translate(runtime.handler_.context, runtime.names_[Slot], code, pointers);
}
void __cdecl Win32ThreadTranslators::ForwardUnnamed(unsigned code, _EXCEPTION_POINTERS* pointers) {
    auto& runtime = *active_;
    runtime.handler_.translate(runtime.handler_.context, "Thread N/A", code, pointers);
}
void Win32ThreadTranslators::InstallSlot(std::int32_t slot) {
    static constexpr std::array<_se_translator_function, 16> translators{
        Forward<0>, Forward<1>, Forward<2>, Forward<3>, Forward<4>, Forward<5>, Forward<6>, Forward<7>,
        Forward<8>, Forward<9>, Forward<10>, Forward<11>, Forward<12>, Forward<13>, Forward<14>, Forward<15>};
    active_ = this;
    _set_se_translator(slot < 0 ? ForwardUnnamed : translators.at(static_cast<std::size_t>(slot)));
}
} // namespace lrc::diagnostics
