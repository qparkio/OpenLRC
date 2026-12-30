#include "RenderElementCache.h"
#include "ShaderTableStorage.h"
#include "RenderQueue.h"

namespace dagor_native::shaders {
namespace {
std::int32_t Add(std::int32_t a, std::int32_t b) {
    return std::int32_t(std::uint32_t(a) + std::uint32_t(b));
}
void InitializeItem(RenderElementCacheRuntime& runtime, RenderElementCacheItem& item) {
    item.geometry = nullptr;
    item.order = -1;
    item.transformVersion = 0;
    item.stencilMode = 0;
    item.captured.storage = {};
    item.captured.allocator = runtime.temporary;
    item.forceState = 0;
    item.dynamicTexture = 0;
}
struct EngineDraws {
    using Item = RenderElementCacheItem;
    RenderElementCacheRuntime& runtime;
    RenderElementCache& cache = runtime.cache;
    GlobalVertexData*& boundVertices = cache.boundVertices;
    std::int32_t& dynamicTexture = cache.dynamicTexture;

    Item& item(int index) const { return cache.items[index]; }
    std::uint32_t groupKey(const Item& item) const { return addressOf(item.capturedClass); }
    bool sameGroup(const Item& a, const Item& b) const { return a.capturedClass == b.capturedClass; }
    const Item& capture(const Item& item) const { return item; }
    detail::CapturedBytes bytes(const Item& item) const {
        return {item.captured.storage.data, item.captured.storage.count};
    }
    std::uint32_t addressOf(const void* object) const { return runtime.addressOf(runtime.context, object); }
    bool applyTransform(const Item& item) const {
        return std::uint8_t(runtime.applyTransform(runtime.context, item.transformVersion, item.transform)) !=
               0;
    }
    void applyStencil(std::uint8_t mode) const { runtime.applyStencil(runtime.context, mode); }
    void bindVertices(GlobalVertexData& vertices) const { runtime.bindVertices(runtime.context, vertices); }
    void resetTransform() const { runtime.resetTransform(runtime.context); }
    void render(Item& item, bool dynamicChanged) const {
        runtime.render(runtime.context, *item.geometry->element, cache.firstVertex, cache.vertexCount,
                       item.geometry->firstFace, cache.faceCount, cache.stateChanged, dynamicChanged,
                       item.captured);
    }
    std::int32_t* indices(std::int32_t count) {
        auto& storage = cache.sorted.storage;
        if (count > storage.capacity) {
            if (std::uint32_t(count) > UINT32_MAX / sizeof(std::int32_t))
                throw RenderElementCacheStorageBoundary();
            auto& allocator = *cache.sorted.allocator;
            auto* data = static_cast<unsigned char*>(
                allocator.reallocate(allocator.context, storage.data, count * sizeof(std::int32_t)));
            if (!data) throw RenderElementCacheStorageBoundary();
            storage.data = data;
            storage.capacity = allocator.getSize(allocator.context, data) / sizeof(std::int32_t);
            if (storage.capacity < count) throw RenderElementCacheStorageBoundary();
        }
        storage.count = count;
        return reinterpret_cast<std::int32_t*>(storage.data);
    }
};
} // namespace

std::uint32_t SetRenderElementCacheEnabled(RenderElementCache& cache, std::uint8_t enabled) {
    if (enabled == cache.enabled) return cache.enabled;
    cache.enabled = enabled;
    if (enabled) ResetRenderElementCache(cache);
    return cache.enabled == 0;
}
void ResetRenderElementCache(RenderElementCache& cache) {
    cache.used = 0;
    cache.stencilMode = 0;
    cache.transformVersion = 0;
    cache.unattributedTransform = 0;
    cache.order = -1;
}
std::uint32_t CaptureRenderElementCacheItem(RenderElementCacheRuntime& runtime,
                                            RenderElementCacheItem& item) {
    if (!std::uint8_t(runtime.capture(runtime.context, *item.geometry->element, item.captured))) return 0;
    auto& cache = runtime.cache;
    item.stencilMode = cache.stencilMode;
    item.transformVersion = cache.transformVersion;
    if (item.transformVersion) item.transform = cache.transform;
    item.order = cache.order;
    return 1;
}
void ResetRenderElementCacheCounters(RenderElementCache& cache) {
    cache.submitted = cache.captured = cache.rendered = cache.queued = 0;
}
void CountRenderElementSubmitted(RenderElementCache& cache) {
    ++cache.submitted;
}
void CountRenderElementCaptured(RenderElementCache& cache) {
    ++cache.captured;
}
std::uint32_t RenderElementCacheEnabled(const RenderElementCache& cache) {
    return cache.enabled;
}

RenderElementCacheItem* ReserveRenderElementCacheItem(RenderElementCacheRuntime& runtime) {
    auto& cache = runtime.cache;
    if (!cache.enabled) runtime.disabledDiagnostic(runtime.context);
    auto& table = cache.items;
    auto& storage = table.storage;
    if (cache.used == storage.count) {
        const auto index = AppendShaderSlot(table, 128, runtime.context, runtime.resizeInPlace);
        if (index < 0) throw RenderElementCacheStorageBoundary();
        InitializeItem(runtime, table[index]);
    }
    const auto index = cache.used;
    cache.used = Add(cache.used, 1);
    return &table[index];
}
void DestroyRenderElementCapturedBytes(ShaderValueTable<std::uint8_t>& bytes) {
    if (bytes.storage.data) bytes.allocator->release(bytes.allocator->context, bytes.storage.data);
}
void CancelRenderElementCacheItem(RenderElementCache& cache) {
    if (cache.used > 0) --cache.used;
}
void AdvanceRenderElementOrder(RenderElementCache& cache) {
    cache.order = Add(cache.order, 1);
}

std::int32_t CompareRenderElementCacheItems(RenderElementCacheRuntime& runtime,
                                            const RenderElementCacheItem& a,
                                            const RenderElementCacheItem& b) {
    EngineDraws draws{runtime};
    return detail::RenderQueue<EngineDraws>(draws, runtime.cache).compare(a, b);
}
void SortRenderElementIndices(RenderElementCacheRuntime& runtime, std::int32_t* indices, std::int32_t count) {
    EngineDraws draws{runtime};
    detail::RenderQueue<EngineDraws>(draws, runtime.cache).sort(indices, count);
}
void FlushRenderElementCache(RenderElementCacheRuntime& runtime) {
    EngineDraws draws{runtime};
    detail::RenderQueue<EngineDraws>(draws, runtime.cache).flush(runtime.cache.enabled != 0);
}
} // namespace dagor_native::shaders
