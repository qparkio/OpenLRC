#include "game_resources.h"
#include "resource_paths.h"

namespace lrc::resources {
void GameResources::ScanDirectory(ResourceDirectoryHost& host, const char* directory, bool recursive) {
    namespace paths = foundation::paths;
    ResourceSearchHandle search{};
    ResourceDirectoryEntry entry;
    const auto pattern = paths::Join(directory, "*.grp");
    bool found = host.FindFirst(pattern.c_str(), 0, search, entry);
    while (found) {
        const auto filename = paths::Join(directory, entry.name.c_str());
        ScanPack(filename.c_str());
        found = host.FindNext(search, entry);
    }
    host.CloseSearch(search); // Native closes even an unsuccessful search.
    if (!recursive) return;

    const auto subdirectories = paths::Join(directory, "*.*");
    found = host.FindFirst(subdirectories.c_str(), 0x10, search, entry);
    while (found) {
        if (entry.attributes & 0x10) {
            // The original concatenates '/' after the joined name. In
            // particular, this is not an OS path canonicalization operation.
            const auto child = paths::Join(directory, entry.name.c_str()) + '/';
            ScanDirectory(host, child.c_str(), true);
        }
        found = host.FindNext(search, entry);
    }
    host.CloseSearch(search);
}
}
