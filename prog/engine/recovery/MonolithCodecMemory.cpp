#include "integration/GameFoundationBridge.h"
#include "integration/codec_compat/memory/dag_memBase.h"
#include <cstring>

static_assert(sizeof(size_t) == sizeof(std::uint32_t), "Codec boundary requires Win32");

namespace {
lrc::foundation::ContainerAllocator DefaultCodecAllocator() {
    auto& bridge = lrc::game::GameFoundationBridge::Required();
    return lrc::game::BorrowGameNativeAllocator(bridge.RequiredDefaultAllocator());
}
}

// These four C ABI names are required by the unchanged Ogg/Theora headers.
// Borrow the same default allocator used by prog; do not create another heap,
// allocator state, CRT override, or replacement for the compiled Engine core.
extern "C" void* memalloc_default(size_t bytes) {
    auto allocator = DefaultCodecAllocator();
    return allocator.allocate(allocator.context, static_cast<std::uint32_t>(bytes));
}

extern "C" void* memrealloc_default(void* memory, size_t bytes) {
    auto allocator = DefaultCodecAllocator();
    return allocator.reallocate(allocator.context, memory, static_cast<std::uint32_t>(bytes));
}

extern "C" void memfree_default(void* memory) {
    auto allocator = DefaultCodecAllocator();
    allocator.release(allocator.context, memory);
}

extern "C" void* memcalloc_default(size_t count, size_t elementBytes) {
    // Preserve Dagor's existing default-pool allocation and zero-fill rule.
    const size_t bytes = count * elementBytes;
    void* memory = memalloc_default(bytes);
    std::memset(memory, 0, bytes);
    return memory;
}
