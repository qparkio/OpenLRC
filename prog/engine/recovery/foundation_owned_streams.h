#pragma once

#include "foundation.h"
#include "foundation_containers.h"

namespace lrc::foundation {

// MemGeneralLoadCB owns its bytes through the allocator in native global
// 009B6A44. This is separate from the allocator of IGenLoad's block stack.
// ContainerAllocator adapts the already verified +10 allocate / +24 free slots;
// no native pointer/vtable identity is fabricated by this host class.
class OwnedMemoryInput final : public ByteInput {
public:
    OwnedMemoryInput(const void* initialData, std::int32_t length,
                     ContainerAllocator&); // 007A29AC
    ~OwnedMemoryInput();                    // 007A1B10
    OwnedMemoryInput(const OwnedMemoryInput&) = delete;
    OwnedMemoryInput& operator=(const OwnedMemoryInput&) = delete;

    void Resize(std::int32_t length); // 007A2A48, fresh allocation even same size
    void Clear();                    // 007A2ABC, preserves inherited block stack
    void Read(void*, std::int32_t bytes) override; // existing 007A2AEC
    std::int32_t TryRead(void*, std::int32_t bytes); // existing 007A2B5C
    std::int32_t Tell() const;                    // existing 007A2BA8
    void SeekTo(std::int32_t position);           // existing 007A2BEC
    void SeekRelative(std::int32_t delta);        // existing 007A2C34
    std::int32_t BeginBlock();
    std::uint32_t BeginTaggedBlock();
    void EndBlock();
    std::int32_t BlockLength() const;
    std::int32_t BlockRemaining() const;
    std::size_t BlockDepth() const noexcept { return blocks_.size(); }
    const std::uint8_t* Data() const noexcept { return data_; }
    std::int32_t Length() const noexcept { return length_; }

private:
    struct Block { std::int32_t start, length; };
    ContainerAllocator& allocator_;
    std::uint8_t* data_ = nullptr;
    std::int32_t length_ = 0, position_ = 0;
    std::vector<Block> blocks_;
};

} // namespace lrc::foundation
