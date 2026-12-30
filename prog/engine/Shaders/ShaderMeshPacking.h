#pragma once
#include "MaterialMeshChannels.h"
#include "ShaderMeshTangentChannels.h"
#include "ShaderMeshPackingValues.h"
#include "ShaderMeshData.h"
#include "ShaderVertexStreams.h"

namespace dagor_native::shaders {
struct ShaderMeshPackingInput {
    ShaderValueTable<ShaderMeshPoint3> vertices;
    ShaderValueTable<ShaderMeshInputFace> faces;
    ShaderValueTable<ShaderMeshTexCoord> texCoords[10];
    ShaderValueTable<ShaderMeshFaceCorners> texCorners[10];
    ShaderValueTable<std::array<float, 4>> colors;
    ShaderValueTable<ShaderMeshFaceCorners> normalCorners;
    ShaderValueTable<std::int32_t> faceWords, groupOffsets;
    ShaderValueTable<ShaderMeshFaceCorners> groupCorners;
    ShaderValueTable<ShaderMeshPoint3> faceNormals, groupNormals;
    ShaderValueTable<std::uint8_t> faceFlags;
    ShaderValueTable<ShaderMeshExtraChannel> extraChannels;
};

// Captured semantic boundary for the virtual color call at 00649841.
class ShaderMeshColorTransform {
public:
    virtual ~ShaderMeshColorTransform() = default;
    virtual std::array<float, 4> Transform(std::array<float, 4>) = 0;
};

struct ShaderMeshPackingRuntime {
    lrc::foundation::ContainerAllocator*& temporaryArrays;
    ShaderMeshPackingValueState& valueState;
    void* diagnosticContext;
    void (*diagnostic)(void*, std::int32_t sourceLine, const MaterialMeshChannel&);
};

struct ShaderMeshPackingStorageBoundary : std::runtime_error {
    ShaderMeshPackingStorageBoundary()
        : std::runtime_error("original packing storage dereference boundary") {}
};

struct ShaderMeshDrawRange {
    std::int32_t firstVertex, vertexCount, firstIndex, faceCount;
};
ShaderMeshDrawRange PackShaderMeshStreams(ShaderMeshPackingRuntime&, const ShaderMeshPackingInput&,
    std::int32_t firstFace, std::int32_t faceCount, const ShaderMeshVertexFaceLinks&,
    unsigned char* usedVertices, const MaterialMeshChannel*, ShaderVertexStreams, ShaderMeshColorTransform*);

// 00648D08. The last original stack argument is unused by this body.
void PackShaderMeshGeometry(ShaderMeshPackingRuntime&, ShaderMeshPackingInput&,
    std::int32_t firstFace, std::int32_t faceCount,
    const ShaderMeshVertexFaceLinks&, unsigned char* usedVertices,
    const MaterialMeshChannel*, ShaderMeshDataEntry&, ShaderMeshColorTransform*);

#if UINTPTR_MAX == 0xffffffffu
static_assert(offsetof(ShaderMeshPackingInput, colors) == 0x160);
static_assert(offsetof(ShaderMeshPackingInput, extraChannels) == 0x1e0);
#endif
}
