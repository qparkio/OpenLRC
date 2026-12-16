#pragma once
#include "ShaderMeshFacePermutation.h"
namespace dagor_native::shaders {
struct ShaderMeshExtraChannel {
    ShaderValueTable<ShaderMeshFaceCorners> corners;
    ShaderValueTable<std::uint8_t> values;
    std::uint8_t type,stride,usage,index;
};
// Resizes the byte payload; its logical count is bytes rather than elements.
bool ResizeShaderMeshExtraChannelValues(ShaderMeshExtraChannel&,std::int32_t elements,std::int32_t type); //0069E714
#if UINTPTR_MAX==0xffffffffu
static_assert(sizeof(ShaderMeshExtraChannel)==36 && offsetof(ShaderMeshExtraChannel,values)==16);
#endif
}
