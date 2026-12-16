#ifndef _CRT_SECURE_NO_WARNINGS
#define _CRT_SECURE_NO_WARNINGS
#endif
#include "foundation_physical_filesystem.h"
#include "foundation_string_concat.h"
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <io.h>
#include <new>
#include <cerrno>
#include <direct.h>

namespace lrc::foundation {
namespace {
std::int32_t SignedBits(std::uint32_t value) {
    std::int32_t result;
    std::memcpy(&result, &value, sizeof result);
    return result;
}
const char* SkipDotSlash(const char* name) {
    return name[0] == '.' && name[1] == '/' ? name + 2 : name;
}
struct TemporaryStorage {
    RawStorage value;
    ContainerAllocator& allocator;
    ~TemporaryStorage() { if (value.data) allocator.release(allocator.context, value.data); }
    const char* CStr() const {
        return value.data && value.count > 0 ? reinterpret_cast<char*>(value.data) : "";
    }
};
}

char* CrtDiskFileApi::FullPath(char* target, const char* name, std::uint32_t bytes) {
    return _fullpath(target, name, bytes);
}
void* CrtDiskFileApi::Open(const char* name, const char* mode) { return std::fopen(name, mode); }
std::int32_t CrtDiskFileApi::Close(void* file) { return std::fclose(static_cast<std::FILE*>(file)); }
std::uint32_t CrtDiskFileApi::Read(void* out, std::uint32_t bytes, void* file) {
    return static_cast<std::uint32_t>(std::fread(out, 1, bytes, static_cast<std::FILE*>(file)));
}
std::uint32_t CrtDiskFileApi::Write(const void* in, std::uint32_t bytes, void* file) {
    return static_cast<std::uint32_t>(std::fwrite(in, 1, bytes, static_cast<std::FILE*>(file)));
}
std::int32_t CrtDiskFileApi::Seek(void* file, std::int32_t offset, std::int32_t origin) {
    return std::fseek(static_cast<std::FILE*>(file), offset, origin);
}
std::int32_t CrtDiskFileApi::Tell(void* file) { return std::ftell(static_cast<std::FILE*>(file)); }
std::int32_t CrtDiskFileApi::Descriptor(void* file) { return _fileno(static_cast<std::FILE*>(file)); }
std::int32_t CrtDiskFileApi::FileLength(std::int32_t descriptor) { return _filelength(descriptor); }
std::int32_t CrtDiskFileApi::Access(const char* path, std::int32_t mode) { return _access(path, mode); }
std::int32_t CrtDiskFileApi::Rename(const char* from, const char* to) { return std::rename(from, to); }
std::int32_t CrtDiskFileApi::Remove(const char* path) { return std::remove(path); }
std::int32_t CrtDiskFileApi::MakeDirectory(const char* path) { return _mkdir(path); }
std::int32_t CrtDiskFileApi::DeleteDirectory(const char* path) { return _rmdir(path); }
std::int32_t CrtDiskFileApi::ErrorNumber() { return errno; }
std::int32_t CrtDiskFileApi::FindFirst(const char* pattern, DiskFindData32& result) {
    static_assert(sizeof(_finddata32_t) == sizeof(DiskFindData32));
    _finddata32_t native;
    std::memcpy(&native, &result, sizeof native);
    const auto handle = _findfirst32(pattern, &native);
    std::memcpy(&result, &native, sizeof result);
    return static_cast<std::int32_t>(handle);
}
std::int32_t CrtDiskFileApi::FindNext(std::int32_t search, DiskFindData32& result) {
    _finddata32_t native;
    std::memcpy(&native, &result, sizeof native);
    const auto status = _findnext32(search, &native);
    std::memcpy(&result, &native, sizeof result);
    return status;
}
std::int32_t CrtDiskFileApi::FindClose(std::int32_t search) { return _findclose(search); }
void CrtDiskFileApi::Lock() { mutex_.lock(); }
void CrtDiskFileApi::Unlock() { mutex_.unlock(); }

struct PhysicalFileSystem::SearchState {
    std::int32_t search;
    DiskFindData32 data;
    std::uint8_t includeDirectories;
};

PhysicalFileSystem::PhysicalFileSystem(const char* root, DiskFileTable& table,
        ContainerAllocator& temporaryAllocator, FileDescriptorHeap heap, DiskSearchWorkspace& workspace)
    : table_(table), temporaryAllocator_(temporaryAllocator), searchHeap_(heap), workspace_(workspace) {
    static_assert(sizeof(SearchState) == 0x120);
    static_assert(offsetof(SearchState, includeDirectories) == 0x11c);
    static_assert(sizeof(void*) == 4, "native shared file/search handles are x86 words");
    if (root) {
        // The native constructor ignores the _fullpath return and examines its
        // destination, whose first byte was set to zero before the call.
        table_.api.FullPath(root_.data(), root, 128);
        const auto length = std::strlen(root_.data());
        if (length && root_[length - 1] != '\\' && root_[length - 1] != '/') {
            if (length + 1 >= root_.size())
                throw StreamError("physical root separator would overflow native 128-byte field");
            root_[length] = '\\'; root_[length + 1] = 0;
        }
    }
}
void PhysicalFileSystem::Destroy() { delete this; }
bool PhysicalFileSystem::IsReady() { return true; } // native slot525288 is the verified constant1
bool PhysicalFileSystem::IsArchive() { return false; } // native7EF7E8 is xor eax,eax;ret

bool PhysicalFileSystem::Exists(const char* name) {
    if (!name || !*name)
        throw StreamError("native readable-path query reads before an empty input string");
    name = SkipDotSlash(name);
    const auto length = std::strlen(name);
    // For original "./", the native strlen-1 read refers to the original '/'
    // and returns false. An originally empty argument is a distinct invalid case.
    if (!length || name[length - 1] == '/' || name[length - 1] == '\\') return false;
    StringBuffer prefix(temporaryAllocator_), suffix(temporaryAllocator_);
    prefix.Assign(root_.data());
    suffix.Assign(name);
    TemporaryStorage fullName{ConcatenateStrings(prefix.Storage(), suffix.Storage(), temporaryAllocator_), temporaryAllocator_};
    return table_.api.Access(fullName.CStr(), 4) == 0;
} // native order: access, destroy result, suffix, prefix
bool PhysicalFileSystem::ExistsPath(const char* name) {
    if (!name) throw StreamError("native presence query requires a path string");
    name = SkipDotSlash(name);
    StringBuffer prefix(temporaryAllocator_), suffix(temporaryAllocator_);
    prefix.Assign(root_.data());
    suffix.Assign(name);
    TemporaryStorage fullName{ConcatenateStrings(prefix.Storage(), suffix.Storage(), temporaryAllocator_), temporaryAllocator_};
    return table_.api.Access(fullName.CStr(), 0) == 0;
}

std::uint32_t PhysicalFileSystem::Open(const char* name, std::uint32_t flags) {
    if (flags & 8) return 0xffffffffu;
    std::uint32_t crtFlags = 0x8000;
    if ((flags & 3) == 3) crtFlags |= 2;
    else if ((flags & 3) == 2) crtFlags |= 1;
    if (flags & 4) crtFlags |= 0x300;
    name = SkipDotSlash(name);
    TemporaryStorage fullName{{}, temporaryAllocator_};
    {
        StringBuffer prefix(temporaryAllocator_), suffix(temporaryAllocator_);
        prefix.Assign(root_.data());
        suffix.Assign(name);
        fullName.value = ConcatenateStrings(prefix.Storage(), suffix.Storage(), temporaryAllocator_);
    } // native frees suffix, then prefix before reserving a file slot
    name = SkipDotSlash(fullName.CStr());
    std::int32_t slot = -1;
    if (table_.synchronized) table_.api.Lock();
    for (std::int32_t i = 0; i < static_cast<std::int32_t>(table_.files.size()); ++i) {
        if (!table_.files[i]) {
            slot = i;
            table_.files[i] = reinterpret_cast<void*>(1); // reserved under the lock
            break;
        }
    }
    if (table_.synchronized) table_.api.Unlock();
    if (slot == -1) return 0xffffffffu;
    char mode[4]{};
    unsigned length;
    if (crtFlags & 1) { mode[0] = 'w'; length = 1; }
    else if (crtFlags & 2) { mode[0] = crtFlags & 0x100 ? 'w' : 'r'; mode[1] = '+'; length = 2; }
    else if (crtFlags & 8) { mode[0] = 'a'; mode[1] = '+'; length = 2; }
    else { mode[0] = 'r'; length = 1; }
    if (crtFlags & 0x8000) mode[length++] = 'b';
    if (crtFlags & 0x4000) mode[length] = 't';
    auto* file = table_.api.Open(name, mode); // fopen occurs AFTER unlocking
    table_.files[slot] = file;
    return file ? static_cast<std::uint32_t>(slot) : 0xffffffffu;
}
std::int32_t PhysicalFileSystem::Close(std::uint32_t id) {
    if (table_.synchronized) table_.api.Lock();
    std::int32_t status = -1;
    if (table_.files[id]) {
        status = table_.api.Close(table_.files[id]);
        table_.files[id] = nullptr; // cleared even when fclose fails
    }
    if (table_.synchronized) table_.api.Unlock();
    return status == 0;
}
std::int32_t PhysicalFileSystem::Read(std::uint32_t id, void* target, std::int32_t bytes) {
    return SignedBits(table_.api.Read(target, static_cast<std::uint32_t>(bytes), table_.files[id]));
}
std::int32_t PhysicalFileSystem::Write(std::uint32_t id, const void* source, std::int32_t bytes) {
    return SignedBits(table_.api.Write(source, static_cast<std::uint32_t>(bytes), table_.files[id]));
}
std::int32_t PhysicalFileSystem::Seek(std::uint32_t id, std::int32_t offset, std::int32_t origin) {
    return table_.api.Seek(table_.files[id], offset, origin);
}
std::int32_t PhysicalFileSystem::Tell(std::uint32_t id) { return table_.api.Tell(table_.files[id]); }
std::int32_t PhysicalFileSystem::GetSize(std::uint32_t id) {
    return table_.api.FileLength(table_.api.Descriptor(table_.files[id]));
}

void PhysicalFileSystem::DeleteSearch(SearchState* state) {
    table_.api.FindClose(state->search); // also performed when FindFirst returned -1
    searchHeap_.release(searchHeap_.context, state);
}
void PhysicalFileSystem::PublishSearch(FileSearch& destination, const SearchState& source) {
    const auto length = std::strlen(source.data.name);
    // Original strcpy at7A0AE7 /7A0BCA can overflow FileSearch's 88-byte name.
    // Exclude that invalid memory domain explicitly instead of truncating it.
    if (length >= 88) throw StreamError("physical search name exceeds native result field");
    std::memcpy(destination.backendData.data() + 4, source.data.name, length + 1);
    const auto size = source.data.size;
    std::memcpy(destination.backendData.data(), &size, sizeof size);
    destination.backendData[92] = source.data.attributes & 0x10 ? 0x10 : 0;
}
std::int32_t PhysicalFileSystem::FindFirst(const char* pattern, std::uint32_t flags, FileSearch& result) {
    return BeginSearch(pattern, flags, &result);
}
std::int32_t PhysicalFileSystem::BeginSearch(const char* pattern, std::uint32_t flags, FileSearch* result) {
    if (!result) return 0;
    result->backendHandle = 0;
    if (flags & 0x80) return 0;
    auto* state = static_cast<SearchState*>(searchHeap_.allocate(searchHeap_.context, 0x120));
    if (!state) return 0;
    new (state) SearchState; // leave untouched allocator bytes untouched
    const auto rootLength = std::strlen(root_.data()), patternLength = std::strlen(pattern);
    if (rootLength + patternLength >= workspace_.path.size())
        throw StreamError("physical search pattern exceeds native shared scratch");
    std::memcpy(workspace_.path.data(), root_.data(), rootLength);
    std::memcpy(workspace_.path.data() + rootLength, pattern, patternLength + 1);
    state->search = table_.api.FindFirst(workspace_.path.data(), state->data);
    if (state->search < 0) { DeleteSearch(state); return 0; }
    // Native skips every directory beginning '.', including '.hidden', then
    // filters remaining directories unless bit10 is set. Files beginning '.'
    // are retained. It never interprets other attribute-selection bits.
    while ((state->data.attributes & 0x10) && state->data.name[0] == '.') {
        if (table_.api.FindNext(state->search, state->data)) { DeleteSearch(state); return 0; }
    }
    if (!(flags & 0x10)) {
        while (state->data.attributes & 0x10) {
            if (table_.api.FindNext(state->search, state->data)) { DeleteSearch(state); return 0; }
        }
    }
    state->includeDirectories = flags & 0x10 ? 1 : 0;
    result->backendHandle = static_cast<std::uint32_t>(reinterpret_cast<std::uintptr_t>(state));
    PublishSearch(*result, *state);
    return 1;
}
std::int32_t PhysicalFileSystem::FindNext(FileSearch& result) {
    auto* state = reinterpret_cast<SearchState*>(static_cast<std::uintptr_t>(result.backendHandle));
    if (table_.api.FindNext(state->search, state->data)) return 0;
    while ((state->data.attributes & 0x10) && state->data.name[0] == '.') {
        if (table_.api.FindNext(state->search, state->data)) return 0;
    }
    if (!state->includeDirectories) {
        while (state->data.attributes & 0x10)
            if (table_.api.FindNext(state->search, state->data)) return 0;
    }
    PublishSearch(result, *state);
    return 1;
}
std::int32_t PhysicalFileSystem::FindClose(FileSearch& result) { return EndSearch(&result); }
std::int32_t PhysicalFileSystem::EndSearch(FileSearch* result) {
    if (!result) return 0;
    if (result->backendHandle) {
        DeleteSearch(reinterpret_cast<SearchState*>(static_cast<std::uintptr_t>(result->backendHandle)));
        result->backendHandle = 0;
    }
    return 1;
}

} // namespace lrc::foundation
