#pragma once

#include "foundation.h"

namespace lrc::foundation {

// The native file descriptor is NOT a FILE*. It contains {filesystem*, id}.
// This host interface adapts only the verified FS slots +10/+14/+18/+1C.
// Native handles are opaque 32-bit words, including a valid zero handle.
class FileSystemIo {
public:
    virtual ~FileSystemIo() = default;
    virtual std::int32_t Read(std::uint32_t id, void*, std::int32_t bytes) = 0;
    virtual std::int32_t Write(std::uint32_t id, const void*, std::int32_t bytes) = 0;
    virtual std::int32_t Seek(std::uint32_t id, std::int32_t offset, std::int32_t origin) = 0;
    virtual std::int32_t Tell(std::uint32_t id) = 0;
};
struct FileHandle {
    FileSystemIo* filesystem;
    std::uint32_t id;
};
std::int32_t ReadFile(FileHandle&, void*, std::int32_t bytes);       // 0079CF68
std::int32_t WriteFile(FileHandle&, const void*, std::int32_t bytes); // 0079CF80
std::int32_t SeekFile(FileHandle&, std::int32_t offset, std::int32_t origin); // 0079D004
std::int32_t TellFile(FileHandle&);                                // 0079D01C

// 0079CF98. Preserves CR/LF and the original full-buffer off-by-one: with
// limit N it reads at most N-1 characters but then writes NUL at index N.
// Storage must have at least max(2, N+1) bytes; EOF writes NUL at the current
// index and returns nullptr, even after reading part of an unterminated line.
char* ReadFileLine(char* destination, std::int32_t limit, FileHandle&);

class FileReadError final : public StreamError {
public:
    FileReadError(std::int32_t line, std::int32_t position);
    const char* SourceFile() const noexcept;
    std::int32_t SourceLine() const noexcept { return line_; }
    std::int32_t Position() const noexcept { return position_; }
private:
    std::int32_t line_, position_;
};

// 007A2758 and vtable A0FB1C. Borrowed handle: the destructor releases the
// block stack, never closes or frees the descriptor. Null handles are allowed.
class FileInput final : public ByteInput {
public:
    explicit FileInput(FileHandle* handle) noexcept;
    void Read(void*, std::int32_t bytes) override;             // 007A2798
    std::int32_t TryRead(void*, std::int32_t bytes);            // 007A2814
    std::int32_t Tell();                                      // 007A2830
    void SeekTo(std::int32_t position);                       // 007A28AC
    void SeekRelative(std::int32_t delta);                    // 007A292C
    std::int32_t BeginBlock();
    std::uint32_t BeginTaggedBlock();
    void EndBlock();
    std::int32_t BlockLength();
    std::int32_t BlockRemaining();
    std::size_t BlockDepth() const noexcept { return blocks_.size(); }
private:
    struct Block { std::int32_t start, length; };
    FileHandle* handle_;
    std::vector<Block> blocks_;
};

// 007A2144 and vtable A0FB4C. Save callbacks have SeekFromEnd, not SeekRelative.
// They report failures through the native save-exception category, with no
// source-line or position payload. StreamError is the portable throw boundary.
class FileOutput final : public ByteOutput {
public:
    explicit FileOutput(FileHandle* handle) noexcept;
    void Write(const void*, std::int32_t bytes) override;      // 007A2184
    std::int32_t Tell();                                      // 007A21D0
    void SeekTo(std::int32_t position);                       // 007A2214
    void SeekFromEnd(std::int32_t delta);                     // 007A2264
    void BeginBlock();
    void BeginTaggedBlock(std::uint32_t tag);
    void EndBlock();
    std::size_t BlockDepth() const noexcept { return blocks_.size(); }
private:
    FileHandle* handle_;
    std::vector<std::int32_t> blocks_;
};

} // namespace lrc::foundation
