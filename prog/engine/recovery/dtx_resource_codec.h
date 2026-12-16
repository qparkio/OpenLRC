#pragma once
#include "dtx_loader.h"
#include "game_resource_factories.h"

namespace lrc::resources {
// Host composition, not an additional original function: the recovered GRP
// factory calls the recovered DTX loader and releases its actual driver object.
class DtxResourceTextureCodec final : public ResourceTextureCodec {
public:
    explicit DtxResourceTextureCodec(textures::DtxRuntime& runtime) : runtime_(runtime) {}
    RawTexture DecodeTexture(ResourcePackInput&, std::int32_t dataSize,
        std::int32_t quality, std::uint32_t flags, std::int32_t mipLevels,
        std::int32_t fatalOnError, std::int32_t software) override;
    void DestroyTexture(RawTexture) override;
private:
    textures::DtxRuntime& runtime_;
};
}
