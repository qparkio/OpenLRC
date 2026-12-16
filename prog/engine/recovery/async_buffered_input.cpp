#include "async_buffered_input.h"
#include <cstring>

namespace lrc::foundation {
namespace {
constexpr const char* SourceFileName = "../..\\prog/engine/minicore\\ale_async.cpp";

std::int32_t Add(std::int32_t left, std::int32_t right) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(left) + static_cast<std::uint32_t>(right));
}
std::int32_t Subtract(std::int32_t left, std::int32_t right) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(left) - static_cast<std::uint32_t>(right));
}
void Source(AsyncInputState& state, std::int32_t line) {
    resources::SetResourceLoadingSource(*state.loading, SourceFileName, line);
}
std::uint32_t Await(AsyncInputState& state, AsyncFileRequests& requests,
    AsyncFileApi& files, std::int32_t request, std::int32_t waitMilliseconds) {
    resources::WaitForResourceLoading(*state.loading, 0);
    std::uint32_t transferred;
    while (!PollAsyncFileRead(requests, files, request, &transferred))
        resources::WaitForResourceLoading(*state.loading, waitMilliseconds);
    ReleaseAsyncFileRequest(requests, request);
    return transferred;
}
void CopyWithLoading(AsyncInputState& state, void* destination,
    const void* source, std::uint32_t bytes) {
    // The original keeps this callback object across its 16KiB copy loop.
    auto& loading = *state.loading;
    resources::SetResourceLoadingSource(loading, SourceFileName, 0x15f);
    auto* output = static_cast<std::uint8_t*>(destination);
    const auto* input = static_cast<const std::uint8_t*>(source);
    while (bytes > 0x4000) {
        std::memcpy(output, input, 0x4000);
        input += 0x4000;
        output += 0x4000;
        bytes -= 0x4000;
        resources::SetResourceLoadingSource(loading, SourceFileName, 0x166);
    }
    std::memcpy(output, input, bytes);
}
[[noreturn]] void ReadFailure(const AsyncInputState& state, std::int32_t line) {
    throw AsyncInputError(line, state.position);
}
} // namespace

AsyncInputError::AsyncInputError(std::int32_t line, std::int32_t position)
    : StreamError("asynchronous input failure"), line_(line), position_(position) {}
const char* AsyncInputError::SourceFile() const noexcept {return SourceFileName;}

void InitializeLoadBlockStack(RawStorage& blocks, ContainerAllocator*& storedAllocator,
    ContainerAllocator& defaultAllocator) {
    blocks = {};
    storedAllocator = &defaultAllocator;
}
void ReleaseLoadBlockStack(RawStorage& blocks, ContainerAllocator* storedAllocator) {
    if (blocks.data)
        storedAllocator->release(storedAllocator->context, blocks.data);
}
void InitializeAsyncInput(AsyncInputState& state, AsyncInputRuntime& runtime,
    const char* filename, resources::ResourceLoadingRuntime& loading) {
    InitializeLoadBlockStack(state.blocks, state.blockAllocator, runtime.blockAllocator);
    state.loading = &loading;
    state.length = state.position = -1;
    state.file = 0;
    state.alignment = 0;
    state.capacity = state.cachedBytes = state.cacheOffset = 0;
    state.buffer = nullptr;
    state.allocation = nullptr;

    StringBuffer path(runtime.strings);
    path.Assign(filename);
    runtime.filesystems.ResolvePhysicalPath(path, runtime.strings);
    state.capacity = 0x10000;
    state.position = 0;
    Source(state, 0xa8);
    const auto alignment = GetAsyncFileAlignment(runtime.handles, path.CStr());
    if (alignment) {
        state.alignment = alignment;
        Source(state, 0xaa);
        const auto sector = static_cast<std::int32_t>(state.alignment);
        auto capacity = static_cast<std::int32_t>(state.alignment * 128u);
        if (capacity > 0x20000)
            capacity = sector > 0x20000 ? sector : 0x20000;
        state.capacity = capacity;
        state.file = OpenAsyncFile(runtime.handles, path.CStr(), 1);
    } else {
        state.alignment = 1;
        state.capacity = 0x10000;
        state.file = OpenAsyncFile(runtime.handles, path.CStr(), 0);
    }
    if (!state.file)
        return;
    Source(state, 0xbc);
    state.length = static_cast<std::int32_t>(runtime.handles.Size(state.file));
    if (state.length == -1) {
        CloseAsyncFile(runtime.requests, runtime.handles, state.file);
        state.file = 0;
        return;
    }
    Source(state, 0xc4);
    if (state.alignment != 1) {
        auto& allocator = *runtime.temporaryAllocator;
        state.allocation = state.buffer = static_cast<std::uint8_t*>(allocator.allocateAligned(
            allocator.context, state.capacity, state.alignment));
        if (state.buffer)
            return;
        CloseAsyncFile(runtime.requests, runtime.handles, state.file);
        state.alignment = 1;
        state.file = OpenAsyncFile(runtime.handles, path.CStr(), 0);
        state.capacity = 0x10000;
    }
    auto& allocator = *runtime.temporaryAllocator;
    state.allocation = state.buffer = static_cast<std::uint8_t*>(
        allocator.allocate(allocator.context, state.capacity));
}

void DestroyAsyncInput(AsyncInputState& state, AsyncInputRuntime& runtime) {
    if (state.allocation) {
        auto& allocator = *runtime.temporaryAllocator;
        allocator.release(allocator.context, state.allocation);
    }
    if (state.file)
        CloseAsyncFile(runtime.requests, runtime.handles, state.file);
    state.buffer = nullptr;
    state.file = 0;
    ReleaseLoadBlockStack(state.blocks, state.blockAllocator);
    // Native destructors do not clear allocation, size or block-stack words.
}
void DeleteAsyncInput(AsyncInputState* state, AsyncInputRuntime& runtime,
    std::uint32_t flags, FileDescriptorHeap objectHeap) {
    DestroyAsyncInput(*state, runtime);
    if (flags & 1)
        objectHeap.release(objectHeap.context, state);
}

void ReadBufferedAsyncInput(AsyncInputState& state, AsyncFileRequests& requests,
    AsyncFileApi& files, void* destination, std::int32_t bytes) {
    if (!bytes)
        return;
    if (Add(state.position, bytes) > state.length)
        ReadFailure(state, 0xec);
    if (bytes < 0)
        throw StreamError("negative native async copy length");
    auto* output = static_cast<std::uint8_t*>(destination);
    const auto cacheEnd = Add(state.cacheOffset, state.cachedBytes);
    if (state.position >= state.cacheOffset && state.position < cacheEnd) {
        const auto copied = Add(state.position, bytes) < cacheEnd ? bytes : Subtract(cacheEnd, state.position);
        std::memcpy(output, state.buffer + Subtract(state.position, state.cacheOffset), copied);
        state.position = Add(state.position, copied);
        output += copied;
        bytes -= copied;
        if (!bytes)
            return;
    }
    if (bytes > state.capacity) {
        const auto request = AcquireAsyncFileRequest(requests);
        Source(state, 0x105);
        if (!BeginAsyncFileRead(requests, files, state.file, request,
                state.position, output, bytes)) {
            ReleaseAsyncFileRequest(requests, request);
            ReadFailure(state, 0x109);
        }
        const auto transferred = Await(state, requests, files, request, 1);
        if (transferred != static_cast<std::uint32_t>(bytes))
            ReadFailure(state, 0x116);
        state.position = Add(state.position, bytes);
        return;
    }

    Source(state, 0x139);
    const auto request = AcquireAsyncFileRequest(requests);
    state.cachedBytes = Add(state.position, state.capacity) > state.length ?
        Subtract(state.length, state.position) : state.capacity;
    state.cacheOffset = state.position;
    Source(state, 0x146);
    if (!BeginAsyncFileRead(requests, files, state.file, request,
            state.cacheOffset, state.buffer, state.cachedBytes)) {
        ReleaseAsyncFileRequest(requests, request);
        ReadFailure(state, 0x149);
    }
    const auto transferred = Await(state, requests, files, request, 1);
    if (transferred != static_cast<std::uint32_t>(state.cachedBytes))
        ReadFailure(state, 0x156);
    std::memcpy(output, state.buffer, bytes);
    state.position = Add(state.position, bytes);
}

void ReadAsyncInput(AsyncInputState& state, AsyncFileRequests& requests,
    AsyncFileApi& files, void* destination, std::int32_t bytes) {
    Source(state, 0x16f);
    if (state.alignment == 1) {
        ReadBufferedAsyncInput(state, requests, files, destination, bytes);
        return;
    }
    if (Add(state.position, bytes) > state.length)
        ReadFailure(state, 0x176);
    if (bytes < 0)
        throw StreamError("negative native async copy length");
    auto* output = static_cast<std::uint8_t*>(destination);
    auto position = state.position;
    const auto cacheEnd = Add(state.cacheOffset, state.cachedBytes);
    if (position >= state.cacheOffset && position < cacheEnd) {
        const auto copied = Add(position, bytes) < cacheEnd ? bytes : Subtract(cacheEnd, position);
        CopyWithLoading(state, output, state.buffer + Subtract(position, state.cacheOffset), copied);
        position = state.position = Add(state.position, copied);
        output += copied;
        bytes -= copied;
    }
    if (!bytes)
        return;

    const auto mask = state.alignment - 1;
    auto fileOffset = position;
    if (static_cast<std::uint32_t>(position) & mask) {
        fileOffset = static_cast<std::int32_t>(static_cast<std::uint32_t>(position) & ~mask);
        bytes = Add(Subtract(bytes, fileOffset), position);
    }
    Source(state, 0x192);
    while (bytes > state.capacity) {
        const auto request = AcquireAsyncFileRequest(requests);
        Source(state, 0x196);
        if (!BeginAsyncFileRead(requests, files, state.file, request,
                fileOffset, state.buffer, state.capacity)) {
            ReleaseAsyncFileRequest(requests, request);
            ReadFailure(state, 0x19a);
        }
        const auto transferred = Await(state, requests, files, request, 0);
        if (transferred != static_cast<std::uint32_t>(state.capacity))
            ReadFailure(state, 0x1a9);
        const auto displacement = Subtract(state.position, fileOffset);
        const auto copied = Subtract(state.capacity, displacement);
        fileOffset = Add(fileOffset, state.capacity);
        state.position = fileOffset;
        CopyWithLoading(state, output, state.buffer + displacement, copied);
        // Capacity is reloaded after callbacks, matching the native loop.
        output += Subtract(state.capacity, displacement);
        bytes = Subtract(bytes, state.capacity);
    }
    Source(state, 0x1b3);
    if (!bytes)
        return;

    auto readBytes = Subtract(state.length, fileOffset);
    if (readBytes > state.capacity)
        readBytes = state.capacity;
    else if (static_cast<std::uint32_t>(readBytes) & mask)
        readBytes = static_cast<std::int32_t>((static_cast<std::uint32_t>(readBytes) & ~mask) + state.alignment);
    const auto request = AcquireAsyncFileRequest(requests);
    Source(state, 0x1c0);
    if (!BeginAsyncFileRead(requests, files, state.file, request,
            fileOffset, state.buffer, readBytes)) {
        ReleaseAsyncFileRequest(requests, request);
        ReadFailure(state, 0x1c4);
    }
    const auto transferred = Await(state, requests, files, request, 0);
    if (transferred != static_cast<std::uint32_t>(readBytes) &&
        transferred != static_cast<std::uint32_t>(Subtract(state.length, fileOffset)))
        ReadFailure(state, 0x1d2);
    const auto displacement = Subtract(state.position, fileOffset);
    state.cacheOffset = fileOffset;
    state.cachedBytes = static_cast<std::int32_t>(transferred);
    state.position = Add(fileOffset, bytes);
    CopyWithLoading(state, output, state.buffer + displacement, Subtract(bytes, displacement));
}

std::int32_t TryReadAsyncInput(AsyncInputState& state, AsyncFileRequests& requests,
    AsyncFileApi& files, void* destination, std::int32_t bytes) {
    if (Add(state.position, bytes) > state.length)
        bytes = Subtract(state.length, state.position);
    if (bytes <= 0)
        return 0;
    try {
        ReadAsyncInput(state, requests, files, destination, bytes);
        return bytes;
    } catch (const AsyncInputError&) {
        return 0;
    }
}
void SeekAsyncInput(AsyncInputState& state, std::int32_t position) {
    if (position < 0 || position > state.length)
        ReadFailure(state, 0x21c);
    state.position = position;
}
void SeekAsyncInputRelative(AsyncInputState& state, std::int32_t delta) {
    SeekAsyncInput(state, Add(state.position, delta));
}
std::int32_t TellAsyncInput(const AsyncInputState& state) noexcept {return state.position;}

} // namespace lrc::foundation
