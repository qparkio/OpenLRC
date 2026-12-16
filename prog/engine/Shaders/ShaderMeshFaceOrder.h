#pragma once
#include "ShaderMeshInputTopology.h"
namespace dagor_native::shaders {
// Relocated original comparator context 009A1530. The owning sort sets this
// to its face table before calling the native index-sort helper.
struct ShaderMeshFaceOrderRuntime { const ShaderMeshInputFace*& faces; };
void SortShaderMeshFaceIndices(ShaderMeshFaceOrderRuntime&,std::int32_t* indices,std::int32_t count); //0069B394
}
