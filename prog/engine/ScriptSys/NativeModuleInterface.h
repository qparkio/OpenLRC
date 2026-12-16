#pragma once
#include <cstddef>
#include <cstdint>

namespace dagor::script {
struct NativeModuleInterfaceInitializer;

// Semantic counterparts of component slots +04/+10/+14. This C++ vtable is
// not exposed to loaded x86 images as though it were the original ABI.
class NativeModuleComponent {
public:
    virtual ~NativeModuleComponent()=default;
    virtual std::uint32_t typeId()=0;
    virtual std::uintptr_t request(std::uintptr_t argument)=0;
    virtual void release(std::uintptr_t argument)=0;
};
struct NativeModuleComponents {
    NativeModuleComponent** entries=nullptr;
    std::int32_t count=0;
};
std::uintptr_t requestModuleComponent(NativeModuleComponents&,std::uint32_t type,std::uintptr_t argument); // 00584E40
void releaseModuleComponent(NativeModuleComponents&,std::uint32_t type,std::uintptr_t argument); // 00584E98

// Exact native image: dispatch-table address at +0, version 0x100 at +4.
// The host supplies an actual x86 ABI bridge/table or a guest address. A
// portable C++ object pointer is never truncated into either native word.
struct NativeModuleInterfaceMemory {
    unsigned char* storage=nullptr;
    std::uint32_t address=0;
};
struct NativeModuleInterfaceAllocator {
    void* context;
    NativeModuleInterfaceMemory (*allocate)(void*,std::uint32_t bytes);
};
class NativeModuleInterfaceState {
public:
    NativeModuleInterfaceState(NativeModuleInterfaceAllocator*& currentAllocator,
        std::uint32_t dispatchTableAddress) noexcept
        :currentAllocator_(currentAllocator),dispatchTableAddress_(dispatchTableAddress) {}
    void ensure(); // 00584EE8
    NativeModuleInterfaceInitializer initializer() noexcept;
    const NativeModuleInterfaceMemory& image() const noexcept {return image_;}
    // Integration access to the original mutable global pointer. Allocation
    // callbacks can reenter or change it before ensure publishes its result.
    NativeModuleInterfaceMemory& image() noexcept {return image_;}
private:
    NativeModuleInterfaceAllocator*& currentAllocator_;
    std::uint32_t dispatchTableAddress_;
    NativeModuleInterfaceMemory image_;
};
} // namespace dagor::script
