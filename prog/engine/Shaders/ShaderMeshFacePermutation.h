#pragma once
#include "ShaderMeshInputTopology.h"
namespace dagor_native::shaders {
struct ShaderMeshFaceCorners {std::int32_t words[3];};
struct ShaderMeshPermutationChannel {
    ShaderValueTable<ShaderMeshFaceCorners> corners;
    std::uint32_t unattributed10[4];
    std::uint16_t unattributed20;
    std::uint8_t usage,index;
};
struct ShaderMeshPermutationInput {
    lrc::foundation::RawStorage vertices;
    lrc::foundation::ContainerAllocator* vertexAllocator;
    ShaderValueTable<ShaderMeshInputFace> faces;
    std::uint8_t unattributed20[0xa0];
    ShaderValueTable<ShaderMeshFaceCorners> channelCorners[10]; //+C0
    std::uint8_t unattributed160[16];
    ShaderValueTable<ShaderMeshFaceCorners> normalCorners; //+170
    ShaderValueTable<std::int32_t> groupFaceWords,groupWordOffsets; //+180/+190
    ShaderValueTable<ShaderMeshFaceCorners> otherCorners; //+1A0
    std::uint32_t unattributed1b0,property1b4;
    std::uint8_t unattributed1b8[24];
    ShaderValueTable<std::uint8_t> faceFlags; //+1D0
    ShaderValueTable<ShaderMeshPermutationChannel> extraChannels; //+1E0
};
struct ShaderMeshPermutationRuntime {
    lrc::foundation::ContainerAllocator*& objects; //009B6A38
    lrc::foundation::ContainerAllocator*& temporaryArrays; //009B6A28
    void* deleteContext;
    void (*deleteObject)(void*,void*); //007A792C
};
bool PermuteShaderMeshFaces(ShaderMeshPermutationRuntime&,ShaderMeshPermutationInput&,const std::int32_t* permutation,std::int32_t firstFace,std::int32_t faceCount); //0069B4CC
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(ShaderMeshPermutationChannel)==36);
static_assert(offsetof(ShaderMeshPermutationInput,normalCorners)==0x170 && offsetof(ShaderMeshPermutationInput,faceFlags)==0x1d0 && offsetof(ShaderMeshPermutationInput,extraChannels)==0x1e0);
#endif
}
