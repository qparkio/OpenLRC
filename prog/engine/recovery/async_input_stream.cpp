#include "async_input_stream.h"
#include <cstring>

namespace lrc::foundation {
namespace {
std::int32_t Add(std::int32_t first, std::int32_t second) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(first) + static_cast<std::uint32_t>(second));
}
}

AsyncInput::AsyncInput(AsyncInputRuntime& runtime, AsyncFileApi& files, const char* filename,
    resources::ResourceLoadingRuntime& loading) : runtime_(runtime), files_(files) {
    InitializeAsyncInput(state_, runtime_, filename, loading);
}
AsyncInput::~AsyncInput() {DestroyAsyncInput(state_, runtime_);}
void AsyncInput::Read(void* destination, std::int32_t bytes) {
    ReadAsyncInput(state_, runtime_.requests, files_, destination, bytes);
}
std::int32_t AsyncInput::TryRead(void* destination, std::int32_t bytes) {
    return TryReadAsyncInput(state_, runtime_.requests, files_, destination, bytes);
}
void AsyncInput::SeekTo(std::int32_t position) {SeekAsyncInput(state_, position);}
void AsyncInput::SeekRelative(std::int32_t delta) {SeekAsyncInputRelative(state_, delta);}
std::int32_t AsyncInput::Tell() const noexcept {return TellAsyncInput(state_);}
std::uint32_t AsyncInput::ReadWord() {
    std::uint32_t word = 0;
    Read(&word, sizeof(word));
    return word;
}
void AsyncInput::PushBlock(std::int32_t length) {
    const Block block{Tell(), length};
    auto& storage = state_.blocks;
    const auto index = storage.count;
    const auto nextCount = Add(index, 1);
    auto& allocator = *state_.blockAllocator;
    if (nextCount <= storage.capacity) {
        storage.count = nextCount;
    } else {
        const auto bytes = static_cast<std::uint32_t>((nextCount + 7) / 8) * 8 * sizeof(Block);
        auto* data = static_cast<unsigned char*>(allocator.reallocate(allocator.context, storage.data, bytes));
        const auto actual = allocator.getSize(allocator.context, data);
        if (data) {
            storage.data = data;
            storage.capacity = static_cast<std::int32_t>(actual / sizeof(Block));
            storage.count = nextCount;
        } else if (InsertRecords(storage, allocator, index, 1, sizeof(Block), nullptr, 8) < 0) {
            // Native would index the missing block storage after both failed
            // allocations. Keep that invalid-memory domain explicit.
            throw StreamError("asynchronous input block storage allocation failed");
        }
    }
    std::memcpy(storage.data + index * sizeof(Block), &block, sizeof(block));
}
AsyncInput::Block AsyncInput::TopBlock(std::int32_t line) const {
    if (state_.blocks.count <= 0) throw FileReadError(line, Tell());
    Block block;
    std::memcpy(&block, state_.blocks.data + (state_.blocks.count - 1) * sizeof(Block), sizeof(block));
    return block;
}
std::int32_t AsyncInput::BeginBlock() {
    const auto length = static_cast<std::int32_t>(ReadWord());
    if (length < 0) throw FileReadError(0x6d, Tell());
    PushBlock(length);
    return length;
}
std::uint32_t AsyncInput::BeginTaggedBlock() {
    const auto length = static_cast<std::int32_t>(ReadWord());
    if (length < 0) throw FileReadError(0x7e, Tell());
    PushBlock(length);
    return ReadWord();
}
void AsyncInput::EndBlock() {
    const auto block = TopBlock(0x8c);
    SeekTo(Add(block.start, block.length));
    --state_.blocks.count;
}
std::int32_t AsyncInput::BlockLength() const {return TopBlock(0x96).length;}
std::int32_t AsyncInput::BlockRemaining() const {
    const auto block = TopBlock(0x9e);
    return Add(Add(block.start, static_cast<std::int32_t>(0u - static_cast<std::uint32_t>(Tell()))), block.length);
}

} // namespace lrc::foundation
