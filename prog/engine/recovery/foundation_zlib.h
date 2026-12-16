#pragma once

#include "foundation.h"
#include <array>
#include <memory>

namespace lrc::foundation {

// Analysis layouts, not a fabricated host C++ vtable. Native zlib uses 32-bit
// unsigned long, pointers and its compiler's fastcall convention.
struct ZlibStream32 {
    std::uint32_t nextIn, availableIn, totalIn;
    std::uint32_t nextOut, availableOut, totalOut;
    std::uint32_t message, state, allocate, release, opaque;
    std::uint32_t dataType, adler, reserved;
};
struct ZlibInput32 {
    std::uint32_t base[5]; // vtable and IGenLoad's block Tab
    std::uint32_t source, progress;
    ZlibStream32 stream;
    std::uint8_t finished, initialized, padding[2];
};
static_assert(sizeof(ZlibStream32) == 0x38);
static_assert(offsetof(ZlibInput32, stream) == 0x1c);
static_assert(offsetof(ZlibInput32, finished) == 0x54);
static_assert(sizeof(ZlibInput32) == 0x58);

// Explicit host boundaries for native input slots +08/+14. TryRead must return
// a value in [0,bytes]; the native reader assumes that contract without a guard.
class ZlibInputSource {
public:
    virtual ~ZlibInputSource() = default;
    virtual std::int32_t TryRead(void* destination, std::int32_t bytes) = 0;
    virtual void SeekRelative(std::int32_t delta) = 0;
};
class ZlibProgress {
public:
    virtual ~ZlibProgress() = default;
    virtual void OnProgress(const char* sourceFile, std::int32_t sourceLine) = 0;
};
struct ZlibHeap {
    void* context = nullptr;
    void* (*allocate)(void*, std::uint32_t bytes) = nullptr;
    void (*release)(void*, void* allocation) = nullptr;
};

// The native objects share buffer 009A23A0 and byte 009B24A0. Pass the SAME
// workspace to readers that share the native global context. There is no native
// lock, reentrancy guard, or per-object compressed-input buffer.
struct ZlibWorkspace {
    std::array<std::uint8_t, 65536> input{};
    bool busy = false;
};

class ZlibError final : public StreamError {
public:
    ZlibError(std::int32_t code, const char* operation)
        : StreamError(operation), code_(code) {}
    std::int32_t Code() const noexcept { return code_; }
private:
    std::int32_t code_;
};

struct ZlibInputState {
    bool initialized, finished;
    std::uint32_t availableIn, availableOut, totalIn, totalOut, adler;
    bool codecAllocated;
};

// Readable ZlibLoadCB. The error bridge throws ZlibError instead of invoking
// native fatal/SEH machinery. The codec is the pinned, unmodified zlib 1.2.3.
// Its source is an upstream dependency, not a claim to have reauthored zlib.
class ZlibInput final : public ByteInput {
public:
    ZlibInput(ZlibInputSource&, ZlibWorkspace&, ZlibProgress* = nullptr,
              ZlibHeap = {}); // 0070F4B8
    ~ZlibInput();             // 0070F464, ordinary destructor semantics
    ZlibInput(const ZlibInput&) = delete;
    ZlibInput& operator=(const ZlibInput&) = delete;

    void Read(void* destination, std::int32_t bytes) override; // 0070F4F8
    std::int32_t Tell() const noexcept; // 0070F644: always -1
    std::int32_t TryRead(void*, std::int32_t) noexcept; // 0049627C: always 0
    void SeekTo(std::int32_t) noexcept; // 004010C4: no operation
    void SeekRelative(std::int32_t) noexcept; // same native entry

    // The inherited, already recovered IGenLoad block methods. With this
    // native Tell/Seek implementation, BlockRemaining is always BlockLength.
    std::int32_t BeginBlock();
    std::uint32_t BeginTaggedBlock();
    void EndBlock();
    std::int32_t BlockLength() const;
    std::int32_t BlockRemaining() const;
    std::size_t BlockDepth() const noexcept { return blocks_.size(); }

    // Analysis view; total/out/adler fields are meaningful after initialization.
    ZlibInputState State() const noexcept;

private:
    struct Codec;
    struct Block { std::int32_t start, length; };
    std::unique_ptr<Codec> codec_;
    ZlibInputSource& source_;
    ZlibWorkspace& workspace_;
    ZlibProgress* progress_;
    std::vector<Block> blocks_;
    bool initialized_ = false, finished_ = false;
};

} // namespace lrc::foundation
