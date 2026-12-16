#pragma once
#include "../recovery/async_buffered_input.h"
#include "../recovery/foundation_synchronization.h"

namespace lrc::input {

// The native class contains separate IGenSave and IGenLoad bases. Vtable
// words below are original-image identities, never callable host pointers.
struct StreamBlockBase {
    std::uint32_t virtualTable;
    foundation::RawStorage blocks;
    foundation::ContainerAllocator* allocator;
};
struct MessageBufferData {
    std::uint8_t readFailed, writeFailed, padding[2];
    std::uint8_t* bytes;
    std::int32_t capacity, available, pending;
    std::int32_t readCursor, writeCursor, committedCursor;
    std::int32_t lastEventType, lastEventStart;
    std::int32_t pendingEventType, pendingEventStart;
};
struct MessageBuffer {
    StreamBlockBase output, input;
    MessageBufferData data;
};
static_assert(sizeof(StreamBlockBase) == 0x14);
static_assert(sizeof(MessageBufferData) == 0x30);
static_assert(sizeof(MessageBuffer) == 0x58);
static_assert(offsetof(MessageBuffer, data) == 0x28);

void WriteMessageBytes(MessageBufferData&, const void*, std::int32_t); // 006CA940
void ReadMessageBytes(MessageBufferData&, void*, std::int32_t);       // 006CA9E0
std::int32_t TryReadMessageBytes(MessageBufferData&, void*, std::int32_t); // 006CA9B8
void SkipMessageBytes(MessageBufferData&, std::int32_t);              // 006C9BD8
void PatchMessageBytes(MessageBufferData&, std::int32_t position, const void*, std::int32_t); // 006C9D6C
void CommitMessageBytes(MessageBufferData&); // 006C9DC0
void CancelMessageBytes(MessageBufferData&); // 006C9DE0

// Semantic stream adapters use the same buffer for event serializers and
// deserializers, without casting a host virtual object to the old dual ABI.
class MessageBufferIo final : public foundation::ByteInput, public foundation::ByteOutput {
public:
    explicit MessageBufferIo(MessageBufferData& state) : state_(state) {}
    void Read(void* destination, std::int32_t count) override {ReadMessageBytes(state_, destination, count);}
    void Write(const void* source, std::int32_t count) override {WriteMessageBytes(state_, source, count);}
    std::int32_t TryRead(void* destination, std::int32_t count) {return TryReadMessageBytes(state_, destination, count);}
private:
    MessageBufferData& state_;
};

struct MessageBufferRuntime {
    MessageBuffer* buffer = nullptr; // 009A195C
    void** lockCell = nullptr;      // 009A1958
    std::int32_t lengthPosition = -1; // 0092D2BC
    std::int32_t mouseMoveType = 0;   // 009A1974
    const std::int32_t* registeredMouseMoveType = nullptr; // optional shared event-name storage
    std::int32_t CurrentMouseMoveType() const {return registeredMouseMoveType ? *registeredMouseMoveType : mouseMoveType;}
    foundation::ContainerAllocator* objectAllocator = nullptr; // manager2, read on each use
    foundation::ContainerAllocator* blockAllocator = nullptr;  // manager1, captured by each base
    foundation::FileDescriptorHeap lockHeap{}, globalDelete{};
    foundation::CriticalSectionPlatform* locks = nullptr;
    foundation::CriticalSectionDiagnostics diagnostics{};
    // Host stream position for cancellation boundaries. It is not stored in
    // MessageBufferData, and neither native stream/base layout changes.
    std::uint64_t consumedBytes = 0;
};

void InitializeMessageBuffer(MessageBufferRuntime&); // 006CBA94
void DestroyMessageBuffer(MessageBuffer&, foundation::ContainerAllocator& currentObjectAllocator); // 006C94C4
void DeleteMessageBuffer(MessageBuffer*, std::uint32_t flags, MessageBufferRuntime&); // 006C94A4
MessageBuffer* BeginInputEvent(MessageBufferRuntime&, const std::int32_t& eventType); // 006C9C2C
void EndInputEvent(MessageBufferRuntime&); // 006C9D00

} // namespace lrc::input
