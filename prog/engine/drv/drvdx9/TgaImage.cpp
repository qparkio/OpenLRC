#define _CRT_SECURE_NO_WARNINGS
#include "../../include/tga_image.h"
#include <algorithm>
#include <cstring>
#include <cstdio>

namespace dagor_native::dx9 {
namespace {
// The native decoder trusts dimensions and packet lengths. The host boundary
// below prevents writes outside the allocations on corrupt images, without
// changing reads, pixels or callback ordering in the native valid domain.
struct TgaMemoryBoundary {};

std::uint32_t ExpandPixel(const std::uint8_t* source, unsigned bytes) {
    switch (bytes) {
    case 1:
        return std::uint32_t(source[0]) * 0x01010101u;
    case 2: {
        const auto word = std::uint32_t(source[0]) | (std::uint32_t(source[1]) << 8);
        return ((word << 3) & 0xf8) | (((word >> 2) & 0xf8) << 8)
             | (((word >> 7) & 0xf8) << 16) | 0xff000000u;
    }
    case 3:
        return std::uint32_t(source[0]) | (std::uint32_t(source[1]) << 8)
             | (std::uint32_t(source[2]) << 16) | 0xff000000u;
    default:
        std::uint32_t pixel;
        std::memcpy(&pixel, source, sizeof(pixel));
        return pixel;
    }
}

void WritePixel(Image32Header* image, std::uint32_t allocationSize,
                std::int64_t offset, std::uint32_t pixel) {
    if (offset < 4 || offset + 4 > allocationSize) throw TgaMemoryBoundary{};
    std::memcpy(reinterpret_cast<std::uint8_t*>(image) + offset, &pixel, sizeof(pixel));
}

void ReadFileInput(void* context, void* data, std::int32_t bytes) {
    static_cast<lrc::foundation::FileInput*>(context)->Read(data, bytes);
}
void SeekFileInput(void* context, std::int32_t bytes) {
    static_cast<lrc::foundation::FileInput*>(context)->SeekRelative(bytes);
}

bool SupportedPixels(const TgaHeader& header) {
    if (header.imageType == 2 || header.imageType == 10)
        return header.pixelBits == 16 || header.pixelBits == 24 || header.pixelBits == 32;
    return (header.imageType == 3 || header.imageType == 11) && header.pixelBits == 8;
}

std::uint8_t GrayPixel(const std::uint8_t* source, unsigned bytes) {
    if (bytes == 1) return source[0];
    const auto color = ExpandPixel(source, bytes);
    return static_cast<std::uint8_t>(((color & 255) + ((color >> 8) & 255) + ((color >> 16) & 255)) / 3);
}

void WriteGrayPixel(Image8Header* image, std::uint32_t allocationSize,
                    std::int64_t offset, std::uint8_t value) {
    if (offset < 4 || offset >= allocationSize) throw TgaMemoryBoundary{};
    reinterpret_cast<std::uint8_t*>(image)[offset] = value;
}
} // namespace

TgaInput TgaInputFromFile(lrc::foundation::FileInput& file) {
    return {&file, ReadFileInput, SeekFileInput};
}

bool ReadTgaHeader(TgaImageRuntime& runtime, TgaInput input) {
    auto& header = runtime.header;
    try {
        input.read(input.context, &header, sizeof(header));
        if (header.idLength) input.seekRelative(input.context, header.idLength);
        if (header.colorMapLength)
            input.seekRelative(input.context, header.colorMapLength * ((header.colorMapBits + 7) / 8));
        return true;
    } catch (...) {
        return false;
    }
}

Image32Header* ReadTgaImage(TgaImageRuntime& runtime, TgaInput input, BufferAllocator& owner) {
    auto& header = runtime.header;
    if (!ReadTgaHeader(runtime, input)) return nullptr;
    if (!SupportedPixels(header)) return nullptr;

    const unsigned pixelBytes = header.pixelBits / 8;
    const std::uint32_t allocationSize = std::uint32_t(header.width) * 4u * std::uint32_t(header.height) + 4u;
    auto* image = static_cast<Image32Header*>(owner.allocate(owner.context, allocationSize));
    if (!image) return nullptr;
    image->width = header.width;
    image->height = header.height;

    const std::uint32_t rowBytes = std::uint32_t(header.width) * pixelBytes;
    auto* temporary = runtime.temporary;
    auto* row = static_cast<std::uint8_t*>(temporary->allocate(temporary->context, rowBytes));
    if (!row) {
        owner.release(owner.context, image);
        return nullptr;
    }

    try {
        if (header.width < 0 || header.height < 0) throw TgaMemoryBoundary{};
        std::int64_t destination = 4;
        if (!(header.descriptor & 0x20))
            destination += std::int64_t(header.height - 1) * header.width * 4;
        while (header.height != 0) {
            if (!(header.imageType & 8)) {
                const std::int32_t bytes = header.width * std::int32_t(pixelBytes);
                if (bytes < 0 || std::uint32_t(bytes) > rowBytes) throw TgaMemoryBoundary{};
                input.read(input.context, row, bytes);
                for (std::int32_t x = 0; x < header.width; ++x) {
                    if (std::uint32_t(x + 1) * pixelBytes > rowBytes) throw TgaMemoryBoundary{};
                    WritePixel(image, allocationSize, destination + std::int64_t(x) * 4,
                               ExpandPixel(row + x * pixelBytes, pixelBytes));
                }
            } else {
                std::int32_t completed = 0;
                std::int64_t output = destination;
                while (completed < header.width) {
                    std::uint8_t packet = 0;
                    input.read(input.context, &packet, 1);
                    const unsigned count = (packet & 0x7f) + 1;
                    if (packet & 0x80) {
                        std::uint8_t encoded[4];
                        input.read(input.context, encoded, pixelBytes);
                        const auto pixel = ExpandPixel(encoded, pixelBytes);
                        completed += count;
                        for (unsigned i = 0; i < count; ++i, output += 4)
                            WritePixel(image, allocationSize, output, pixel);
                    } else {
                        const unsigned bytes = count * pixelBytes;
                        if (bytes > rowBytes) throw TgaMemoryBoundary{};
                        input.read(input.context, row, bytes);
                        completed += count;
                        for (unsigned i = 0; i < count; ++i, output += 4)
                            WritePixel(image, allocationSize, output, ExpandPixel(row + i * pixelBytes, pixelBytes));
                    }
                }
            }

            if (header.descriptor & 0x10) {
                if (destination < 4 || destination + std::int64_t(header.width) * 4 > allocationSize)
                    throw TgaMemoryBoundary{};
                auto* pixels = reinterpret_cast<std::uint32_t*>(reinterpret_cast<std::uint8_t*>(image) + destination);
                for (std::int32_t a = 0, b = header.width - 1; a < b; ++a, --b) std::swap(pixels[a], pixels[b]);
            }
            const std::int32_t stride = header.width * 4;
            destination += (header.descriptor & 0x20) ? stride : -stride;
            header.height = static_cast<std::int16_t>(std::uint16_t(header.height) - 1);
        }
        temporary = runtime.temporary;
        temporary->release(temporary->context, row);
        return image;
    } catch (...) {
        temporary = runtime.temporary;
        temporary->release(temporary->context, row);
        owner.release(owner.context, image);
        return nullptr;
    }
}

TgaFiles TgaFilesFromRegistry(lrc::foundation::FileSystemRegistry& registry) {
    return {&registry,
        [](void* context, const char* name, std::uint32_t flags) {
            return static_cast<lrc::foundation::FileSystemRegistry*>(context)->Open(name, flags);
        },
        [](void* context, lrc::foundation::FileHandle* file) {
            return static_cast<lrc::foundation::FileSystemRegistry*>(context)->Close(file);
        }};
}

Image32Header* LoadTgaFile(TgaFileRuntime& runtime, const char* name, BufferAllocator& owner) {
    auto* handle = runtime.files.open(runtime.files.context, name, 0x11);
    if (!handle) return nullptr;
    lrc::foundation::FileInput file(handle);
    try {
        auto* image = ReadTgaImage(runtime.decoder, TgaInputFromFile(file), owner);
        runtime.files.close(runtime.files.context, handle);
        return image;
    } catch (...) {
        runtime.files.close(runtime.files.context, handle);
        throw;
    }
}

Image32Header* TgaImageReader(void* context, const char* name, BufferAllocator& owner) {
    return LoadTgaFile(*static_cast<TgaFileRuntime*>(context), name, owner);
}

bool ReadTgaFileHeader(TgaImageRuntime& runtime, lrc::foundation::FileHandle& file) {
    auto& header = runtime.header;
    if (lrc::foundation::ReadFile(file, &header, sizeof(header)) != sizeof(header)) return false;
    if (header.idLength && lrc::foundation::SeekFile(file, header.idLength, 1) == -1) return false;
    if (header.colorMapLength && lrc::foundation::SeekFile(file,
        header.colorMapLength * ((header.colorMapBits + 7) / 8), 1) == -1) return false;
    return true;
}

Image8Header* LoadTgaGrayFile(TgaFileRuntime& runtime, const char* name, BufferAllocator& owner) {
    auto* file = runtime.files.open(runtime.files.context, name, 1);
    if (!file) return nullptr;
    const auto close = [&] { runtime.files.close(runtime.files.context, file); };
    auto& header = runtime.decoder.header;
    if (!ReadTgaFileHeader(runtime.decoder, *file) || !SupportedPixels(header)) {
        close();
        return nullptr;
    }

    const unsigned pixelBytes = header.pixelBits / 8;
    const std::uint32_t allocationSize = std::uint32_t(header.width) * std::uint32_t(header.height) + 4u;
    auto* image = static_cast<Image8Header*>(owner.allocate(owner.context, allocationSize));
    if (!image) {
        close();
        return nullptr;
    }
    image->width = header.width;
    image->height = header.height;
    const std::uint32_t rowBytes = std::uint32_t(header.width) * pixelBytes;
    auto* temporary = runtime.decoder.temporary;
    auto* row = static_cast<std::uint8_t*>(temporary->allocate(temporary->context, rowBytes));
    if (!row) {
        owner.release(owner.context, image);
        close();
        return nullptr;
    }
    const auto releaseRow = [&] {
        auto* allocator = runtime.decoder.temporary;
        allocator->release(allocator->context, row);
    };
    const auto fail = [&]() -> Image8Header* {
        releaseRow();
        owner.release(owner.context, image);
        close();
        return nullptr;
    };
    const auto read = [&](void* data, std::int32_t bytes) {
        return lrc::foundation::ReadFile(*file, data, bytes) == bytes;
    };

    // The direct-file grayscale routine uses checked read counts, not the
    // throwing IGenLoad contract. Its cleanup order is row, image, file.
    try {
        if (header.width < 0 || header.height < 0) throw TgaMemoryBoundary{};
        std::int64_t destination = 4;
        if (!(header.descriptor & 0x20)) destination += std::int64_t(header.height - 1) * header.width;
        while (header.height != 0) {
            if (!(header.imageType & 8)) {
                const auto bytes = header.width * std::int32_t(pixelBytes);
                if (bytes < 0 || std::uint32_t(bytes) > rowBytes) throw TgaMemoryBoundary{};
                if (!read(row, bytes)) return fail();
                for (std::int32_t x = 0; x < header.width; ++x)
                    WriteGrayPixel(image, allocationSize, destination + x, GrayPixel(row + x * pixelBytes, pixelBytes));
            } else {
                std::int32_t completed = 0;
                auto output = destination;
                while (completed < header.width) {
                    std::uint8_t packet = 0;
                    if (!read(&packet, 1)) return fail();
                    const unsigned count = (packet & 127) + 1;
                    completed += count;
                    if (packet & 128) {
                        std::uint8_t encoded[4];
                        if (!read(encoded, pixelBytes)) return fail();
                        const auto gray = GrayPixel(encoded, pixelBytes);
                        for (unsigned i = 0; i < count; ++i)
                            WriteGrayPixel(image, allocationSize, output++, gray);
                    } else {
                        const unsigned bytes = count * pixelBytes;
                        if (bytes > rowBytes) throw TgaMemoryBoundary{};
                        if (!read(row, bytes)) return fail();
                        for (unsigned i = 0; i < count; ++i)
                            WriteGrayPixel(image, allocationSize, output++, GrayPixel(row + i * pixelBytes, pixelBytes));
                    }
                }
            }
            if (header.descriptor & 0x10) {
                if (destination < 4 || destination + header.width > allocationSize) throw TgaMemoryBoundary{};
                auto* pixels = reinterpret_cast<std::uint8_t*>(image) + destination;
                for (std::int32_t a = 0, b = header.width - 1; a < b; ++a, --b) std::swap(pixels[a], pixels[b]);
            }
            destination += (header.descriptor & 0x20) ? header.width : -header.width;
            header.height = static_cast<std::int16_t>(std::uint16_t(header.height) - 1);
        }
    } catch (const TgaMemoryBoundary&) {
        // Explicit host memory boundary; the native routine can overrun its
        // allocations on malformed dimensions or packets instead of returning.
        return fail();
    }
    releaseRow();
    close();
    return image;
}

TgaOutputFiles StdioTgaOutputFiles() {
    return {nullptr,
        [](void*, const char* name, const char* mode) -> void* { return std::fopen(name, mode); },
        [](void*, const void* data, std::size_t size, std::size_t count, void* file) {
            return std::fwrite(data, size, count, static_cast<std::FILE*>(file));
        },
        [](void*, void* file) { return std::fclose(static_cast<std::FILE*>(file)); }};
}

bool WriteTgaFile(TgaOutputFiles files, const char* name, const void* pixels,
                 std::int32_t width, std::int32_t height, std::int32_t stride) {
    if (!pixels) return false;
    void* file = files.open(files.context, name, "wb");
    if (!file) return false;
    constexpr std::uint8_t prefix[12]{0, 0, 2, 0, 0, 0, 0, 0, 0, 0, 0, 0}; // 00A051B8
    constexpr std::uint8_t suffix[2]{32, 8}; // 00A051C8
    const auto narrowWidth = static_cast<std::uint16_t>(width);
    const auto narrowHeight = static_cast<std::uint16_t>(height);
    bool written = files.write(files.context, prefix, 12, 1, file) == 1
        && files.write(files.context, &narrowWidth, 2, 1, file) == 1
        && files.write(files.context, &narrowHeight, 2, 1, file) == 1
        && files.write(files.context, suffix, 2, 1, file) == 1;
    // Address arithmetic is only evaluated when there is a row to write. The
    // original computes an unused wrapping pointer for zero/negative heights.
    if (height > 0) {
        const auto* row = static_cast<const std::uint8_t*>(pixels) + std::int64_t(height - 1) * stride;
        const std::uint32_t bytes = std::uint32_t(width) * 4u;
        for (std::int32_t y = 0; written && y < height; ++y) {
            written = files.write(files.context, row, bytes, 1, file) == 1;
            if (y + 1 < height) row -= stride;
        }
    }
    return files.close(files.context, file) == 0 && written;
}
} // namespace dagor_native::dx9
