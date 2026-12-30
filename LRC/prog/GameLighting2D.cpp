#include "projector.h"
#include "game/GamePhysicalVector.h"
#include "integration/GameActorStorage.h"
#include "integration/GameDebugDrawing.h"
#include "integration/GameShaderStorage.h"
#include "recovery/foundation_file_streams.h"
#include <algorithm>
#include <cstring>
#include <new>
#include <stdexcept>
#include <string>
#include <utility>

namespace lrc::game {
namespace {
using Map = NativeVehicleSceneLightmap;
using Node = NativeVehicleSceneLightTreeNode;
using Root = NativeVehicleSceneLightRoot;
using Indices = ScoreNativeTable<std::int32_t>;
auto& host() {
    return GameProjectorServices::Required();
}
Map*& lightmap() {
    return host().scene.state.lightmap;
}
template <class T> T* create(NativeScoreAllocator* memory) {
    auto* storage = memory->methods->allocate(memory, sizeof(T));
    if (!storage) throw std::bad_alloc();
    return new (storage) T{};
}
void destroyChildren(Node& node, int span) {
    for (auto*& child : node.children) {
        if (!child) continue;
        if (span == 2)
            child->triangleIndices.release();
        else
            destroyChildren(*child, span / 2);
        lrc_score_host::releaseAnyMemory(child);
        child = nullptr;
    }
}
Root& rootFor(Map& map, int x, int z) {
    const int mask = ~(map.treeSpan - 1);
    const int rx = x & mask, rz = z & mask;
    for (int i = 0; i < map.roots.count; ++i) {
        auto* root = map.roots.entries[i];
        if (root->x == rx && root->z == rz) return *root;
    }
    auto* root = create<Root>(lrc_score_host::scoreAllocator);
    root->x = rx;
    root->z = rz;
    try {
        AppendActorRecord(map.roots, root, 8);
    } catch (...) {
        lrc_score_host::releaseAnyMemory(root);
        throw;
    }
    return *root;
}
int readInt(foundation::ByteInput& in) {
    int value;
    in.Read(&value, sizeof(value));
    return value;
}
bool readMap(foundation::ByteInput& in, Map& map) {
    char tag[4];
    in.Read(tag, sizeof(tag));
    if (std::memcmp(tag, "2DLM", 4) || readInt(in) < 0x600) return false;
    const int heights = readInt(in), vertices = readInt(in), triangles = readInt(in);
    constexpr int maxRecords = 0x100000;
    if (heights != 3 || vertices < 0 || triangles < 0 || vertices > maxRecords || triangles > maxRecords)
        return false;
    float levels[3];
    in.Read(levels, sizeof(levels));
    map.minimumHeight = levels[0];
    map.middleHeight = levels[1];
    map.maximumHeight = levels[2];
    in.Read(&map.defaultLighting, sizeof(map.defaultLighting));
    ResizeGameShaderTable(map.vertices, vertices);
    ResizeGameShaderTable(map.triangles, triangles);
    in.Read(map.vertices.entries, vertices * sizeof(NativeVehicleSceneLightVertex));
    in.Read(map.triangles.entries, triangles * sizeof(NativeVehicleSceneLightTriangle));
    in.Read(&map.cellSize, sizeof(map.cellSize));

    for (;;) {
        const int x = readInt(in), z = readInt(in), count = readInt(in);
        if (!x && !z && !count) return true;
        if (count < 0 || count > maxRecords) return false;
        auto& root = rootFor(map, x, z);
        auto& ids = *GetOrCreateGameLighting2DLeaf(&root.node, nullptr, x, z, map.treeSpan);
        ResizeGameShaderTable(ids, count);
        in.Read(ids.entries, count * sizeof(int));
    }
}
} // namespace
Indices* __fastcall GetOrCreateGameLighting2DLeaf(Node* node, void*, std::uint32_t x, std::uint32_t z,
                                                  int span) {
    if (span < 2 || (span & (span - 1))) throw std::invalid_argument("Invalid light grid span");
    for (unsigned mask = unsigned(span) / 2; mask; mask >>= 1) {
        const unsigned quadrant = (x & mask ? 1u : 0u) | (z & mask ? 2u : 0u);
        auto*& child = node->children[quadrant];
        if (!child) {
            child = create<Node>(lrc_score_host::scoreAllocator);
            if (mask == 1) {
                auto* list = new (&child->triangleIndices) Indices{};
                list->initialize(lrc_score_host::scoreAllocator);
            }
        }
        node = child;
    }
    return &node->triangleIndices;
}
void __fastcall DestroyGameLighting2D(Map* map, void*, std::uint32_t flags) {
    if (!map) return;
    for (int i = 0; i < map->roots.count; ++i) {
        auto* root = map->roots.entries[i];
        if (!root) continue;
        destroyChildren(root->node, map->treeSpan);
        lrc_score_host::releaseAnyMemory(root);
    }
    map->roots.release();
    map->triangles.release();
    map->vertices.release();
    if (flags & 1) lrc_score_host::releaseAnyMemory(map);
}
void ClearGameLighting2D() {
    DestroyGameLighting2D(std::exchange(lightmap(), nullptr), nullptr, 1);
}
void LoadGameLighting2DBlock(foundation::ByteInput& input) {
    ClearGameLighting2D();
    auto* memory = host().foundation.RequiredScoreAllocator();
    auto* map = create<Map>(lrc_score_host::temporaryAllocator);
    map->cellSize = 128;
    map->heightBias = 0.1f;
    map->treeDepth = 5;
    map->treeSpan = 1 << map->treeDepth;
    map->lastTriangle = -1;
    map->vertices.initialize(lrc_score_host::scoreAllocator);
    map->triangles.initialize(lrc_score_host::scoreAllocator);
    map->roots.initialize(memory);
    try {
        if (readMap(input, *map)) {
            lightmap() = map;
            return;
        }
    } catch (...) {
        DestroyGameLighting2D(map, nullptr, 1);
        throw;
    }
    DestroyGameLighting2D(map, nullptr, 1);
}
void __fastcall LoadSceneLighting00423fd0(const char* directory) {
    ClearGameLighting2D();
    std::string path = directory ? directory : "";
    if (!path.empty() && path.back() != '/' && path.back() != '\\') path += '/';
    path += "ltgrid.l2d";
    auto& files = host().foundation.Files();
    auto* handle = files.Open(path.c_str(), 1);
    if (!handle) return;
    try {
        foundation::FileInput input(handle);
        LoadGameLighting2DBlock(input);
    } catch (...) {
        files.Close(handle);
        throw;
    }
    files.Close(handle);
}
void DrawGameLighting2D() {
    auto* map = lightmap();
    if (!map || !host().scene.state.interpolateLighting) return;
    const auto channel = [](float c) {
        return static_cast<unsigned>(std::clamp(double(c) * 255, 0.0, 255.0));
    };
    const float height[]{map->minimumHeight, map->middleHeight, map->maximumHeight};
    for (int i = 0; i < map->vertices.count; ++i) {
        const auto& vertex = map->vertices.entries[i];
        const auto p = vertex.position;
        if ((vehicle_math::Vector(host().camera.position) - p).squared() >= 100) continue;
        for (int level = 0; level < 3; ++level) {
            const auto* rgb = vertex.lighting[level].values;
            const auto color =
                0xff000000u | (channel(rgb[0]) << 16) | (channel(rgb[1]) << 8) | channel(rgb[2]);
            EngineDrawDebugSphere0067eb70(p.x, p.y + height[level], p.z, 0.2f, color);
        }
    }
}
} // namespace lrc::game
