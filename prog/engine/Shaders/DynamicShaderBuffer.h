#pragma once
#include "MaterialElement.h"
#include "ShaderMeshDeclarations.h"
#include "../include/native_dx9_buffer_dispatch.h"

namespace dagor_native::shaders {

// Ring wrappers owned by the dynamic batch. Their resources are the existing
// driver buffer types; these wrappers are not driver objects themselves.
struct DynamicShaderVertices {
    dx9::VertexBufferRecord* resource;
    std::int32_t cursor, capacity, stride, declarationHandle;
    void* mapped;
};
struct DynamicShaderIndices {
    dx9::IndexBufferRecord* resource;
    std::int32_t cursor, capacity;
    void* mapped;
};
struct DynamicShaderBuffer {
    std::int32_t maxVertices, maxFaces;
    DynamicShaderVertices* vertices;
    DynamicShaderIndices* indices;
    ShaderElement* element;
    std::int32_t queuedVertices, queuedFaces;
};

// Explicit host bindings for material virtual +24, operator delete 007A792C,
// and diagnostics. They are not native vtable entries. Resource/driver methods
// use the existing typed dispatch contracts. The allocator and driver are
// references to mutable globals and are reloaded after external callbacks.
struct DynamicShaderBufferRuntime {
    ShaderMeshDeclarationRuntime& declarations;
    lrc::foundation::ContainerAllocator*& wrappers; // 009B6A38
    dx9::InitializingDriver*& driver; // 009B560C
    void* context;
    // Global delete, including EH's cdecl adapter 00401000. Must accept raw
    // unfinished storage and must not run a wrapper destructor or throw.
    void (*deleteWrapper)(void*, void*); // 007A792C
    void (*renderElement)(void*, ShaderElement&, std::int32_t firstVertex,
        std::int32_t vertices, std::int32_t firstFace, std::int32_t faces);
    // Providers reproduce diagnostic context/last-driver-error lookup. If a
    // diagnostic returns normally, execution deliberately continues.
    void (*driverFailure)(void*, std::int32_t sourceLine);
    void (*capacityFailure)(void*, std::int32_t sourceLine,
        std::int32_t vertices, std::int32_t faces,
        std::int32_t maxVertices, std::int32_t maxFaces);
};

void DeleteDynamicShaderVertices(DynamicShaderBufferRuntime&, DynamicShaderVertices&, std::uint32_t flags); // 0064DE14
void DeleteDynamicShaderIndices(DynamicShaderBufferRuntime&, DynamicShaderIndices&, std::uint32_t flags); // 0064DE90
void ResetDynamicShaderBuffer(DynamicShaderBufferRuntime&, DynamicShaderBuffer&); // 0064DF0C
void InitializeDynamicShaderBuffer(DynamicShaderBufferRuntime&, DynamicShaderBuffer&,
    const ShaderVertexChannel*, std::int32_t channels, std::int32_t vertices, std::int32_t faces); // 0064DFD0
void DestroyDynamicShaderBuffer(DynamicShaderBufferRuntime&, DynamicShaderBuffer&); // 0064E048
void SetDynamicShaderElement(DynamicShaderBufferRuntime&, DynamicShaderBuffer&, ShaderElement*); // 0064E0AC
void FlushDynamicShaderBuffer(DynamicShaderBufferRuntime&, DynamicShaderBuffer&); // 0064E148
void AppendDynamicShaderGeometry(DynamicShaderBufferRuntime&, DynamicShaderBuffer&,
    const void* vertices, std::int32_t vertexCount, const std::int32_t* indices, std::int32_t faceCount); // 0064E338
void RecreateDynamicShaderBuffer(DynamicShaderBufferRuntime&, DynamicShaderBuffer&,
    const ShaderVertexChannel*, std::int32_t channels, std::int32_t vertices, std::int32_t faces); // 0064E5D4

#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(DynamicShaderVertices) == 24);
static_assert(sizeof(DynamicShaderIndices) == 16);
static_assert(sizeof(DynamicShaderBuffer) == 28);
static_assert(offsetof(DynamicShaderBuffer, element) == 0x10);
static_assert(offsetof(DynamicShaderBuffer, queuedVertices) == 0x14);
#endif

} // namespace dagor_native::shaders
