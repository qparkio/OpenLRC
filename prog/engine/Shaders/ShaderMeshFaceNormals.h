#pragma once
#include "ShaderMeshTangentBasis.h"
#include "ShaderMeshInputTopology.h"
namespace dagor_native::shaders {
struct ShaderMeshFaceNormalsInput {
    ShaderValueTable<ShaderMeshPoint3> vertices;
    ShaderValueTable<ShaderMeshInputFace> faces;
    std::uint8_t unattributed20[0x190];
    ShaderValueTable<ShaderMeshPoint3> faceNormals;
};
bool BuildShaderMeshFaceNormals(ShaderMeshFaceNormalsInput&); //0069AF88
#if UINTPTR_MAX==0xffffffffu
static_assert(offsetof(ShaderMeshFaceNormalsInput,faceNormals)==0x1b0);
#endif
}
