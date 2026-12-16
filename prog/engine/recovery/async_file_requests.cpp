#include "async_file_requests.h"
#define WIN32_LEAN_AND_MEAN
#include <Windows.h>
#include <cstring>
#include <stdexcept>

namespace lrc::foundation {
namespace {
void CALLBACK CompleteWin32Read(DWORD error, DWORD transferred, OVERLAPPED* overlapped) {
    CompleteAsyncFileRead(*reinterpret_cast<AsyncFileRequest*>(overlapped), error, transferred);
}
}
void CompleteAsyncFileRead(AsyncFileRequest& request, std::uint32_t error, std::uint32_t bytes) {
    request.error = error;
    request.completed = 1;
    request.transferred = bytes;
}
bool Win32AsyncFileApi::Read(std::uintptr_t file, void* buffer, std::uint32_t bytes, AsyncFileRequest& request) {
    static_assert(sizeof(OVERLAPPED) == 20 && offsetof(OVERLAPPED, hEvent) == 16);
    return ::ReadFileEx(reinterpret_cast<HANDLE>(file), buffer, bytes,
        reinterpret_cast<OVERLAPPED*>(&request), CompleteWin32Read) != FALSE;
}
std::uint32_t Win32AsyncFileApi::LastError() { return ::GetLastError(); }
std::uintptr_t Win32AsyncFileApi::CreatePollEvent() {
    return reinterpret_cast<std::uintptr_t>(::CreateEventA(nullptr, FALSE, FALSE, nullptr));
}
std::uint32_t Win32AsyncFileApi::PollEvent(std::uintptr_t event) {
    return ::WaitForSingleObjectEx(reinterpret_cast<HANDLE>(event), 0, TRUE);
}
std::int32_t AcquireAsyncFileRequest(AsyncFileRequests& requests) {
    for(std::int32_t index = 0; index < 32; ++index) {
        const auto bit = std::uint32_t{1} << index;
        if(!(requests.used & bit)) { requests.used |= bit; return index; }
    }
    return -1;
}
void ReleaseAsyncFileRequest(AsyncFileRequests& requests, std::int32_t index) {
    if(index >= 0 && index < 32) requests.used &= ~(std::uint32_t{1} << index);
}
bool BeginAsyncFileRead(AsyncFileRequests& requests, AsyncFileApi& api, std::uintptr_t file,
        std::int32_t index, std::uint32_t offset, void* buffer, std::uint32_t bytes) {
    if(index < 0 || index >= 32 || !(requests.used & (std::uint32_t{1} << index))) return false;
    auto& request = requests.entries[index];
    std::memset(&request, 0, sizeof request);
    request.offset = offset; // OffsetHigh remains zero, even for a negative signed offset.
    if(api.Read(file, buffer, bytes, request)) return true;
    if(!api.LastError()) return true; // Preserved native false-return/zero-error case.
    api.LastError();
    return false;
}
bool PollAsyncFileRead(AsyncFileRequests& requests, AsyncFileApi& api, std::int32_t index,
        std::uint32_t* transferred) {
    if(index < 0 || index >= 32) throw std::out_of_range("native async request index");
    auto& request = requests.entries[index];
    if(!request.completed) {
        if(!requests.pollEvent) requests.pollEvent = api.CreatePollEvent();
        api.PollEvent(requests.pollEvent); // Return code and creation failure are ignored.
        if(!request.completed) return false;
    }
    if(transferred) *transferred = request.transferred;
    return true; // Completion error is retained in the entry, not checked here.
}
} // namespace lrc::foundation
