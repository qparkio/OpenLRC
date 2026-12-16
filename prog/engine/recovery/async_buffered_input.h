#pragma once
#include "async_file_requests.h"
#include "foundation.h"
#include "foundation_vfs.h"
#include "async_file_handles.h"
#include "resource_loading.h"

namespace lrc::foundation {

// Typed state of the asynchronous load callback (native fields +14..38).
// The inherited block stack is handled separately by the owning adapter.
struct AsyncInputState {
    resources::ResourceLoadingRuntime* loading = nullptr;
    std::int32_t length = -1, position = -1;
    std::uintptr_t file = 0;
    std::uint32_t alignment = 0;
    std::int32_t capacity = 0, cachedBytes = 0, cacheOffset = 0;
    std::uint8_t* buffer = nullptr;
    void* allocation = nullptr;
    RawStorage blocks;
    ContainerAllocator* blockAllocator = nullptr;
};
struct AsyncInputAllocator {
    void* context;
    void* (*allocate)(void*, std::uint32_t);
    void* (*allocateAligned)(void*, std::uint32_t, std::uint32_t);
    void (*release)(void*, void*);
};
struct AsyncInputRuntime {
    AsyncFileRequests& requests;
    AsyncFileHandleApi& handles;
    FileSystemRegistry& filesystems;
    ContainerAllocator& strings;
    ContainerAllocator& blockAllocator;
    AsyncInputAllocator* temporaryAllocator;
};
// Shared IGenLoad base helpers; native allocator initialization is supplied
// by the host allocator binding, while its stored ownership is preserved.
void InitializeLoadBlockStack(RawStorage&, ContainerAllocator*& storedAllocator,
    ContainerAllocator& defaultAllocator); // 007A2778
void ReleaseLoadBlockStack(RawStorage&, ContainerAllocator* storedAllocator); // 007A1A90
// 007A512C. An unsuccessful open returns a record with file==0; ordinary
// allocation failure can leave an open file and null buffer, as in native code.
void InitializeAsyncInput(AsyncInputState&, AsyncInputRuntime&, const char*,
    resources::ResourceLoadingRuntime&);
void DestroyAsyncInput(AsyncInputState&, AsyncInputRuntime&); // 007A4F7C
void DeleteAsyncInput(AsyncInputState*, AsyncInputRuntime&, std::uint32_t flags,
    FileDescriptorHeap objectHeap); // 007A4F5C: bit0 requests object release
class AsyncInputError final : public StreamError {
public:
    AsyncInputError(std::int32_t sourceLine, std::int32_t position);
    const char* SourceFile() const noexcept;
    std::int32_t SourceLine() const noexcept {return line_;}
    std::int32_t Position() const noexcept {return position_;}
private:
    std::int32_t line_, position_;
};

void ReadAsyncInput(AsyncInputState&, AsyncFileRequests&, AsyncFileApi&,
    void* destination, std::int32_t bytes); // 007A56CC
void ReadBufferedAsyncInput(AsyncInputState&, AsyncFileRequests&, AsyncFileApi&,
    void* destination, std::int32_t bytes); // 007A5DC0
std::int32_t TryReadAsyncInput(AsyncInputState&, AsyncFileRequests&, AsyncFileApi&,
    void* destination, std::int32_t bytes); // 007A5630
void SeekAsyncInput(AsyncInputState&, std::int32_t position); // 007A62A0
void SeekAsyncInputRelative(AsyncInputState&, std::int32_t delta); // 007A62E4
std::int32_t TellAsyncInput(const AsyncInputState&) noexcept; // 005E9354, shared vtable getter

} // namespace lrc::foundation
