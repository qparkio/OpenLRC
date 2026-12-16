#pragma once
#include "ShaderMeshInputTopology.h"
namespace dagor_native::shaders {
using ShaderMeshNestedFaceLinks = ShaderValueTable<ShaderValueTable<std::int32_t>>;
bool BuildShaderMeshNestedFaceLinks(
    const ShaderMeshInputTopology& input,
    ShaderMeshNestedFaceLinks& output,
    lrc::foundation::ContainerAllocator*& temporaryArrays,
    std::int32_t firstFace,
    std::int32_t faceCount); //0069F48C
void DestroyShaderMeshNestedFaceLinks(ShaderMeshNestedFaceLinks&); //0069F3E8
}
