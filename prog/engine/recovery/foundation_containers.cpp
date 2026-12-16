#include "foundation_containers.h"
#include <algorithm>
#include <cstring>

namespace lrc::foundation {
std::int32_t InsertRecords(RawStorage& s, ContainerAllocator& a, std::int32_t index,
        std::int32_t count, std::uint32_t stride, const void* source, std::int32_t quantum) {
    if (count <= 0) return index;
    if (quantum < 1) quantum = 1;
    if (index > s.count) index = s.count;
    const auto offset = std::uint32_t(index) * stride;
    const auto insertedBytes = std::uint32_t(count) * stride;
    const auto tailBytes = std::uint32_t(s.count - index) * stride;
    if (s.count + count > s.capacity) {
        const auto requested = std::uint32_t(((s.count + count + quantum - 1) / quantum) * quantum) * stride;
        auto* next = static_cast<unsigned char*>(a.allocate(a.context, requested));
        const auto actualBytes = a.getSize(a.context, next); // native calls even on allocation failure
        if (!next) return -1;
        if (index) std::memmove(next, s.data, offset);
        if (source) std::memmove(next + offset, source, insertedBytes);
        if (index != s.count) std::memmove(next + offset + insertedBytes, s.data + offset, tailBytes);
        if (s.data) a.release(a.context, s.data);
        s.data = next;
        s.capacity = static_cast<std::int32_t>(actualBytes / stride);
    } else {
        if (index != s.count) std::memmove(s.data + offset + insertedBytes, s.data + offset, tailBytes);
        if (source) std::memmove(s.data + offset, source, insertedBytes);
    }
    s.count += count;
    return index;
}

StringBuffer::StringBuffer(ContainerAllocator& allocator) noexcept : allocator_(allocator) {}
StringBuffer::~StringBuffer() { if (storage_.data) allocator_.release(allocator_.context, storage_.data); }
const char* StringBuffer::CStr() const noexcept {
    return storage_.data && storage_.count > 0 ? reinterpret_cast<const char*>(storage_.data) : "";
}
void AssignStringStorage(RawStorage& storage_,ContainerAllocator& allocator_,const char* value) {
    const auto count = value ? static_cast<std::int32_t>(std::strlen(value) + 1) : 1;
    if (storage_.capacity < count) {
        auto* next = static_cast<unsigned char*>(allocator_.reallocate(allocator_.context, storage_.data, count));
        const auto actual = allocator_.getSize(allocator_.context, next);
        if (!next) return;
        storage_.data = next;
        storage_.capacity = static_cast<std::int32_t>(actual);
    }
    storage_.count = count;
    if (value) std::memmove(storage_.data, value, count);
    else *storage_.data = 0;
}
void StringBuffer::Assign(const char* value) { AssignStringStorage(storage_,allocator_,value); }
bool StringBuffer::EnsureTerminator() {
    if (storage_.count != 0) return true;
    Assign(nullptr);
    return storage_.count != 0;
}
std::int32_t StringBuffer::InsertBytes(std::int32_t index, const char* bytes, std::int32_t count) {
    if (!EnsureTerminator()) return -1;
    index = std::clamp(index, 0, storage_.count - 1);
    if (count <= 0) return index;
    const auto result = InsertRecords(storage_, allocator_, index, count, 1, bytes, 8);
    if (!bytes && result >= 0) std::memset(storage_.data + result, ' ', count);
    return result;
}
std::int32_t StringBuffer::Insert(std::int32_t index, const char* text) {
    if (!EnsureTerminator()) return -1;
    index = std::clamp(index, 0, storage_.count - 1);
    if (!text) return index;
    return InsertRecords(storage_, allocator_, index, static_cast<std::int32_t>(std::strlen(text)), 1, text, 8);
}
std::int32_t StringBuffer::AppendBytes(const char* bytes, std::int32_t count) {
    if (!EnsureTerminator()) return -1;
    return InsertBytes(storage_.count - 1, bytes, count);
}
std::int32_t StringBuffer::Append(const char* text) {
    if (!EnsureTerminator()) return -1;
    if (!text) return storage_.count - 1;
    return InsertRecords(storage_, allocator_, storage_.count - 1, static_cast<std::int32_t>(std::strlen(text)), 1, text, 8);
}
void StringBuffer::NormalizeSlashes() {
    for (auto i = storage_.count - 2; i >= 0; --i) if (storage_.data[i] == '\\') storage_.data[i] = '/';
}
void StringBuffer::LowerAscii() {
    for (std::int32_t i = 0; i < Length(); ++i)
        if (storage_.data[i] >= 'A' && storage_.data[i] <= 'Z') storage_.data[i] += 'a' - 'A';
}
bool StringBuffer::StartsWith(const char* prefix) const {
    const char* text = CStr();
    while (*prefix) if (*text++ != *prefix++) return false;
    return true;
}
bool StringBuffer::EndsWith(const char* suffix, ContainerAllocator& temporaryAllocator) const {
    const char* text = CStr();
    const auto length = std::strlen(text), ending = std::strlen(suffix);
    if (ending > length) return false;
    // The original constructs an owning temporary String for the tail. Keep
    // this allocation, including its empty fallback if it fails.
    StringBuffer tail(temporaryAllocator);
    tail.Assign(text + length - ending);
    return !std::strcmp(tail.CStr(), suffix);
}
const char* StringBuffer::FindChar(unsigned char value, const char* from, bool forward) const {
    const char* text = CStr();
    const char* end = text + Length();
    if (forward) {
        if (!from) from = text;
        for (; from < end; ++from) if (static_cast<unsigned char>(*from) == value) return from;
    } else {
        if (!from) from = end;
        // Native reverse search starts one byte BEFORE the supplied cursor.
        for (; from > text; ) if (static_cast<unsigned char>(*--from) == value) return from;
    }
    return nullptr;
}
}
