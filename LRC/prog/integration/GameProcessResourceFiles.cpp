#include "GameProcessResourceFiles.h"
#include <algorithm>
#include <cstring>
#include <vector>

namespace lrc::game {
namespace {
class PackFileInput final : public resources::ResourcePackInput {
public:
    PackFileInput(foundation::FileSystemRegistry& files, foundation::FileHandle* handle)
        : files_(files), handle_(handle), input_(handle) {}
    ~PackFileInput() override { files_.Close(handle_); }
    void Read(void* output, std::int32_t bytes) override { input_.Read(output, bytes); }
    std::int32_t Tell() const override { return input_.Tell(); }
    void SeekTo(std::int32_t position) override { input_.SeekTo(position); }
    void SeekRelative(std::int32_t delta) override { input_.SeekRelative(delta); }
    std::int32_t BeginBlock() override { return input_.BeginBlock(); }
    void EndBlock() override { input_.EndBlock(); }
private:
    foundation::FileSystemRegistry& files_;
    foundation::FileHandle* handle_;
    mutable foundation::FileInput input_;
};
void directoryEntry(const foundation::FileSearch& search, resources::ResourceDirectoryEntry& entry) {
    // Physical and ALE backends both publish name at +f4 and flags at +14c.
    // FileSearch.pattern retains the original search query for VFS fallthrough.
    const auto* name = reinterpret_cast<const char*>(search.backendData.data() + 4);
    const auto* end = static_cast<const char*>(std::memchr(name, 0, 88));
    if (!end) throw foundation::StreamError("VFS resource search name is not terminated");
    entry.name.assign(name, end);
    entry.attributes = search.backendData[92];
}
}
struct GameProcessResourceFiles::State {
    foundation::FileSystemRegistry& files;
    std::vector<std::unique_ptr<foundation::FileSearch>> searches;
    explicit State(foundation::FileSystemRegistry& value) : files(value) {}
    ~State() {
        for (const auto& search : searches) files.FindClose(*search);
    }
};
GameProcessResourceFiles::GameProcessResourceFiles(foundation::FileSystemRegistry& files)
    : state_(std::make_unique<State>(files)) {}
GameProcessResourceFiles::~GameProcessResourceFiles() = default;
std::unique_ptr<resources::ResourcePackInput> GameProcessResourceFiles::OpenPack(const char* name) {
    auto& files = state_->files;
    auto* handle = files.Open(name, 0); // original synchronous df_open flags
    if (!handle) return nullptr;
    try { return std::make_unique<PackFileInput>(files, handle); }
    catch (...) { files.Close(handle); throw; }
}
std::unique_ptr<resources::ResourcePackInput> GameProcessResourceFiles::OpenSizedPack(
    const char* name, std::int32_t& size) {
    auto& files = state_->files;
    auto* handle = files.Open(name, 1);
    if (!handle) return nullptr;
    try {
        size = files.GetSize(*handle);
        return std::make_unique<PackFileInput>(files, handle);
    } catch (...) {
        files.Close(handle);
        throw;
    }
}
bool GameProcessResourceFiles::FindFirst(const char* pattern, std::uint32_t attributes,
    resources::ResourceSearchHandle& handle, resources::ResourceDirectoryEntry& entry) {
    auto& state = *state_;
    auto search = std::make_unique<foundation::FileSearch>();
    auto* pointer = search.get();
    state.searches.push_back(std::move(search));
    handle = reinterpret_cast<resources::ResourceSearchHandle>(pointer);
    // Retain the record even when no match exists: ScanDirectory still reaches
    // native FindClose for that failed search, just as 006c1d6c does.
    const bool found = state.files.FindFirst(pattern, attributes, pointer);
    if (found) directoryEntry(*pointer, entry);
    return found;
}
bool GameProcessResourceFiles::FindNext(resources::ResourceSearchHandle handle,
    resources::ResourceDirectoryEntry& entry) {
    if (!handle) return false;
    auto* search = reinterpret_cast<foundation::FileSearch*>(handle);
    const bool found = state_->files.FindNext(*search);
    if (found) directoryEntry(*search, entry);
    return found;
}
void GameProcessResourceFiles::CloseSearch(resources::ResourceSearchHandle handle) {
    if (!handle) return;
    auto& state = *state_;
    const auto found = std::find_if(state.searches.begin(), state.searches.end(),
        [handle](const auto& search) { return reinterpret_cast<resources::ResourceSearchHandle>(search.get()) == handle; });
    if (found == state.searches.end()) return;
    state.files.FindClose(**found);
    state.searches.erase(found);
}
}
