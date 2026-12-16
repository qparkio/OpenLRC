#include "UserInputBuffer.h"
#include <algorithm>
#include <cstring>
#include <new>

namespace lrc::input {
namespace {
std::int32_t Add(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}
std::int32_t Subtract(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}
void Copy(void* destination, const void* source, std::int32_t count) {
    if (count < 0) throw foundation::StreamError("invalid native message-buffer copy domain");
    if (count) std::memmove(destination, source, static_cast<std::size_t>(count));
}
void InitializeBase(StreamBlockBase& base, foundation::ContainerAllocator& allocator, std::uint32_t table) {
    foundation::InitializeLoadBlockStack(base.blocks, base.allocator, allocator);
    base.virtualTable = table;
}
void ReleaseBase(StreamBlockBase& base, std::uint32_t table) {
    base.virtualTable = table;
    foundation::ReleaseLoadBlockStack(base.blocks, base.allocator);
}
} // namespace

void WriteMessageBytes(MessageBufferData& state, const void* rawSource, std::int32_t count) {
    if (count <= 0) return;
    if (Add(Add(state.available, count), state.pending) > state.capacity) {
        state.writeFailed = 1;
        return;
    }
    auto* source = static_cast<const std::uint8_t*>(rawSource);
    if (Add(state.writeCursor, count) >= state.capacity) {
        const auto tail = Subtract(state.capacity, state.writeCursor);
        Copy(state.bytes + state.writeCursor, source, tail);
        source += tail;
        count -= tail;
        state.writeCursor = 0;
        state.pending = Add(state.pending, tail);
        if (count <= 0) return;
    }
    Copy(state.bytes + state.writeCursor, source, count);
    state.writeCursor = Add(state.writeCursor, count);
    state.pending = Add(state.pending, count);
}
void ReadMessageBytes(MessageBufferData& state, void* rawDestination, std::int32_t count) {
    if (count <= 0) return;
    if (count > state.available) {
        state.readFailed = 1;
        return;
    }
    auto* destination = static_cast<std::uint8_t*>(rawDestination);
    if (Add(state.readCursor, count) >= state.capacity) {
        const auto tail = Subtract(state.capacity, state.readCursor);
        Copy(destination, state.bytes + state.readCursor, tail);
        destination += tail;
        count -= tail;
        state.readCursor = 0;
        state.available = Subtract(state.available, tail);
        if (count <= 0) return;
    }
    Copy(destination, state.bytes + state.readCursor, count);
    state.readCursor = Add(state.readCursor, count);
    state.available = Subtract(state.available, count);
}
std::int32_t TryReadMessageBytes(MessageBufferData& state, void* destination, std::int32_t count) {
    if (count <= 0) return 0;
    const auto copied = std::min(count, state.available);
    ReadMessageBytes(state, destination, copied);
    return copied;
}
void SkipMessageBytes(MessageBufferData& state, std::int32_t count) {
    if (count <= 0) return;
    if (state.available < count) {
        state.readFailed = 1;
        return;
    }
    auto cursor = Add(state.readCursor, count);
    if (cursor >= state.capacity) {
        const auto tail = Subtract(state.capacity, state.readCursor);
        state.available = Subtract(state.available, tail);
        count -= tail;
        cursor = count;
        if (count <= 0) {
            state.readCursor = 0;
            return;
        }
    }
    state.readCursor = cursor;
    state.available = Subtract(state.available, count);
}
void PatchMessageBytes(MessageBufferData& state, std::int32_t position, const void* rawSource, std::int32_t count) {
    if (count <= 0) return;
    auto* source = static_cast<const std::uint8_t*>(rawSource);
    if (Add(position, count) >= state.capacity) {
        const auto tail = Subtract(state.capacity, position);
        Copy(state.bytes + position, source, tail);
        position = 0;
        source += tail;
        count -= tail;
        if (count <= 0) return;
    }
    Copy(state.bytes + position, source, count);
}
void CommitMessageBytes(MessageBufferData& state) {
    state.committedCursor = state.writeCursor;
    state.available = Add(state.available, state.pending);
    state.pending = 0;
    state.lastEventStart = state.pendingEventStart;
    state.lastEventType = state.pendingEventType;
}
void CancelMessageBytes(MessageBufferData& state) {
    state.writeCursor = state.committedCursor;
    state.pending = 0;
    state.writeFailed = 0;
}

void InitializeMessageBuffer(MessageBufferRuntime& runtime) {
    if (!runtime.buffer) {
        auto& allocator = *runtime.objectAllocator;
        auto* storage = allocator.allocate(allocator.context, sizeof(MessageBuffer));
        auto* buffer = storage ? new (storage) MessageBuffer : nullptr;
        if (buffer) {
            InitializeBase(buffer->output, *runtime.blockAllocator, 0x9fe0d0);
            InitializeBase(buffer->input, *runtime.blockAllocator, 0x9fe0f4);
            auto& state = buffer->data;
            state.bytes = nullptr;
            state.capacity = state.available = state.pending = 0;
            state.readCursor = state.writeCursor = state.committedCursor = 0;
            state.lastEventType = state.pendingEventType = -1;
            state.lastEventStart = state.pendingEventStart = 0;
            state.readFailed = state.writeFailed = 0;
            state.bytes = static_cast<std::uint8_t*>(allocator.allocate(allocator.context, 65536));
            state.capacity = 65536; // Native retains capacity even if allocation failed.
        }
        runtime.buffer = buffer;
    }
    if (!runtime.lockCell) {
        auto& allocator = *runtime.objectAllocator;
        auto** cell = static_cast<void**>(allocator.allocate(allocator.context, sizeof(void*)));
        if (cell) *cell = foundation::CreateEngineCriticalSection(runtime.lockHeap, *runtime.locks);
        runtime.lockCell = cell;
    }
}
void DestroyMessageBuffer(MessageBuffer& buffer, foundation::ContainerAllocator& allocator) {
    buffer.output.virtualTable = 0x9fe0d0;
    buffer.input.virtualTable = 0x9fe0f4;
    if (buffer.data.bytes) {
        allocator.release(allocator.context, buffer.data.bytes);
        buffer.data.bytes = nullptr;
    }
    ReleaseBase(buffer.input, 0xa0fabc);
    ReleaseBase(buffer.output, 0xa0fa98);
}
void DeleteMessageBuffer(MessageBuffer* buffer, std::uint32_t flags, MessageBufferRuntime& runtime) {
    DestroyMessageBuffer(*buffer, *runtime.objectAllocator);
    if (flags & 1) runtime.globalDelete.release(runtime.globalDelete.context, buffer);
}
MessageBuffer* BeginInputEvent(MessageBufferRuntime& runtime, const std::int32_t& eventType) {
    if (!runtime.buffer || !runtime.lockCell)
        throw foundation::StreamError("input event requires initialized buffer and lock cell");
    foundation::EnterEngineCriticalSection(*runtime.lockCell, *runtime.locks, runtime.diagnostics);
    auto& state = runtime.buffer->data;
    state.writeFailed = 0;
    const auto type = eventType;
    const auto replacementType = type == runtime.CurrentMouseMoveType() ? type : -1;
    if (state.lastEventStart > state.readCursor && replacementType == state.lastEventType) {
        state.pendingEventStart = state.lastEventStart;
        state.pendingEventType = type;
        state.available = Subtract(state.available, Subtract(state.writeCursor, state.lastEventStart));
        state.writeCursor = state.lastEventStart;
    } else {
        state.pendingEventStart = state.writeCursor;
        state.pendingEventType = type;
    }
    WriteMessageBytes(state, &type, sizeof(type));
    runtime.lengthPosition = state.writeCursor;
    const std::int32_t emptyLength = 0;
    WriteMessageBytes(state, &emptyLength, sizeof(emptyLength));
    if (state.writeFailed) runtime.lengthPosition = -1;
    return runtime.buffer;
}
void EndInputEvent(MessageBufferRuntime& runtime) {
    auto& state = runtime.buffer->data;
    if (runtime.lengthPosition >= 0) {
        const auto end = state.writeCursor >= runtime.lengthPosition ? state.writeCursor : Add(state.capacity, state.writeCursor);
        const auto length = Subtract(Subtract(end, runtime.lengthPosition), 4);
        PatchMessageBytes(state, runtime.lengthPosition, &length, sizeof(length));
    }
    if (state.writeFailed) CancelMessageBytes(state); else CommitMessageBytes(state);
    runtime.lengthPosition = -1;
    foundation::LeaveEngineCriticalSection(*runtime.lockCell, *runtime.locks, runtime.diagnostics);
}

} // namespace lrc::input
