#pragma once
#include "game/ScoreNativeStorage.h"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <cstring>
#include <vector>

namespace race_mesh {
// Native runtime layouts. These views borrow both buffers from the material.
using Index = std::uint16_t;
struct VertexData {
    std::uint32_t object[3];
    ScoreNativeTable<unsigned char> bytes;
    ScoreNativeTable<Index> indices;
    ScoreNativeTable<std::uint32_t> indices32;
    int vertexCount, properties[2];
    ScoreNativeTable<unsigned char> channels;
    int stride;
};
struct Element {
    void* material;
    int flags;
    VertexData* data;
    int properties[2];
    int firstVertex, vertexCount, firstIndex, faceCount;
};
struct Skin {
    void** methods;
    ScoreNativeTable<Element> groups[2];
};
static_assert(offsetof(VertexData, stride) == 0x58 && offsetof(VertexData, indices) == 0x1c);
static_assert(sizeof(Element) == 0x24 && offsetof(Element, firstVertex) == 0x14);
static_assert(offsetof(Skin, groups) == 4);

// Triangle lists are the only output used by the skin renderer. Schedule them
// directly, without building intermediate strips or allocating a global arena.
struct Cache {
    static constexpr int capacity = 24;
    Index recent[capacity]{};
    int size = 0;
    int misses = 0;

    void visit(Index v) {
        int pos = 0;
        while (pos < size && recent[pos] != v) ++pos;
        if (pos == size) {
            ++misses;
            if (size < capacity) ++size;
            else --pos;
        }
        for (; pos > 0; --pos) recent[pos] = recent[pos - 1];
        recent[0] = v;
    }
};

struct IncidentFaces {
    int cursor = 0, end = 0;
    int live = 0;
    bool cached = false;
};

inline std::vector<Index> schedule(const Index* input, int faces, int base, int vertices) {
    std::vector<IncidentFaces> adjacency(vertices);
    std::vector<int> neighbors(3 * faces);
    Cache original, trial;
    for (int i = 0; i < 3 * faces; ++i) {
        ++adjacency[input[i] - base].live;
        original.visit(input[i]);
    }
    int offset = 0;
    for (auto& vertex : adjacency) {
        vertex.cursor = vertex.end = offset;
        offset += vertex.live;
    }
    for (int i = 0; i < 3 * faces; ++i)
        neighbors[adjacency[input[i] - base].end++] = i / 3;

    // Consider one pending triangle per resident vertex. Advancing each cursor
    // just once per corner also keeps the cost bounded on high-valence fans.
    std::vector<unsigned char> used(faces);
    std::vector<Index> order;
    order.reserve(3 * faces);
    int start = 0;
    for (int emitted = 0; emitted < faces; ++emitted) {
        int best = -1, bestHits = -1;
        unsigned bestCost = 0;
        for (int i = 0; i < trial.size; ++i) {
            auto& v = adjacency[trial.recent[i] - base];
            while (v.cursor < v.end && used[neighbors[v.cursor]]) ++v.cursor;
            if (v.cursor == v.end) continue;
            const int face = neighbors[v.cursor];
            int hits = 0;
            unsigned cost = 0;
            for (int j = 0; j < 3; ++j) {
                const auto& neighbor = adjacency[input[face * 3 + j] - base];
                hits += neighbor.cached;
                cost += neighbor.live;
            }
            if (hits > bestHits || (hits == bestHits && cost < bestCost)) {
                best = face;
                bestHits = hits;
                bestCost = cost;
            }
        }
        if (best < 0) {
            while (used[start]) ++start;
            best = start;
        }
        used[best] = 1;
        for (int j = 0; j < 3; ++j) {
            const Index index = input[3 * best + j];
            auto& vertex = adjacency[index - base];
            if (!vertex.cached && trial.size == Cache::capacity)
                adjacency[trial.recent[Cache::capacity - 1] - base].cached = false;
            trial.visit(index);
            vertex.cached = true;
            --vertex.live;
            order.push_back(index);
        }
    }
    if (trial.misses >= original.misses)
        std::copy_n(input, order.size(), order.begin());
    return order;
}

// Number vertices on first use. Only referenced records are written so
// unreferenced tail records retain their original bytes, including padding.
inline void remap(std::vector<Index>& order, int base, int count, int stride, unsigned char* bytes) {
    std::vector<int> newIndex(count, -1);
    std::vector<unsigned char> source(bytes, bytes + count * stride);
    int next = 0;
    for (Index& index : order) {
        const int old = index - base;
        int& mapped = newIndex[old];
        if (mapped < 0) {
            mapped = base + next;
            std::memcpy(bytes + next * stride, source.data() + old * stride, stride);
            ++next;
        }
        index = static_cast<Index>(mapped);
    }
}

inline bool optimize(const Element& e) {
    auto* data = e.data;
    if (!data || !data->bytes.entries || !data->indices.entries || data->stride <= 0 ||
        data->bytes.count < 0 || e.firstVertex < 0 || e.vertexCount <= 0 || e.vertexCount > 65536 - e.firstVertex ||
        e.vertexCount > data->bytes.count / data->stride - e.firstVertex ||
        e.firstIndex < 0 || e.faceCount <= 0 || e.firstIndex > data->indices.count ||
        e.faceCount > (data->indices.count - e.firstIndex) / 3) return false;

    auto* indices = data->indices.entries + e.firstIndex;
    for (int i = 0; i < e.faceCount * 3; ++i) {
        const int local = indices[i] - e.firstVertex;
        if (local < 0 || local >= e.vertexCount) return false;
    }
    auto order = schedule(indices, e.faceCount, e.firstVertex, e.vertexCount);
    remap(order, e.firstVertex, e.vertexCount, data->stride,
          data->bytes.entries + data->stride * e.firstVertex);
    std::copy(order.begin(), order.end(), indices);
    return true;
}
// A second draw can refer to the same vertex or index range. A local
// renumbering there would silently change the other material's geometry.
inline bool sharedRange(const Skin& skin, const Element& e) {
    auto overlaps = [](int a, std::int64_t n, int b, std::int64_t m) {
        return a < b + m && b < a + n;
    };
    for (const auto& group : skin.groups) {
        if (!group.entries) continue;
        for (int i = 0; i < group.count; ++i) {
            const auto& other = group.entries[i];
            if (&other == &e || other.data != e.data) continue;
            if (overlaps(e.firstVertex, e.vertexCount, other.firstVertex, other.vertexCount) ||
                overlaps(e.firstIndex, 3LL * e.faceCount, other.firstIndex, 3LL * other.faceCount))
                return true;
        }
    }
    return false;
}
} // namespace race_mesh

// The vtable slot receives the skin object. The mesh begins after its vptr.
static void __fastcall optimizeSkinnedMesh(race_mesh::Skin* skin) {
    for (const auto& group : skin->groups) {
        if (!group.entries) continue;
        for (int i = 0; i < group.count; ++i) {
            auto& element = group.entries[i];
            if (!race_mesh::sharedRange(*skin, element)) race_mesh::optimize(element);
        }
    }
}
