#include "ShaderMeshFaceNormals.h"
#include "ShaderMeshTangentArithmetic.h"
namespace dagor_native::shaders {
namespace {
template<class Real>
void faceNormals(ShaderMeshFaceNormalsInput& input) {
    auto& table = input.faceNormals;
    const auto count = input.faces.storage.count;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto& face = input.faces[i];
        const auto& p0 = input.vertices[face.vertices[0]];
        const auto& p1 = input.vertices[face.vertices[1]];
        const auto& p2 = input.vertices[face.vertices[2]];
        const auto ax = Real(p2.x) - p0.x;
        const auto ay = Real(p2.y) - p0.y;
        const auto az = Real(p2.z) - p0.z;
        const auto bx = Real(p1.x) - p0.x;
        const auto by = Real(p1.y) - p0.y;
        const auto bz = Real(p1.z) - p0.z;
        const auto x = ay * bz - az * by;
        const auto y = az * bx - ax * bz;
        const auto z = ax * by - ay * bx;
        // Original squares y before x and retains the cross product in x87.
        const auto length = tangent_detail::Root((y * y + x * x) + z * z);
        if (tangent_detail::ZeroOrUnordered(length)) {
            table[i] = {0, 0, 0};
        } else {
            table[i] = {
                tangent_detail::Store(x / length),
                tangent_detail::Store(y / length),
                tangent_detail::Store(z / length)
            };
        }
    }
}
} // namespace

bool BuildShaderMeshFaceNormals(ShaderMeshFaceNormalsInput& input) {
    auto& table = input.faceNormals;
    auto& storage = table.storage;
    const auto count = input.faces.storage.count;
    if (count != storage.count) {
        if (count <= storage.capacity) {
            storage.count = count;
        } else {
            auto& allocator = *table.allocator;
            const auto requestedBytes = std::uint32_t(count) * 12;
            auto* next = static_cast<unsigned char*>(allocator.reallocate(
                allocator.context, storage.data, requestedBytes));
            const auto bytes = allocator.getSize(allocator.context, next);
            if (!next) return false;
            storage.count = count;
            storage.capacity = static_cast<std::int32_t>(bytes / 12);
            storage.data = next;
        }
    }
    if (tangent_detail::extendedPrecision()) faceNormals<tangent_detail::Extended>(input);
    else faceNormals<double>(input);
    return true;
}
}
