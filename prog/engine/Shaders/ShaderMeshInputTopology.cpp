#include "ShaderMeshInputTopology.h"
#include <cstring>
namespace dagor_native::shaders {
namespace {
bool Resize(ShaderValueTable<std::int32_t>& table, std::int32_t count) {
    if (count <= table.storage.capacity) {
        table.storage.count = count;
        return true;
    }
    auto& allocator = *table.allocator;
    auto* data = static_cast<unsigned char*>(
        allocator.reallocate(allocator.context, table.storage.data, static_cast<std::uint32_t>(count) * 4));
    const auto bytes = allocator.getSize(allocator.context, data);
    if (!data) return false;
    table.storage.count = count;
    table.storage.capacity = static_cast<std::int32_t>(bytes / 4);
    table.storage.data = data;
    return true;
}
} // namespace
std::int32_t FindShaderMeshInputChannel(const ShaderMeshInputTopology& input, std::int32_t usage,
                                        std::int32_t index) {
    for (std::int32_t i = 0; i < input.extraChannels.storage.count; ++i)
        if (input.extraChannels[i].usage == usage && input.extraChannels[i].index == index) return i;
    return -1;
}
bool BuildShaderMeshVertexFaceLinks(const ShaderMeshInputTopology& input, ShaderMeshVertexFaceLinks& links,
                                    std::int32_t firstFace, std::int32_t faceCount) {
    if (input.vertices.count < 0 || firstFace < 0 || firstFace > input.faces.storage.count ||
        faceCount > input.faces.storage.count - firstFace)
        return false;
    // Negative count uses the original unusual endpoint: faceCount-firstFace,
    // rather than the end of the face array. Do not silently repair it.
    const auto end = faceCount < 0 ? input.faces.storage.count - firstFace
                                   : static_cast<std::int32_t>(static_cast<std::uint32_t>(firstFace) +
                                                               static_cast<std::uint32_t>(faceCount));
    faceCount = end - firstFace;
    links.faces.storage.count = 0;
    links.offsets.storage.count = 0;
    if (faceCount < 0 || faceCount > INT32_MAX / 12 || input.vertices.count > INT32_MAX / 8) return false;
    if (!Resize(links.faces, static_cast<std::int32_t>(static_cast<std::uint32_t>(faceCount) * 3)))
        return false;
    const auto vertexCount = input.vertices.count;
    if (!Resize(links.offsets, static_cast<std::int32_t>(static_cast<std::uint32_t>(vertexCount) * 2)))
        return false;
    if (vertexCount) std::memset(links.offsets.storage.data, 0, static_cast<std::uint32_t>(vertexCount) * 8);
    for (auto i = firstFace; i < end; ++i) {
        for (auto vertex : input.faces[i].vertices) {
            if (vertex >= static_cast<std::uint32_t>(vertexCount)) return false;
            ++links.offsets[vertex];
        }
    }
    std::int32_t total = 0;
    for (std::int32_t vertex = 0; vertex < input.vertices.count; ++vertex) {
        const auto count = links.offsets[vertex];
        links.offsets[vertex] = total;
        total =
            static_cast<std::int32_t>(static_cast<std::uint32_t>(total) + static_cast<std::uint32_t>(count));
    }
    for (auto i = firstFace; i < end; ++i)
        for (int corner = 0; corner < 3; ++corner) {
            const auto vertex = input.faces[i].vertices[corner];
            const auto offset = links.offsets[vertex] + links.offsets[vertex + input.vertices.count];
            links.faces[offset] = i;
            ++links.offsets[vertex + input.vertices.count];
        }
    // Native shrinking changes logical count while retaining the doubled
    // capacity and the now-hidden occurrence counters in the second half.
    Resize(links.offsets, input.vertices.count);
    return true;
}
} // namespace dagor_native::shaders
