#pragma once
#include "async_file_requests.h"

namespace lrc::foundation {

struct DiskGeometry {
    std::uint32_t sectorsPerCluster, bytesPerSector, freeClusters, totalClusters;
};
class AsyncFileHandleApi {
public:
    virtual ~AsyncFileHandleApi() = default;
    // Read-only, shared-read, OPEN_EXISTING, null security/template arguments.
    virtual std::uintptr_t Open(const char* filename, std::uint32_t attributes) = 0;
    virtual std::uint32_t LastError() = 0;
    virtual bool DiskSpace(const char* directory, DiskGeometry&) = 0;
    virtual bool Close(std::uintptr_t) = 0;
    virtual std::uint32_t Size(std::uintptr_t) = 0; // GetFileSize(handle,nullptr)
};
class Win32AsyncFileHandleApi final : public AsyncFileHandleApi {
public:
    std::uintptr_t Open(const char*, std::uint32_t) override;
    std::uint32_t LastError() override;
    bool DiskSpace(const char*, DiskGeometry&) override;
    bool Close(std::uintptr_t) override;
    std::uint32_t Size(std::uintptr_t) override;
};

std::uintptr_t OpenAsyncFile(AsyncFileHandleApi&, const char*, std::uint8_t unbuffered); // 007A5000
// The native stack copy requires a slash and a directory prefix below1024
// bytes. Paths outside that valid-memory domain throw StreamError.
std::uint32_t GetAsyncFileAlignment(AsyncFileHandleApi&, const char*); // 007A503C
// Closing any handle except INVALID_HANDLE_VALUE also closes the shared
// polling event. A zero handle is passed to CloseHandle, as in the original.
void CloseAsyncFile(AsyncFileRequests&, AsyncFileHandleApi&, std::uintptr_t); // 007A5608

} // namespace lrc::foundation
