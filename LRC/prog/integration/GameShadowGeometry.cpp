#include "GameShadowPass.h"
#include "GameActorStorage.h"
#include "GameProcessCityShadowTree.h"
#include "GameShaderStorage.h"
#include "game/GamePhysicalVector.h"
#include "recovery/foundation_sort.h"
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <utility>
#include <vector>
#include <windows.h>
#include <mmsystem.h>

namespace lrc::game {
namespace shadows {
namespace {
using Sources = ScoreNativeTable<Source*>;
using IndexBuffer = dx9::IndexBufferRecord;
using vehicle_math::Vector;

void releaseGeometry(Cache* cache) {
    for (int i = 0; i < cache->geometry.count; ++i) {
        auto& row = cache->geometry.entries[i];
        if (row.indices) dx9::ReleaseBufferResource(row.indices);
    }
    cache->geometry.release();
    lrc_score_host::releaseAnyMemory(cache);
}

void releaseChildren(Tree& node, int depth) {
    for (auto* child : node.children) {
        if (!child) continue;
        if (depth == 1) {
            for (int i = 0; i < child->geometry.count; ++i)
                child->geometry.entries[i].triangleIndices.release();
            child->geometry.release();
        } else {
            releaseChildren(*child, depth - 1);
        }
        lrc_score_host::releaseAnyMemory(child);
    }
}

void clear(ScoreNativeTable<Cache*>& caches, Renderer*& renderer, Tree*& root, int depth) {
    for (int i = 0; i < caches.count; ++i)
        if (auto* cache = caches.entries[i]) releaseGeometry(cache);
    caches.release();
    if (renderer && --renderer->references == 0) DestroyGameSceneShadowRenderer(renderer, nullptr, 1);
    renderer = nullptr;
    // The loader holds the temporary allocation for the root itself.
    if (root) releaseChildren(*std::exchange(root, nullptr), depth);
}

bool intersects(const Box& a, const Box& b) {
    return a.minimum.x <= a.maximum.x && a.minimum.y <= a.maximum.y && a.minimum.z <= a.maximum.z &&
           a.minimum.x <= b.maximum.x && a.maximum.x >= b.minimum.x && a.minimum.y <= b.maximum.y &&
           a.maximum.y >= b.minimum.y && a.minimum.z <= b.maximum.z && a.maximum.z >= b.minimum.z;
}
void collect(std::vector<Tree*>& leaves, const Tree& node, int depth, const Box& bounds) {
    for (auto* child : node.children) {
        if (!child || !intersects(bounds, child->bounds)) continue;
        if (depth == 1)
            leaves.push_back(child);
        else
            collect(leaves, *child, depth - 1, bounds);
    }
}

int compareSources(void*, const void* first, const void* second) {
    auto key = [](const void* row) {
        return reinterpret_cast<std::uintptr_t>((*static_cast<Source* const*>(row))->vertices);
    };
    return int(key(first) - key(second));
}
Sources& scratch() {
    auto& service = host();
    auto& state = service.state;
    auto& sources = state.scratch;
    if (!(state.scratchInitialized & 1)) {
        sources.initialize(lrc_score_host::scoreAllocator);
        auto exits = service.process.Exits();
        // This release can run after the shadow services have deactivated.
        exits.add(exits.context, [](void* p) { static_cast<Sources*>(p)->release(); }, &sources);
        state.scratchInitialized |= 1;
    }
    sources.count = 0;
    return sources;
}

const dx9::IndexBufferMethods& methods(IndexBuffer* ib) {
    return *static_cast<const dx9::IndexBufferMethods*>(ib->vtableIdentity);
}
void pack(Cache& cache, Source** rows, int count, int faces) {
    auto& first = *rows[0];
    auto& entries = cache.geometry;
    ResizeGameShaderTable(entries, entries.count + 1);
    auto& row = entries.entries[entries.count - 1];
    row = {nullptr, first.vertices, first.declaration, first.stride, faces};
    auto* driver = host().render.declarations.driver;
    const auto bytes = faces * 3 * sizeof(std::uint16_t);
    // The driver reserves two copies of the 16-bit range. Only the first
    // range is locked and used for drawing.
    row.indices = dx9::Methods(*driver).CreateIndexBuffer(driver, 2 * bytes, 0);
    checkDriver(row.indices != nullptr, 0x5a9);
    auto& output = methods(row.indices);
    auto& input = methods(first.indices);
    void *destination = nullptr, *source = nullptr;
    checkDriver(output.Lock16(row.indices, 0, bytes, &destination, 0) && destination, 0x5b3);
    if (!input.Lock16(first.indices, 0, 0, &source, 2) || !source) {
        output.Unlock(row.indices);
        checkDriver(false, 0x5b9);
    }
    auto* out = static_cast<std::uint16_t*>(destination);
    auto* in = static_cast<const std::uint16_t*>(source);
    for (int i = 0; i < count; ++i) {
        const auto& triangles = rows[i]->triangleIndices;
        for (int j = 0; j < triangles.count; ++j)
            out = std::copy_n(in + 3 * triangles.entries[j], 3, out);
    }
    output.Unlock(row.indices);
    input.Unlock(first.indices);
}

void gather(Cache& cache, const std::vector<Tree*>& leaves) {
    auto& sources = scratch();
    for (auto* leaf : leaves) {
        for (int i = 0; i < leaf->geometry.count; ++i) {
            auto& row = leaf->geometry.entries[i];
            if (!(row.flags & 1)) AppendActorRecord(sources, &row, 8);
        }
    }
    foundation::SortRecords(sources.entries, sources.count, sizeof(Source*), compareSources, nullptr);
    for (int at = 0; at < sources.count;) {
        const auto& first = *sources.entries[at];
        int end = at + 1;
        std::uint64_t faces = first.triangleIndices.count;
        while (end < sources.count) {
            const auto& row = *sources.entries[end];
            if (row.vertices != first.vertices || row.indices != first.indices) break;
            faces += row.triangleIndices.count;
            ++end;
        }
        // This pass uses 16-bit indices. On overflow try the next starting row.
        if (faces > 65535 / 3 || (methods(first.indices).Flags(first.indices) & 0x200)) {
            ++at;
            continue;
        }
        pack(cache, sources.entries + at, end - at, int(faces));
        at = end;
    }
}
} // namespace

void eraseCache(ScoreNativeTable<Cache*>& caches, int index) {
    if (auto* cache = caches.entries[index]) releaseGeometry(cache);
    --caches.count;
    auto* slot = caches.entries + index;
    std::memmove(slot, slot + 1, (caches.count - index) * sizeof(Cache*));
}

void renew(Cache& cache) {
    const auto now = timeGetTime();
    cache.expires = std::int32_t(now + 1500u + std::rand() * 1000 / RAND_MAX);
}

Cache* buildCache(Scene& scene, const Box& bounds) {
    auto* heap = lrc_score_host::temporaryAllocator;
    void* memory = heap->methods->allocate(heap, sizeof(Cache));
    if (!memory) throw std::bad_alloc();
    auto* cache = new (memory) Cache{};
    cache->geometry.initialize(lrc_score_host::scoreAllocator);
    try {
        const Vector margin(1, 1, 1);
        cache->bounds = {(Vector(bounds.minimum) - margin).store(),
                         (Vector(bounds.maximum) + margin).store()};
        renew(*cache);
        std::vector<Tree*> leaves;
        collect(leaves, *scene.shadowTree, scene.shadowTreeDepth, cache->bounds);
        if (!leaves.empty()) gather(*cache, leaves);
        AppendActorRecord(scene.shadowGeometry, cache, 8);
        return cache;
    } catch (...) {
        releaseGeometry(cache);
        throw;
    }
}
} // namespace shadows

void __fastcall ClearNativeGameSceneShadows(NativeGameShaderScene* scene) {
    shadows::clear(scene->shadowGeometry, scene->shadowRenderer, scene->shadowTree, scene->shadowTreeDepth);
}
void __fastcall ClearNativeCitySceneShadowTreeMembers(NativeCityShadowTreeMemberData* scene) {
    shadows::clear(scene->geometry, scene->renderer, scene->root, scene->depth);
}
} // namespace lrc::game
