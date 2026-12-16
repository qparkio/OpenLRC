#pragma once
#include "../../recovery/foundation_containers.h"
#include "../../recovery/foundation_dobject.h"
#include <memory>
#include <type_traits>

namespace dagor::animation {
// Live allocator globals are explicit dependencies. Array and String records
// capture their allocator; the post-blend weight buffer uses currentTemporary
// again on every allocation/free, exactly like 009B6A30 in the executable.
struct PostBlendMemory {
    lrc::foundation::ContainerAllocator* currentTemporary=nullptr;
    lrc::foundation::ContainerAllocator* currentStrings=nullptr;
    lrc::foundation::ContainerAllocator* fallbackStrings=nullptr;
    lrc::foundation::DObjectRegistry* objectRegistry=nullptr;
    void* context=nullptr;
    // Object host layout has C++ metadata, so this boundary receives both
    // the native request (align=104, rotate=60) and actual host storage size.
    void* (*allocateObject)(void*,std::uint32_t nativeBytes,std::size_t hostBytes)=nullptr;
    void (*releaseObject)(void*,void*)=nullptr;
    bool (*resizeInPlace)(void*,lrc::foundation::ContainerAllocator&,void*,std::uint32_t)=nullptr;
};
std::shared_ptr<PostBlendMemory> DefaultPostBlendMemory();

// Trivially relocatable counterpart of one native String record. The owned
// bytes participate in the actual bind/apply path, not a tracing shadow copy.
struct PostBlendString {
    lrc::foundation::RawStorage storage;
    lrc::foundation::ContainerAllocator* allocator=nullptr;
    const char* text() const noexcept {
        return storage.data && storage.count>0 ? reinterpret_cast<const char*>(storage.data) : "";
    }
    void assign(const char* value) {lrc::foundation::AssignStringStorage(storage,*allocator,value);}
    // String destructor operation; the dead record is not cleared or reused.
    void release() noexcept;
};
static_assert(std::is_trivially_copyable_v<PostBlendString>);
#if defined(_M_IX86)
static_assert(sizeof(PostBlendString)==16);
#endif
} // namespace dagor::animation
