#pragma once
#include "../include/native_shader_variant_program.h"

namespace dagor_native::shaders {
// The allocator's in-place resize returns a success flag. A successful resize
// keeps the original address. Check the reported size before publishing a slot.
template<class T, class Resize>
std::int32_t AppendShaderSlot(ShaderValueTable<T>& table, std::int32_t growth, void* context, Resize resize) {
    auto& storage = table.storage;
    if (storage.count < 0 || storage.count > storage.capacity || growth <= 0 ||
        std::uint32_t(storage.count) + std::uint32_t(growth) > INT32_MAX / sizeof(T))
        return -1;
    if (storage.count < storage.capacity) return storage.count++;

    auto& allocator = *table.allocator;
    const auto requested = (storage.count + growth) * sizeof(T);
    if (storage.data && resize && resize(context, allocator, storage.data, requested)) {
        const auto capacity = allocator.getSize(allocator.context, storage.data) / sizeof(T);
        if (capacity > std::uint32_t(storage.count) && capacity <= INT32_MAX) {
            storage.capacity = static_cast<std::int32_t>(capacity);
            return storage.count++;
        }
    }
    return lrc::foundation::InsertRecords(storage, allocator, storage.count, 1, sizeof(T), nullptr, growth);
}
} // namespace dagor_native::shaders
