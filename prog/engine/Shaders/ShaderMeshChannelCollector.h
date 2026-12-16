#pragma once
#include "MaterialMeshChannels.h"

namespace dagor_native::shaders {

class ShaderMeshChannelCollector final : public MaterialMeshChannelConsumer {
public:
    explicit ShaderMeshChannelCollector(lrc::foundation::ContainerAllocator*& temporary);
    ~ShaderMeshChannelCollector() override;
    void Add(std::int32_t, std::int32_t, std::int32_t, std::int32_t,
             std::int32_t, std::int32_t) override; // actual 00647784
    void ResetCounts() noexcept;

    ShaderValueTable<MaterialMeshChannel> channels;
    ShaderValueTable<ShaderVertexChannel> vertexChannels;
};

class ShaderMeshChannelCollectorBoundary final : public std::runtime_error {
public:
    ShaderMeshChannelCollectorBoundary()
        : std::runtime_error("native channel collector reaches invalid storage") {}
};

} // namespace dagor_native::shaders
