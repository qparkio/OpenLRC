#include "dtx_async.h"
#include <cstring>

namespace lrc::textures {
namespace {
constexpr const char* SourceFile = "../..\\prog/engine/core\\dtx_load.cpp";

void Release(DtxRuntime& runtime, void* memory) {
    auto& allocator = runtime.hdr.temporaryAllocator;
    allocator.release(allocator.context, memory);
}

void Report(DtxRuntime& runtime, DtxFailure failure, std::uint32_t detail = 0) {
    if (runtime.report)
        runtime.report(runtime.diagnosticContext, failure, detail, nullptr);
}
} // namespace

void LoadDtxAsyncRange(DtxLoadResult& out, DtxAsyncRuntime& runtime,
    std::uintptr_t file, std::uint32_t alignment, std::uint32_t offset,
    std::uint32_t bytes, std::int32_t quality, std::uint32_t flags,
    std::int32_t levels, std::uint8_t fatalOnError, std::uint8_t software) {
    auto& textures = runtime.textures;
    out.texture = nullptr;
    InitializeDtxMetadata(out.metadata);
    out.flags = flags;
    out.levels = levels;
    out.quality = quality;
    out.fatalOnError = fatalOnError;
    out.software = software;

    const std::uint32_t mask = alignment - 1;
    const std::uint32_t displacement = alignment == 1 ? 0 : offset & mask;
    void* allocation;
    if (alignment == 1) {
        auto& allocator = textures.hdr.temporaryAllocator;
        allocation = allocator.allocate(allocator.context, bytes);
    } else {
        allocation = runtime.allocateAligned(runtime.alignedContext,
            bytes + 2 * alignment, alignment);
    }
    if (!allocation) {
        if (out.fatalOnError)
            Report(textures, DtxFailure::Allocation, bytes);
        return;
    }

    auto* payload = static_cast<std::uint8_t*>(allocation) + displacement;
    resources::SetResourceLoadingSource(textures.loading, SourceFile, 0x4cc);
    const auto request = foundation::AcquireAsyncFileRequest(runtime.requests);
    // Native rounding always adds one alignment unit, even when the sum is
    // already aligned. Its unsigned arithmetic wraps at 32 bits.
    const auto readBytes = mask ? ((displacement + bytes) & ~mask) + alignment : bytes;
    if (!foundation::BeginAsyncFileRead(runtime.requests, runtime.files, file,
            request, offset - displacement, allocation, readBytes)) {
        // Preserve the original failure path: it passes payload, not allocation.
        Release(textures, payload);
        foundation::ReleaseAsyncFileRequest(runtime.requests, request);
        if (out.fatalOnError)
            Report(textures, DtxFailure::AsyncRead);
        return;
    }

    resources::WaitForResourceLoading(textures.loading, 0);
    std::uint32_t transferred;
    while (!foundation::PollAsyncFileRead(runtime.requests, runtime.files, request, &transferred))
        resources::WaitForResourceLoading(textures.loading, 1);
    foundation::ReleaseAsyncFileRequest(runtime.requests, request);

    std::uint32_t metadataBytes;
    std::memcpy(&metadataBytes, payload, sizeof(metadataBytes));
    std::uint32_t dataBytes;
    if (metadataBytes == 0x20534444) {
        dataBytes = bytes - 36;
        std::memcpy(&out.metadata, payload + dataBytes, sizeof(out.metadata));
    } else {
        // This overload copies 32 bytes even if the declared prefix is shorter.
        std::memcpy(&out.metadata, payload + 4, sizeof(out.metadata));
        payload += metadataBytes + 4;
        dataBytes = bytes - metadataBytes - 4;
    }
    if (!(out.metadata.addressU & 7))
        out.metadata.addressU = 1;
    if (!(out.metadata.addressV & 7))
        out.metadata.addressV = out.metadata.addressU;

    CreateDtxTexture(out, textures, payload, static_cast<std::int32_t>(dataBytes),
        out.quality, out.flags, out.levels, out.fatalOnError, out.software);
    Release(textures, allocation);
}

} // namespace lrc::textures
