#pragma once
#include "integration/GameNativeVertexData.h"
#include "integration/GameShaderMeshBridge.h"
#include "integration/GameProcessCarModelVisual.h"
#include <algorithm>
#include <climits>
#include <cstring>
#include <new>
#include <stdexcept>
#include <vector>
#include <type_traits>

namespace {
namespace race_models {
using Source = lrc::game::NativeGameGlobalVertexDataSource;
using InputRow = lrc::game::NativeGameShaderMeshDataEntry;

template<class T>
T* extendBuffer(ScoreNativeTable<T>& table, int size) {
    if (size <= 0 || table.count < 0 ||
        std::uint64_t(table.count) + size > (INT_MAX-7) / sizeof(T))
        throw std::length_error("Invalid vehicle mesh buffer size");
    const int first = table.appendUninitialized(size);
    if (first < 0) throw std::bad_alloc();
    return table.entries + first;
}

// 0064b960. The source index is a word offset. The destination stores face
// counts, hence the factor of three when a draw range is relocated.
void appendSlice(Source& out, const Source& in, const InputRow& row) {
    const auto indexCount = std::int64_t(row.faceCount)*3;
    const auto vertexEnd = std::int64_t(row.firstVertex)+row.vertexCount;
    const int available = in.indices16.count ? in.indices16.count : in.indices32.count;
    if (row.firstVertex < 0 || row.vertexCount < 0 || out.stride <= 0 ||
        std::int64_t(out.vertexCount)+row.vertexCount > INT_MAX ||
        vertexEnd*out.stride > in.vertices.count || row.firstFace < 0 ||
        row.faceCount < 0 || row.firstFace+indexCount > available || !available)
        throw std::runtime_error("Invalid vertex or index range in vehicle model");
    const auto base = out.vertexCount;
    if (row.vertexCount) {
        const int bytes = row.vertexCount*out.stride;
        auto* destination = extendBuffer(out.vertices, bytes);
        std::memcpy(destination, in.vertices.entries + row.firstVertex*out.stride, bytes);
    }
    const auto copy = [&](auto& indices) {
        if (!indexCount) return;
        auto* dest = extendBuffer(indices, int(indexCount));
        for (int i = 0; i < indexCount; ++i) {
            const auto at = row.firstFace + i;
            const auto original = in.indices16.count ? in.indices16.entries[at] : in.indices32.entries[at];
            const auto local = original - static_cast<unsigned>(row.firstVertex);
            if (local >= static_cast<unsigned>(row.vertexCount))
                throw std::runtime_error("Vehicle triangle outside its vertex range");
            using Index = std::remove_reference_t<decltype(*dest)>;
            *dest++ = static_cast<Index>(base + local);
        }
    };
    if (base + row.vertexCount < 0xffff && !out.indices32.count) {
        copy(out.indices16);
    } else {
        if (out.indices16.count) {
            auto* wider = extendBuffer(out.indices32, out.indices16.count);
            std::copy_n(out.indices16.entries, out.indices16.count, wider);
            out.indices16.release();
        }
        copy(out.indices32);
    }
    out.vertexCount += row.vertexCount;
    out.property40 += row.faceCount;
    ++out.property44;
}

struct VehicleVertexFactory {
    lrc::game::NativeGameMeshVertexFactory factory;
    struct Entry {
        lrc::game::NativeGameGlobalVertexData* vertices;
        Source* source;
    };
    ScoreNativeTable<Entry> cache;
    ~VehicleVertexFactory() { cache.release(); }
};
static_assert(sizeof(VehicleVertexFactory) == 0x14);

void repackSource(Source& original, const std::vector<InputRow*>& rows) {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
    auto* buffer = static_cast<Source*>(heap->methods->allocate(heap, sizeof(Source)));
    if (!buffer) throw std::bad_alloc();
    try {
        lrc::game::ConstructGameGlobalVertexDataSourceWithChannels(buffer, nullptr,
            original.channels.count ? original.channels.entries : nullptr, original.channels.count);
    } catch (...) {
        heap->methods->release(heap, buffer);
        throw;
    }
    retainObject(buffer);
    struct Guard {
        Source* value;
        ~Guard() { releaseObject(value); }
    } guard{buffer};

    // Finish copying before replacing any input pointers. A failed allocation
    // must not leave the original rows pointing into a half-built buffer.
    for (auto* row : rows) appendSlice(*buffer, original, *row);
    int vertex = 0, index = 0, sequence = 0;
    for (auto* row : rows) {
        row->sourceIndex = -1;
        row->sequence = sequence++;
        row->firstVertex = vertex;
        row->firstFace = index;
        vertex += row->vertexCount;
        index += 3*row->faceCount;
        replace(row->source, buffer);
    }
}

// 0041d8b8. Both passes and every level of detail may share vertex sources.
// Keep the original traversal order within each source and compile each node
// once using a common vertex cache.
void prepareVehicleGeometry(Model& model) {
    using Node = lrc::game::NativeCarModelStaticNode;
    struct Batch { Source* source; std::vector<InputRow*> rows; };
    std::vector<Node*> nodes;
    std::vector<Batch> batches;
    for (int i = 0; i < model.lods.count; ++i) {
        auto* resource = model.lods.entries[i].resource;
        if (!resource) continue;
        auto* names = reinterpret_cast<Scene*>(resource)->names[1];
        if (!names) continue;
        for (int id = 0; id < names->count; ++id) {
            auto* node = reinterpret_cast<Node*>(findRaceSceneNode(resource, nullptr, id));
            if (!node || !node->input || std::find(nodes.begin(), nodes.end(), node) != nodes.end()) continue;
            nodes.push_back(node);
            for (auto* pass : {&node->input->first, &node->input->second}) {
                for (int j = 0; j < pass->count; ++j) {
                    auto& row = pass->entries[j];
                    if (!row.source) continue;
                    auto match = std::find_if(batches.begin(), batches.end(),
                        [&](const Batch& batch) { return batch.source == row.source; });
                    if (match == batches.end()) batches.push_back({row.source, {&row}});
                    else match->rows.push_back(&row);
                }
            }
        }
    }
    for (const auto& batch : batches) repackSource(*batch.source, batch.rows);
    using namespace lrc::game;
    VehicleVertexFactory shared{};
    shared.factory.methods = reinterpret_cast<const NativeGameMeshVertexFactoryMethods*>(lrcVt_009beccc);
    shared.cache.initialize(raceEditor.get<NativeScoreAllocator*, 0x4428>());
    using Build = void (__thiscall*)(Node*, NativeGameMaterialElementProgress*, NativeGameMeshVertexFactory*);
    for (auto* node : nodes) guiMethod<Build>(node, 0x24)(node, nullptr, &shared.factory);
}
} // namespace race_models
} // namespace
