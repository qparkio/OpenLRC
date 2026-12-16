#include "GuiCachePools.h"

namespace lrc::gui {
namespace {

template<class Record>
Record* At(const GuiCachePoolStorage& pool, std::int32_t index) {
    return reinterpret_cast<Record**>(pool.pointers.data)[index];
}

template<class Record>
std::int32_t Append(GuiCachePoolStorage& pool, Record* record) {
    auto& values = pool.pointers;
    if (values.count + 1 > values.capacity) {
        const auto capacity = ((values.count + 8) / 8) * 8;
        auto* allocator = pool.allocator;
        auto* replacement = static_cast<unsigned char*>(allocator->reallocate(
            allocator->context, values.data, capacity * sizeof(Record*)));
        const auto bytes = allocator->getSize(allocator->context, replacement);
        if (!replacement) {
            // The original delegates a failed reallocation to the full Tab
            // insertion path, which may allocate a new buffer and copy it.
            return foundation::InsertRecords(values, *pool.allocator,
                values.count, 1, sizeof(Record*), &record, 8);
        }
        values.capacity = static_cast<std::int32_t>(bytes / sizeof(Record*));
        values.data = replacement;
    }
    const auto index = values.count;
    reinterpret_cast<Record**>(values.data)[index] = record;
    ++values.count;
    return index;
}

} // namespace

GuiCachedGeometry* AcquireGuiCachedGeometry(GuiCachePools& state,
    const GuiCacheGeometryBindings& bindings) {
    auto& pool = state.geometry;
    if (pool.used >= pool.pointers.count) {
        auto* allocator = state.temporary;
        auto* geometry = static_cast<GuiCachedGeometry*>(
            allocator->allocate(allocator->context, 28));
        if (geometry) {
            bindings.construct(bindings.context, geometry,
                reinterpret_cast<const dagor_native::shaders::ShaderVertexChannel*>(state.channels.data),
                state.channels.count, 8192, 4096);
        }
        const auto index = Append(pool, geometry);
        // All allocation/constructor callbacks have completed before this
        // material value and the appended pointer are read again.
        bindings.setElement(bindings.context, At<GuiCachedGeometry>(pool, index), state.element);
    }
    const auto index = pool.used;
    auto* geometry = At<GuiCachedGeometry>(pool, index);
    pool.used = index + 1;
    return geometry;
}

GuiBatchRegions* AcquireGuiBatchRegions(GuiCachePools& state) {
    auto& pool = state.regions;
    if (pool.used >= pool.pointers.count) {
        auto* allocator = state.temporary;
        auto* regions = static_cast<GuiBatchRegions*>(
            allocator->allocate(allocator->context, sizeof(GuiBatchRegions)));
        if (regions) {
            regions->rectangles = {};
            // The allocator may have changed during object allocation.
            regions->allocator = state.temporary;
        }
        Append(pool, regions);
    }
    const auto index = pool.used;
    auto* regions = At<GuiBatchRegions>(pool, index);
    pool.used = index + 1;
    regions->rectangles.count = 0;
    return regions;
}

void ResetGuiCacheUsage(foundation::RawStorage& batches, GuiCachePools& state) noexcept {
    batches.count = 0;
    state.geometry.used = 0;
    state.regions.used = 0;
}

} // namespace lrc::gui
