#pragma once
#include <cstdint>

namespace lrc::resources {
// On-disk metadata starts at file offset 12, not 16. Each record is
// {relativeNameOffset, absoluteFileOffset, byteSize}. Borrowed storage.
struct LevelPackEntry {
    const char* name;
    std::uint32_t offset;
    std::uint32_t size;
};
class LevelPackDirectoryView {
public:
    static constexpr std::uint32_t Magic = 0x10101010;
    LevelPackDirectoryView(const void* metadata, std::uint32_t metadataSize,
                           std::uint32_t count, std::uint64_t archiveSize);
    std::uint32_t Count() const noexcept { return count_; }
    LevelPackEntry Entry(std::uint32_t index) const;
private:
    const unsigned char* metadata_;
    std::uint32_t metadataSize_, count_;
};
}
