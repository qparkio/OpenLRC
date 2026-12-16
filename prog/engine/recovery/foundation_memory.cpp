#include "foundation.h"
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <cstring>

namespace lrc::foundation {

char* DuplicateString(const char* text, AllocationProvider allocator) {
    // 007A7E74..007A7EB8: null does not dereference the allocator.
    if (!text) return nullptr;
    const std::size_t bytes = std::strlen(text) + 1;
    auto* result = static_cast<char*>(allocator.allocate(allocator.context, bytes));
    if (result) std::memcpy(result, text, bytes);
    return result;
}

std::int32_t AtomicFetchIncrement(std::int32_t& value) {
    static_assert(sizeof(LONG) == sizeof(value));
    return static_cast<std::int32_t>(InterlockedExchangeAdd(
        reinterpret_cast<volatile LONG*>(&value), 1));
}

std::int32_t AtomicFetchDecrement(std::int32_t& value) {
    return static_cast<std::int32_t>(InterlockedExchangeAdd(
        reinterpret_cast<volatile LONG*>(&value), -1));
}

VirtualRegion::VirtualRegion() noexcept : base_(nullptr), reserved_(0), committed_(0) {}
VirtualRegion::~VirtualRegion() { Release(); }

void VirtualRegion::Release() noexcept {
    // 007A889C clears fields only when a region exists. After failed Reserve,
    // native preserves the requested reserved size even if Release is called.
    if (base_) {
        VirtualFree(base_, 0, MEM_RELEASE);
        base_ = nullptr;
        reserved_ = 0;
        committed_ = 0;
    }
}

void* VirtualRegion::Reserve(std::uint32_t bytes) {
    Release();
    base_ = VirtualAlloc(nullptr, bytes, MEM_RESERVE, PAGE_READWRITE);
    reserved_ = bytes;
    committed_ = 0;
    return base_;
}

bool VirtualRegion::Commit(std::uint32_t bytes) {
    // Native routes this invalid-domain condition through its assert callback
    // (007A88F3), which can resume execution. The portable diagnostic bridge
    // throws rather than invoking an unbound native callback.
    if (bytes > reserved_) throw std::out_of_range("VirtualRegion commit exceeds reserve");
    const bool success = VirtualAlloc(base_, bytes, MEM_COMMIT, PAGE_READWRITE) != nullptr;
    if (success) committed_ = bytes;
    return success;
}

} // namespace lrc::foundation
