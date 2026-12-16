#include "foundation_file_streams.h"
#include <cstring>

namespace lrc::foundation {
namespace {
constexpr char SourceFileName[] = "../..\\prog/engine/minicore\\saveload.cpp";
std::uint32_t DecodeWord(const std::uint8_t* value) {
    return static_cast<std::uint32_t>(value[0]) |
        (static_cast<std::uint32_t>(value[1]) << 8) |
        (static_cast<std::uint32_t>(value[2]) << 16) |
        (static_cast<std::uint32_t>(value[3]) << 24);
}
std::int32_t SignedWord(std::uint32_t value) {
    std::int32_t result;
    std::memcpy(&result, &value, sizeof result);
    return result;
}
void WriteWord(ByteOutput& output, std::uint32_t value) {
    const std::uint8_t bytes[] = {static_cast<std::uint8_t>(value),
        static_cast<std::uint8_t>(value >> 8), static_cast<std::uint8_t>(value >> 16),
        static_cast<std::uint8_t>(value >> 24)};
    output.Write(bytes, 4);
}
}

std::int32_t ReadFile(FileHandle& file, void* destination, std::int32_t bytes) {
    return file.filesystem->Read(file.id, destination, bytes);
}
std::int32_t WriteFile(FileHandle& file, const void* source, std::int32_t bytes) {
    return file.filesystem->Write(file.id, source, bytes);
}
std::int32_t SeekFile(FileHandle& file, std::int32_t offset, std::int32_t origin) {
    return file.filesystem->Seek(file.id, offset, origin);
}
std::int32_t TellFile(FileHandle& file) { return file.filesystem->Tell(file.id); }

char* ReadFileLine(char* destination, std::int32_t limit, FileHandle& file) {
    std::int32_t count = 0;
    // Native decrements limit with 32-bit wrap. Negative, non-overflowing
    // limits simply skip reads, still writing destination[1].
    const auto maximum = SignedWord(static_cast<std::uint32_t>(limit) - 1);
    while (count < maximum) {
        if (ReadFile(file, destination + count, 1) != 1) {
            destination[count] = '\0';
            return nullptr;
        }
        if (destination[count] == '\r' || destination[count] == '\n') break;
        ++count;
    }
    destination[count + 1] = '\0';
    return destination;
}

FileReadError::FileReadError(std::int32_t line, std::int32_t position)
    : StreamError("file input failure"), line_(line), position_(position) {}
const char* FileReadError::SourceFile() const noexcept { return SourceFileName; }

FileInput::FileInput(FileHandle* handle) noexcept : handle_(handle) {}
void FileInput::Read(void* destination, std::int32_t bytes) {
    if (!handle_) throw FileReadError(0xb1, 0);
    // No null/zero early return: the native FS sees even those arguments.
    if (ReadFile(*handle_, destination, bytes) != bytes)
        throw FileReadError(0xb2, Tell());
}
std::int32_t FileInput::TryRead(void* destination, std::int32_t bytes) {
    return handle_ ? ReadFile(*handle_, destination, bytes) : 0;
}
std::int32_t FileInput::Tell() {
    if (!handle_) throw FileReadError(0xbe, 0);
    const auto position = TellFile(*handle_);
    // Original 007A2857 calls virtual +0C again to obtain the exception's
    // position. A backend that forever returns -1 therefore recurses forever.
    // Preserve it; a supervising backend may throw to stop a failed operation.
    if (position == -1) throw FileReadError(0xc0, Tell());
    return position;
}
void FileInput::SeekTo(std::int32_t position) {
    if (!handle_) throw FileReadError(0xc7, 0);
    if (SeekFile(*handle_, position, 0) == -1) throw FileReadError(0xc8, Tell());
}
void FileInput::SeekRelative(std::int32_t delta) {
    if (!handle_) throw FileReadError(0xce, 0);
    if (SeekFile(*handle_, delta, 1) == -1) throw FileReadError(0xcf, Tell());
}
std::int32_t FileInput::BeginBlock() {
    std::uint8_t bytes[4];
    Read(bytes, 4);
    const auto length = DecodeWord(bytes);
    if (length & 0x80000000u) throw FileReadError(0x6d, Tell());
    blocks_.push_back({Tell(), static_cast<std::int32_t>(length)});
    return static_cast<std::int32_t>(length);
}
std::uint32_t FileInput::BeginTaggedBlock() {
    std::uint8_t bytes[4];
    Read(bytes, 4);
    const auto length = DecodeWord(bytes);
    if (length & 0x80000000u) throw FileReadError(0x7e, Tell());
    blocks_.push_back({Tell(), static_cast<std::int32_t>(length)});
    Read(bytes, 4);
    return DecodeWord(bytes);
}
void FileInput::EndBlock() {
    if (blocks_.empty()) throw FileReadError(0x8c, Tell());
    const auto& block = blocks_.back();
    SeekTo(SignedWord(static_cast<std::uint32_t>(block.start) +
        static_cast<std::uint32_t>(block.length)));
    blocks_.pop_back(); // failed seek leaves the native block present
}
std::int32_t FileInput::BlockLength() {
    if (blocks_.empty()) throw FileReadError(0x96, Tell());
    return blocks_.back().length;
}
std::int32_t FileInput::BlockRemaining() {
    if (blocks_.empty()) throw FileReadError(0x9e, Tell());
    const auto& block = blocks_.back();
    return SignedWord(static_cast<std::uint32_t>(block.start) -
        static_cast<std::uint32_t>(Tell()) + static_cast<std::uint32_t>(block.length));
}

FileOutput::FileOutput(FileHandle* handle) noexcept : handle_(handle) {}
void FileOutput::Write(const void* source, std::int32_t bytes) {
    if (!handle_ || WriteFile(*handle_, source, bytes) != bytes)
        throw StreamError("file output write failure");
}
std::int32_t FileOutput::Tell() {
    if (!handle_) throw StreamError("file output tell without handle");
    const auto position = TellFile(*handle_);
    if (position == -1) throw StreamError("file output tell failure");
    return position;
}
void FileOutput::SeekTo(std::int32_t position) {
    if (!handle_ || SeekFile(*handle_, position, 0) == -1)
        throw StreamError("file output absolute seek failure");
}
void FileOutput::SeekFromEnd(std::int32_t delta) {
    if (!handle_ || SeekFile(*handle_, delta, 2) == -1)
        throw StreamError("file output end seek failure");
}
void FileOutput::BeginBlock() {
    WriteWord(*this, 0);
    blocks_.push_back(Tell());
}
void FileOutput::BeginTaggedBlock(std::uint32_t tag) {
    BeginBlock();
    WriteWord(*this, tag);
}
void FileOutput::EndBlock() {
    if (blocks_.empty()) throw StreamError("end output block without begin");
    const auto end = Tell(), start = blocks_.back();
    SeekTo(SignedWord(static_cast<std::uint32_t>(start) - 4));
    WriteWord(*this, static_cast<std::uint32_t>(end) - static_cast<std::uint32_t>(start));
    SeekTo(end);
    blocks_.pop_back();
}

} // namespace lrc::foundation
