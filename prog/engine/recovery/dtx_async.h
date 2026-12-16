#pragma once
#include "async_file_requests.h"
#include "dtx_loader.h"

namespace lrc::textures {

struct DtxAsyncRuntime {
    DtxRuntime& textures;
    foundation::AsyncFileRequests& requests;
    foundation::AsyncFileApi& files;
    // Native temporary allocator method +0C. Ordinary allocation and release
    // use textures.hdr.temporaryAllocator and are reloaded after callbacks.
    void* alignedContext = nullptr;
    void* (*allocateAligned)(void*, std::uint32_t bytes, std::uint32_t alignment) = nullptr;
};

// 0070F178. The file is already open for overlapped reads. Native code assumes
// complete readable metadata and DDS data; it ignores the completion error
// and byte count. A failed read starts the native interior-pointer release
// path when offset is unaligned (documented in DTX_ASYNC_AUDIT.md).
void LoadDtxAsyncRange(DtxLoadResult&, DtxAsyncRuntime&, std::uintptr_t file,
    std::uint32_t alignment, std::uint32_t offset, std::uint32_t bytes,
    std::int32_t quality, std::uint32_t flags, std::int32_t levels,
    std::uint8_t fatalOnError, std::uint8_t software);

} // namespace lrc::textures
