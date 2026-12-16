#pragma once
#include "native_hdr_texture.h"

namespace dagor_native::textures {
struct HdrInput;
struct HdrInputMethods {
    dx9::OpaqueMethod Delete;
    void (LRC_DX9_THISCALL* Read)(HdrInput*,void*,std::uint32_t); //+04, exact read/exception boundary
    dx9::OpaqueMethod TryRead;
    std::int32_t (LRC_DX9_THISCALL* Tell)(HdrInput*); //+0C
    void (LRC_DX9_THISCALL* SeekTo)(HdrInput*,std::int32_t); //+10
};
struct HdrInput {const HdrInputMethods* methods;};
struct RadianceHeader {
    std::uint32_t valid; //bit0 program,bit1 gamma,bit2 exposure
    char program[16];
    float gamma,exposure;
};
//0071FFE4. Preserves exact case/newline matching and partial sscanf outputs.
// Original unterminated127-byte lines read an uninitialized stack byte; such
// input is outside this function's defined parity domain. Read exceptions pass
// through unchanged, as in the original implementation.
std::int32_t ReadRadianceHeader(HdrInput&,std::int32_t& width,std::int32_t& height,RadianceHeader*);
//00720298. Decodes four planar RLE channels, or falls back to raw RGBE tuples.
// Temporary storage uses the original global allocator, even if the caller's
// eventual image allocation belongs to another allocator.
std::int32_t ReadRadiancePixels(HdrInput&,float* rgb,std::int32_t width,std::int32_t height,const dx9::BufferAllocator& temporary);
//0071FEB0. Always seeks to initial Tell()+bytes after an ordinary success or
// failure; the bytes parameter is not a read limit. Exposure/gamma outputs are
// written only after successful decoding. Output dimensions truncate to16 bits.
HdrImageHeader* ReadRadianceImage(HdrInput&,std::int32_t bytes,const dx9::BufferAllocator& imageAllocator,
    const dx9::BufferAllocator& temporary,float exposureGamma[2]);
// Host relocation adapter: context points to the temporary BufferAllocator.
// Install as HdrTextureRuntime.readImage; codecContext must contain that adapter
// if the caller uses this callback directly (or forward from its own context).
HdrImageHeader* RadianceImageReader(void* temporaryAllocator,void* input,std::int32_t bytes,
    const dx9::BufferAllocator& imageAllocator,float exposureGamma[2]);
#if UINTPTR_MAX == 0xffffffffu
static_assert(sizeof(RadianceHeader)==28 && offsetof(RadianceHeader,exposure)==24,"native Radiance metadata");
static_assert(offsetof(HdrInputMethods,Tell)==0xc && offsetof(HdrInputMethods,SeekTo)==0x10,"native input methods");
#endif
} // namespace dagor_native::textures
