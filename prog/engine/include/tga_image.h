#pragma once
#include "native_dx9_texture_pixels.h"
#include "../recovery/foundation_file_streams.h"
#include "../recovery/foundation_vfs.h"

namespace dagor_native::dx9 {
#pragma pack(push, 1)
struct TgaHeader {
    std::uint8_t idLength, colorMapType, imageType;
    std::uint16_t colorMapFirst, colorMapLength;
    std::uint8_t colorMapBits;
    std::uint16_t originX, originY;
    std::int16_t width, height;
    std::uint8_t pixelBits, descriptor;
};
#pragma pack(pop)
static_assert(sizeof(TgaHeader) == 18 && offsetof(TgaHeader, width) == 12);

// Semantic adapters for the native IGenLoad +04 Read and +14 SeekRelative.
// The existing FileInput implementation supplies both operations directly.
struct TgaInput {
    void* context;
    void (*read)(void*, void*, std::int32_t);
    void (*seekRelative)(void*, std::int32_t);
};
TgaInput TgaInputFromFile(lrc::foundation::FileInput&);

struct TgaImageRuntime {
    TgaHeader& header; // mutable shared scratch at 009B24C8; height counts down
    BufferAllocator*& temporary; // 009B6A28, reloaded for release
};
bool ReadTgaHeader(TgaImageRuntime&, TgaInput); // 0071570C, catch landing 007157A7
Image32Header* ReadTgaImage(TgaImageRuntime&, TgaInput, BufferAllocator&); // 007150A0

struct TgaFiles {
    void* context;
    lrc::foundation::FileHandle* (*open)(void*, const char*, std::uint32_t);
    bool (*close)(void*, lrc::foundation::FileHandle*);
};
TgaFiles TgaFilesFromRegistry(lrc::foundation::FileSystemRegistry&);
struct TgaFileRuntime {
    TgaImageRuntime& decoder;
    TgaFiles files;
};
Image32Header* LoadTgaFile(TgaFileRuntime&, const char*, BufferAllocator&); // 00714F7C
// Direct RendererImageReaders::tga callback. Its context is TgaFileRuntime*.
Image32Header* TgaImageReader(void*, const char*, BufferAllocator&);

// TexImage8 uses the same four-byte dimension header, followed by one byte per
// pixel. This is the distinct grayscale loader, not an alias of TexImage32.
struct Image8Header { std::int16_t width, height; };
static_assert(sizeof(Image8Header) == 4);
bool ReadTgaFileHeader(TgaImageRuntime&, lrc::foundation::FileHandle&); // 007157D0
Image8Header* LoadTgaGrayFile(TgaFileRuntime&, const char*, BufferAllocator&); // 00715840

// These callbacks adapt the original CRT fopen/fwrite/fclose calls. They are
// intentionally separate from the Dagor FileHandle/VFS interface above.
struct TgaOutputFiles {
    void* context;
    void* (*open)(void*, const char*, const char* mode);
    std::size_t (*write)(void*, const void*, std::size_t size, std::size_t count, void* file);
    int (*close)(void*, void* file);
};
TgaOutputFiles StdioTgaOutputFiles();
// 00715E3C. Input is top-down BGRA with a signed byte stride. Native output is
// bottom-up, 32-bit, eight alpha bits. A short write or a failed close returns false.
bool WriteTgaFile(TgaOutputFiles, const char*, const void* pixels,
                 std::int32_t width, std::int32_t height, std::int32_t stride);
} // namespace dagor_native::dx9
