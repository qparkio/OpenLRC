#pragma once
#include "ShaderMeshNestedFaceLinks.h"
#include "ShaderMeshTangentBasis.h"
#include "ShaderMeshFacePermutation.h"
#include <stdexcept>
namespace dagor_native::shaders {
struct ShaderMeshNormalGroupsInput {
    lrc::foundation::RawStorage vertices;
    lrc::foundation::ContainerAllocator* vertexAllocator;
    ShaderValueTable<ShaderMeshInputFace> faces;
    std::uint8_t unattributed20[0x160];
    ShaderValueTable<std::int32_t> faceWords;
    ShaderValueTable<std::int32_t> groupOffsets;
    ShaderValueTable<ShaderMeshFaceCorners> corners;
    ShaderValueTable<ShaderMeshPoint3> faceNormals;
    ShaderValueTable<ShaderMeshPoint3> groupNormals;
};
struct ShaderMeshNormalGroupsStorageBoundary : std::runtime_error {
    ShaderMeshNormalGroupsStorageBoundary()
        : std::runtime_error("original normal-group nested table dereference boundary") {}
};
bool BuildShaderMeshNormalGroups(
    ShaderMeshNormalGroupsInput&,
    lrc::foundation::ContainerAllocator*& temporaryArrays); //0069E7F8
#if UINTPTR_MAX==0xffffffffu
static_assert(offsetof(ShaderMeshNormalGroupsInput,faceWords)==0x180);
static_assert(offsetof(ShaderMeshNormalGroupsInput,corners)==0x1a0);
static_assert(offsetof(ShaderMeshNormalGroupsInput,groupNormals)==0x1c0);
#endif
}
