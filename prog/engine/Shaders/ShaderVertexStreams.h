#pragma once
#include "ShaderMeshGpuData.h"

namespace dagor_native::shaders {
// A mesh can be owned by the engine or by the game's reference registry.
// Share the stream operations without casting between the owners' layouts.
struct ShaderVertexStreams {
    ShaderValueTable<std::uint8_t>& vertices;
    ShaderValueTable<std::uint16_t>& indices16;
    ShaderValueTable<std::uint32_t>& indices32;
    std::int32_t& vertexCount;
    std::int32_t& faceCount;
    std::int32_t& flags;
    ShaderValueTable<ShaderVertexChannel>& channels;
    std::int32_t& stride;

    void Load(lrc::foundation::ByteInput&, std::int32_t& serializedCount);
    void Upload(ShaderMeshDeclarationRuntime&, dx9::VertexBufferRecord*& vertexBuffer,
        dx9::IndexBufferRecord*& indexBuffer, std::int32_t& declaration, ShaderMeshProgress*);
};

inline ShaderVertexStreams VertexStreams(GlobalVertexDataSrc& source) {
    return {source.vertices, source.indices16, source.indices32, source.vertexCount,
            source.property40, source.property44, source.channels, source.property58};
}
} // namespace dagor_native::shaders
