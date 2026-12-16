#pragma once
#include "native_hdr_decoder.h"
#include "native_dxt_encoder.h"

namespace dagor_native::textures {
// Shared host context for both original codecs. It must outlive every use of
// the connected HDR runtime. In the original process all three allocators
// (HDR image/RGBA, scanline and DXT) refer to IMemAlloc at009B6A28.
struct HdrCodecBindings {
    dx9::BufferAllocator scanlineAllocator;
    DxtEncoderRuntime* dxtEncoder=nullptr;
};
// Relocation/composition glue; not an additional claimed original function.
// Installs both actual recovered bodies without making codecContext carry two
// incompatible pointer types. Caller configures the explicit allocator/driver
// dependencies and retains the lifetime of bindings and its DXT runtime.
void ConnectHdrCodecs(HdrTextureRuntime&,HdrCodecBindings&);
} //namespace dagor_native::textures
