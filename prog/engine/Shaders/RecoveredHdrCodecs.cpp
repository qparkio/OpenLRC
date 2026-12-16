#include "../include/native_hdr_codecs.h"

namespace dagor_native::textures {
namespace {
HdrImageHeader* ReadImage(void* context,void* input,std::int32_t bytes,
    const dx9::BufferAllocator& imageAllocator,float exposureGamma[2]) {
    auto& bindings=*static_cast<HdrCodecBindings*>(context);
    return ReadRadianceImage(*static_cast<HdrInput*>(input),bytes,imageAllocator,
        bindings.scanlineAllocator,exposureGamma);
}
const std::uint32_t* Compress(void* context,std::int32_t mode,const void* pixels,
    std::int32_t pitch,std::int32_t width,std::int32_t height,std::int32_t levels,
    std::uint32_t* bytes,std::int32_t quality) {
    auto& bindings=*static_cast<HdrCodecBindings*>(context);
    return CompressDxtDds(*bindings.dxtEncoder,static_cast<DxtCompression>(mode),
        pixels,pitch,width,height,levels,bytes,static_cast<DxtQuality>(quality));
}
}
void ConnectHdrCodecs(HdrTextureRuntime& hdr,HdrCodecBindings& bindings) {
    hdr.codecContext=&bindings;hdr.readImage=ReadImage;hdr.compressDxt=Compress;
}
} //namespace dagor_native::textures
