#pragma once
#include "ShaderMeshChannelCollector.h"
#include "ShaderMeshFaceSort.h"
#include "ShaderMeshPacking.h"
#include "ShaderMeshVertexHostOwner.h"

namespace dagor_native::shaders {

// Typed full-entry recovery. Native ABI and exceptional domains remain explicit
// boundaries in recovery/SHADER_MESH_GEOMETRY_BUILDER_RECOVERY.md.
struct ShaderMeshGeometryBuilderRuntime {
    ShaderVariantValueRuntime& variants;
    const ShaderNameRegistry& names;
    ShaderMeshPackingRuntime& packing;
    ShaderMeshPermutationRuntime& permutation;
    ShaderMeshFaceOrderRuntime& faceOrder;
    ShaderMeshExtraChannelRuntime& tangentChannels;
    ShaderVertexDataRuntime& vertexData;
    ShaderMeshVertexHostMemory& vertexMemory;
    void* managerContext;
    lrc::foundation::ContainerAllocator* (*memoryManagerOne)(void*);
    // Actual default-manager slot +1C is 007A8814: usable-size >= bytes.
    // This callback does not replace the subsequent virtual getSize call.
    bool (*allocationHasCapacity)(void*, lrc::foundation::ContainerAllocator&,
                                  void*, std::uint32_t);
    void* diagnosticContext;
    void (*diagnostic)(void*, std::int32_t sourceLine);
};

class ShaderMeshGeometryBuilderBoundary final : public std::runtime_error {
public:
    ShaderMeshGeometryBuilderBoundary()
        : std::runtime_error("original geometry builder storage boundary") {}
};

// Actual entry 00647FE0. EAX after cleanup has no established semantic result.
void BuildShaderMeshGeometry(ShaderMeshGeometryBuilderRuntime&, ShaderMeshData&,
    ShaderMeshPackingInput&, ShaderMaterial* const*, std::int32_t materialCount,
    const ShaderValueTable<MaterialVariantOverride>*, ShaderMeshColorTransform*,
    bool allowLargeIndices);

} // namespace dagor_native::shaders
