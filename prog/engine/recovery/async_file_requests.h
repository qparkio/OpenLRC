#pragma once
#include <array>
#include <cstddef>
#include <cstdint>

namespace lrc::foundation {

// The first20 bytes are Win32 OVERLAPPED. Native pool entries occupy32 bytes.
struct AsyncFileRequest {
    std::uint32_t internal, internalHigh, offset, offsetHigh, event;
    std::uint32_t error, transferred;
    std::uint8_t completed, padding[3];
};
static_assert(sizeof(AsyncFileRequest) == 32 && offsetof(AsyncFileRequest, completed) == 28);
void CompleteAsyncFileRead(AsyncFileRequest&, std::uint32_t error, std::uint32_t transferred); // 007A5110

class AsyncFileApi {
public:
    virtual ~AsyncFileApi() = default;
    virtual bool Read(std::uintptr_t file, void* buffer, std::uint32_t bytes, AsyncFileRequest&) = 0;
    virtual std::uint32_t LastError() = 0;
    virtual std::uintptr_t CreatePollEvent() = 0; // CreateEventA(nullptr,FALSE,FALSE,nullptr)
    virtual std::uint32_t PollEvent(std::uintptr_t event) = 0; // zero timeout, alertable
};
class Win32AsyncFileApi final:public AsyncFileApi {
public:
    bool Read(std::uintptr_t, void*, std::uint32_t, AsyncFileRequest&) override;
    std::uint32_t LastError() override;
    std::uintptr_t CreatePollEvent() override;
    std::uint32_t PollEvent(std::uintptr_t) override;
};

// Original globals9B6560,9B6960,9B6964 made explicit. The owning thread also
// executes completion callbacks during alertable waits. Acquire/Release are
// not atomic; releasing a pending entry does not cancel its OS request.
struct AsyncFileRequests {
    std::array<AsyncFileRequest,32> entries{};
    std::uint32_t used = 0;
    std::uintptr_t pollEvent = 0;
};
std::int32_t AcquireAsyncFileRequest(AsyncFileRequests&); // 007A50D8
void ReleaseAsyncFileRequest(AsyncFileRequests&, std::int32_t); // 007A627C
bool BeginAsyncFileRead(AsyncFileRequests&, AsyncFileApi&, std::uintptr_t file,
    std::int32_t request, std::uint32_t offset, void* buffer, std::uint32_t bytes); // 007A616C
// Native Poll does not validate the slot or require its used bit. Valid indices
// are0..31; an out-of-range index is an explicit invalid-memory-domain error.
bool PollAsyncFileRead(AsyncFileRequests&, AsyncFileApi&, std::int32_t request,
    std::uint32_t* transferred); // 007A6210

} // namespace lrc::foundation
