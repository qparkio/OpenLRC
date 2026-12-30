#pragma once
#include "RenderElementCache.h"
#include <algorithm>
#include <cstring>
#include <numeric>

namespace dagor_native::shaders::detail {
struct CapturedBytes {
    const std::uint8_t* data;
    std::int32_t count;
};

// Both owners sort indices into their own tables. Only the ordering and draw
// policy are shared. In particular a native material is not a ShaderElement.
template <class Backend> class RenderQueue {
    using Item = typename Backend::Item;
    Backend& backend;
    RenderElementCache& cache;
    static std::int32_t Add(std::int32_t a, std::int32_t b) {
        return std::int32_t(std::uint32_t(a) + std::uint32_t(b));
    }
    static std::int32_t Difference(std::uint32_t a, std::uint32_t b) { return std::int32_t(a - b); }
    bool SameBytes(const Item& a, const Item& b) {
        const auto left = backend.bytes(a);
        const auto right = backend.bytes(b);
        return left.count == right.count &&
               (!left.count || std::memcmp(left.data, right.data, left.count) == 0);
    }
    template <class Geometry> void SetBatch(const Geometry& geometry) {
        cache.nextSequence = Add(geometry.sequence, 1);
        cache.firstVertex = geometry.firstVertex;
        cache.vertexCount = geometry.vertexCount;
        cache.faceCount = geometry.faceCount;
    }
    bool CanMerge(const Item& a, const Item& b) {
        const auto& left = *a.geometry;
        const auto& right = *b.geometry;
        return cache.merge && a.transformVersion == b.transformVersion &&
               left.vertexData == right.vertexData && cache.nextSequence == right.sequence &&
               a.stencilMode == b.stencilMode && left.element == right.element && SameBytes(a, b);
    }
    void Draw(Item& item, Item* previous) {
        auto& geometry = *item.geometry;
        if (backend.applyTransform(item)) cache.stateChanged = 1;
        if (item.stencilMode != cache.stencilMode) {
            cache.stencilMode = item.stencilMode;
            backend.applyStencil(cache.stencilMode);
        }
        if (geometry.vertexData != backend.boundVertices) {
            backend.boundVertices = geometry.vertexData;
            backend.bindVertices(*backend.boundVertices);
        }
        if (previous && !cache.stateChanged)
            cache.stateChanged = backend.capture(item).forceState || !backend.sameGroup(item, *previous) ||
                                 !SameBytes(item, *previous);
        const bool dynamicChanged = !cache.stateChanged && item.dynamicTexture != backend.dynamicTexture;
        ++cache.rendered;
        backend.dynamicTexture = item.dynamicTexture;
        backend.render(item, dynamicChanged);
        cache.stateChanged = 0;
    }

  public:
    RenderQueue(Backend& backend, RenderElementCache& cache) : backend(backend), cache(cache) {}
    // These are signed distances in the source layout. Preserve ties even for
    // different addresses less than one record apart.
    std::int32_t compare(const Item& a, const Item& b) {
        if (a.order >= 0) {
            const auto order = Difference(std::uint32_t(a.order), std::uint32_t(b.order));
            if (order) return order;
        }
        const auto& left = *a.geometry;
        const auto& right = *b.geometry;
        auto difference =
            Difference(backend.addressOf(left.element->code), backend.addressOf(right.element->code)) / 164;
        if (difference) return difference;
        difference = Difference(backend.addressOf(left.element), backend.addressOf(right.element)) / 12;
        if (difference) return difference;
        difference =
            std::int32_t(backend.capture(a).forceState) - std::int32_t(backend.capture(b).forceState);
        if (difference) return difference;
        difference = Difference(backend.groupKey(a), backend.groupKey(b)) / 48;
        if (difference) return difference;
        const auto first = backend.bytes(a), second = backend.bytes(b);
        if (first.count && first.count == second.count) {
            difference = std::memcmp(first.data, second.data, first.count);
            if (difference) return difference;
        }
        difference = Difference(backend.addressOf(left.vertexData), backend.addressOf(right.vertexData)) / 24;
        if (difference) return difference;
        return Difference(std::uint32_t(left.sequence), std::uint32_t(right.sequence));
    }

    // Quicksort with the original middle pivot. Equal keys are observable
    // in the ordering of transparent geometry. Recurse on the shorter side.
    void sort(std::int32_t* indices, std::int32_t count) {
        while (count > 1) {
            std::swap(indices[0], indices[count / 2]);
            const auto& pivot = backend.item(indices[0]);
            auto lower = 1, upper = count;
            while (lower < upper) {
                if (compare(backend.item(indices[lower]), pivot) <= 0) {
                    ++lower;
                } else {
                    --upper;
                    while (lower < upper && compare(backend.item(indices[upper]), pivot) >= 0)
                        --upper;
                    std::swap(indices[lower], indices[upper]);
                }
            }
            std::swap(indices[0], indices[lower - 1]);
            const auto left = lower - 1, right = count - upper;
            if (left < right) {
                if (left > 1) sort(indices, left);
                indices += upper;
                count = right;
            } else {
                if (right > 1) sort(indices + upper, right);
                count = left;
            }
        }
    }

    void flush(bool enabled) {
        if (!enabled || !cache.used) {
            backend.resetTransform();
            return;
        }
        if (cache.used < 0) throw RenderElementCacheStorageBoundary();
        const auto count = cache.used;
        cache.queued += count;
        auto* indices = backend.indices(count);
        std::iota(indices, indices + count, 0);
        sort(indices, count);
        const auto savedDynamicTexture = backend.dynamicTexture;
        cache.previousElement = cache.previousCode = -1;
        backend.boundVertices = nullptr;
        cache.stateChanged = 1;
        cache.stencilMode = 0;
        backend.dynamicTexture = {};
        auto* batch = &backend.item(indices[0]);
        SetBatch(*batch->geometry);
        Item* previous = nullptr;
        for (std::int32_t i = 1; i < count; ++i) {
            auto& current = backend.item(indices[i]);
            if (CanMerge(*batch, current)) {
                cache.nextSequence = Add(cache.nextSequence, 1);
                const auto& geometry = *current.geometry;
                const auto end = (std::max)(Add(cache.firstVertex, cache.vertexCount),
                                            Add(geometry.firstVertex, geometry.vertexCount));
                cache.firstVertex = (std::min)(cache.firstVertex, geometry.firstVertex);
                cache.vertexCount = Difference(end, cache.firstVertex);
                cache.faceCount = Add(cache.faceCount, geometry.faceCount);
            } else {
                Draw(*batch, previous);
                previous = batch;
                batch = &current;
                SetBatch(*batch->geometry);
            }
        }
        Draw(*batch, previous);
        if (cache.stencilMode) {
            cache.stencilMode = 0;
            backend.applyStencil(0);
        }
        ResetRenderElementCache(cache);
        backend.resetTransform();
        backend.dynamicTexture = savedDynamicTexture;
    }
};
} // namespace dagor_native::shaders::detail
