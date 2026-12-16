#include "lrc_level_pack.h"
#include <cstring>
#include <stdexcept>
namespace lrc::resources {
namespace {
std::uint32_t Word(const unsigned char* p) {
    std::uint32_t value;
    std::memcpy(&value, p, sizeof(value));
    return value; // accepted little-endian Win32 target
}
}
LevelPackDirectoryView::LevelPackDirectoryView(const void* metadata,
    std::uint32_t bytes, std::uint32_t count, std::uint64_t archiveSize)
    : metadata_(static_cast<const unsigned char*>(metadata)), metadataSize_(bytes), count_(count) {
    const auto tableSize = static_cast<std::uint64_t>(count) * 12;
    if (tableSize > bytes || (bytes && !metadata_) || archiveSize < 12ull + bytes)
        throw std::invalid_argument("invalid LRC level-pack metadata extent");
    for (std::uint32_t i = 0; i < count; ++i) {
        const auto* record = metadata_ + static_cast<std::size_t>(i) * 12;
        const auto name = Word(record), offset = Word(record + 4), size = Word(record + 8);
        if (name < tableSize || name >= bytes ||
            !std::memchr(metadata_ + name, 0, bytes - name))
            throw std::invalid_argument("invalid LRC level-pack name offset/termination");
        if (offset < 12ull + bytes || static_cast<std::uint64_t>(offset) + size > archiveSize)
            throw std::invalid_argument("invalid LRC level-pack payload extent");
    }
}
LevelPackEntry LevelPackDirectoryView::Entry(std::uint32_t index) const {
    if (index >= count_) throw std::out_of_range("LRC level-pack entry index");
    const auto* record = metadata_ + static_cast<std::size_t>(index) * 12;
    return {reinterpret_cast<const char*>(metadata_ + Word(record)), Word(record + 4), Word(record + 8)};
}
}
