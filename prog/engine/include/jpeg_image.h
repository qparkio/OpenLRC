#pragma once
#include "tga_image.h"

namespace dagor_native::dx9 {
// Both native image libraries use the recovered Dagor FileHandle open/close
// interface. The TGA-named adapter is reused without a second filesystem ABI.
struct JpegRuntime {
    BufferAllocator*& temporary; // 009B6A28, reread on each pool allocation/free
    TgaFiles files;
    void* diagnosticContext = nullptr;
    void (*message)(void*, std::int32_t code, const char* text) = nullptr;
};

Image32Header* LoadJpegFile(JpegRuntime&, const char*, BufferAllocator&); // 0077F3F8
Image8Header* LoadJpegGrayFile(JpegRuntime&, const char*, BufferAllocator&); // 0077F6B8
Image32Header* JpegImageReader(void*, const char*, BufferAllocator&);
// 0077F18C / 0077F140: source is BGRA with a signed byte stride. The file
// wrapper opens with flags 0x16 and always closes an opened descriptor.
bool WriteJpeg(JpegRuntime&, const void*, std::int32_t width, std::int32_t height,
               std::int32_t stride, std::int32_t quality, lrc::foundation::FileHandle&);
bool WriteJpegFile(JpegRuntime&, const void*, std::int32_t width, std::int32_t height,
                   std::int32_t stride, std::int32_t quality, const char*);
} // namespace dagor_native::dx9

