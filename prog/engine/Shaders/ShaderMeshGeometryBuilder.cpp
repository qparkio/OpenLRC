#include "ShaderMeshGeometryBuilder.h"
#include <algorithm>
#include <cstring>
#include <exception>
#include <vector>

namespace dagor_native::shaders {
namespace geometry_builder_detail {

template<class Destination, class Source>
void CopyGeometryHeaders(Destination& destination, const Source& source) {
    destination.vertices = source.vertices;
    destination.faces = source.faces;
    for (int channel = 0; channel < 10; ++channel) {
        destination.texCoords[channel] = source.texCoords[channel];
        destination.texCorners[channel] = source.texCorners[channel];
    }
    destination.normalCorners = source.normalCorners;
    destination.faceWords = source.faceWords;
    destination.groupOffsets = source.groupOffsets;
    destination.groupCorners = source.groupCorners;
    destination.faceNormals = source.faceNormals;
    destination.groupNormals = source.groupNormals;
    destination.faceFlags = source.faceFlags;
    destination.extraChannels = source.extraChannels;
}

bool BuildTangentPrerequisite(ShaderMeshGeometryBuilderRuntime& runtime,
                              ShaderMeshPackingInput& input) {
    ShaderMeshTangentChannelsInput view{};
    CopyGeometryHeaders(view, input);
    try {
        const auto result = BuildShaderMeshTangentChannels(
            runtime.tangentChannels, view, 5, 50, 51);
        CopyGeometryHeaders(input, view);
        return result;
    } catch (...) {
        CopyGeometryHeaders(input, view);
        throw;
    }
}

bool SortFaces(ShaderMeshGeometryBuilderRuntime& runtime,
                ShaderMeshPackingInput& input) {
    ShaderMeshPermutationInput view{};
    view.vertices = input.vertices.storage;
    view.vertexAllocator = input.vertices.allocator;
    view.faces = input.faces;
    for (int channel = 0; channel < 10; ++channel)
        view.channelCorners[channel] = input.texCorners[channel];
    view.normalCorners = input.normalCorners;
    view.groupFaceWords = input.faceWords;
    view.groupWordOffsets = input.groupOffsets;
    view.otherCorners = input.groupCorners;
    view.property1b4 = std::uint32_t(input.faceNormals.storage.count);
    view.faceFlags = input.faceFlags;

    // Host-only view storage keeps the two semantic record types distinct.
    // The original permutation only mutates each extra channel's corners.
    std::vector<ShaderMeshPermutationChannel> channels(
        std::size_t(input.extraChannels.storage.count));
    for (std::int32_t index = 0; index < input.extraChannels.storage.count; ++index) {
        const auto& source = input.extraChannels[index];
        auto& destination = channels[std::size_t(index)];
        destination.corners = source.corners;
        destination.usage = source.usage;
        destination.index = source.index;
    }
    view.extraChannels.storage.capacity = input.extraChannels.storage.count;
    view.extraChannels.storage.count = input.extraChannels.storage.count;
    view.extraChannels.storage.data = reinterpret_cast<unsigned char*>(channels.data());
    view.extraChannels.allocator = input.extraChannels.allocator;

    const auto commit = [&] {
        input.faces = view.faces;
        for (int channel = 0; channel < 10; ++channel)
            input.texCorners[channel] = view.channelCorners[channel];
        input.normalCorners = view.normalCorners;
        input.faceWords = view.groupFaceWords;
        input.groupOffsets = view.groupWordOffsets;
        input.groupCorners = view.otherCorners;
        input.faceNormals.storage.count = static_cast<std::int32_t>(view.property1b4);
        input.faceFlags = view.faceFlags;
        for (std::int32_t index = 0; index < input.extraChannels.storage.count; ++index)
            input.extraChannels[index].corners = channels[std::size_t(index)].corners;
    };
    try {
        const auto result = SortShaderMeshFaces(runtime.permutation, runtime.faceOrder, view);
        commit();
        return result;
    } catch (...) {
        commit();
        throw;
    }
}

template<class T>
T& Record(ShaderValueTable<T>& table, std::int32_t index) {
    if (reinterpret_cast<std::uintptr_t>(table.storage.data) < 256 ||
        index < 0 || index >= table.storage.capacity)
        throw ShaderMeshGeometryBuilderBoundary();
    return table[index];
}

template<class T>
class ScratchTable {
public:
    explicit ScratchTable(lrc::foundation::ContainerAllocator* allocator) {
        table.allocator = allocator;
    }

    ~ScratchTable() {
        // A boundary captures the original fault prefix. Native EH ownership
        // is not established by this host adapter.
        if (!std::uncaught_exceptions() && table.storage.data)
            table.allocator->release(table.allocator->context, table.storage.data);
    }

    ShaderValueTable<T> table;
};

std::int32_t AppendEntry(ShaderMeshGeometryBuilderRuntime& runtime,
                         ShaderValueTable<ShaderMeshDataEntry>& entries) {
    const auto index = entries.storage.count;
    const auto requestedCount = index + 1;
    if (requestedCount <= entries.storage.capacity) {
        entries.storage.count = requestedCount;
        return index;
    }

    const auto requestedCapacity = std::max(entries.storage.capacity + 8,
                                             requestedCount);
    auto& allocator = *entries.allocator;
    const auto hasCapacity = runtime.allocationHasCapacity(
        runtime.managerContext, allocator, entries.storage.data,
        std::uint32_t(requestedCapacity) * 36);
    const auto bytes = allocator.getSize(allocator.context, entries.storage.data);
    if (hasCapacity) {
        entries.storage.capacity = static_cast<std::int32_t>(bytes / 36);
        // Actual 006483F2/006482FA zero-extend AL and retain that value as
        // data. Preserve this prefix only for undercounted-header fixtures.
        entries.storage.data = reinterpret_cast<unsigned char*>(std::uintptr_t(1));
        entries.storage.count = requestedCount;
        return index;
    }

    return lrc::foundation::InsertRecords(entries.storage, allocator, index,
                                          1, 36, nullptr, 8);
}

std::int32_t AppendPool(ShaderValueTable<GlobalVertexDataSrc*>& pool) {
    const auto index = pool.storage.count;
    const auto requestedCount = index + 1;
    if (requestedCount <= pool.storage.capacity) {
        pool.storage.count = requestedCount;
        return index;
    }

    const auto reservedCount = (requestedCount + 7) / 8 * 8;
    auto& allocator = *pool.allocator;
    auto* data = static_cast<unsigned char*>(allocator.reallocate(
        allocator.context, pool.storage.data, std::uint32_t(reservedCount) * 4));
    const auto bytes = allocator.getSize(allocator.context, data);
    if (data) {
        pool.storage.capacity = static_cast<std::int32_t>(bytes / 4);
        pool.storage.data = data;
        ++pool.storage.count;
        return index;
    }
    return lrc::foundation::InsertRecords(pool.storage, allocator, index,
                                          1, 4, nullptr, 8);
}

void AssignOwner(lrc::foundation::DObject*& slot,
                 lrc::foundation::DObject* object) {
    if (object)
        object->AddRef();
    // States 23/24 unwind through 008CF8EF/008CF90E -> 005A3534.
    // The state is entered after the first AddRef, not before it.
    struct TemporaryOwner {
        lrc::foundation::DObject* pointer;
        void Reset() {
            auto* released = pointer;
            pointer = nullptr;
            if (released)
                released->Release();
        }
        ~TemporaryOwner() noexcept(false) { Reset(); }
    } temporary{object};
    auto* old = slot;
    slot = object;
    if (object)
        object->AddRef();
    if (old)
        old->Release();
    // Clear the temporary owner before invoking Release, as 005A3534 does.
    temporary.Reset();
}

bool CompatiblePool(GlobalVertexDataSrc& data,
                    const ShaderValueTable<ShaderVertexChannel>& channels,
                    std::uint32_t newCorners, bool allowLargeIndices) {
    if (data.channels.storage.count != channels.storage.count)
        return false;
    if (channels.storage.count && std::memcmp(data.channels.storage.data,
        channels.storage.data, std::uint32_t(channels.storage.count) * 12))
        return false;

    const auto limit = allowLargeIndices ? 0x7fffffff : 0xfffe;
    const auto vertices = static_cast<std::int32_t>(
        std::uint32_t(data.vertexCount) + newCorners);
    const auto indices = static_cast<std::int32_t>(
        std::uint32_t(data.property40) * 3 + newCorners);
    return vertices <= limit && indices <= limit;
}

ShaderMeshDataEntry& CreateEntry(ShaderMeshGeometryBuilderRuntime& runtime,
                                ShaderMeshData& output, std::uint32_t flags) {
    auto& table = flags & 1 ? output.entries10 : output.entries00;
    const auto index = AppendEntry(runtime, table);
    auto& entry = Record(table, index);
    entry.material = nullptr;
    entry.property04 = 0;
    entry.vertexData = nullptr;
    entry.properties0c[0] = 0xffffffffu;
    entry.properties0c[1] = 0;
    entry.properties0c[2] = 0xffffffffu;
    entry.properties0c[3] = 0;
    entry.properties0c[4] = 0xffffffffu;
    entry.properties0c[5] = 0;
    if (flags & 1)
        entry.property04 |= 1;
    return entry;
}

void PackGroup(ShaderMeshGeometryBuilderRuntime& runtime, ShaderMeshData& output,
               ShaderMeshPackingInput& input, ShaderMeshChannelCollector& collector,
               ShaderValueTable<GlobalVertexDataSrc*>& pool,
               const ShaderMeshVertexFaceLinks& links, unsigned char* usedVertices,
               ShaderMaterial& material, std::uint32_t flags,
               std::int32_t firstFace, std::int32_t faceCount,
               ShaderMeshColorTransform* colorTransform, bool allowLargeIndices) {
    auto& entry = CreateEntry(runtime, output, flags);
    GlobalVertexDataSrc* selected = nullptr;
    const auto newCorners = std::uint32_t(faceCount) * 3;
    for (std::int32_t index = 0; index < pool.storage.count; ++index) {
        auto* candidate = Record(pool, index);
        if (!candidate)
            throw ShaderMeshGeometryBuilderBoundary();
        if (CompatiblePool(*candidate, collector.vertexChannels, newCorners,
                           allowLargeIndices)) {
            selected = candidate;
            break;
        }
    }

    if (!selected) {
        const auto index = AppendPool(pool);
        selected = ConstructOwnedShaderMeshVertexData(runtime.vertexMemory,
            runtime.vertexData, collector.vertexChannels);
        Record(pool, index) = selected;
    }
    AssignOwner(entry.vertexData, selected);
    auto* assigned = static_cast<GlobalVertexDataSrc*>(entry.vertexData);
    if (!assigned)
        throw ShaderMeshGeometryBuilderBoundary();
    entry.properties0c[1] = std::uint32_t(assigned->property44);
    assigned->property44 = static_cast<std::int32_t>(
        std::uint32_t(assigned->property44) + 1);
    AssignOwner(entry.material, &material);
    PackShaderMeshGeometry(runtime.packing, input, firstFace, faceCount, links,
        usedVertices, reinterpret_cast<const MaterialMeshChannel*>(
            collector.channels.storage.data), entry, colorTransform);
}

} // namespace geometry_builder_detail

void BuildShaderMeshGeometry(ShaderMeshGeometryBuilderRuntime& runtime,
    ShaderMeshData& output, ShaderMeshPackingInput& input,
    ShaderMaterial* const* materials, std::int32_t materialCount,
    const ShaderValueTable<MaterialVariantOverride>* overrides,
    ShaderMeshColorTransform* colorTransform, bool allowLargeIndices) {
    using namespace geometry_builder_detail;
    const auto diagnose = [&](std::int32_t line) {
        runtime.diagnostic(runtime.diagnosticContext, line);
    };

    bool hasTangent = false;
    bool hasBitangent = false;
    for (std::int32_t index = 0; index < input.extraChannels.storage.count; ++index) {
        const auto& channel = Record(input.extraChannels, index);
        hasTangent |= channel.usage == 5 && channel.index == 50;
        hasBitangent |= channel.usage == 5 && channel.index == 51;
    }
    if (!hasTangent || !hasBitangent) {
        bool needsTangent = false;
        for (std::uint32_t index = 0; index < std::uint32_t(materialCount); ++index) {
            ShaderMeshChannelCollector prerequisite(runtime.packing.temporaryArrays);
            if (!materials[index])
                throw ShaderMeshGeometryBuilderBoundary();
            std::uint32_t flags = 0;
            if (EnumerateMaterialMeshChannels(runtime.variants, runtime.names,
                *materials[index], prerequisite, nullptr, flags)) {
                for (std::int32_t channel = 0;
                     channel < prerequisite.channels.storage.count; ++channel) {
                    const auto& value = Record(prerequisite.channels, channel);
                    if (value.words[0] == 5 &&
                        (value.words[1] == 50 || value.words[1] == 51)) {
                        needsTangent = true;
                        break;
                    }
                }
            }
            if (needsTangent)
                break;
        }
        if (needsTangent && !BuildTangentPrerequisite(runtime, input))
            diagnose(0x1b3);
    }

    bool sorted = true;
    for (std::int32_t index = 0; index < input.faces.storage.count; ++index) {
        auto& face = Record(input.faces, index);
        if (std::int32_t(face.material) >= materialCount)
            face.material = static_cast<std::uint16_t>(materialCount - 1);
        if (index && Record(input.faces, index - 1).material > face.material)
            sorted = false;
    }
    if (!sorted && !SortFaces(runtime, input))
        diagnose(0x1c0);

    ShaderMeshChannelCollector collector(runtime.packing.temporaryArrays);
    // Declaration order gives the native normal cleanup order: pool, used,
    // offsets, faces, collector vertex channels, collector full channels.
    ScratchTable<std::int32_t> linkedFaces(
        runtime.memoryManagerOne(runtime.managerContext));
    ScratchTable<std::int32_t> linkedOffsets(
        runtime.memoryManagerOne(runtime.managerContext));
    ShaderMeshVertexFaceLinks links{linkedFaces.table, linkedOffsets.table};
    ShaderMeshInputTopology topology{};
    topology.vertices = input.vertices.storage;
    topology.vertexAllocator = input.vertices.allocator;
    topology.faces = input.faces;
    const auto updateLinks = [&] {
        linkedFaces.table = links.faces;
        linkedOffsets.table = links.offsets;
    };
    try {
        const auto linked = BuildShaderMeshVertexFaceLinks(topology, links, 0, -1);
        updateLinks();
        if (!linked)
            diagnose(0x1c6);
    } catch (...) {
        updateLinks();
        throw;
    }

    ScratchTable<unsigned char> used(runtime.packing.temporaryArrays);
    const auto vertexCount = input.vertices.storage.count;
    if (vertexCount > used.table.storage.capacity) {
        auto& allocator = *used.table.allocator;
        auto* data = static_cast<unsigned char*>(allocator.reallocate(
            allocator.context, used.table.storage.data, std::uint32_t(vertexCount)));
        const auto bytes = allocator.getSize(allocator.context, data);
        if (data) {
            used.table.storage.data = data;
            used.table.storage.capacity = static_cast<std::int32_t>(bytes);
            used.table.storage.count = vertexCount;
        }
    } else {
        used.table.storage.count = vertexCount;
    }
    ScratchTable<GlobalVertexDataSrc*> pool(runtime.packing.temporaryArrays);

    std::int32_t firstFace = 0;
    while (firstFace < input.faces.storage.count) {
        const auto materialIndex = Record(input.faces, firstFace).material;
        auto endFace = firstFace + 1;
        while (endFace < input.faces.storage.count &&
               Record(input.faces, endFace).material == materialIndex) {
            if (!allowLargeIndices &&
                std::uint32_t(endFace - firstFace + 1) * 3 >= 0xfffe)
                break;
            ++endFace;
        }
        if (materialIndex >= materialCount)
            throw ShaderMeshGeometryBuilderBoundary();
        auto* material = materials[materialIndex];
        if (material) {
            collector.ResetCounts();
            std::uint32_t flags = 0;
            if (EnumerateMaterialMeshChannels(runtime.variants, runtime.names,
                *material, collector, overrides, flags)) {
                PackGroup(runtime, output, input, collector, pool.table, links,
                    used.table.storage.data, *material, flags, firstFace,
                    endFace - firstFace, colorTransform, allowLargeIndices);
            }
        }
        firstFace = endFace;
    }
}

} // namespace dagor_native::shaders
