#pragma once
#include "MaterialElement.h"
#include "ShaderMeshGpuData.h"
#include <array>

namespace dagor_native::shaders {

class ShaderMaterial;

struct RenderCachedGeometry {
    ShaderElement* element;
    ShaderMaterial* material;
    GlobalVertexData* vertexData;
    std::int32_t sequence, firstVertex, vertexCount, firstFace, faceCount;
};

struct RenderElementCacheItem {
    RenderCachedGeometry* geometry;
    std::int32_t order;
    std::array<std::uint32_t, 12> transform;
    std::int32_t transformVersion;
    std::uint8_t stencilMode, padding3d[3];
    ShaderValueTable<std::uint8_t> captured;
    std::uint32_t unattributed50, unattributed54;
    const void* capturedClass;
    std::uint8_t forceState, padding5d[3];
    std::int32_t dynamicTexture;
};

struct RenderElementCache {
    explicit RenderElementCache(std::int32_t& dynamic) : dynamicTexture(dynamic) {}
    std::uint8_t enabled = 0, merge = 0, stencilMode = 0, stateChanged = 0;
    std::uint64_t submitted = 0, captured = 0, rendered = 0, queued = 0;
    std::int32_t used = 0, order = -1, transformVersion = 0, unattributedTransform = 0;
    std::array<std::uint32_t, 12> transform{};
    ShaderValueTable<RenderElementCacheItem> items;
    ShaderValueTable<std::int32_t> sorted;
    GlobalVertexData* boundVertices = nullptr;
    std::int32_t nextSequence = 0, firstVertex = -1, vertexCount = 0, faceCount = 0;
    std::int32_t previousElement = -1, previousCode = -1;
    std::int32_t& dynamicTexture; // mutable 00934FC4
};

// Native virtual +1C capture/+20 render are explicit semantic providers.
// addressOf maps host objects to their original 32-bit ordering identities;
// using unrelated host address differences would change the comparator.
struct RenderElementCacheRuntime {
    RenderElementCache& cache;
    lrc::foundation::ContainerAllocator*& temporary; // 009B6A28
    void* context;
    std::uint8_t (*resizeInPlace)(void*, lrc::foundation::ContainerAllocator&, void*, std::uint32_t);
    std::uint32_t (*addressOf)(void*, const void*);
    std::uint32_t (*capture)(void*, ShaderElement&, ShaderValueTable<std::uint8_t>&);
    std::uint32_t (*applyTransform)(void*, std::int32_t, const std::array<std::uint32_t, 12>&);
    void (*applyStencil)(void*, std::uint8_t); // 0064FEE8
    void (*bindVertices)(void*, GlobalVertexData&); // 0064C0E0
    void (*render)(void*, ShaderElement&, std::int32_t firstVertex, std::int32_t vertices,
        std::int32_t firstFace, std::int32_t faces, std::uint8_t changed,
        std::uint32_t dynamicChanged, ShaderValueTable<std::uint8_t>&);
    void (*resetTransform)(void*); // 0066E3A8
    void (*disabledDiagnostic)(void*); // 0064F343; returning diagnostics continue
};

class RenderElementCacheStorageBoundary : public std::runtime_error {
public: RenderElementCacheStorageBoundary() : std::runtime_error("original render cache reaches invalid storage") {}
};

std::uint32_t SetRenderElementCacheEnabled(RenderElementCache&, std::uint8_t); // 0064F030
void ResetRenderElementCache(RenderElementCache&); // 0064F068
std::uint32_t CaptureRenderElementCacheItem(RenderElementCacheRuntime&, RenderElementCacheItem&); // 0064F08C
void ResetRenderElementCacheCounters(RenderElementCache&); // 0064F134
void CountRenderElementSubmitted(RenderElementCache&); // 0064F160
void CountRenderElementCaptured(RenderElementCache&); // 0064F170
std::uint32_t RenderElementCacheEnabled(const RenderElementCache&); // 0064F180
RenderElementCacheItem* ReserveRenderElementCacheItem(RenderElementCacheRuntime&); // 0064F188
void DestroyRenderElementCapturedBytes(ShaderValueTable<std::uint8_t>&); // 0064F364
void CancelRenderElementCacheItem(RenderElementCache&); // 0064F3C0
void AdvanceRenderElementOrder(RenderElementCache&); // 0064F3D0
void FlushRenderElementCache(RenderElementCacheRuntime&); // 0064F3D8
void SortRenderElementIndices(RenderElementCacheRuntime&, std::int32_t*, std::int32_t); // 0064FC1C
std::int32_t CompareRenderElementCacheItems(RenderElementCacheRuntime&,
    const RenderElementCacheItem&, const RenderElementCacheItem&); // 0064FDC8

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(RenderCachedGeometry) == 32);
static_assert(offsetof(RenderCachedGeometry, material) == 4);
static_assert(sizeof(RenderElementCacheItem) == 100);
static_assert(offsetof(RenderElementCacheItem, captured) == 0x40);
static_assert(offsetof(RenderElementCacheItem, forceState) == 0x5c);
#endif

} // namespace dagor_native::shaders
