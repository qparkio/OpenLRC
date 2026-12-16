#pragma once
#include "renderer_bootstrap.h"
#include "jpeg_image.h"

namespace dagor_native::dx9 {
// Composition of the recovered decoders behind RendererImageReaders' shared
// context. Own this adapter for as long as the returned callbacks are used.
// It adds no native entrypoint and invents no alternate image format policy.
struct RendererImageCodecs {
    TgaFileRuntime& tga;
    JpegRuntime& jpeg;
    RendererImageReaders Readers() noexcept;
};
}
