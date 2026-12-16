#pragma once
#include "../recovery/foundation_containers.h"
#include <array>
#include <cstdint>
#include <mutex>

struct _EXCEPTION_POINTERS;

namespace lrc::diagnostics {
// The sixteen borrowed slot pointers are the native 009B6440 table. Register
// allocates each name; Unregister releases it with the current string allocator.
using ThreadContextTable = std::array<char*, 16>;
class ThreadTranslatorPlatform {
public:
    virtual ~ThreadTranslatorPlatform() = default;
    virtual void InstallSlot(std::int32_t slot) = 0; // -1 selects Thread N/A
};
class ThreadContextRegistry {
public:
    ThreadContextRegistry(ThreadContextTable& names, foundation::ContainerAllocator*& strings,
        ThreadTranslatorPlatform& platform) : names_(names), strings_(strings), platform_(platform) {}
    std::int32_t Register(const char* name); // 007A3C3C
    void Unregister(std::int32_t slot); // 007A3C9C
private:
    ThreadContextTable& names_;
    foundation::ContainerAllocator*& strings_;
    ThreadTranslatorPlatform& platform_;
    // The native table layout stays unchanged; serialize the host registry's
    // slot reservation and release, including its allocator callbacks.
    std::recursive_mutex mutex_;
};
struct ThreadExceptionHandler {
    void* context;
    // 007A36AC formats/throws the exception; its recovery is a separate unit.
    void (*translate)(void*, const char* name, std::uint32_t code, _EXCEPTION_POINTERS*);
};
class Win32ThreadTranslators final : public ThreadTranslatorPlatform {
public:
    Win32ThreadTranslators(ThreadContextTable& names, ThreadExceptionHandler handler)
        : names_(names), handler_(handler) {}
    void InstallSlot(std::int32_t slot) override;
private:
    template<unsigned Slot> static void __cdecl Forward(unsigned code, _EXCEPTION_POINTERS* pointers);
    static void __cdecl ForwardUnnamed(unsigned code, _EXCEPTION_POINTERS* pointers);
    static thread_local Win32ThreadTranslators* active_;
    ThreadContextTable& names_;
    ThreadExceptionHandler handler_;
};
// Registry, names and the Win32 adapter must outlive registered threads. Native
// Unregister does not restore the previous CRT translator.
} // namespace lrc::diagnostics
