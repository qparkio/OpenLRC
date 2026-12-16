#include "foundation_vfs.h"
#include "resource_paths.h"
#include <stdexcept>

namespace lrc::foundation {
namespace {
using PathQuery = bool (RegisteredFileSystem::*)(const char*);
bool QueryPath(FileSystemRegistry& registry, const char* path,
               std::uint32_t flags, PathQuery query) {
    if (!path) throw std::invalid_argument("filesystem path query requires a string");
    if (*path == '/' || *path == '\\') ++path; // exactly one leading separator
    for (std::int32_t index = 0; index < registry.Count(); ++index) {
        auto* filesystem = registry.At(index);
        if (!filesystem) continue;
        const bool archive = filesystem->IsArchive();
        if (flags & (archive ? 0x10u : 8u)) continue;
        // Native reloads the entry after the IsArchive callback. A callback
        // replacing its own slot therefore changes the queried filesystem.
        filesystem = registry.At(index);
        if ((filesystem->*query)(path)) return true;
    }
    return false;
}
}

bool FileSystemRegistry::Exists(const char* name, std::uint32_t flags) {
    // Native79CC70 is shared with the already recovered resource-path group.
    // Host std::string ownership is that group's explicit allocation boundary.
    const auto canonical = paths::MakeFilePath(name);
    return QueryPath(*this, canonical.c_str(), flags, &RegisteredFileSystem::Exists);
}
bool FileSystemRegistry::ExistsPath(const char* name, std::uint32_t flags) {
    return QueryPath(*this, name, flags, &RegisteredFileSystem::ExistsPath);
}
} // namespace lrc::foundation
