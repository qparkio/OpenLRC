#include "ShaderVertexStreams.h"
#include <new>
#include <cstring>

namespace dagor_native::shaders {
namespace {
constexpr const char* meshSource = "../..\\prog/engine/Shaders\\ShaderMesh.cpp";
const dx9::DriverMethods& DriverMethods(const ShaderMeshDeclarationRuntime& runtime) {
    return *reinterpret_cast<const dx9::DriverMethods*>(runtime.driver->methods);
}
const dx9::VertexBufferMethods& VertexMethods(const dx9::VertexBufferRecord* object) {
    if (!object) throw ShaderDeclarationStorageFailure();
    return *static_cast<const dx9::VertexBufferMethods*>(object->vtableIdentity);
}
const dx9::IndexBufferMethods& IndexMethods(const dx9::IndexBufferRecord* object) {
    if (!object) throw ShaderDeclarationStorageFailure();
    return *static_cast<const dx9::IndexBufferMethods*>(object->vtableIdentity);
}

} // namespace
GlobalVertexData::GlobalVertexData(ShaderMeshGpuRuntime& runtime)
    : DObject(runtime.objects), vertices(nullptr), indices(nullptr), declarationIndex(-1), runtime_(runtime) {
}
GlobalVertexData::~GlobalVertexData() noexcept(false) {
    if (vertices) VertexMethods(vertices).Release(vertices);
    vertices = nullptr;
    if (indices) IndexMethods(indices).Release(indices);
    indices = nullptr;
}
const char* GlobalVertexData::ClassName() const {
    return "GlobalVertexData";
}
void GlobalVertexData::Upload(GlobalVertexDataSrc& source, ShaderMeshProgress* progress) {
    VertexStreams(source).Upload(runtime_.declarations, vertices, indices, declarationIndex, progress);
}

void ShaderVertexStreams::Upload(ShaderMeshDeclarationRuntime& declarationRuntime,
                                 dx9::VertexBufferRecord*& vertexBuffer, dx9::IndexBufferRecord*& indexBuffer,
                                 std::int32_t& declarationIndex, ShaderMeshProgress* progress) {
    const auto step = [&](int line) {
        if (progress) progress->Step(meshSource, line);
    };
    const auto error = [&](int line) {
        declarationRuntime.diagnostics.SetContext(meshSource, line);
        declarationRuntime.diagnostics.FatalWithShutdown(
            "Driver3d error:\n%s",
            DriverMethods(declarationRuntime).GetDriverDiagnostic(declarationRuntime.driver));
        throw ShaderDeclarationStorageFailure();
    };
    // These line numbers are part of the loading progress callback protocol.
    const auto upload = [&](auto* buffer, auto lock, auto unlock, const auto& data, int line) {
        step(line);
        void* destination = nullptr;
        if (!lock(buffer, 0, 0, &destination, 4)) error(line + 2);
        try {
            step(line + 3);
            if (data.storage.count) {
                if (!destination || !data.storage.data) throw ShaderDeclarationStorageFailure();
                std::memmove(destination, data.storage.data, data.storage.count * sizeof(data[0]));
            }
            step(line + 5);
        } catch (...) {
            unlock(buffer);
            throw;
        }
        if (!unlock(buffer)) error(line + 6);
        step(line + 7);
    };

    auto*& driver = declarationRuntime.driver;
    declarationIndex = FindOrCreateShaderMeshDeclaration(
        declarationRuntime, reinterpret_cast<const ShaderVertexChannel*>(channels.storage.data),
        channels.storage.count, stride);
    step(0x483);
    step(0x489);
    vertexBuffer = DriverMethods(declarationRuntime).CreateVertexBuffer(driver, 0, vertices.storage.count, 0);
    if (!vertexBuffer) error(0x48b);
    const auto& vb = VertexMethods(vertexBuffer);
    upload(vertexBuffer, vb.Lock, vb.Unlock, vertices, 0x48d);

    if (faceCount == 0) return;
    if (vertexCount < 0xffff) {
        step(0x49b);
        indexBuffer = DriverMethods(declarationRuntime)
                          .CreateIndexBuffer(driver, std::uint32_t(indices16.storage.count) * 2, 0);
        if (!indexBuffer) error(0x49d);
        const auto& ib = IndexMethods(indexBuffer);
        upload(indexBuffer, ib.Lock16, ib.Unlock, indices16, 0x49f);
        return;
    }

    // Large meshes may still store 16-bit indices. Widen them once and keep
    // the converted stream so a later device upload can reuse it.
    if (!indices32.storage.count) {
        auto& dst = indices32.storage;
        auto& allocator = *indices32.allocator;
        const auto count = indices16.storage.count;
        if (!count) {
            declarationRuntime.diagnostics.SetContext(meshSource, 0x4ae);
            declarationRuntime.diagnostics.FatalWithShutdown("iData32 is empty");
            return;
        }
        if (std::uint32_t(count) > UINT32_MAX / 4) throw ShaderDeclarationStorageFailure();
        if (count > dst.capacity) {
            auto* next = static_cast<unsigned char*>(
                allocator.reallocate(allocator.context, dst.data, std::uint32_t(count) * 4));
            if (!next) throw std::bad_alloc();
            dst.data = next;
            dst.capacity = static_cast<std::int32_t>(allocator.getSize(allocator.context, next) / 4);
        }
        dst.count = count;
        for (int i = 0; i < count; ++i)
            indices32[i] = indices16[i];
        if (indices16.storage.data)
            indices16.allocator->release(indices16.allocator->context, indices16.storage.data);
        indices16.storage = {};
    }

    step(0x4b7);
    indexBuffer = DriverMethods(declarationRuntime)
                      .CreateIndexBuffer(driver, std::uint32_t(indices32.storage.count) * 4, 0x200);
    if (!indexBuffer) error(0x4b9);
    const auto& ib = IndexMethods(indexBuffer);
    upload(indexBuffer, ib.Lock32, ib.Unlock, indices32, 0x4bc);
}
} // namespace dagor_native::shaders
