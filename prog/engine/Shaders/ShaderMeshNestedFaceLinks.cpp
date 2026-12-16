#include "ShaderMeshNestedFaceLinks.h"
namespace dagor_native::shaders {
namespace {
void ReleaseInner(ShaderValueTable<std::int32_t>& table) {
    if (table.storage.data) {
        table.allocator->release(table.allocator->context, table.storage.data);
    }
}
bool AppendFace(ShaderValueTable<std::int32_t>& table, std::int32_t face) {
    auto& storage = table.storage;
    if (storage.count + 1 > storage.capacity) {
        auto& allocator = *table.allocator;
        const auto capacity = ((storage.count + 8) / 8) * 8;
        auto* next = static_cast<unsigned char*>(allocator.reallocate(
            allocator.context, storage.data, std::uint32_t(capacity) * 4));
        const auto bytes = allocator.getSize(allocator.context, next);
        if (!next) {
            return lrc::foundation::InsertRecords(storage, allocator,
                storage.count, 1, 4, &face, 8) >= 0;
        }
        storage.data = next;
        storage.capacity = static_cast<std::int32_t>(bytes / 4);
    }
    table[storage.count++] = face;
    return true;
}
}
bool BuildShaderMeshNestedFaceLinks(
    const ShaderMeshInputTopology& input,
    ShaderMeshNestedFaceLinks& output,
    lrc::foundation::ContainerAllocator*& temporaryArrays,
    std::int32_t firstFace,
    std::int32_t faceCount) {
    auto& storage = output.storage;
    const auto vertices = input.vertices.count;
    if (vertices > storage.capacity) {
        auto& allocator = *output.allocator;
        auto* next = static_cast<unsigned char*>(allocator.reallocate(
            allocator.context, storage.data, std::uint32_t(vertices) * 16));
        const auto bytes = allocator.getSize(allocator.context, next);
        if (!next) return false;
        storage.capacity = static_cast<std::int32_t>(bytes / 16);
        storage.data = next;
    }
    if (vertices > storage.count) {
        for (auto i = storage.count; i < vertices; ++i) {
            output[i] = {};
            output[i].allocator = temporaryArrays;
        }
    } else {
        for (auto i = vertices; i < storage.count; ++i) ReleaseInner(output[i]);
    }
    storage.count = vertices;
    for (std::int32_t i = 0; i < vertices; ++i) output[i].storage.count = 0;
    // The negative-count branch sets the absolute endpoint to N-first.
    const auto end = faceCount < 0
        ? input.faces.storage.count - firstFace : firstFace + faceCount;
    for (auto i = firstFace; i < end; ++i) {
        const auto& face = input.faces[i];
        for (const auto vertex : face.vertices) {
            if (!AppendFace(output[vertex], i)) return false;
        }
    }
    return true;
}
void DestroyShaderMeshNestedFaceLinks(ShaderMeshNestedFaceLinks& output) {
    for (std::int32_t i = 0; i < output.storage.count; ++i) ReleaseInner(output[i]);
    if (output.storage.data) {
        output.allocator->release(output.allocator->context, output.storage.data);
    }
}
}
