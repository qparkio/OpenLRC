#pragma once
#include "RaceObjects.h"
#include "RaceStreams.h"
#include "recovery/foundation_sort.h"
#include "recovery/foundation_vfs.h"
#include "recovery/foundation_datablock.h"
#include <cstdlib>
#include <cstring>

namespace {
struct SceneNames {
    RaceReference reference;
    ScoreNativeTable<char*> names;
};
SceneNames* __fastcall initSceneNames(SceneNames* self, void*, NativeScoreAllocator* allocator) {
    registerObject(self);
    self->reference.methods = reinterpret_cast<const NativeActorReferenceMethods*>(lrcVt_009fa3b0);
    self->names.initialize(allocator);
    return self;
}
void __fastcall clearSceneNames(SceneNames* self) {
    auto* strings = raceEditor.get<NativeScoreAllocator*, 0x4434>();
    for (int i = 0; i < self->names.count; ++i)
        strings->methods->release(strings, self->names.entries[i]);
    self->names.release();
}
const char* __fastcall sceneNameAt(SceneNames* self, void*, int index) {
    const auto& list = self->names;
    return index >= 0 && index < list.count ? list.entries[index] : nullptr;
}
Word __fastcall queryFileLocation(int* file) {
    const auto& roots = raceEditor.get<ScoreNativeTable<void*>, 0x3a24>();
    if (*file < 0 || *file >= roots.count) return 0;
    auto* root = roots.entries[*file];
    return guiMethod<Word (__thiscall*)(void*, int*)>(root, 0x34)(root, file);
}

void __fastcall destroySceneNames(SceneNames* self) {
    self->reference.methods = reinterpret_cast<const NativeActorReferenceMethods*>(lrcVt_009fa3b0);
    clearSceneNames(self);
    unregisterObject(self);
}
void __fastcall deleteSceneNames(SceneNames* self, void*, unsigned flags) {
    destroySceneNames(self);
    if (flags & 1) lrc_score_host::releaseAnyMemory(self);
}
void reserveNames(ScoreNativeTable<char*>& table, int count) {
    if (count <= table.capacity) return;
    if (count > INT_MAX / int(sizeof(char*))) throw std::bad_alloc();
    auto* heap = table.allocator;
    auto* data = heap->methods->reallocate(heap, table.entries, count * sizeof(char*));
    if (!data) throw std::bad_alloc();
    table.entries = static_cast<char**>(data);
    table.capacity = heap->methods->blockSize(heap, data) / sizeof(char*);
}
void __fastcall loadSceneNames(SceneNames* self, void*, RaceInput* stream) {
    clearSceneNames(self);
    int count = 0;
    stream->methods->read(stream, &count, sizeof(count));
    if (count < 0) failRaceRead();
    auto& names = self->names;
    auto* strings = raceEditor.get<NativeScoreAllocator*, 0x4434>();
    reserveNames(names, count);
    // Keep only fully allocated slots in the table if a read throws.
    try {
        for (int i = 0; i < count; ++i) {
            std::uint16_t size = 0;
            stream->methods->read(stream, &size, sizeof(size));
            auto* name = static_cast<char*>(strings->methods->allocate(strings, size + 1));
            if (!name) throw std::bad_alloc();
            names.entries[names.count++] = name;
            name[size] = '\0';
            if (size) stream->methods->read(stream, name, size);
        }
    } catch (...) {
        clearSceneNames(self);
        throw;
    }
}
int __fastcall internSceneName(SceneNames* self, void*, const char* text) {
    if (!text) return -1;
    auto& names = self->names;
    for (int i = 0; i < names.count; ++i)
        if (!std::strcmp(names.entries[i], text)) return i;
    if (names.count >= names.capacity) reserveNames(names, (names.count / 100 + 1) * 100);
    auto* strings = raceEditor.get<NativeScoreAllocator*, 0x4434>();
    const auto size = std::strlen(text) + 1;
    auto* copy = static_cast<char*>(strings->methods->allocate(strings, size));
    if (!copy) throw std::bad_alloc();
    std::memcpy(copy, text, size);
    names.entries[names.count] = copy;
    return names.count++;
}

// The race packet writer has a Win32 method table. Only Write (+04) is
// required by the engine's BLK 1.1 codec, which handles the length prefix.
struct RacePacketOutput final : lrc::foundation::ByteOutput {
    void* stream;
    explicit RacePacketOutput(void* output) : stream(output) {}
    void Write(const void* data, int bytes) override {
        using WriteBytes = void (__thiscall*)(void*, const void*, int);
        guiMethod<WriteBytes>(stream, 4)(stream, data, bytes);
    }
};
void __fastcall saveRaceBlock(const lrc::foundation::DataBlock* block, void*, void* stream) {
    RacePacketOutput output(stream);
    block->SaveBinary(output);
}

using Search = lrc::foundation::FileSearch;
const auto& fileRoots() { return raceEditor.get<ScoreNativeTable<void*>, 0x3a24>(); }
int searchRoots(int start, const char* pattern, Word flags, Search* result) {
    using First = int (__thiscall*)(void*, const char*, Word, Search*);
    const auto& roots = fileRoots();
    for (int i = start; i < roots.count; ++i) {
        auto* root = roots.entries[i];
        if (root && guiMethod<First>(root, 0x2c)(root, pattern, flags, result)) return i;
    }
    return -1;
}
int __fastcall findFirstRaceFile(const char* pattern, Word flags, Search* result) {
    if (!result || !pattern) return 0;
    result->filesystemIndex = -1;
    std::strncpy(result->pattern, pattern, sizeof(result->pattern) - 1);
    result->pattern[sizeof(result->pattern) - 1] = 0;
    result->flags = flags & 255;
    const int found = searchRoots(0, pattern, flags, result);
    if (found < 0) return 0;
    result->filesystemIndex = found;
    return 1;
}
int __fastcall findNextRaceFile(Search* current) {
    if (!current) return 0;
    const int index = current->filesystemIndex;
    const auto& roots = fileRoots();
    if (index < 0 || index >= roots.count || !roots.entries[index]) return 0;
    auto* root = roots.entries[index];
    using Next = int (__thiscall*)(void*, Search*);
    if (guiMethod<Next>(root, 0x30)(root, current)) return 1;
    // Keep the old search open until a later backend accepts the pattern.
    Search next = *current;
    const int found = searchRoots(index + 1, current->pattern, current->flags & 255, &next);
    if (found < 0) return 0;
    queryFileLocation(&current->filesystemIndex);
    *current = next;
    current->filesystemIndex = found;
    return 1;
}
int __fastcall racePathExists(const char* name, Word flags) {
    if (!name) return 0;
    if (*name == '/' || *name == '\\') ++name;
    const auto& roots = fileRoots();
    for (int i = 0; i < roots.count; ++i) {
        auto* root = roots.entries[i];
        if (!root) continue;
        const bool packaged = guiMethod<int (__thiscall*)(void*)>(root, 0x4c)(root) != 0;
        if (flags & (packaged ? 16 : 8)) continue;
        using Exists = int (__thiscall*)(void*, const char*);
        if (guiMethod<Exists>(root, 0x48)(root, name)) return 1;
    }
    return 0;
}
} // namespace
