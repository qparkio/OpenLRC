#pragma once
#include "GameNativeVertexData.h"
#include "GameShaderStorage.h"
#include "Shaders/ShaderVertexStreams.h"

namespace lrc::game {
struct GameNativeVertexStreams {
    NativeGameGlobalVertexDataSource& source;
    GameShaderTable<std::uint8_t> vertices;
    GameShaderTable<std::uint16_t> indices16;
    GameShaderTable<std::uint32_t> indices32;
    GameShaderTable<dagor_native::shaders::ShaderVertexChannel> channels;

    explicit GameNativeVertexStreams(NativeGameGlobalVertexDataSource& data)
        : source(data), vertices(data.vertices), indices16(data.indices16), indices32(data.indices32),
          channels(data.channels) {}
    dagor_native::shaders::ShaderVertexStreams view() {
        return {vertices.table,    indices16.table,   indices32.table, source.vertexCount,
                source.property40, source.property44, channels.table,  source.stride};
    }
};
} // namespace lrc::game
