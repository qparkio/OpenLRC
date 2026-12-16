#include "async_file_handles.h"
#include "foundation.h"
#include <cstring>
#include <limits>
#define NOMINMAX
#include <windows.h>

namespace lrc::foundation {
namespace {
constexpr auto InvalidHandle = std::numeric_limits<std::uintptr_t>::max();
}

std::uintptr_t OpenAsyncFile(AsyncFileHandleApi& api, const char* filename,
    std::uint8_t unbuffered) {
    const auto attributes = 0x48000080u | (unbuffered ? 0x20000000u : 0);
    const auto file = api.Open(filename, attributes);
    if (file != InvalidHandle)
        return file;
    api.LastError();
    return 0;
}

std::uint32_t GetAsyncFileAlignment(AsyncFileHandleApi& api, const char* filename) {
    const auto length = std::strlen(filename);
    auto slash = length;
    while (slash && filename[slash - 1] != '/' && filename[slash - 1] != '\\')
        --slash;
    if (!slash || slash > 1024)
        throw StreamError("async alignment path exceeds the native stack-copy domain");
    --slash;
    char directory[1024];
    std::memcpy(directory, filename, slash);
    directory[slash] = '\0';
    DiskGeometry geometry;
    return api.DiskSpace(slash > 1 ? directory : nullptr, geometry) ? geometry.bytesPerSector : 0;
}

void CloseAsyncFile(AsyncFileRequests& requests, AsyncFileHandleApi& api,
    std::uintptr_t file) {
    if (file == InvalidHandle)
        return;
    api.Close(file);
    if (requests.pollEvent) {
        api.Close(requests.pollEvent);
        requests.pollEvent = 0;
    }
}

std::uintptr_t Win32AsyncFileHandleApi::Open(const char* filename, std::uint32_t attributes) {
    return reinterpret_cast<std::uintptr_t>(CreateFileA(filename, GENERIC_READ,
        FILE_SHARE_READ, nullptr, OPEN_EXISTING, attributes, nullptr));
}
std::uint32_t Win32AsyncFileHandleApi::LastError() {
    return GetLastError();
}
bool Win32AsyncFileHandleApi::DiskSpace(const char* directory, DiskGeometry& geometry) {
    DWORD sectors, bytes, freeClusters, totalClusters;
    if (!GetDiskFreeSpaceA(directory, &sectors, &bytes, &freeClusters, &totalClusters))
        return false;
    geometry = {sectors, bytes, freeClusters, totalClusters};
    return true;
}
bool Win32AsyncFileHandleApi::Close(std::uintptr_t file) {
    return CloseHandle(reinterpret_cast<HANDLE>(file)) != FALSE;
}
std::uint32_t Win32AsyncFileHandleApi::Size(std::uintptr_t file) {
    return GetFileSize(reinterpret_cast<HANDLE>(file), nullptr);
}

} // namespace lrc::foundation
