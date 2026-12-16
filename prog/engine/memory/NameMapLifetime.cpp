#include "NameMapLifetime.h"

namespace lrc::foundation {

void ClearNativeNameMap(NativeNameMapStorage& map, NameMapLifetimeHost& host) {
    for (std::int32_t index = 0; index < map.count; ++index) {
        // Null string slots are passed to the allocator too. Reread the live
        // array/count after every callback; individual slots are not cleared.
        auto* allocator = host.currentStringAllocator;
        allocator->release(allocator->context, map.names[index]);
    }
    if (map.names != nullptr) {
        map.allocator->release(map.allocator->context, map.names);
    }
    map.names = nullptr;
    map.count = 0;
    map.capacity = 0;
}

void DestroyNativeNameMap(NativeNameMapStorage& map, NameMapLifetimeHost& host) {
    map.dispatchToken = 0x009fa3b0;
    ClearNativeNameMap(map, host);
    // Preserve the original destructor's final embedded Tab cleanup, even
    // though normal clear has just emptied its descriptor.
    if (map.names != nullptr) {
        map.allocator->release(map.allocator->context, map.names);
    }
    host.destroyDObjectBase(host.context, map);
}

} // namespace lrc::foundation
