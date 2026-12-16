#include "RenderElementCache.h"
#include <cstring>
#include <algorithm>

namespace dagor_native::shaders {
namespace {
std::int32_t Add(std::int32_t a, std::int32_t b) {
    return std::int32_t(std::uint32_t(a) + std::uint32_t(b));
}
std::int32_t Difference(std::uint32_t a, std::uint32_t b) {
    return std::int32_t(a - b);
}
std::uint32_t Identity(RenderElementCacheRuntime& runtime, const void* object) {
    return runtime.addressOf(runtime.context, object);
}
bool SameBytes(const RenderElementCacheItem& a, const RenderElementCacheItem& b) {
    return a.captured.storage.count == b.captured.storage.count &&
        std::memcmp(a.captured.storage.data, b.captured.storage.data,
            std::uint32_t(a.captured.storage.count)) == 0;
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
void SetBatch(RenderElementCache& cache, const RenderCachedGeometry& geometry) {
    cache.nextSequence = Add(geometry.sequence, 1);
    cache.firstVertex = geometry.firstVertex;
    cache.vertexCount = geometry.vertexCount;
    cache.faceCount = geometry.faceCount;
}
bool CanMerge(const RenderElementCache& cache,
    const RenderElementCacheItem& a, const RenderElementCacheItem& b) {
    const auto& left = *a.geometry;
    const auto& right = *b.geometry;
    return cache.merge && a.transformVersion == b.transformVersion &&
        left.vertexData == right.vertexData && cache.nextSequence == right.sequence &&
        a.stencilMode == b.stencilMode && left.element->code == right.element->code &&
        left.element == right.element && SameBytes(a, b);
}
void Draw(RenderElementCacheRuntime& runtime, RenderElementCacheItem& item,
    RenderElementCacheItem* previous) {
    auto& cache = runtime.cache;
    auto* geometry = item.geometry;
    if (std::uint8_t(runtime.applyTransform(runtime.context, item.transformVersion, item.transform))) {
        cache.stateChanged = 1;
    }
    if (item.stencilMode != cache.stencilMode) {
        cache.stencilMode = item.stencilMode;
        runtime.applyStencil(runtime.context, cache.stencilMode);
    }
    if (geometry->vertexData != cache.boundVertices) {
        cache.boundVertices = geometry->vertexData;
        runtime.bindVertices(runtime.context, *cache.boundVertices);
    }
    if (previous && !cache.stateChanged) {
        if (item.forceState || item.capturedClass != previous->capturedClass || !SameBytes(item, *previous)) {
            cache.stateChanged = 1;
        } else {
            cache.stateChanged = 0;
        }
    }
    const auto dynamicChanged = !cache.stateChanged && item.dynamicTexture != cache.dynamicTexture;
    ++cache.rendered;
    cache.dynamicTexture = item.dynamicTexture;
    runtime.render(runtime.context, *geometry->element, cache.firstVertex, cache.vertexCount,
        geometry->firstFace, cache.faceCount, cache.stateChanged, dynamicChanged, item.captured);
    cache.stateChanged = 0;
}
}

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
std::uint32_t CaptureRenderElementCacheItem(RenderElementCacheRuntime& runtime, RenderElementCacheItem& item) {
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
void CountRenderElementSubmitted(RenderElementCache& cache) { ++cache.submitted; }
void CountRenderElementCaptured(RenderElementCache& cache) { ++cache.captured; }
std::uint32_t RenderElementCacheEnabled(const RenderElementCache& cache) { return cache.enabled; }

RenderElementCacheItem* ReserveRenderElementCacheItem(RenderElementCacheRuntime& runtime) {
    auto& cache = runtime.cache;
    if (!cache.enabled) runtime.disabledDiagnostic(runtime.context);
    auto& table = cache.items;
    auto& storage = table.storage;
    if (cache.used == storage.count) {
        auto index = storage.count;
        if (Add(storage.count, 1) <= storage.capacity) {
            storage.count = Add(storage.count, 1);
        } else {
            const auto requested = std::max(Add(storage.count, 1), Add(storage.capacity, 128));
            auto* allocator = table.allocator;
            auto* previous = storage.data;
            const auto resized = runtime.resizeInPlace(runtime.context, *allocator, previous,
                std::uint32_t(requested) * sizeof(RenderElementCacheItem));
            const auto bytes = allocator->getSize(allocator->context, previous);
            if (resized) {
                storage.capacity = std::int32_t(bytes / sizeof(RenderElementCacheItem));
                index = storage.count;
                storage.data = reinterpret_cast<unsigned char*>(std::uintptr_t(resized));
                storage.count = Add(storage.count, 1);
                // Preserve the low-byte pointer write before exposing the
                // original invalid-dereference boundary to the wider host.
                throw RenderElementCacheStorageBoundary();
            }
            index = lrc::foundation::InsertRecords(storage, *table.allocator,
                storage.count, 1, sizeof(RenderElementCacheItem), nullptr, 128);
        }
        if (index >= 0) InitializeItem(runtime, table[index]);
    }
    const auto index = cache.used;
    cache.used = Add(cache.used, 1);
    return &table[index];
}
void DestroyRenderElementCapturedBytes(ShaderValueTable<std::uint8_t>& bytes) {
    if (bytes.storage.data) bytes.allocator->release(bytes.allocator->context, bytes.storage.data);
}
void CancelRenderElementCacheItem(RenderElementCache& cache) { if (cache.used > 0) --cache.used; }
void AdvanceRenderElementOrder(RenderElementCache& cache) { cache.order = Add(cache.order, 1); }

std::int32_t CompareRenderElementCacheItems(RenderElementCacheRuntime& runtime,
    const RenderElementCacheItem& a, const RenderElementCacheItem& b) {
    if (a.order >= 0) {
        const auto order = Difference(std::uint32_t(a.order), std::uint32_t(b.order));
        if (order) return order;
    }
    const auto& left = *a.geometry;
    const auto& right = *b.geometry;
    auto difference = Difference(Identity(runtime, left.element->code), Identity(runtime, right.element->code)) / 164;
    if (difference) return difference;
    difference = Difference(Identity(runtime, left.element), Identity(runtime, right.element)) / 12;
    if (difference) return difference;
    difference = std::int32_t(a.forceState) - std::int32_t(b.forceState);
    if (difference) return difference;
    difference = Difference(Identity(runtime, a.capturedClass), Identity(runtime, b.capturedClass)) / 48;
    if (difference) return difference;
    if (a.captured.storage.count && a.captured.storage.count == b.captured.storage.count) {
        difference = std::memcmp(a.captured.storage.data, b.captured.storage.data,
            std::uint32_t(a.captured.storage.count));
        if (difference) return difference;
    }
    difference = Difference(Identity(runtime, left.vertexData), Identity(runtime, right.vertexData)) / 24;
    if (difference) return difference;
    return Difference(std::uint32_t(left.sequence), std::uint32_t(right.sequence));
}

void SortRenderElementIndices(RenderElementCacheRuntime& runtime, std::int32_t* indices, std::int32_t count) {
    while (count > 1) {
        std::swap(indices[0], indices[count / 2]);
        const auto pivot = indices[0];
        auto lower = 1;
        auto upper = count;
        while (lower < upper) {
            if (CompareRenderElementCacheItems(runtime,
                runtime.cache.items[indices[lower]], runtime.cache.items[pivot]) <= 0) {
                ++lower;
            } else {
                --upper;
                while (lower < upper && CompareRenderElementCacheItems(runtime,
                    runtime.cache.items[indices[upper]], runtime.cache.items[pivot]) >= 0) --upper;
                std::swap(indices[lower], indices[upper]);
            }
        }
        std::swap(indices[0], indices[lower - 1]);
        const auto leftCount = lower - 1;
        const auto rightCount = count - upper;
        if (leftCount > 1) {
            if (rightCount > 1) {
                SortRenderElementIndices(runtime, indices, leftCount);
                indices += upper;
                count = rightCount;
            } else {
                count = leftCount;
            }
        } else {
            indices += upper;
            count = rightCount;
        }
    }
}

void FlushRenderElementCache(RenderElementCacheRuntime& runtime) {
    auto& cache = runtime.cache;
    if (!cache.enabled || !cache.used) {
        runtime.resetTransform(runtime.context);
        return;
    }
    auto count = cache.used;
    cache.queued += std::uint64_t(std::int64_t(count));
    auto& indices = cache.sorted.storage;
    if (count <= indices.capacity) {
        indices.count = count;
    } else {
        auto* allocator = cache.sorted.allocator;
        auto* replacement = static_cast<unsigned char*>(allocator->reallocate(
            allocator->context, indices.data, std::uint32_t(count) * 4));
        const auto bytes = allocator->getSize(allocator->context, replacement);
        if (replacement) indices = {std::int32_t(bytes / 4), count, replacement};
    }
    for (std::int32_t i = 0; i < count; ++i) cache.sorted[i] = i;
    SortRenderElementIndices(runtime, reinterpret_cast<std::int32_t*>(indices.data), indices.count);
    const auto savedDynamicTexture = cache.dynamicTexture;
    cache.previousElement = -1;
    cache.previousCode = -1;
    cache.boundVertices = nullptr;
    cache.stateChanged = 1;
    cache.stencilMode = 0;
    cache.dynamicTexture = 0;
    count = cache.used;
    if (count <= 0) {
        cache.nextSequence = cache.vertexCount = cache.faceCount = 0;
        cache.firstVertex = -1;
    } else {
        RenderElementCacheItem* batch = nullptr;
        RenderElementCacheItem* previouslyDrawn = nullptr;
        for (std::int32_t i = 0; i < count; ++i) {
            auto* item = &cache.items[cache.sorted[i]];
            if (!batch) {
                batch = item;
                SetBatch(cache, *item->geometry);
            } else if (CanMerge(cache, *batch, *item)) {
                ++cache.nextSequence;
                const auto end = std::max(Add(cache.firstVertex, cache.vertexCount),
                    Add(item->geometry->firstVertex, item->geometry->vertexCount));
                cache.firstVertex = std::min(cache.firstVertex, item->geometry->firstVertex);
                cache.vertexCount = Difference(std::uint32_t(end), std::uint32_t(cache.firstVertex));
                cache.faceCount = Add(cache.faceCount, item->geometry->faceCount);
            } else {
                Draw(runtime, *batch, previouslyDrawn);
                previouslyDrawn = batch;
                count = cache.used;
                batch = item;
                SetBatch(cache, *item->geometry);
            }
        }
        if (batch) Draw(runtime, *batch, previouslyDrawn);
    }
    if (cache.stencilMode) {
        cache.stencilMode = 0;
        runtime.applyStencil(runtime.context, 0);
    }
    ResetRenderElementCache(cache);
    runtime.resetTransform(runtime.context);
    cache.dynamicTexture = savedDynamicTexture;
}

} // namespace dagor_native::shaders
