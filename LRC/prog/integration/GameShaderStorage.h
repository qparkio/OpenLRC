#pragma once
#include "GameFoundationBridge.h"
#include "game/ScoreNativeStorage.h"
#include "include/native_shader_variant_program.h"

#include <new>

namespace lrc::game {
// Native Resize uses the exact requested byte length when growing and
// retains the allocation on shrink. Only publish a count that fits.
template<class T> void ResizeGameShaderTable(ScoreNativeTable<T>& table, std::int32_t count) {
    if (count < 0 || std::uint32_t(count) > INT32_MAX / sizeof(T)) throw std::bad_alloc();
    if (count > table.capacity) {
        auto* allocator = table.allocator;
        auto* storage = allocator->methods->reallocate(allocator, table.entries, count * sizeof(T));
        if (!storage) throw std::bad_alloc();
        table.entries = static_cast<T*>(storage);
        table.capacity = allocator->methods->blockSize(allocator, storage) / sizeof(T);
        if (table.capacity < count) throw std::bad_alloc();
    }
    table.count = count;
}

// The native table captures an IMemAlloc. The engine takes a ContainerAllocator.
// Both access the same allocation. Publish any resized storage on all exit paths.
template<class T> class GameShaderTable {
    ScoreNativeTable<T>& native;
    foundation::ContainerAllocator backend;

public:
    dagor_native::shaders::ShaderValueTable<T> table;
    explicit GameShaderTable(ScoreNativeTable<T>& owner) noexcept
        : native(owner), backend(BorrowGameNativeAllocator(owner.allocator)),
          table{{owner.capacity, owner.count, reinterpret_cast<unsigned char*>(owner.entries)}, &backend} {}
    GameShaderTable(const GameShaderTable&) = delete;
    GameShaderTable& operator=(const GameShaderTable&) = delete;
    ~GameShaderTable() {
        native.capacity = table.storage.capacity;
        native.count = table.storage.count;
        native.entries = reinterpret_cast<T*>(table.storage.data);
    }
};
} // namespace lrc::game
