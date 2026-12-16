#include "NativeModuleInterface.h"
#include "NativeModuleLoader.h"
#include <cstring>
#include <stdexcept>

namespace dagor::script {
namespace {
NativeModuleComponent* findComponent(NativeModuleComponents& components,std::uint32_t type) {
    for(std::int32_t index=0;index<components.count;++index) {
        if(components.entries[index]->typeId()==type)
            // Original reloads the table AND the entry after the callback.
            // It does not use the pointer whose Type() returned the match.
            return components.entries[index];
    }
    return nullptr;
}
void ensureInterface(void* state) {static_cast<NativeModuleInterfaceState*>(state)->ensure();}
}
std::uintptr_t requestModuleComponent(NativeModuleComponents& components,std::uint32_t type,std::uintptr_t argument) {
    if(auto* component=findComponent(components,type))return component->request(argument);
    return 0;
}
void releaseModuleComponent(NativeModuleComponents& components,std::uint32_t type,std::uintptr_t argument) {
    if(auto* component=findComponent(components,type))component->release(argument);
}
void NativeModuleInterfaceState::ensure() {
    if(image_.address)return;
    if(!currentAllocator_||!currentAllocator_->allocate)
        throw std::logic_error("Native module interface requires its current allocator");
    auto* allocator=currentAllocator_;
    auto replacement=allocator->allocate(allocator->context,8);
    if(replacement.address) {
        if(!replacement.storage)throw std::logic_error("Native module interface allocation has no host storage");
        const std::uint32_t version=0x100;
        std::memcpy(replacement.storage+4,&version,4);
        std::memcpy(replacement.storage,&dispatchTableAddress_,4);
    } else replacement={};
    // No second null test. Even a callback-published image is replaced by the
    // return value of this allocation, including a failed allocation's null.
    image_=replacement;
}
NativeModuleInterfaceInitializer NativeModuleInterfaceState::initializer() noexcept {return {this,ensureInterface};}
} // namespace dagor::script
