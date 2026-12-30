#include "ShaderMeshTangentChannels.h"
#include "ShaderMeshTangentArithmetic.h"
namespace dagor_native::shaders {
namespace {
using tangent_detail::Vector;

template<class Real>
ShaderMeshPoint3 normalizePoint(ShaderMeshPoint3 p) {
    return Vector<Real>{p.x, p.y, p.z}.normalized().store();
}

template <class T> bool Resize(ShaderValueTable<T>& table, std::int32_t count) {
    auto& storage = table.storage;
    if (count <= storage.capacity) {
        storage.count = count;
        return true;
    }
    auto& allocator = *table.allocator;
    auto* next = static_cast<unsigned char*>(
        allocator.reallocate(allocator.context, storage.data, std::uint32_t(count) * sizeof(T)));
    const auto bytes = allocator.getSize(allocator.context, next);
    if (!next) return false;
    storage.count = count;
    storage.capacity = static_cast<std::int32_t>(bytes / sizeof(T));
    storage.data = next;
    return true;
}
std::int32_t Find(const ShaderMeshTangentChannelsInput& input, std::int32_t usage, std::int32_t index) {
    for (std::int32_t i = 0; i < input.extraChannels.storage.count; ++i) {
        const auto& channel = input.extraChannels[i];
        if (channel.usage == usage && channel.index == index) return i;
    }
    return -1;
}
std::int32_t Create(ShaderMeshExtraChannelRuntime& runtime, ShaderMeshTangentChannelsInput& input,
                    std::int32_t usage, std::int32_t index) {
    ShaderMeshExtraChannelInput view{};
    view.faces = input.faces;
    view.extraChannels = input.extraChannels;
    struct Commit {
        ShaderMeshTangentChannelsInput& input;
        ShaderMeshExtraChannelInput& view;
        ~Commit() { input.extraChannels = view.extraChannels; }
    } commit{input, view};
    return CreateShaderMeshExtraChannel(runtime, view, 3, usage, index);
}
void PrepareGroups(ShaderMeshTangentChannelsInput& input, lrc::foundation::ContainerAllocator*& temporary) {
    ShaderMeshNormalGroupsInput view{};
    view.vertices = input.vertices.storage;
    view.vertexAllocator = input.vertices.allocator;
    view.faces = input.faces;
    view.faceWords = input.faceWords;
    view.groupOffsets = input.groupOffsets;
    view.corners = input.groupCorners;
    view.faceNormals = input.faceNormals;
    view.groupNormals = input.groupNormals;
    struct Commit {
        ShaderMeshTangentChannelsInput& input;
        ShaderMeshNormalGroupsInput& view;
        ~Commit() {
            input.faceWords = view.faceWords;
            input.groupOffsets = view.groupOffsets;
            input.groupCorners = view.corners;
            input.faceNormals = view.faceNormals;
            input.groupNormals = view.groupNormals;
        }
    } commit{input, view};
    BuildShaderMeshNormalGroups(view, temporary);
}
bool PrepareFaceNormals(ShaderMeshTangentChannelsInput& input) {
    ShaderMeshFaceNormalsInput view{};
    view.vertices = input.vertices;
    view.faces = input.faces;
    view.faceNormals = input.faceNormals;
    const auto result = BuildShaderMeshFaceNormals(view);
    input.faceNormals = view.faceNormals;
    return result;
}
ShaderMeshPoint3& Payload(ShaderMeshExtraChannel& channel, std::int32_t group) {
    if (group < 0 || !channel.values.storage.data || channel.values.storage.capacity < (group + 1) * 12) {
        throw ShaderMeshTangentChannelsStorageBoundary();
    }
    return reinterpret_cast<ShaderMeshPoint3*>(channel.values.storage.data)[group];
}
template<class Real>
bool groupNormals(ShaderMeshTangentChannelsInput& input) {
    for (std::int32_t i = 0; i < input.groupNormals.storage.count; ++i) {
        const auto offset = input.groupOffsets[i];
        if (offset < 0 || offset >= input.faceWords.storage.count) return false;
        const auto count = input.faceWords[offset];
        if (count < 0 || count > input.faceWords.storage.count - offset - 1) return false;
        Vector<Real> sum{0, 0, 0};
        for (std::int32_t j = 0; j < count; ++j) {
            const auto face = input.faceWords[offset + j + 1];
            if (face < 0 || face >= input.faceNormals.storage.count) return false;
            const auto& value = input.faceNormals[face];
            sum.x = sum.x + value.x;
            sum.y = sum.y + value.y;
            sum.z = sum.z + value.z;
        }
        input.groupNormals[i] = sum.normalized().store();
    }
    return true;
}

void Accumulate(ShaderMeshPoint3& target, const ShaderMeshPoint3& value) {
    target.x = value.x + target.x;
    target.y = value.y + target.y;
    target.z = value.z + target.z;
}
} // namespace
bool BuildShaderMeshTangentChannels(ShaderMeshExtraChannelRuntime& runtime,
                                    ShaderMeshTangentChannelsInput& input, std::int32_t usage,
                                    std::int32_t tangentIndex, std::int32_t bitangentIndex) {
    const auto faces = input.faces.storage.count;
    if (input.texCorners[0].storage.count != faces) return false;
    if (Find(input, usage, tangentIndex) >= 0 || Find(input, usage, bitangentIndex) >= 0) return false;
    const auto tangentChannel = Create(runtime, input, usage, tangentIndex);
    if (tangentChannel < 0) return false;
    const auto bitangentChannel = Create(runtime, input, usage, bitangentIndex);
    if (bitangentChannel < 0) return false;
    return FillShaderMeshTangents(input, input.extraChannels[tangentChannel],
                                  input.extraChannels[bitangentChannel], runtime.temporaryArrays);
}

bool BuildShaderMeshGroupNormals(ShaderMeshTangentChannelsInput& input) {
    if (!PrepareFaceNormals(input) || !Resize(input.groupNormals, input.groupOffsets.storage.count))
        return false;
    return tangent_detail::extendedPrecision() ? groupNormals<tangent_detail::Extended>(input)
                                                : groupNormals<double>(input);
}

bool FillShaderMeshTangents(ShaderMeshTangentChannelsInput& input, ShaderMeshExtraChannel& tangent,
                            ShaderMeshExtraChannel& bitangent,
                            lrc::foundation::ContainerAllocator*& temporary) {
    const auto faces = input.faces.storage.count;
    if (input.groupCorners.storage.count != faces) PrepareGroups(input, temporary);
    if ((!input.groupNormals.storage.count || input.faceNormals.storage.count != faces) &&
        !BuildShaderMeshGroupNormals(input))
        return false;
    const auto groups = input.groupNormals.storage.count;
    if (!ResizeShaderMeshExtraChannelValues(tangent, groups, tangent.type) ||
        !Resize(tangent.corners, faces) ||
        !ResizeShaderMeshExtraChannelValues(bitangent, groups, bitangent.type) ||
        !Resize(bitangent.corners, faces))
        return false;
    for (std::int32_t i = 0; i < groups; ++i) {
        Payload(tangent, i) = {0, 0, 0};
        Payload(bitangent, i) = {0, 0, 0};
    }
    for (std::int32_t i = 0; i < faces; ++i) {
        if (input.faceNormals.storage.count <= i) throw ShaderMeshTangentChannelsStorageBoundary();
        const auto& face = input.faces[i];
        const auto& uvCorners = input.texCorners[0][i];
        const auto& faceNormal = input.faceNormals[i];
        const ShaderMeshPoint3 normal{-faceNormal.x, -faceNormal.y, -faceNormal.z};
        ShaderMeshPoint3 t, b;
        ComputeShaderMeshTangentBasis(
            normal, input.vertices[face.vertices[0]], input.vertices[face.vertices[1]],
            input.vertices[face.vertices[2]], input.texCoords[0][uvCorners.words[0]],
            input.texCoords[0][uvCorners.words[1]], input.texCoords[0][uvCorners.words[2]], t, b);
        if (input.groupCorners.storage.capacity <= i || tangent.corners.storage.capacity <= i)
            throw ShaderMeshTangentChannelsStorageBoundary();
        tangent.corners[i] = input.groupCorners[i];
        if (bitangent.corners.storage.capacity <= i) throw ShaderMeshTangentChannelsStorageBoundary();
        bitangent.corners[i] = input.groupCorners[i];
        for (const auto group : tangent.corners[i].words) {
            if (group < 0 || group >= groups) throw ShaderMeshTangentChannelsStorageBoundary();
            Accumulate(Payload(tangent, group), t);
        }
        for (const auto group : bitangent.corners[i].words) {
            if (group < 0 || group >= groups) throw ShaderMeshTangentChannelsStorageBoundary();
            Accumulate(Payload(bitangent, group), b);
        }
    }
    const auto normalize = tangent_detail::extendedPrecision()
        ? normalizePoint<tangent_detail::Extended> : normalizePoint<double>;
    for (std::int32_t i = 0; i < groups; ++i) {
        auto& t = Payload(tangent, i);
        auto& b = Payload(bitangent, i);
        t = normalize(t);
        b = normalize(b);
    }
    return true;
}
} // namespace dagor_native::shaders
