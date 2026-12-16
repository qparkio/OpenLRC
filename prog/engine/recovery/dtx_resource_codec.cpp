#include "dtx_resource_codec.h"

namespace lrc::resources {
namespace {
class PackDtxInput final : public textures::DtxInput {
public:
    explicit PackDtxInput(ResourcePackInput& source) : source_(source) {}
    void Read(void* destination, std::int32_t bytes) override { source_.Read(destination, bytes); }
    std::int32_t Tell() const override { return source_.Tell(); }
    void SeekTo(std::int32_t offset) override { source_.SeekTo(offset); }
    void SeekRelative(std::int32_t delta) override { source_.SeekRelative(delta); }
private:
    ResourcePackInput& source_;
};
}
RawTexture DtxResourceTextureCodec::DecodeTexture(ResourcePackInput& input, std::int32_t bytes,
    std::int32_t quality, std::uint32_t flags, std::int32_t mipLevels, std::int32_t fatal, std::int32_t software) {
    PackDtxInput stream(input); textures::DtxLoadResult result;
    textures::LoadDtx(result, runtime_, stream, bytes, quality, flags, mipLevels,
        static_cast<std::uint8_t>(fatal), static_cast<std::uint8_t>(software));
    return reinterpret_cast<RawTexture>(result.texture);
}
void DtxResourceTextureCodec::DestroyTexture(RawTexture raw) {
    auto* texture = reinterpret_cast<textures::dx9::TextureResourceRecord*>(raw);
    texture->methods->Release(texture);
}
}
