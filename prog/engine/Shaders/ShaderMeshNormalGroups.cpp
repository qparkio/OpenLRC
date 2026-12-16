#include "ShaderMeshNormalGroups.h"
namespace dagor_native::shaders {
namespace {
template<class T> void ClearStorage(ShaderValueTable<T>& table) {
    if (table.storage.data) {
        table.allocator->release(table.allocator->context, table.storage.data);
    }
    table.storage = {};
}
std::int32_t ReserveWords(ShaderValueTable<std::int32_t>& table,
    std::int32_t count, const std::int32_t* source) {
    auto& storage = table.storage;
    const auto position = storage.count;
    const auto needed = position + count;
    if (needed > storage.capacity) {
        auto& allocator = *table.allocator;
        const auto capacity = ((needed + 999) / 1000) * 1000;
        auto* next = static_cast<unsigned char*>(allocator.reallocate(
            allocator.context, storage.data, std::uint32_t(capacity) * 4));
        const auto bytes = allocator.getSize(allocator.context, next);
        if (!next) {
            return lrc::foundation::InsertRecords(storage, allocator,
                position, count, 4, source, 1000);
        }
        storage.data = next;
        storage.capacity = static_cast<std::int32_t>(bytes / 4);
    }
    storage.count = needed;
    if (source) {
        for (std::int32_t i = 0; i < count; ++i) table[position + i] = source[i];
    }
    return position;
}
std::int32_t CornerForVertex(const ShaderMeshInputFace& face, std::int32_t vertex) {
    if (face.vertices[0] == std::uint32_t(vertex)) return 0;
    if (face.vertices[1] == std::uint32_t(vertex)) return 1;
    return 2;
}
}
bool BuildShaderMeshNormalGroups(ShaderMeshNormalGroupsInput& input,
    lrc::foundation::ContainerAllocator*& temporaryArrays) {
    const auto faceCount = input.faces.storage.count;
    if (input.corners.storage.count == faceCount) return true;
    ClearStorage(input.faceWords);
    ClearStorage(input.groupOffsets);
    ClearStorage(input.groupNormals);
    auto& corners = input.corners.storage;
    if (faceCount > corners.capacity) {
        auto& allocator = *input.corners.allocator;
        auto* next = static_cast<unsigned char*>(allocator.reallocate(
            allocator.context, corners.data, std::uint32_t(faceCount) * 12));
        const auto bytes = allocator.getSize(allocator.context, next);
        if (!next) return false;
        corners.data = next;
        corners.capacity = static_cast<std::int32_t>(bytes / 12);
    }
    corners.count = faceCount;
    ShaderMeshNestedFaceLinks links{};
    links.allocator = temporaryArrays;
    struct Cleanup {
        ShaderMeshNestedFaceLinks& links;
        ~Cleanup() { DestroyShaderMeshNestedFaceLinks(links); }
    } cleanup{links};
    ShaderMeshInputTopology topology{};
    topology.vertices = input.vertices;
    topology.faces = input.faces;
    BuildShaderMeshNestedFaceLinks(topology, links, temporaryArrays, 0, -1);
    // The original ignores the helper result. A failed outer allocation leaves
    // no vertex records and its next access is unsafe; preserve that boundary.
    for (std::int32_t i = 0; i < faceCount; ++i) input.corners[i] = {{-1, -1, -1}};
    if (links.storage.count < input.vertices.count) {
        throw ShaderMeshNormalGroupsStorageBoundary();
    }
    for (std::int32_t vertex = 0; vertex < input.vertices.count; ++vertex) {
        const auto& incident = links[vertex];
        for (std::int32_t i = 0; i < incident.storage.count; ++i) {
            const auto faceIndex = incident[i];
            const auto& face = input.faces[faceIndex];
            const auto corner = CornerForVertex(face, vertex);
            if (input.corners[faceIndex].words[corner] != -1) continue;
            const auto mask = face.unattributed0c;
            if (!mask) {
                const std::int32_t words[2] = {1, faceIndex};
                const auto offset = ReserveWords(input.faceWords, 2, nullptr);
                if (offset < 0) return false;
                input.faceWords[offset] = words[0];
                input.faceWords[offset + 1] = words[1];
                const auto group = ReserveWords(input.groupOffsets, 1, &offset);
                if (group < 0) return false;
                input.corners[faceIndex].words[corner] = group;
                continue;
            }
            const auto offset = ReserveWords(input.faceWords, 1, nullptr);
            if (offset < 0) return false;
            const auto group = ReserveWords(input.groupOffsets, 1, &offset);
            if (group < 0) return false;
            std::int32_t members = 0;
            for (auto j = i; j < incident.storage.count; ++j) {
                const auto other = incident[j];
                if (!(input.faces[other].unattributed0c & mask)) continue;
                const auto otherCorner = CornerForVertex(input.faces[other], vertex);
                input.corners[other].words[otherCorner] = group;
                if (ReserveWords(input.faceWords, 1, &other) < 0) return false;
                ++members;
            }
            input.faceWords[offset] = members;
        }
    }
    return true;
}
}
