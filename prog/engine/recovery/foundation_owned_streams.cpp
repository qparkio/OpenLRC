#include "foundation_owned_streams.h"
#include <algorithm>
#include <cstring>

namespace lrc::foundation {

OwnedMemoryInput::OwnedMemoryInput(const void* initialData, std::int32_t length,
                                 ContainerAllocator& allocator)
    : allocator_(allocator) {
    if (!allocator_.allocate || !allocator_.release)
        throw StreamError("owning input requires allocate and release callbacks");
    if (length < 0 || (!initialData && length != 0))
        throw StreamError("invalid owning input source view");
    if (length != 0) {
        Resize(length);
        // Native constructor attempts memcpy even if allocation returned null.
        // Its invalid-memory outcome is a host error boundary, not a successful
        // empty construction or a claimed recovery of the native exception ABI.
        if (!data_) throw StreamError("native input constructor would copy to null");
        std::memcpy(data_, initialData, static_cast<std::size_t>(length));
    }
}

OwnedMemoryInput::~OwnedMemoryInput() {
    // Unlike Clear, 007A1B10 frees a non-null pointer even if length is zero.
    if (data_) {
        allocator_.release(allocator_.context, data_);
        data_ = nullptr;
    }
    length_ = 0;
    position_ = 0;
    // The host block vector then releases the inherited stack's storage.
}

void OwnedMemoryInput::Resize(std::int32_t length) {
    if (length < 0) throw StreamError("owning input negative allocation length");
    if (length == 0) { Clear(); return; }
    auto* replacement = static_cast<std::uint8_t*>(
        allocator_.allocate(allocator_.context, static_cast<std::uint32_t>(length)));
    if (data_) {
        if (!replacement) throw StreamError("native input resize would copy to null");
        std::memcpy(replacement, data_, static_cast<std::size_t>(std::min(length_, length)));
        if (length_ >= length) position_ = std::min(position_, length);
        allocator_.release(allocator_.context, data_);
    }
    // Empty-object allocation failure is observable without a native fault:
    // the native body stores null data with the requested positive length.
    data_ = replacement;
    length_ = length;
}

void OwnedMemoryInput::Clear() {
    if (data_ && length_ != 0) {
        allocator_.release(allocator_.context, data_);
        data_ = nullptr;
        length_ = 0;
    }
    position_ = 0;
}

void OwnedMemoryInput::Read(void* destination, std::int32_t bytes) {
    if (!destination || bytes == 0) return;
    if (bytes < 0 || static_cast<std::int64_t>(position_) + bytes > length_)
        throw StreamError("memory input exact read exceeds length");
    if (!data_) throw StreamError("native input would read through null storage");
    // Original 007BDE60 also handles overlapping source/destination ranges.
    std::memmove(destination, data_ + position_, static_cast<std::size_t>(bytes));
    position_ += bytes;
}
std::int32_t OwnedMemoryInput::TryRead(void* destination, std::int32_t bytes) {
    if (!destination || bytes == 0) return 0;
    if (bytes < 0) throw StreamError("memory input negative read length");
    const auto copied = std::min(bytes, length_ - position_);
    if (copied) {
        if (!data_) throw StreamError("native input would read through null storage");
        std::memmove(destination, data_ + position_, static_cast<std::size_t>(copied));
    }
    position_ += copied;
    return copied;
}
std::int32_t OwnedMemoryInput::Tell() const {
    if (position_ < 0 || position_ > length_)
        throw StreamError("memory input position outside length");
    return position_;
}
void OwnedMemoryInput::SeekTo(std::int32_t position) {
    if (position < 0 || position > length_)
        throw StreamError("memory input absolute seek outside length");
    position_ = position;
}
void OwnedMemoryInput::SeekRelative(std::int32_t delta) {
    const auto position = static_cast<std::int64_t>(position_) + delta;
    if (position < 0 || position > length_)
        throw StreamError("memory input relative seek outside length");
    position_ = static_cast<std::int32_t>(position);
}

std::int32_t OwnedMemoryInput::BeginBlock() {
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
std::uint32_t OwnedMemoryInput::BeginTaggedBlock() {
    BeginBlock();
    std::uint8_t encoded[4];
    Read(encoded, 4);
    return static_cast<std::uint32_t>(encoded[0]) |
        (static_cast<std::uint32_t>(encoded[1]) << 8) |
        (static_cast<std::uint32_t>(encoded[2]) << 16) |
        (static_cast<std::uint32_t>(encoded[3]) << 24);
}
void OwnedMemoryInput::EndBlock() {
    if (blocks_.empty()) throw StreamError("end binary block without begin");
    const auto& block = blocks_.back();
    const auto end = static_cast<std::int64_t>(block.start) + block.length;
    if (end > length_) throw StreamError("binary block end exceeds stream");
    SeekTo(static_cast<std::int32_t>(end));
    blocks_.pop_back();
}
std::int32_t OwnedMemoryInput::BlockLength() const {
    if (blocks_.empty()) throw StreamError("binary block length without begin");
    return blocks_.back().length;
}
std::int32_t OwnedMemoryInput::BlockRemaining() const {
    if (blocks_.empty()) throw StreamError("binary block remaining without begin");
    const auto& block = blocks_.back();
    const std::uint32_t wrapped = static_cast<std::uint32_t>(block.start) -
        static_cast<std::uint32_t>(Tell()) + static_cast<std::uint32_t>(block.length);
    std::int32_t result;
    std::memcpy(&result, &wrapped, sizeof result);
    return result;
}

} // namespace lrc::foundation
