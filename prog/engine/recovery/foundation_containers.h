#pragma once
#include <cstdint>

namespace lrc::foundation {
// Explicit allocator boundary for Tab/String. The callbacks correspond to
// native virtual slots +10, +08, +20, +24, not this struct's memory layout.
struct ContainerAllocator {
    void* context;
    void* (*allocate)(void*, std::uint32_t bytes);
    std::uint32_t (*getSize)(void*, void* block);
    void* (*reallocate)(void*, void* block, std::uint32_t bytes);
    void (*release)(void*, void* block);
};
struct RawStorage {
    std::int32_t capacity = 0, count = 0;
    unsigned char* data = nullptr;
};
struct Tab32 {
    std::int32_t capacity, count;
    std::uint32_t data, allocator;
};
static_assert(sizeof(Tab32) == 16);

// 00796D70: count<=0 returns the requested index unchanged. Otherwise only
// index>oldCount is clamped. Positive counts/nonnegative index, valid source
// span and nonoverflowing byte sizes are the native valid-input contract.
// Null source leaves inserted bytes untouched. Does not own storage itself.
std::int32_t InsertRecords(RawStorage& storage, ContainerAllocator& allocator,
    std::int32_t index, std::int32_t count, std::uint32_t stride,
    const void* source, std::int32_t growthQuantum);

// The same 006B814C operation for a trivially relocatable String record.
// Keeping allocation in the record's captured allocator permits native
// Tab<String> storage without byte-relocating a C++ owning object.
void AssignStringStorage(RawStorage&, ContainerAllocator&, const char*);

// Owning host representation of native String's Tab<char>. Count includes NUL;
// a newly constructed string has count=0, as opposed to assigned empty count=1.
class StringBuffer {
public:
    explicit StringBuffer(ContainerAllocator& allocator) noexcept; // 006B82B0 initializes only material+08's String
    ~StringBuffer();
    StringBuffer(const StringBuffer&) = delete;
    StringBuffer& operator=(const StringBuffer&) = delete;
    void Assign(const char* value); // 006B814C; allocation failure preserves old contents
    std::int32_t InsertBytes(std::int32_t index, const char* bytes, std::int32_t count); // 0079579C
    std::int32_t Insert(std::int32_t index, const char* text); // 007958B0
    std::int32_t AppendBytes(const char* bytes, std::int32_t count); // 00795968
    std::int32_t Append(const char* text); // 00795A68
    void NormalizeSlashes(); // 00795B0C
    void LowerAscii(); // 00795E14
    bool StartsWith(const char* prefix) const; // 00795E64
    bool EndsWith(const char* suffix, ContainerAllocator& temporaryAllocator) const; // 00795EB4
    const char* FindChar(unsigned char value, const char* from, bool forward) const; // 00796F58
    const char* CStr() const noexcept;
    char* Data() noexcept { return reinterpret_cast<char*>(storage_.data); }
    std::int32_t Length() const noexcept { return storage_.count > 0 ? storage_.count - 1 : 0; }
    const RawStorage& Storage() const noexcept { return storage_; }
private:
    friend class StringFormatOutput; // recovered 00794774/00794804 write the native Tab directly
    bool EnsureTerminator();
    RawStorage storage_;
    ContainerAllocator& allocator_;
};
}
