#include "foundation.h"
#include <algorithm>
#include <cstring>
#include <limits>

namespace lrc::foundation {

MemoryInput::MemoryInput(const void* data, std::int32_t length)
    : data_(static_cast<const std::uint8_t*>(data)), length_(length), position_(0) {
    // View adapter preconditions; constructor is not assigned a native address.
    if (length < 0 || (!data && length != 0))
        throw StreamError("invalid memory input view");
}
void MemoryInput::Read(void* destination, std::int32_t bytes) {
    // Preserve native null/zero no-op, including an otherwise oversized request.
    if (!destination || bytes == 0) return;
    if (bytes < 0 || static_cast<std::int64_t>(position_) + bytes > length_)
        throw StreamError("memory input exact read exceeds length");
    std::memcpy(destination, data_ + position_, static_cast<std::size_t>(bytes));
    position_ += bytes;
}
std::int32_t MemoryInput::TryRead(void* destination, std::int32_t bytes) {
    if (!destination || bytes == 0) return 0;
    // Negative lengths fall outside native's valid memory-copy domain.
    if (bytes < 0) throw StreamError("memory input negative read length");
    const auto copied = std::min(bytes, length_ - position_);
    if (copied) std::memcpy(destination, data_ + position_, copied);
    position_ += copied;
    return copied;
}
std::int32_t MemoryInput::Tell() const {
    if (position_ < 0 || position_ > length_)
        throw StreamError("memory input position outside length");
    return position_;
}
void MemoryInput::SeekTo(std::int32_t position) {
    if (position < 0 || position > length_)
        throw StreamError("memory input absolute seek outside length");
    position_ = position;
}
void MemoryInput::SeekRelative(std::int32_t delta) {
    const auto position = static_cast<std::int64_t>(position_) + delta;
    if (position < 0 || position > length_)
        throw StreamError("memory input relative seek outside length");
    position_ = static_cast<std::int32_t>(position);
}

std::int32_t MemoryInput::BeginBlock() {
    std::uint8_t encoded[4];
    Read(encoded, 4);
    const auto length = static_cast<std::uint32_t>(encoded[0]) |
        (static_cast<std::uint32_t>(encoded[1]) << 8) |
        (static_cast<std::uint32_t>(encoded[2]) << 16) |
        (static_cast<std::uint32_t>(encoded[3]) << 24);
    if (length & 0x80000000u) throw StreamError("negative binary block length");
    blocks_.push_back({Tell(), static_cast<std::int32_t>(length)});
    return static_cast<std::int32_t>(length);
}
std::uint32_t MemoryInput::BeginTaggedBlock() {
    BeginBlock();
    std::uint8_t tag[4];
    // Native pushes the block before attempting tag read; on failure it remains.
    Read(tag, 4);
    return static_cast<std::uint32_t>(tag[0]) |
        (static_cast<std::uint32_t>(tag[1]) << 8) |
        (static_cast<std::uint32_t>(tag[2]) << 16) |
        (static_cast<std::uint32_t>(tag[3]) << 24);
}
void MemoryInput::EndBlock() {
    if (blocks_.empty()) throw StreamError("end binary block without begin");
    const auto& block = blocks_.back();
    // Store/pop happens only after successful seek, matching 007A201F/007A2064.
    const std::int64_t end = static_cast<std::int64_t>(block.start) + block.length;
    if (end > length_) throw StreamError("binary block end exceeds stream");
    SeekTo(static_cast<std::int32_t>(end));
    blocks_.pop_back();
}
std::int32_t MemoryInput::BlockLength() const {
    if (blocks_.empty()) throw StreamError("binary block length without begin");
    return blocks_.back().length;
}
std::int32_t MemoryInput::BlockRemaining() const {
    if (blocks_.empty()) throw StreamError("binary block remaining without begin");
    const auto& block = blocks_.back();
    // Native ordinary Read is NOT restricted by block boundaries. A caller can
    // read past a block and obtain negative remaining length; EndBlock rewinds.
    const std::uint32_t wrapped = static_cast<std::uint32_t>(block.start)
        - static_cast<std::uint32_t>(Tell()) + static_cast<std::uint32_t>(block.length);
    std::int32_t result;
    std::memcpy(&result, &wrapped, sizeof result);
    return result;
}

MemoryOutput::MemoryOutput(std::int32_t initialCapacity, std::int32_t growthQuantum)
    : growthQuantum_(growthQuantum) {
    if (initialCapacity < 0 || growthQuantum <= 0)
        throw StreamError("invalid memory output allocation domain");
    Resize(initialCapacity);
}
void MemoryOutput::Resize(std::int32_t bytes) {
    const std::int64_t rounded = ((static_cast<std::int64_t>(bytes) + growthQuantum_ - 1)
        / growthQuantum_) * growthQuantum_;
    if (rounded > std::numeric_limits<std::int32_t>::max())
        throw StreamError("memory output capacity overflow");
    if (rounded == 0) {
        std::vector<std::uint8_t>().swap(data_);
        position_ = 0;
        length_ = 0;
        return;
    }
    // Native allocates a new block and copies min(length,new capacity), not the
    // old capacity. The host's otherwise-uninitialized tail is zero-filled;
    // Write/Tell do not expose holes in the valid native stream domain.
    std::vector<std::uint8_t> replacement(static_cast<std::size_t>(rounded));
    if (!data_.empty()) {
        const auto copied = std::min<std::int64_t>(length_, rounded);
        if (copied) std::memcpy(replacement.data(), data_.data(), static_cast<std::size_t>(copied));
        if (rounded <= length_ && position_ > rounded) position_ = static_cast<std::int32_t>(rounded);
    }
    data_.swap(replacement);
}
void MemoryOutput::Write(const void* source, std::int32_t bytes) {
    if (!source || bytes == 0) return;
    const auto end = static_cast<std::int64_t>(position_) + bytes;
    if (bytes < 0 || end > std::numeric_limits<std::int32_t>::max())
        throw StreamError("memory output write overflow");
    if (end > Capacity()) Resize(static_cast<std::int32_t>(end));
    std::memcpy(data_.data() + position_, source, bytes);
    position_ = static_cast<std::int32_t>(end);
    length_ = std::max(length_, position_);
}
std::int32_t MemoryOutput::Tell() const {
    if (position_ < 0 || position_ > length_) throw StreamError("memory output position outside length");
    return position_;
}
void MemoryOutput::SeekTo(std::int32_t position) {
    if (position < 0 || position > length_) throw StreamError("memory output absolute seek outside length");
    position_ = position;
}
void MemoryOutput::SeekFromEnd(std::int32_t offset) {
    const auto position = static_cast<std::int64_t>(length_) + offset;
    if (offset > 0 || position < 0) throw StreamError("memory output end seek outside length");
    position_ = static_cast<std::int32_t>(position);
}
void MemoryOutput::BeginBlock() {
    const std::uint8_t zero[4]{};
    Write(zero, 4);
    blocks_.push_back(Tell());
}
void MemoryOutput::BeginTaggedBlock(std::uint32_t tag) {
    BeginBlock();
    const std::uint8_t encoded[] = {static_cast<std::uint8_t>(tag), static_cast<std::uint8_t>(tag >> 8),
        static_cast<std::uint8_t>(tag >> 16), static_cast<std::uint8_t>(tag >> 24)};
    Write(encoded, 4);
}
void MemoryOutput::EndBlock() {
    if (blocks_.empty()) throw StreamError("end output block without begin");
    const auto end = Tell();
    const auto start = blocks_.back();
    SeekTo(start - 4);
    const auto length = static_cast<std::uint32_t>(end) - static_cast<std::uint32_t>(start);
    const std::uint8_t encoded[] = {static_cast<std::uint8_t>(length), static_cast<std::uint8_t>(length >> 8),
        static_cast<std::uint8_t>(length >> 16), static_cast<std::uint8_t>(length >> 24)};
    Write(encoded, 4);
    SeekTo(end);
    blocks_.pop_back();
}

} // namespace lrc::foundation
