#pragma once
#include "RaceWidgetRows.h"
#include "RaceFiles.h"
#include "recovery/resource_paths.h"
#include <memory>
#include <string>

namespace {
namespace widget_rows {
// The folder selector uses the Pair layout but +04 is its file list and +08
// borrows the final branch of the path rooted at +0c.
using FolderSelector = Pair;
struct FileEntry {
    Branch branch;
    Word depth;
    Word reserved;
};
static_assert(sizeof(FileEntry) == 0x44);

void assignPath(ScoreNativeTable<char>& field, const std::string& value) {
    auto* heap = field.allocator;
    const auto bytes = static_cast<int>(value.size() + 1);
    if (field.capacity < bytes) {
        auto* p = heap->methods->reallocate(heap, field.entries, bytes);
        if (!p) throw std::bad_alloc();
        field.entries = static_cast<char*>(p);
        field.capacity = heap->methods->blockSize(heap, p);
    }
    std::memcpy(field.entries, value.c_str(), bytes);
    field.count = bytes;
}

struct DeleteFileEntry {
    void operator()(FileEntry* entry) const { destroyBranch(&entry->branch, nullptr, 1); }
};
using OwnedEntry = std::unique_ptr<FileEntry, DeleteFileEntry>;

OwnedEntry makeEntry(const std::string& parent, const char* name, bool file, Word depth,
                     NativeScoreAllocator* heap) {
    auto* memory = heap->methods->allocate(heap, sizeof(FileEntry));
    if (!memory) throw std::bad_alloc();
    OwnedEntry entry(new(memory) FileEntry{});
    auto& branch = entry->branch;
    branch.row.methods = lrcVt_00a21a48;
    branch.row.attributes = file;
    branch.attributes = entry->depth = depth;
    auto* strings = raceEditor.get<NativeScoreAllocator*, 0x4434>();
    branch.row.label.initialize(strings);
    branch.row.command.initialize(strings);
    branch.children.initialize(raceEditor.get<NativeScoreAllocator*, 0x4430>());
    assignPath(branch.row.label, name);
    assignPath(branch.row.command, parent);
    return entry;
}

void __fastcall setFolderRoot(FolderSelector* self, void*, const char* path) {
    if (!racePathExists(path, 0)) return;
    if (*path == '/' || *path == '\\') ++path;
    const std::string root(path);
    assignPath(self->second->label, root);
    assignPath(self->second->command, root);
    using ChangeFolder = void (__thiscall*)(FolderSelector*, const char*);
    guiMethod<ChangeFolder>(self, 0xc)(self, raceText_empty);
}

void listEntries(FolderSelector* self, const std::string& folder, Word depth, bool files) {
    const auto pattern = folder + "/" + text(self->name);
    Search search{};
    if (!findFirstRaceFile(pattern.c_str(), 0x10, &search)) return;
    struct CloseSearch {
        Search& value;
        ~CloseSearch() { queryFileLocation(&value.filesystemIndex); }
    } close{search};
    // The UI expects directories first. Both passes include the first result.
    auto* firstHeap = raceEditor.get<NativeScoreAllocator*, 0x4430>();
    auto* nextHeap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
    auto* heap = firstHeap;
    do {
        const auto& data = search.backendData;
        const bool directory = (data[92] & 0x10) != 0;
        if (directory != files) {
            const char* name = reinterpret_cast<const char*>(data.data() + 4);
            auto item = makeEntry(folder, name, files, depth, heap);
            using Add = void (__thiscall*)(void*, Row*);
            guiMethod<Add>(self->list, 0xd0)(self->list, &item->branch.row);
            item.release(); // ownership passed to the visual list
        }
        heap = nextHeap;
    } while (findNextRaceFile(&search));
}

void __fastcall openFolder(FolderSelector* self, void*, const char* path) {
    // Split a private copy. Lua and the root setter can pass string literals.
    std::string relative = path ? path : "";
    for (auto& ch : relative) if (ch == '\\') ch = '/';
    if (!relative.empty() && relative.front() == '/') relative.erase(0, 1);
    auto* root = reinterpret_cast<Branch*>(self->second);
    std::string folder = text(root->row.label);
    auto childPath = [](const std::string& parent, const std::string& name) {
        return parent.empty() || parent.back() == '/' ? parent + name : parent + "/" + name;
    };
    const auto location = lrc::foundation::paths::Normalize(childPath(folder, relative).c_str());
    if (!racePathExists(location.c_str(), 0)) return;

    using Clear = void (__thiscall*)(void*);
    guiMethod<Clear>(self->list, 0x74)(self->list);
    auto* current = root;
    self->first = &current->row;
    for (int i = 0; i < root->children.count; ++i) releaseChild(root->children.entries[i]);
    root->children.release();

    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4430>();
    Word depth = root->attributes;
    for (size_t start = 0; start < relative.size();) {
        auto end = relative.find('/', start);
        auto part = relative.substr(start, end - start);
        if (!part.empty()) {
            auto entry = makeEntry(folder, part.c_str(), false, ++depth, heap);
            if (current->children.append(&entry->branch.row) < 0) throw std::bad_alloc();
            current = &entry.release()->branch;
            self->first = &current->row;
            folder = childPath(folder, part);
        }
        if (end == std::string::npos) break;
        start = end + 1;
    }
    listEntries(self, folder, depth + 1, false);
    listEntries(self, folder, depth + 1, true);
}
} // namespace widget_rows
} // namespace
