#include "../include/anim_v20/AnimPostBlendMemory.h"
#include <cstdlib>
#include <limits>
#include <new>

namespace dagor::animation {
namespace {
union AllocationHeader {std::size_t bytes;std::max_align_t alignment;};
void* allocate(void*,std::uint32_t bytes) {
    auto* block=static_cast<AllocationHeader*>(std::malloc(sizeof(AllocationHeader)+bytes));
    if(!block)return nullptr;block->bytes=bytes;return block+1;
}
std::uint32_t size(void*,void* block) {
    return block ? static_cast<std::uint32_t>((static_cast<AllocationHeader*>(block)-1)->bytes) : 0;
}
void* reallocate(void*,void* old,std::uint32_t bytes) {
    auto* block=static_cast<AllocationHeader*>(std::realloc(old ? static_cast<AllocationHeader*>(old)-1 : nullptr,sizeof(AllocationHeader)+bytes));
    if(!block)return nullptr;block->bytes=bytes;return block+1;
}
void release(void*,void* block) {if(block)std::free(static_cast<AllocationHeader*>(block)-1);}
struct DefaultMemory {
    lrc::foundation::ContainerAllocator allocator{nullptr,allocate,size,reallocate,release};
    lrc::foundation::ObjectRegistryAllocator registryAllocator{
        nullptr,[](void*,std::size_t bytes)->void* {return bytes<=UINT32_MAX ? allocate(nullptr,static_cast<std::uint32_t>(bytes)) : nullptr;},
        [](void*,void* block)->std::size_t {return size(nullptr,block);},
        [](void*,void* block,std::size_t bytes)->void* {return bytes<=UINT32_MAX ? reallocate(nullptr,block,static_cast<std::uint32_t>(bytes)) : nullptr;},release};
    lrc::foundation::DObjectRegistry registry{registryAllocator};
    PostBlendMemory memory;
    DefaultMemory() {
        memory.currentTemporary=memory.currentStrings=memory.fallbackStrings=&allocator;
        memory.objectRegistry=&registry;
        memory.allocateObject=[](void*,std::uint32_t,std::size_t bytes)->void* {return bytes<=UINT32_MAX ? allocate(nullptr,static_cast<std::uint32_t>(bytes)) : nullptr;};
        memory.releaseObject=release;
        memory.resizeInPlace=[](void*,lrc::foundation::ContainerAllocator&,void*,std::uint32_t) {return false;};
    }
};
}
std::shared_ptr<PostBlendMemory> DefaultPostBlendMemory() {
    static auto owner=std::make_shared<DefaultMemory>();
    return std::shared_ptr<PostBlendMemory>(owner,&owner->memory);
}
void PostBlendString::release() noexcept {
    if(storage.data)allocator->release(allocator->context,storage.data);
}
} // namespace dagor::animation
