#include "foundation.h"
#include <cstring>
#include <limits>

namespace lrc::foundation {
namespace {
void Write16(ByteOutput& stream, std::uint16_t value) {
    const std::uint8_t bytes[] = {static_cast<std::uint8_t>(value),
        static_cast<std::uint8_t>(value >> 8)};
    stream.Write(bytes, 2);
}
void Write32(ByteOutput& stream, std::uint32_t value) {
    const std::uint8_t bytes[] = {static_cast<std::uint8_t>(value),
        static_cast<std::uint8_t>(value >> 8), static_cast<std::uint8_t>(value >> 16),
        static_cast<std::uint8_t>(value >> 24)};
    stream.Write(bytes, 4);
}
std::uint16_t Read16(ByteInput& stream) {
    std::uint8_t bytes[2];
    stream.Read(bytes, 2);
    return static_cast<std::uint16_t>(bytes[0] | (bytes[1] << 8));
}
std::uint32_t Read32(ByteInput& stream) {
    std::uint8_t bytes[4];
    stream.Read(bytes, 4);
    return static_cast<std::uint32_t>(bytes[0]) |
        (static_cast<std::uint32_t>(bytes[1]) << 8) |
        (static_cast<std::uint32_t>(bytes[2]) << 16) |
        (static_cast<std::uint32_t>(bytes[3]) << 24);
}
}

void NameMap::Clear() noexcept {
    // Native releases both strings and the pointer array, rather than retaining
    // capacity like vector::clear().
    std::vector<std::string>().swap(names_);
}
std::int32_t NameMap::Count() const noexcept {
    return static_cast<std::int32_t>(names_.size());
}
const char* NameMap::Name(std::int32_t id) const noexcept {
    return id >= 0 && id < Count() ? names_[id].c_str() : nullptr;
}
std::int32_t NameMap::Find(const char* name) const {
    if (name) {
        for (std::int32_t id = 0; id < Count(); ++id)
            if (std::strcmp(names_[id].c_str(), name) == 0) return id;
    }
    return -1;
}
std::int32_t NameMap::Append(const char* name) {
    const auto id = Count();
    if (names_.size() == names_.capacity()) {
        // 00698D9D..00698DBB: ceil((count+1)/100)*100 entries.
        const auto requested = (names_.size() / 100 + 1) * 100;
        names_.reserve(requested);
    }
    names_.emplace_back(name);
    return id;
}
std::int32_t NameMap::Add(const char* name) {
    if (!name) return -1;
    const auto id = Find(name);
    return id >= 0 ? id : Append(name);
}
std::int32_t NameMap::AddCaseInsensitive(const char* name) {
    if (!name) return -1;
    for (std::int32_t id = 0; id < Count(); ++id) {
        // Native calls MSVCRT _stricmp at 007CE5CD, so retain CRT locale rules.
        if (_stricmp(names_[id].c_str(), name) == 0) return id;
    }
    return Append(name);
}
void NameMap::Save(ByteOutput& stream) const {
    Write32(stream, static_cast<std::uint32_t>(Count()));
    for (const auto& name : names_) {
        // strlen matches native even after loading embedded zero bytes.
        const auto length = std::strlen(name.c_str());
        if (length >= 0x10000)
            throw StreamError("NameMap string is too long to save");
        Write16(stream, static_cast<std::uint16_t>(length));
        if (length) stream.Write(name.data(), static_cast<std::int32_t>(length));
    }
}
void NameMap::Load(ByteInput& stream) {
    Clear();
    const std::uint32_t count = Read32(stream);
    // Valid native files contain a non-negative signed count. Negative counts
    // are malformed: native leaves a negative internal Tab count; this storage
    // adapter rejects them explicitly, never claims successful recovery.
    if (count > static_cast<std::uint32_t>(std::numeric_limits<std::int32_t>::max()))
        throw StreamError("NameMap negative count");
    names_.reserve(count);
    for (std::uint32_t id = 0; id < count; ++id) {
        const auto length = Read16(stream);
        std::string name(length, '\0');
        if (length) stream.Read(name.data(), length);
        // No Add(): native binary loading preserves repeated equal names.
        names_.push_back(std::move(name));
    }
}

} // namespace lrc::foundation
