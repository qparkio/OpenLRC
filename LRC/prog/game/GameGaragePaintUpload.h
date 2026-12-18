#pragma once
#include "GameGarageVisualServices.h"
#include "include/native_dxt_encoder.h"
#include <new>
#include <stdexcept>

namespace lrc::game {
namespace garage_paint {
struct Temporary {
    NativeScoreAllocator* heap;
    void* data = nullptr;
    explicit Temporary(NativeScoreAllocator* allocator) : heap(allocator) {}
    Temporary(const Temporary&) = delete;
    Temporary& operator=(const Temporary&) = delete;
    ~Temporary() { if (data) heap->methods->release(heap, data); }
};
inline NativeGarageImage16* halfSize(const NativeGarageImage16& source, Temporary& storage) {
    const int width = source.width / 2, height = source.height / 2;
    if (width <= 0 || height <= 0) throw std::invalid_argument("Invalid paint image size");
    storage.data = storage.heap->methods->allocate(storage.heap, 8 + 4 * width * height);
    if (!storage.data) throw std::bad_alloc();
    auto* out = static_cast<NativeGarageImage16*>(storage.data);
    out->width = static_cast<std::int16_t>(width);
    out->height = static_cast<std::int16_t>(height);
    const auto* pixels = reinterpret_cast<const std::uint32_t*>(&source + 1);
    auto* dst = reinterpret_cast<std::uint32_t*>(out + 1);
    // Each BGRA component is truncated before the four pixels are added.
    const auto quarter = [](std::uint32_t p) { return (p >> 2) & 0x3f3f3f3fu; };
    for (int y = 0; y < height; ++y) {
        const auto* row = pixels + y * 2 * source.width;
        const auto* next = row + source.width;
        for (int x = 0; x < width; ++x) {
            const int i = 2 * x;
            *dst++ = quarter(row[i]) + quarter(row[i+1]) + quarter(next[i]) + quarter(next[i+1]);
        }
    }
    return out;
}

inline void upload(NativeGaragePaintableTexture& paint, bool lowQuality, NativeScoreAllocator* heap) {
    const auto* image = paint.working;
    if (!image) return;
    Temporary half(heap);
    if (lowQuality) image = halfSize(*image, half);
    auto* texture = paint.texture;
    const auto pitch = image->width * 4;
    if (!paint.compressed) {
        texture->methods->update(texture, image + 1, pitch, 0, 1);
        return;
    }

    using namespace dagor_native::textures;
    // A DXT3 block is 4x4. The DDS writer sizes its top level by pixel count.
    if (image->width < 4 || image->height < 4 || (image->width & (image->width - 1)) ||
            (image->height & (image->height - 1)))
        throw std::invalid_argument("Invalid DXT3 paint image size");
    DxtEncoderRuntime encoder{};
    Temporary dds(heap);
    encoder.temporaryAllocator.context = &dds;
    encoder.temporaryAllocator.allocate = [](void* context, std::uint32_t bytes) -> void* {
        auto& buffer = *static_cast<Temporary*>(context);
        auto* data = buffer.heap->methods->allocate(buffer.heap, bytes);
        if (!data) throw std::bad_alloc();
        if (!buffer.data) buffer.data = data; // the DDS precedes the mip scratch buffer
        return data;
    };
    encoder.temporaryAllocator.release = [](void* context, void* buffer) {
        auto* allocator = static_cast<Temporary*>(context)->heap;
        allocator->methods->release(allocator, buffer);
    };
    std::uint32_t bytes = 0;
    auto* data = CompressDxtDds(encoder, DxtCompression::Dxt3, image + 1, pitch, image->width,
                               image->height, 0, &bytes, DxtQuality::FarthestPair);
    if (!data) throw std::bad_alloc();
    texture->methods->updateCompressed(texture, data, bytes, data[7], 0);
}
} // namespace garage_paint
} // namespace lrc::game
