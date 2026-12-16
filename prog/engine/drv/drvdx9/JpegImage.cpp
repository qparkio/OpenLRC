#define _CRT_SECURE_NO_WARNINGS
#include "../../include/jpeg_image.h"
#include <csetjmp>
#include <cstdio>
#include <cstring>
#include <type_traits>

extern "C" {
#define JPEG_INTERNALS
#include "../../recovery/vendor/jpeg-6/jpeglib.h"
#include "../../recovery/vendor/jpeg-6/jerror.h"
#include "../../recovery/vendor/jpeg-6/jmemsys.h"
}

namespace dagor_native::dx9 {
namespace {
static_assert(sizeof(jpeg_decompress_struct) == 0x1d0);
static_assert(sizeof(jpeg_compress_struct) == 0x168);
static_assert(sizeof(jpeg_error_mgr) == 0x84);
static_assert(offsetof(jpeg_decompress_struct, num_components) == 0x20);
static_assert(offsetof(jpeg_decompress_struct, output_width) == 0x70);
static_assert(offsetof(jpeg_decompress_struct, output_scanline) == 0x8c);
static_assert(offsetof(jpeg_compress_struct, next_scanline) == 0xd8);

struct ErrorState {
    jpeg_error_mgr methods;
    std::jmp_buf jump;
    JpegRuntime* runtime;
};

JpegRuntime& Runtime(j_common_ptr common) {
    return *reinterpret_cast<ErrorState*>(common->err)->runtime;
}

void* AllocateImage(BufferAllocator& allocator, std::uint32_t bytes) { // 0077F394
    return allocator.allocate(allocator.context, bytes);
}
void ReleaseImage(BufferAllocator& allocator, void* image) { // 0077F3A0
    allocator.release(allocator.context, image);
}
void* AllocatePool(JpegRuntime& runtime, std::uint32_t bytes) { // 0077F3D8
    auto* allocator = runtime.temporary;
    return allocator->allocate(allocator->context, bytes);
}
void ReleasePool(JpegRuntime& runtime, void* memory) { // 0077F3E8
    auto* allocator = runtime.temporary;
    allocator->release(allocator->context, memory);
}

void DecodeError(j_common_ptr common) { // 0077F960
    std::longjmp(reinterpret_cast<ErrorState*>(common->err)->jump, 1);
}

void EncodeError(j_common_ptr common) { // 0077F3AC
    char discarded[JMSG_LENGTH_MAX];
    common->err->format_message(common, discarded);
    std::longjmp(reinterpret_cast<ErrorState*>(common->err)->jump, 1);
}

void OutputMessage(j_common_ptr common) {
    // 0077F978 uses the same IJG format_message and then fprintf(stderr).
    char text[JMSG_LENGTH_MAX];
    common->err->format_message(common, text);
    auto& runtime = Runtime(common);
    if (runtime.message) runtime.message(runtime.diagnosticContext, common->err->msg_code, text);
    else std::fprintf(stderr, "%s\n", text);
}

struct Source {
    jpeg_source_mgr methods;
    lrc::foundation::FileHandle* file;
    JOCTET* buffer;
    boolean firstRead;
};
static_assert(sizeof(Source) == 0x28);

void InitializeSource(j_decompress_ptr decoder) { // 00780CB0
    reinterpret_cast<Source*>(decoder->src)->firstRead = TRUE;
}

boolean FillSource(j_decompress_ptr decoder) { // 00780B24
    auto& source = *reinterpret_cast<Source*>(decoder->src);
    // The original compares this as unsigned. A negative filesystem read
    // result therefore remains a large unsigned count, not EOF.
    auto count = static_cast<std::uint32_t>(lrc::foundation::ReadFile(*source.file, source.buffer, 4096));
    if (!count) {
        if (source.firstRead) ERREXIT(decoder, JERR_INPUT_EMPTY);
        WARNMS(decoder, JWRN_JPEG_EOF);
        source.buffer[0] = 0xff;
        source.buffer[1] = JPEG_EOI;
        count = 2;
    }
    source.methods.next_input_byte = source.buffer;
    source.methods.bytes_in_buffer = count;
    source.firstRead = FALSE;
    return TRUE;
}

void SkipSource(j_decompress_ptr decoder, long bytes) { // 00780B94
    auto& source = *reinterpret_cast<Source*>(decoder->src);
    if (bytes <= 0) return;
    while (bytes > static_cast<long>(source.methods.bytes_in_buffer)) {
        bytes -= static_cast<long>(source.methods.bytes_in_buffer);
        FillSource(decoder);
    }
    source.methods.next_input_byte += static_cast<std::uint32_t>(bytes);
    source.methods.bytes_in_buffer -= static_cast<std::uint32_t>(bytes);
}

void FinishSource(j_decompress_ptr) {} // shared native return-only body 00453994

void SetSource(j_decompress_ptr decoder, lrc::foundation::FileHandle& file) { // 00780C48
    if (!decoder->src) {
        decoder->src = static_cast<jpeg_source_mgr*>(decoder->mem->alloc_small(
            reinterpret_cast<j_common_ptr>(decoder), JPOOL_PERMANENT, sizeof(Source)));
        auto& source = *reinterpret_cast<Source*>(decoder->src);
        source.buffer = static_cast<JOCTET*>(decoder->mem->alloc_small(
            reinterpret_cast<j_common_ptr>(decoder), JPOOL_PERMANENT, 4096));
    }
    auto& source = *reinterpret_cast<Source*>(decoder->src);
    source.methods.init_source = InitializeSource;
    source.methods.fill_input_buffer = FillSource;
    source.methods.skip_input_data = SkipSource;
    source.methods.resync_to_restart = jpeg_resync_to_restart;
    source.methods.term_source = FinishSource;
    source.file = &file;
    source.methods.bytes_in_buffer = 0;
    source.methods.next_input_byte = nullptr;
}

struct Destination {
    jpeg_destination_mgr methods;
    lrc::foundation::FileHandle* file;
    JOCTET* buffer;
};
static_assert(sizeof(Destination) == 0x1c);

void InitializeDestination(j_compress_ptr encoder) { // 0077FD98
    auto& destination = *reinterpret_cast<Destination*>(encoder->dest);
    destination.buffer = static_cast<JOCTET*>(encoder->mem->alloc_small(
        reinterpret_cast<j_common_ptr>(encoder), JPOOL_IMAGE, 4096));
    destination.methods.next_output_byte = destination.buffer;
    destination.methods.free_in_buffer = 4096;
}

boolean FlushDestination(j_compress_ptr encoder) { // 0077FCE4
    auto& destination = *reinterpret_cast<Destination*>(encoder->dest);
    if (lrc::foundation::WriteFile(*destination.file, destination.buffer, 4096) != 4096)
        ERREXIT(encoder, JERR_FILE_WRITE);
    destination.methods.next_output_byte = destination.buffer;
    destination.methods.free_in_buffer = 4096;
    return TRUE;
}

void FinishDestination(j_compress_ptr encoder) { // 0077FD28: no CRT fflush/ferror
    auto& destination = *reinterpret_cast<Destination*>(encoder->dest);
    const std::uint32_t count = 4096u - static_cast<std::uint32_t>(destination.methods.free_in_buffer);
    if (count && static_cast<std::uint32_t>(lrc::foundation::WriteFile(*destination.file, destination.buffer,
        static_cast<std::int32_t>(count))) != count) ERREXIT(encoder, JERR_FILE_WRITE);
}

void SetDestination(j_compress_ptr encoder, lrc::foundation::FileHandle& file) { // 0077FD60
    if (!encoder->dest)
        encoder->dest = static_cast<jpeg_destination_mgr*>(encoder->mem->alloc_small(
            reinterpret_cast<j_common_ptr>(encoder), JPOOL_PERMANENT, sizeof(Destination)));
    auto& destination = *reinterpret_cast<Destination*>(encoder->dest);
    destination.methods.init_destination = InitializeDestination;
    destination.methods.empty_output_buffer = FlushDestination;
    destination.methods.term_destination = FinishDestination;
    destination.file = &file;
}

// Only POD locals are live across these legacy longjmp boundaries. There are
// no C++ destructors to skip; the explicit native cleanup remains below.
#pragma warning(push)
#pragma warning(disable: 4611)
template<bool Grayscale>
auto* LoadImage(JpegRuntime& runtime, const char* name, BufferAllocator& owner) {
    using Header = std::conditional_t<Grayscale, Image8Header, Image32Header>;
    auto* file = runtime.files.open(runtime.files.context, name, 1);
    if (!file) return static_cast<Header*>(nullptr);
    jpeg_decompress_struct decoder;
    ErrorState error;
    decoder.err = jpeg_std_error(&error.methods);
    error.runtime = &runtime;
    error.methods.error_exit = DecodeError;
    error.methods.output_message = OutputMessage;
    if (setjmp(error.jump)) {
        jpeg_destroy_decompress(&decoder);
        runtime.files.close(runtime.files.context, file);
        // Original longjmp branch releases codec pools, but does not free an
        // output image allocated before a later decoding error.
        return static_cast<Header*>(nullptr);
    }
    jpeg_create_decompress(&decoder);
    SetSource(&decoder, *file);
    jpeg_read_header(&decoder, TRUE);
    jpeg_start_decompress(&decoder);
    auto rows = decoder.mem->alloc_sarray(reinterpret_cast<j_common_ptr>(&decoder), JPOOL_IMAGE,
                                          decoder.output_width * 4u, 1);
    const std::uint32_t bytes = decoder.output_width * decoder.output_height * (Grayscale ? 1u : 4u) + 4u;
    auto* image = static_cast<Header*>(AllocateImage(owner, bytes));
    if (image) {
        image->width = static_cast<std::int16_t>(decoder.output_width);
        image->height = static_cast<std::int16_t>(decoder.output_height);
        auto* output = reinterpret_cast<std::uint8_t*>(image) + 4;
        while (decoder.output_scanline < decoder.output_height) {
            jpeg_read_scanlines(&decoder, rows, 1);
            auto* input = rows[0];
            const int components = decoder.num_components; // input, not output_components
            if (components != 1 && components != 3 && components != 4) continue;
            for (std::int32_t x = 0; x < image->width; ++x) {
                if constexpr (Grayscale) {
                    *output++ = components == 1 ? input[0] : static_cast<std::uint8_t>((unsigned(input[0]) + input[1] + input[2]) / 3);
                } else {
                    output[0] = components == 1 ? input[0] : input[2];
                    output[1] = components == 1 ? input[0] : input[1];
                    output[2] = input[0];
                    output[3] = components == 4 ? input[3] : 255;
                    output += 4;
                }
                input += components;
            }
        }
    }
    // The native allocation-failure path still calls finish_decompress before
    // destroy; a real IJG error can consequently take the longjmp branch.
    jpeg_finish_decompress(&decoder);
    jpeg_destroy_decompress(&decoder);
    runtime.files.close(runtime.files.context, file);
    return image;
}
} // namespace

Image32Header* LoadJpegFile(JpegRuntime& runtime, const char* name, BufferAllocator& owner) {
    return LoadImage<false>(runtime, name, owner);
}
Image8Header* LoadJpegGrayFile(JpegRuntime& runtime, const char* name, BufferAllocator& owner) {
    return LoadImage<true>(runtime, name, owner);
}
Image32Header* JpegImageReader(void* context, const char* name, BufferAllocator& owner) {
    return LoadJpegFile(*static_cast<JpegRuntime*>(context), name, owner);
}

bool WriteJpeg(JpegRuntime& runtime, const void* pixels, std::int32_t width, std::int32_t height,
               std::int32_t stride, std::int32_t quality, lrc::foundation::FileHandle& file) {
    auto* allocator = runtime.temporary;
    auto* row = static_cast<std::uint8_t*>(AllocateImage(*allocator, std::uint32_t(width) * 3u));
    if (!row) return false;
    jpeg_compress_struct encoder;
    ErrorState error;
    encoder.err = jpeg_std_error(&error.methods);
    error.runtime = &runtime;
    error.methods.error_exit = EncodeError;
    error.methods.output_message = OutputMessage;
    if (setjmp(error.jump)) {
        jpeg_destroy_compress(&encoder);
        // The original error branch also leaves this separately allocated row
        // owned by its allocator. Preserve and document that behavior.
        return false;
    }
    jpeg_create_compress(&encoder);
    SetDestination(&encoder, file);
    encoder.in_color_space = JCS_RGB;
    encoder.image_width = static_cast<JDIMENSION>(width);
    encoder.image_height = static_cast<JDIMENSION>(height);
    encoder.input_components = 3;
    jpeg_set_defaults(&encoder);
    encoder.data_precision = 8;
    encoder.arith_code = FALSE;
    encoder.optimize_coding = FALSE;
    encoder.CCIR601_sampling = FALSE;
    jpeg_set_quality(&encoder, quality, TRUE);
    jpeg_default_colorspace(&encoder); // 00780384 selects YCbCr for RGB input
    jpeg_start_compress(&encoder, TRUE);
    auto* source = static_cast<const std::uint8_t*>(pixels);
    while (encoder.next_scanline < encoder.image_height) {
        for (std::int32_t x = 0; x < width; ++x) {
            row[x * 3] = source[x * 4 + 2];
            row[x * 3 + 1] = source[x * 4 + 1];
            row[x * 3 + 2] = source[x * 4];
        }
        if (encoder.next_scanline + 1 < encoder.image_height) source += stride;
        JSAMPROW scanline = row;
        jpeg_write_scanlines(&encoder, &scanline, 1);
    }
    allocator = runtime.temporary;
    ReleaseImage(*allocator, row);
    jpeg_finish_compress(&encoder);
    jpeg_destroy_compress(&encoder);
    return true;
}
#pragma warning(pop)

bool WriteJpegFile(JpegRuntime& runtime, const void* pixels, std::int32_t width, std::int32_t height,
                   std::int32_t stride, std::int32_t quality, const char* name) {
    auto* file = runtime.files.open(runtime.files.context, name, 0x16);
    if (!file) return false;
    const bool result = WriteJpeg(runtime, pixels, width, height, stride, quality, *file);
    runtime.files.close(runtime.files.context, file);
    return result;
}
} // namespace dagor_native::dx9

// IJG's system-memory platform uses the same current Dagor allocator as the
// native 0077F3D8/0077F3E8 helpers. No malloc/free replacement codec is used.
extern "C" {
void* jpeg_get_small(j_common_ptr common, std::size_t bytes) {
    return dagor_native::dx9::AllocatePool(dagor_native::dx9::Runtime(common), static_cast<std::uint32_t>(bytes));
}
void jpeg_free_small(j_common_ptr common, void* memory, std::size_t) {
    dagor_native::dx9::ReleasePool(dagor_native::dx9::Runtime(common), memory);
}
void* jpeg_get_large(j_common_ptr common, std::size_t bytes) { return jpeg_get_small(common, bytes); }
void jpeg_free_large(j_common_ptr common, void* memory, std::size_t bytes) { jpeg_free_small(common, memory, bytes); }
long jpeg_mem_available(j_common_ptr, long, long maximum, long) { return maximum; }
void jpeg_open_backing_store(j_common_ptr common, backing_store_ptr, long) { ERREXIT(common, JERR_NO_BACKING_STORE); }
long jpeg_mem_init(j_common_ptr) { return 0; }
void jpeg_mem_term(j_common_ptr) {}
}
