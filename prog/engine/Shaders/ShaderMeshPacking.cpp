#include "ShaderMeshPacking.h"
#include <algorithm>
#include <cstring>
#include <new>

namespace dagor_native::shaders {
namespace {
using lrc::foundation::RawStorage;
using lrc::foundation::ContainerAllocator;

std::int32_t Add(std::int32_t a, std::int32_t b)
{
    return static_cast<std::int32_t>(std::uint32_t(a) + std::uint32_t(b));
}

struct TemporaryTable {
    RawStorage storage;
    ContainerAllocator* allocator;
    ~TemporaryTable()
    {
        if (storage.data)
            allocator->release(allocator->context, storage.data);
    }
};

bool Resize(RawStorage& storage, ContainerAllocator& allocator,
    std::int32_t count, std::uint32_t stride)
{
    if (count <= storage.capacity) {
        storage.count = count;
        return true;
    }
    auto* replacement = static_cast<unsigned char*>(allocator.reallocate(
        allocator.context, storage.data, std::uint32_t(count) * stride));
    const auto bytes = allocator.getSize(allocator.context, replacement);
    if (!replacement)
        return false;
    storage = {static_cast<std::int32_t>(bytes / stride), count, replacement};
    return true;
}

std::int32_t Append(RawStorage& storage, ContainerAllocator& allocator,
    std::int32_t count, std::uint32_t stride, const void* source)
{
    const auto start = storage.count;
    if (count <= 0)
        return start;
    if (start < 0 || !stride || std::uint64_t(start) + count + 7 > INT32_MAX / stride)
        throw std::bad_alloc();
    const auto needed = start + count;
    if (needed <= storage.capacity) {
        if (source)
            std::memcpy(storage.data + std::uint32_t(start) * stride,
                source, std::uint32_t(count) * stride);
        storage.count = needed;
        return start;
    }
    const auto capacity = static_cast<std::int32_t>(std::uint32_t(Add(needed, 7) / 8) * 8);
    auto* replacement = static_cast<unsigned char*>(allocator.reallocate(
        allocator.context, storage.data, std::uint32_t(capacity) * stride));
    const auto bytes = allocator.getSize(allocator.context, replacement);
    if (!replacement)
    {
        const auto inserted = lrc::foundation::InsertRecords(storage, allocator, start, count, stride, source, 8);
        if (inserted < 0) throw std::bad_alloc();
        return inserted;
    }
    storage = {static_cast<std::int32_t>(bytes / stride), needed, replacement};
    if (source)
        std::memcpy(replacement + std::uint32_t(start) * stride,
            source, std::uint32_t(count) * stride);
    return start;
}

unsigned char* Span(const RawStorage& storage, std::int32_t index,
    std::uint32_t stride, std::uint32_t bytes)
{
    if (index < 0 || !storage.data ||
        std::uint64_t(std::uint32_t(index)) * stride + bytes >
            std::uint64_t(std::uint32_t(storage.capacity)) * stride)
        throw ShaderMeshPackingStorageBoundary();
    return storage.data + std::uint32_t(index) * stride;
}

template<class T> const T& Element(const ShaderValueTable<T>& table, std::int32_t index)
{
    return *reinterpret_cast<const T*>(Span(table.storage, index, sizeof(T), sizeof(T)));
}

std::int32_t Extra(const ShaderMeshPackingInput& input, const MaterialMeshChannel& channel)
{
    for (int i = 0; i < input.extraChannels.storage.count; ++i) {
        const auto& extra = input.extraChannels[i];
        if (extra.usage == channel.words[0] && extra.index == channel.words[1]) return i;
    }
    return -1;
}

void Diagnostic(ShaderMeshPackingRuntime& runtime, std::int32_t line,
    const MaterialMeshChannel& channel)
{
    if (runtime.diagnostic)
        runtime.diagnostic(runtime.diagnosticContext, line, channel);
}

std::int32_t SourceId(ShaderMeshPackingRuntime& runtime,
    const ShaderMeshPackingInput& input, const MaterialMeshChannel& channel,
    std::int32_t vertex, std::int32_t face, unsigned corner)
{
    const auto extra = Extra(input, channel);
    if (extra >= 0) {
        const auto& source = Element(input.extraChannels, extra);
        return source.corners.storage.count ? Element(source.corners, face).words[corner] : -1;
    }
    switch (channel.words[0]) {
    case 0:
        if (channel.words[1])
            Diagnostic(runtime, 0x246, channel);
        return vertex;
    case 1:
        if (channel.words[1])
            Diagnostic(runtime, 0x24a, channel);
        if (!input.groupCorners.storage.count)
            Diagnostic(runtime, 0x24b, channel);
        return Element(input.groupCorners, face).words[corner];
    case 2:
        if (channel.words[1])
            Diagnostic(runtime, 0x250, channel);
        return input.normalCorners.storage.count ? Element(input.normalCorners, face).words[corner] : -1;
    case 3:
        if (channel.words[1] < 0 || channel.words[1] >= 10)
            Diagnostic(runtime, 0x256, channel);
        if (channel.words[1] < 0 || channel.words[1] >= 10)
            throw ShaderMeshPackingStorageBoundary();
        return input.texCorners[channel.words[1]].storage.count
            ? Element(input.texCorners[channel.words[1]], face).words[corner] : -1;
    default:
        Diagnostic(runtime, 0x25b, channel);
        return -1;
    }
}

std::array<float, 4> SourceValue(ShaderMeshPackingRuntime& runtime,
    const ShaderMeshPackingInput& input, const MaterialMeshChannel& channel,
    std::int32_t id, ShaderMeshColorTransform* transform)
{
    std::array<float, 4> value = {0, 0, 0, 1};
    if (id < 0)
        return value;
    const auto extra = Extra(input, channel);
    if (extra >= 0) {
        const auto& source = Element(input.extraChannels, extra);
        const auto* bytes = Span(source.values.storage,
            static_cast<std::int32_t>(std::uint32_t(id) * source.stride), 1, source.stride);
        if (source.type >= 1 && source.type <= 4) {
            std::memcpy(value.data(), bytes, source.type * 4);
        } else if (source.type == 5) {
            for (unsigned component = 0; component != 4; ++component) {
                const unsigned order[] = {2, 1, 0, 3};
                value[component] = float(bytes[order[component]]) / 255.0f;
            }
        } else {
            // The original retains unspecified stack words for unknown types.
            // Their arbitrary continuation has no typed reconstruction claim.
            throw ShaderMeshPackingStorageBoundary();
        }
        return value;
    }
    switch (channel.words[0]) {
    case 0: {
        const auto& point = Element(input.vertices, id);
        return {point.x, point.y, point.z, 1};
    }
    case 1: {
        const auto& normal = Element(input.groupNormals, id);
        return {normal.x, normal.y, normal.z, 0};
    }
    case 2:
        if (!transform)
            throw ShaderMeshPackingStorageBoundary();
        return transform->Transform(Element(input.colors, id));
    case 3: {
        if (channel.words[1] < 0 || channel.words[1] >= 10)
            throw ShaderMeshPackingStorageBoundary();
        const auto& uv = Element(input.texCoords[channel.words[1]], id);
        return {uv.u, uv.v, 0, 1};
    }
    default:
        Diagnostic(runtime, 0x2f9, channel);
        throw ShaderMeshPackingStorageBoundary();
    }
}
}

void PackShaderMeshGeometry(ShaderMeshPackingRuntime& runtime, ShaderMeshPackingInput& input,
    std::int32_t firstFace, std::int32_t faceCount,
    const ShaderMeshVertexFaceLinks& links, unsigned char* usedVertices,
    const MaterialMeshChannel* channels, ShaderMeshDataEntry& entry,
    ShaderMeshColorTransform* transform)
{
    auto& source = *static_cast<GlobalVertexDataSrc*>(entry.vertexData);
    const auto range = PackShaderMeshStreams(runtime, input, firstFace, faceCount, links, usedVertices,
                                              channels, VertexStreams(source), transform);
    entry.properties0c[2] = range.firstVertex;
    entry.properties0c[3] = range.vertexCount;
    entry.properties0c[4] = range.firstIndex;
    entry.properties0c[5] = range.faceCount;
}

ShaderMeshDrawRange PackShaderMeshStreams(ShaderMeshPackingRuntime& runtime, const ShaderMeshPackingInput& input,
    std::int32_t firstFace, std::int32_t faceCount, const ShaderMeshVertexFaceLinks& links,
    unsigned char* usedVertices, const MaterialMeshChannel* channels, ShaderVertexStreams output,
    ShaderMeshColorTransform* transform)
{
    const auto vertices = input.vertices.storage.count;
    if (vertices > 0 && !usedVertices)
        throw ShaderMeshPackingStorageBoundary();
    if (vertices > 0)
        std::memset(usedVertices, 0, vertices);
    const auto endFace = Add(firstFace, faceCount);
    for (auto face = firstFace; face < endFace; ++face) {
        const auto& indices = Element(input.faces, face);
        for (auto vertex : indices.vertices) {
            if (vertex >= std::uint32_t(vertices))
                throw ShaderMeshPackingStorageBoundary();
            usedVertices[vertex] = 1;
        }
    }

    TemporaryTable accumulated{{}, runtime.temporaryArrays};
    TemporaryTable tuple{{}, runtime.temporaryArrays};
    const auto channelCount = output.channels.storage.count;
    const auto indexCount = static_cast<std::int32_t>(std::uint32_t(faceCount) * 3);
    if (channelCount < 0 || indexCount < 0 || std::uint64_t(indexCount) * channelCount > INT32_MAX / 4)
        throw std::bad_alloc();
    const auto reserve = indexCount * channelCount;
    if (reserve > 0) {
        Resize(accumulated.storage, *accumulated.allocator, reserve, 4);
        accumulated.storage.count = 0;
    }
    if (!Resize(tuple.storage, *tuple.allocator, channelCount, 4)) throw std::bad_alloc();
    const auto firstVertex = output.vertexCount;
    output.faceCount = Add(output.faceCount, faceCount);

    std::int32_t bound = 0;
    for (auto vertex = vertices - 1; vertex >= 0; --vertex) {
        if (!usedVertices[vertex])
            continue;
        const auto begin = Element(links.offsets, vertex);
        const auto end = vertex + 1 < links.offsets.storage.count
            ? Element(links.offsets, vertex + 1) : links.faces.storage.count;
        bound = Add(bound, end - begin);
    }
    const bool wide = Add(std::min(bound, indexCount), output.vertexCount) >= 0xffff;
    if (wide && output.indices16.storage.count) {
        if (!Resize(output.indices32.storage, *output.indices32.allocator,
            output.indices16.storage.count, 4)) throw std::bad_alloc();
        for (auto i = output.indices32.storage.count - 1; i >= 0; --i) {
            const auto value = Element(output.indices16, i);
            std::memcpy(Span(output.indices32.storage, i, 4, 4), &value, 2);
            std::memset(Span(output.indices32.storage, i, 4, 4) + 2, 0, 2);
        }
        if (output.indices16.storage.data)
            output.indices16.allocator->release(output.indices16.allocator->context, output.indices16.storage.data);
        output.indices16.storage = {};
    }
    auto& indices = wide ? output.indices32.storage : output.indices16.storage;
    auto& indexAllocator = wide ? *output.indices32.allocator : *output.indices16.allocator;
    const auto indexStride = wide ? 4u : 2u;
    const auto start = Append(indices, indexAllocator, indexCount, indexStride, nullptr);
    for (auto i = start; i < indices.count; ++i) {
        const std::uint32_t marker = 0x200;
        std::memcpy(Span(indices, i, indexStride, indexStride), &marker, indexStride);
    }

    std::int32_t unique = 0;
    for (std::int32_t vertex = 0; vertex < vertices; ++vertex) {
        if (!usedVertices[vertex])
            continue;
        const auto tupleStart = accumulated.storage.count;
        const auto uniqueStart = unique;
        const auto begin = Element(links.offsets, vertex);
        const auto end = vertex + 1 < links.offsets.storage.count
            ? Element(links.offsets, vertex + 1) : links.faces.storage.count;
        for (auto link = begin; link < end; ++link) {
            const auto face = Element(links.faces, link);
            if (face < firstFace || face >= endFace)
                continue;
            const auto& sourceFace = Element(input.faces, face);
            unsigned corner = 0;
            while (corner < 2 && sourceFace.vertices[corner] != std::uint32_t(vertex))
                ++corner;
            for (std::int32_t channel = 0; channel < tuple.storage.count; ++channel) {
                const auto id = SourceId(runtime, input, channels[channel], vertex, face, corner);
                std::memcpy(Span(tuple.storage, channel, 4, 4), &id, 4);
            }
            auto candidate = tupleStart;
            auto outputVertex = uniqueStart;
            const auto bytes = std::uint32_t(tuple.storage.count) * 4;
            for (; candidate < accumulated.storage.count; candidate = Add(candidate, tuple.storage.count)) {
                if (!std::memcmp(Span(accumulated.storage, candidate, 4, bytes),
                    Span(tuple.storage, 0, 4, bytes), bytes))
                    break;
                ++outputVertex;
            }
            if (candidate >= accumulated.storage.count) {
                Append(accumulated.storage, *accumulated.allocator,
                    tuple.storage.count, 4, tuple.storage.data);
                outputVertex = unique++;
            }
            const auto index = Add(start, Add(static_cast<std::int32_t>(std::uint32_t(face - firstFace) * 3), corner));
            const auto global = std::uint32_t(outputVertex) + std::uint32_t(firstVertex);
            std::memcpy(Span(indices, index, indexStride, indexStride), &global, indexStride);
        }
    }
    output.vertexCount = Add(output.vertexCount, unique);
    if (output.stride < 0 || std::uint64_t(unique) * output.stride > INT32_MAX) throw std::bad_alloc();
    const auto payload = unique * output.stride;
    auto destination = Append(output.vertices.storage, *output.vertices.allocator, payload, 1, nullptr);
    std::int32_t idOffset = 0;
    while (idOffset < accumulated.storage.count) {
        for (std::int32_t channel = 0; channel < tuple.storage.count; ++channel, ++idOffset) {
            std::int32_t id;
            std::memcpy(&id, Span(accumulated.storage, idOffset, 4, 4), 4);
            auto value = SourceValue(runtime, input, channels[channel], id, transform);
            unsigned char packed[16];
            const auto bytes = PackShaderMeshValue(runtime.valueState, value,
                channels[channel].words[2], channels[channel].words[5], packed);
            if (!bytes)
                Diagnostic(runtime, 0x33f, channels[channel]);
            if (bytes)
                std::memcpy(Span(output.vertices.storage, destination, 1, bytes), packed, bytes);
            destination = Add(destination, bytes);
        }
    }
    return {firstVertex, unique, start, faceCount};
}
}
