#pragma once
#include "../include/native_shader_variant_program.h"
#include <array>
namespace dagor_native::shaders {
struct ShaderMeshInputFace {
    std::uint32_t vertices[3];
    std::uint32_t unattributed0c;
    std::uint16_t material,unattributed12;
};
struct ShaderMeshInputChannel {
    std::uint8_t unattributedPrefix[34];
    std::uint8_t usage,index;
};
struct ShaderMeshVertexFaceLinks {
    ShaderValueTable<std::int32_t> faces;
    ShaderValueTable<std::int32_t> offsets;
};
// A view of the fields actually read by these prerequisites, not a full Mesh
// class reconstruction. Vertex element representation is unused here.
struct ShaderMeshInputTopology {
    lrc::foundation::RawStorage vertices;
    lrc::foundation::ContainerAllocator* vertexAllocator;
    ShaderValueTable<ShaderMeshInputFace> faces;
    std::uint8_t unattributed20[0x1c0];
    ShaderValueTable<ShaderMeshInputChannel> extraChannels;
};
std::int32_t FindShaderMeshInputChannel(const ShaderMeshInputTopology&,std::int32_t usage,std::int32_t index); //0069ADC4
bool BuildShaderMeshVertexFaceLinks(const ShaderMeshInputTopology&,ShaderMeshVertexFaceLinks&,std::int32_t firstFace,std::int32_t faceCount); //0069CEA8
static_assert(sizeof(ShaderMeshInputFace)==20 && sizeof(ShaderMeshInputChannel)==36);
#if UINTPTR_MAX==0xffffffffu
static_assert(offsetof(ShaderMeshInputTopology,faces)==0x10 && offsetof(ShaderMeshInputTopology,extraChannels)==0x1e0);
#endif
}
