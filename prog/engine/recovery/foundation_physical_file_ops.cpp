#include "foundation_physical_filesystem.h"
#include "foundation_string_concat.h"
#include <cstring>

namespace lrc::foundation {
namespace {
const char* SkipDotSlash(const char* name) {
    if (!name) throw StreamError("native physical path operation requires a string");
    return name[0] == '.' && name[1] == '/' ? name + 2 : name;
}
struct TemporaryPath {
    RawStorage storage;
    ContainerAllocator& allocator;
    ~TemporaryPath() { if (storage.data) allocator.release(allocator.context, storage.data); }
    const char* CStr() const { return storage.data && storage.count > 0 ? reinterpret_cast<const char*>(storage.data) : ""; }
};
RawStorage JoinedPath(ContainerAllocator& allocator, const char* root, const char* name) {
    StringBuffer prefix(allocator), suffix(allocator);
    prefix.Assign(root); suffix.Assign(name);
    return ConcatenateStrings(prefix.Storage(), suffix.Storage(), allocator);
} // Native frees suffix and prefix before using the retained concatenation.
}

bool PhysicalFileSystem::RenameFile(const char* from, const char* to, std::uint32_t flags) {
    if (flags & 8) return false;
    from = SkipDotSlash(from); to = SkipDotSlash(to);
    TemporaryPath source{JoinedPath(temporaryAllocator_, Root(), from), temporaryAllocator_};
    TemporaryPath destination{JoinedPath(temporaryAllocator_, Root(), to), temporaryAllocator_};
    return table_.api.Rename(source.CStr(), destination.CStr()) == 0;
}
bool PhysicalFileSystem::RemoveFile(const char* name, std::uint32_t flags) {
    if (flags & 8) return false;
    TemporaryPath path{JoinedPath(temporaryAllocator_, Root(), SkipDotSlash(name)), temporaryAllocator_};
    return table_.api.Remove(path.CStr()) == 0;
}
bool PhysicalFileSystem::DeleteDirectory(const char* name, std::uint32_t flags) {
    if (flags & 8) return false;
    TemporaryPath path{JoinedPath(temporaryAllocator_, Root(), SkipDotSlash(name)), temporaryAllocator_};
    return table_.api.DeleteDirectory(path.CStr()) == 0;
}
void PhysicalFileSystem::GetPhysicalPath(const char* name, StringBuffer& output) {
    name = SkipDotSlash(name);
    StringBuffer prefix(temporaryAllocator_), suffix(temporaryAllocator_);
    prefix.Assign(Root()); suffix.Assign(name);
    TemporaryPath path{ConcatenateStrings(prefix.Storage(), suffix.Storage(), temporaryAllocator_), temporaryAllocator_};
    output.Assign(path.CStr());
} // Native output assignment precedes destruction of result/suffix/prefix.

bool PhysicalFileSystem::CreateDirectories(const char* name, std::uint32_t flags) {
    if (flags & 8) return false;
    TemporaryPath path{JoinedPath(temporaryAllocator_, Root(), SkipDotSlash(name)), temporaryAllocator_};
    auto& storage = path.storage;
    // Exact String::NormalizeSlashes traversal, including counted bytes after
    // any embedded NUL; ordinary constructor inputs cannot introduce those.
    for (std::int32_t i = storage.count - 2; i >= 0; --i)
        if (storage.data[i] == '\\') storage.data[i] = '/';
    const auto rootLength = std::strlen(Root());
    if (!storage.data || storage.count <= 0 || rootLength >= static_cast<std::size_t>(storage.count))
        throw StreamError("native mkdir scan would leave its allocated path after allocation failure");
    auto* data = reinterpret_cast<char*>(storage.data);
    for (auto* separator = std::strchr(data + rootLength, '/'); separator;
         separator = std::strchr(separator + 1, '/')) {
        *separator = 0;
        table_.api.MakeDirectory(path.CStr()); // intermediate failures are ignored
        *separator = '/';
    }
    if (table_.api.MakeDirectory(path.CStr()) == 0) return true;
    return table_.api.ErrorNumber() == 17; // original CRT EEXIST, including an existing file
}
} // namespace lrc::foundation
