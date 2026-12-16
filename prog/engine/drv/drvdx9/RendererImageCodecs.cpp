#include "../../include/renderer_image_codecs.h"

namespace dagor_native::dx9 {
namespace {
Image32Header* ReadTga(void* context, const char* name, BufferAllocator& allocator) {
    return LoadTgaFile(static_cast<RendererImageCodecs*>(context)->tga, name, allocator);
}
Image32Header* ReadJpeg(void* context, const char* name, BufferAllocator& allocator) {
    return LoadJpegFile(static_cast<RendererImageCodecs*>(context)->jpeg, name, allocator);
}
}
RendererImageReaders RendererImageCodecs::Readers() noexcept { return {this, ReadTga, ReadJpeg}; }
}
