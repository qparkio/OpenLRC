#pragma once
#include "ShaderMeshNormalGroups.h"
#include "ShaderMeshFaceNormals.h"
#include "ShaderMeshExtraChannelCreate.h"
namespace dagor_native::shaders {
struct ShaderMeshTangentChannelsInput {
    ShaderValueTable<ShaderMeshPoint3> vertices;
    ShaderValueTable<ShaderMeshInputFace> faces;
    ShaderValueTable<ShaderMeshTexCoord> texCoords[10];
    ShaderValueTable<ShaderMeshFaceCorners> texCorners[10];
    std::uint8_t unattributed160[16];
    ShaderValueTable<ShaderMeshFaceCorners> normalCorners;
    ShaderValueTable<std::int32_t> faceWords, groupOffsets;
    ShaderValueTable<ShaderMeshFaceCorners> groupCorners;
    ShaderValueTable<ShaderMeshPoint3> faceNormals, groupNormals;
    ShaderValueTable<std::uint8_t> faceFlags;
    ShaderValueTable<ShaderMeshExtraChannel> extraChannels;
};
struct ShaderMeshTangentChannelsStorageBoundary : std::runtime_error {
    ShaderMeshTangentChannelsStorageBoundary()
        : std::runtime_error("original tangent-channel storage dereference boundary") {}
};
bool BuildShaderMeshGroupNormals(ShaderMeshTangentChannelsInput&); //0069AE14
bool FillShaderMeshTangents(ShaderMeshTangentChannelsInput&, ShaderMeshExtraChannel&, ShaderMeshExtraChannel&,
                            lrc::foundation::ContainerAllocator*& temporary);
bool BuildShaderMeshTangentChannels(ShaderMeshExtraChannelRuntime&,
    ShaderMeshTangentChannelsInput&, std::int32_t usage,
    std::int32_t tangentIndex, std::int32_t bitangentIndex); //0069D794
#if UINTPTR_MAX==0xffffffffu
static_assert(offsetof(ShaderMeshTangentChannelsInput,texCorners)==0xc0);
static_assert(offsetof(ShaderMeshTangentChannelsInput,groupCorners)==0x1a0);
static_assert(offsetof(ShaderMeshTangentChannelsInput,extraChannels)==0x1e0);
#endif
}
