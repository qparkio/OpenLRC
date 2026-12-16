//Native1c shader buffer: Engine resource/declaration implementation reused;
//native element refcount/render dispatch remain canonical and separate.
#include "GameNativeShaderBuffer.h"
#include <stdexcept>
#include <cstring>

namespace lrc::game {
namespace shaders=dagor_native::shaders;
namespace dx9=dagor_native::dx9;
using shaders::DynamicShaderBufferRuntime;
using shaders::DynamicShaderVertices;
using shaders::DynamicShaderIndices;
using shaders::ShaderVertexChannel;
using shaders::FindOrCreateShaderMeshDeclaration;
using shaders::ShaderMeshChannelStride;
using shaders::DeleteDynamicShaderVertices;
using shaders::DeleteDynamicShaderIndices;
static void ResetNativeBuffer(DynamicShaderBufferRuntime&,NativeGameShaderBuffer&);
static void RecreateNativeBuffer(DynamicShaderBufferRuntime&,NativeGameShaderBuffer&,
 const ShaderVertexChannel*,std::int32_t,std::int32_t,std::int32_t);
static void FlushNativeBuffer(DynamicShaderBufferRuntime&,NativeGameShaderBuffer&);
namespace {

std::int32_t Add(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(std::uint32_t(a) + std::uint32_t(b));
}

std::int32_t Multiply(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(std::uint32_t(a) * std::uint32_t(b));
}

const dx9::DriverMethods& Driver(DynamicShaderBufferRuntime& runtime) {
    return dx9::Methods(*runtime.driver);
}

const dx9::VertexBufferMethods& Vertex(dx9::VertexBufferRecord* resource) {
    return *static_cast<const dx9::VertexBufferMethods*>(resource->vtableIdentity);
}

const dx9::IndexBufferMethods& Index(dx9::IndexBufferRecord* resource) {
    return *static_cast<const dx9::IndexBufferMethods*>(resource->vtableIdentity);
}

void Check(DynamicShaderBufferRuntime& runtime, std::uint32_t result, std::int32_t line) {
    if (!result) runtime.driverFailure(runtime.context, line);
}

// The native temporary reference is cleared before calling Release, including
// its exception cleanup. The host does not expose the native DObject vtable.
struct TemporaryElement {
    NativeGameShaderElement* value;
    ~TemporaryElement() noexcept(false) {
        auto* previous = value;
        value = nullptr;
        if (previous) ReleaseGameShaderElement(previous);
    }
};

// Member smart-pointer cleanup used by constructor and destructor EH. Native
// 008D0008/008D0024 call 005A3534 on the current element slot, so a callback
// replacement must be read here rather than captured before the operation.
struct ElementMemberCleanup {
    NativeGameShaderElement*& slot;
    bool active = true;
    ~ElementMemberCleanup() noexcept(false) {
        if (!active) return;
        auto* previous = slot;
        slot = nullptr;
        if (previous) ReleaseGameShaderElement(previous);
    }
};

// EH 009F2C50: state 0 frees vertex allocation -40 only while -30 != 0
// and -38 == 1; state 1 frees index allocation -44 only while -34 != 0
// and -3C == 1. Neither action destroys the wrapper or releases a resource.
struct PendingWrapper {
    DynamicShaderBufferRuntime& runtime;
    void* allocation;
    bool constructing;

    ~PendingWrapper() noexcept(false) {
        // EH calls 00401000, a cdecl adapter to the same 007A792C delete.
        if (constructing) runtime.deleteWrapper(runtime.context, allocation);
    }
};

} // namespace

void ResetNativeBuffer(DynamicShaderBufferRuntime& runtime, NativeGameShaderBuffer& buffer) {
    if (buffer.vertices) {
        DeleteDynamicShaderVertices(runtime, *buffer.vertices, 1);
        buffer.vertices = nullptr;
    }
    if (buffer.indices) {
        DeleteDynamicShaderIndices(runtime, *buffer.indices, 1);
        buffer.indices = nullptr;
    }
    buffer.maxFaces = 0;
    buffer.maxVertices = 0;
    buffer.queuedFaces = 0;
    buffer.queuedVertices = 0;
    auto* previous = buffer.element;
    buffer.element = nullptr;
    if (previous) ReleaseGameShaderElement(previous);
}

void InitializeNativeBuffer(DynamicShaderBufferRuntime& runtime,
    NativeGameShaderBuffer& buffer, const ShaderVertexChannel* channels,
    std::int32_t channelCount, std::int32_t vertices, std::int32_t faces) {
    buffer.vertices = nullptr;
    buffer.indices = nullptr;
    buffer.element = nullptr;
    ElementMemberCleanup cleanup{buffer.element};
    RecreateNativeBuffer(runtime, buffer, channels, channelCount, vertices, faces);
    cleanup.active = false;
}

void DestroyNativeBuffer(DynamicShaderBufferRuntime& runtime, NativeGameShaderBuffer& buffer) {
    ElementMemberCleanup cleanup{buffer.element};
    ResetNativeBuffer(runtime, buffer);
}

void SetNativeBufferElement(DynamicShaderBufferRuntime& runtime,
    NativeGameShaderBuffer& buffer, NativeGameShaderElement* element) {
    if (buffer.element == element) return;
    FlushNativeBuffer(runtime, buffer);
    if (element) AddGameShaderElementReference(element);
    TemporaryElement temporary{element};
    auto* previous = buffer.element;
    buffer.element = element;
    if (element) AddGameShaderElementReference(element);
    if (previous) ReleaseGameShaderElement(previous);
}

void FlushNativeBuffer(DynamicShaderBufferRuntime& runtime, NativeGameShaderBuffer& buffer) {
    if (!buffer.queuedVertices || !buffer.queuedFaces || !buffer.element || !buffer.vertices) return;
    auto* indices = buffer.indices;
    if (indices->resource) {
        if (indices->mapped) {
            Check(runtime, Index(indices->resource).Unlock(indices->resource), 0x61);
            indices->mapped = nullptr;
        }
        Check(runtime, Driver(runtime).SetIndices(runtime.driver, indices->resource, 0), 0x48);
        indices->cursor = 0;
    }
    Check(runtime, Driver(runtime).BindVertexDeclaration(runtime.driver,
        buffer.vertices->declarationHandle), 0x144);
    auto* vertices = buffer.vertices;
    if (vertices->resource) {
        if (vertices->mapped) {
            Check(runtime, Vertex(vertices->resource).Unlock(vertices->resource), 0x15a);
            vertices->mapped = nullptr;
        }
        Check(runtime, Driver(runtime).SetVertexSource(runtime.driver, 0,
            vertices->resource, std::uint32_t(vertices->stride)), 0x137);
        vertices->cursor = 0;
    }
    RenderNativeGameShaderElement(buffer.element,
        0, buffer.queuedVertices, 0, buffer.queuedFaces);
    buffer.queuedVertices = 0;
    buffer.queuedFaces = 0;
    if (buffer.indices->resource) Index(buffer.indices->resource).Swap(buffer.indices->resource);
    if (buffer.vertices->resource) Vertex(buffer.vertices->resource).Swap(buffer.vertices->resource);
}

void AppendNativeBufferGeometry(DynamicShaderBufferRuntime& runtime,
    NativeGameShaderBuffer& buffer, const void* sourceVertices, std::int32_t vertexCount,
    const std::int32_t* sourceIndices, std::int32_t faceCount) {
    if (!buffer.vertices) return;
    if (vertexCount > buffer.maxVertices) {
        runtime.capacityFailure(runtime.context, 0x53, vertexCount, faceCount,
            buffer.maxVertices, buffer.maxFaces);
    }
    if (faceCount > buffer.maxFaces) {
        runtime.capacityFailure(runtime.context, 0x57, vertexCount, faceCount,
            buffer.maxVertices, buffer.maxFaces);
    }
    if (Add(buffer.queuedVertices, vertexCount) > buffer.maxVertices ||
        Add(buffer.queuedFaces, faceCount) > buffer.maxFaces) {
        FlushNativeBuffer(runtime, buffer);
    }
    auto* vertices = buffer.vertices;
    if (Add(vertices->cursor, vertexCount) <= vertices->capacity && vertices->resource) {
        if (!vertices->mapped) {
            Check(runtime, Vertex(vertices->resource).Lock(vertices->resource, 0, 0,
                &vertices->mapped, 0x14), 0x14e);
        }
        auto* destination = static_cast<unsigned char*>(vertices->mapped) +
            std::uint32_t(Multiply(vertices->cursor, vertices->stride));
        std::memcpy(destination, sourceVertices,
            std::uint32_t(Multiply(vertexCount, vertices->stride)));
        vertices->cursor = Add(vertices->cursor, vertexCount);
    }
    auto* indices = buffer.indices;
    const auto indexCount = Multiply(faceCount, 3);
    std::uint16_t* destination = nullptr;
    if (Add(indices->cursor, indexCount) <= indices->capacity && indices->resource) {
        if (!indices->mapped) {
            Check(runtime, Index(indices->resource).Lock16(indices->resource, 0, 0,
                &indices->mapped, 0x14), 0x55);
        }
        destination = reinterpret_cast<std::uint16_t*>(
            static_cast<unsigned char*>(indices->mapped) +
            std::uint32_t(Multiply(indices->cursor, 2)));
        indices->cursor = Add(indices->cursor, indexCount);
    }
    for (std::int32_t i = 0; i < indexCount; ++i) {
        destination[i] = static_cast<std::uint16_t>(Add(sourceIndices[i], buffer.queuedVertices));
    }
    buffer.queuedVertices = Add(buffer.queuedVertices, vertexCount);
    buffer.queuedFaces = Add(buffer.queuedFaces, faceCount);
}

void RecreateNativeBuffer(DynamicShaderBufferRuntime& runtime,
    NativeGameShaderBuffer& buffer, const ShaderVertexChannel* channels,
    std::int32_t channelCount, std::int32_t vertexCount, std::int32_t faceCount) {
    ResetNativeBuffer(runtime, buffer);
    buffer.maxVertices = vertexCount;
    buffer.maxFaces = faceCount;
    // 006650B0 passes derived stride to 00665188 and returns the handle at +08.
    const auto declarationIndex = FindOrCreateShaderMeshDeclaration(runtime.declarations,
        channels, channelCount, ShaderMeshChannelStride(channels, channelCount));
    const auto declaration = runtime.declarations.declarations[declarationIndex].driverHandle;
    const auto stride = ShaderMeshChannelStride(channels, channelCount);
    auto* allocator = runtime.wrappers;
    auto* vertices = static_cast<DynamicShaderVertices*>(allocator->allocate(
        allocator->context, sizeof(DynamicShaderVertices)));
    if (vertices) {
        PendingWrapper pending{runtime, vertices, true};
        vertices->stride = stride;
        vertices->declarationHandle = declaration;
        vertices->mapped = nullptr;
        vertices->resource = nullptr;
        vertices->cursor = 0;
        vertices->capacity = 0;
        vertices->resource = Driver(runtime).CreateVertexBuffer(runtime.driver,
            0, std::uint32_t(Multiply(stride, vertexCount)), 0x20);
        if (!vertices->resource) runtime.driverFailure(runtime.context, 0x10f);
        vertices->cursor = 0;
        vertices->capacity = vertexCount;
        pending.constructing = false;
    }
    buffer.vertices = vertices;
    allocator = runtime.wrappers;
    auto* indices = static_cast<DynamicShaderIndices*>(allocator->allocate(
        allocator->context, sizeof(DynamicShaderIndices)));
    if (indices) {
        PendingWrapper pending{runtime, indices, true};
        indices->mapped = nullptr;
        indices->resource = nullptr;
        indices->cursor = 0;
        indices->capacity = 0;
        indices->resource = Driver(runtime).CreateIndexBuffer(runtime.driver,
            std::uint32_t(Multiply(faceCount, 6)), 0x20);
        if (!indices->resource) runtime.driverFailure(runtime.context, 0x20);
        indices->cursor = 0;
        indices->capacity = Multiply(faceCount, 3);
        pending.constructing = false;
    }
    buffer.indices = indices;
}

namespace {GameNativeShaderBufferServices* activeNativeBuffers;}
GameNativeShaderBufferServices::GameNativeShaderBufferServices(DynamicShaderBufferRuntime& value) noexcept:backend(value) {}
GameNativeShaderBufferServices::~GameNativeShaderBufferServices(){Deactivate();}
void GameNativeShaderBufferServices::Activate(){
 if(activeNativeBuffers&&activeNativeBuffers!=this)throw std::logic_error("native shader buffer already composed");
 activeNativeBuffers=this;
}
void GameNativeShaderBufferServices::Deactivate() noexcept {if(activeNativeBuffers==this)activeNativeBuffers=nullptr;}
GameNativeShaderBufferServices& GameNativeShaderBufferServices::Required(){
 if(!activeNativeBuffers)throw std::logic_error("native shader buffer is not composed");return *activeNativeBuffers;
}
void ConstructNativeShaderBuffer(NativeGameShaderBuffer* value,const ShaderVertexChannel* channels,
 std::int32_t count,std::int32_t vertices,std::int32_t faces){
 InitializeNativeBuffer(GameNativeShaderBufferServices::Required().backend,*value,channels,count,vertices,faces);
}
void SetNativeShaderBufferElement(NativeGameShaderBuffer* value,NativeGameShaderElement* element){
 SetNativeBufferElement(GameNativeShaderBufferServices::Required().backend,*value,element);
}
void FlushNativeShaderBuffer(NativeGameShaderBuffer* value){FlushNativeBuffer(GameNativeShaderBufferServices::Required().backend,*value);}
void AppendNativeShaderBufferGeometry(NativeGameShaderBuffer* value,const void* vertices,
 std::int32_t vertexCount,const std::int32_t* indices,std::int32_t faces){
 AppendNativeBufferGeometry(GameNativeShaderBufferServices::Required().backend,*value,vertices,vertexCount,indices,faces);
}
void DestroyNativeShaderBuffer(NativeGameShaderBuffer* value,std::uint32_t flags){
 auto& runtime=GameNativeShaderBufferServices::Required().backend;
 DestroyNativeBuffer(runtime,*value);
 if(flags&1u)runtime.deleteWrapper(runtime.context,value);
}
} // namespace lrc::game
