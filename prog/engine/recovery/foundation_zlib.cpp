#include "foundation_zlib.h"
#define Z_PREFIX
#include "vendor/zlib-1.2.3/zlib.h"
#include <cstdlib>
#include <cstring>

namespace lrc::foundation {
namespace {
constexpr char SourceFile[] = "../..\\prog/engine/core\\ZlibSaveLoad.cpp";
void* HeapAllocate(void*, std::uint32_t bytes) { return std::malloc(bytes); }
void HeapRelease(void*, void* allocation) { std::free(allocation); }
std::uint32_t DecodeWord(const std::uint8_t* value) {
    return static_cast<std::uint32_t>(value[0]) |
        (static_cast<std::uint32_t>(value[1]) << 8) |
        (static_cast<std::uint32_t>(value[2]) << 16) |
        (static_cast<std::uint32_t>(value[3]) << 24);
}
}

struct ZlibInput::Codec {
    z_stream stream{};
    ZlibHeap heap;

    explicit Codec(ZlibHeap requested) : heap(requested) {
        if (!heap.allocate && !heap.release) heap = {nullptr, HeapAllocate, HeapRelease};
        if (!heap.allocate || !heap.release)
            throw StreamError("zlib heap adapter requires allocate and release");
    }
    static voidpf Allocate(voidpf opaque, uInt items, uInt size) {
        auto& self = *static_cast<Codec*>(opaque);
        // Native 007D7064 multiplies the two 32-bit factors, then calls malloc.
        return self.heap.allocate(self.heap.context, static_cast<std::uint32_t>(items * size));
    }
    static void Release(voidpf opaque, voidpf allocation) {
        auto& self = *static_cast<Codec*>(opaque);
        self.heap.release(self.heap.context, allocation);
    }
};

ZlibInput::ZlibInput(ZlibInputSource& source, ZlibWorkspace& workspace,
                   ZlibProgress* progress, ZlibHeap heap)
    : codec_(std::make_unique<Codec>(heap)), source_(source),
      workspace_(workspace), progress_(progress) {
    static_assert(sizeof(z_stream) == 0x38, "native codec requires the x86 build");
    // 0070F4B8 leaves the codec uninitialized, next_in/avail_in zero and both
    // flags false. Its initial opaque=global IMemAlloc is overwritten with NULL
    // by inflateInit's default zalloc branch and never used by the decoder.
}

ZlibInput::~ZlibInput() {
    // 0070F464 destroys only the inherited block Tab. It does NOT call
    // inflateEnd when abandoned or when a fragmented trailer remains unread.
    // Keep this native ownership defect visible: the caller's heap arena may
    // reclaim abandoned allocations, but this destructor does not invent it.
}

void ZlibInput::Read(void* destination, std::int32_t bytes) {
    workspace_.busy = true;
    if (progress_) progress_->OnProgress(SourceFile, 0x33);
    auto& stream = codec_->stream;
    if (!initialized_) {
        // Adapt the original CRT malloc/free boundary. No codec operation is
        // replaced: inflateInit_, inflate and inflateEnd execute zlib 1.2.3.
        stream.zalloc = Codec::Allocate;
        stream.zfree = Codec::Release;
        stream.opaque = codec_.get();
        const auto status = inflateInit_(&stream, "1.2.3", 0x38);
        if (status != Z_OK) throw ZlibError(status, "inflateInit");
        initialized_ = true;
    }
    stream.next_out = static_cast<Bytef*>(destination);
    stream.avail_out = static_cast<uInt>(bytes);
    int status;
    do {
        if (progress_) progress_->OnProgress(SourceFile, 0x43);
        if (stream.avail_in == 0) {
            stream.avail_in = static_cast<uInt>(source_.TryRead(workspace_.input.data(), 65536));
            stream.next_in = workspace_.input.data();
        }
        status = inflate(&stream, Z_SYNC_FLUSH);
        if (status != Z_OK && status != Z_STREAM_END)
            throw ZlibError(status, "inflate");
        // This exact native condition can loop forever if bytes exceeds the
        // decoded length. There is deliberately no fabricated EOF success.
    } while (stream.avail_out != 0);

    if (status == Z_STREAM_END) {
        source_.SeekRelative(-static_cast<std::int32_t>(stream.avail_in));
        const auto ended = inflateEnd(&stream);
        if (ended != Z_OK) throw ZlibError(ended, "inflateEnd");
        finished_ = true;
    }
    // Original does not clear this byte on a fatal path/callback interruption.
    workspace_.busy = false;
}

std::int32_t ZlibInput::Tell() const noexcept { return -1; }
std::int32_t ZlibInput::TryRead(void*, std::int32_t) noexcept { return 0; }
void ZlibInput::SeekTo(std::int32_t) noexcept {}
void ZlibInput::SeekRelative(std::int32_t) noexcept {}

std::int32_t ZlibInput::BeginBlock() {
    std::uint8_t encoded[4];
    Read(encoded, 4);
    const auto length = DecodeWord(encoded);
    if (length & 0x80000000u) throw StreamError("negative binary block length");
    blocks_.push_back({Tell(), static_cast<std::int32_t>(length)});
    return static_cast<std::int32_t>(length);
}
std::uint32_t ZlibInput::BeginTaggedBlock() {
    BeginBlock();
    std::uint8_t encoded[4];
    Read(encoded, 4);
    return DecodeWord(encoded);
}
void ZlibInput::EndBlock() {
    if (blocks_.empty()) throw StreamError("end binary block without begin");
    const auto& block = blocks_.back();
    const auto wrapped = static_cast<std::uint32_t>(block.start) +
        static_cast<std::uint32_t>(block.length);
    std::int32_t end;
    std::memcpy(&end, &wrapped, sizeof end);
    SeekTo(end);
    blocks_.pop_back();
}
std::int32_t ZlibInput::BlockLength() const {
    if (blocks_.empty()) throw StreamError("binary block length without begin");
    return blocks_.back().length;
}
std::int32_t ZlibInput::BlockRemaining() const {
    if (blocks_.empty()) throw StreamError("binary block remaining without begin");
    const auto& block = blocks_.back();
    const auto wrapped = static_cast<std::uint32_t>(block.start) -
        static_cast<std::uint32_t>(Tell()) + static_cast<std::uint32_t>(block.length);
    std::int32_t result;
    std::memcpy(&result, &wrapped, sizeof result);
    return result;
}
ZlibInputState ZlibInput::State() const noexcept {
    const auto& stream = codec_->stream;
    return {initialized_, finished_, stream.avail_in, stream.avail_out,
        stream.total_in, stream.total_out, stream.adler, stream.state != nullptr};
}

} // namespace lrc::foundation
