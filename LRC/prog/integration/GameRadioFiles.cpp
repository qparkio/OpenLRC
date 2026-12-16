#include "GameRadioFiles.h"
#include "GameDataBlockFiles.h"
#include "GameFoundationBridge.h"
#include "game/GameTrackStorage.h"
#include "game/ScoreNativeString.h"
#include "recovery/resource_paths.h"
#include <cstring>

namespace lrc::game {
namespace {
void __fastcall clearFiles(NativeRadioFileList* list, void*) {
    auto* last = list->last;
    if (last != list->Sentinel()) {
        auto* node = list->first;
        // The native loop deliberately stops before last. In particular, a
        // one-node list frees no node here. first is left unchanged afterwards.
        while (node != last) {
            auto* next = node->next;
            if (node) {
                DestroyGameRadioFileNode(node, nullptr, 1);
                last = list->last;
            }
            node = next;
        }
    }
    list->last = list->current = list->Sentinel();
}
void __fastcall destroyFiles(NativeRadioFileList* list, void*, std::uint8_t flags) {
    list->methods = &gameRadioFileListMethods;
    try { clearFiles(list, nullptr); }
    catch (...) { track_storage::Release(list->sentinel); throw; }
    track_storage::Release(list->sentinel);
    if (flags & 1) GameFoundationBridge::Required().ReleaseAnyMemory(list);
}
NativeRadioFileNode* allocateNode(NativeScoreAllocator* allocator, bool newExpression) {
    auto* node = static_cast<NativeRadioFileNode*>(allocator->methods->allocate(allocator, 0x14));
    if (node) {
        try { track_storage::Initialize(node->value, true); }
        catch (...) {
            track_storage::Release(node->value);
            if (newExpression) GameFoundationBridge::Required().ReleaseAnyMemory(node);
            throw;
        }
    }
    return node;
}
NativeRadioFileNode* __fastcall appendFile(NativeRadioFileList* list, void*,
    const NativeScoreString* source) {
    //004113d0 uses the live global temporary allocator, unlike prepend/insert.
    auto* node = allocateNode(GameFoundationBridge::Required().TemporaryAllocator(), true);
    list->last->next = node;
    list->last = node;
    lrc_score_host::assignString(&node->value, track_storage::Text(*source));
    return node;
}
void __fastcall prependFile(NativeRadioFileList* list, void*, const NativeScoreString* source) {
    auto* node = allocateNode(list->nodeAllocator, false);
    node->next = list->first;
    lrc_score_host::assignString(&node->value, track_storage::Text(*source));
    list->first = node;
    if (list->last == list->Sentinel()) list->last = node;
}
std::uint32_t foldedRightMinusLeftSign(const char* left, const char* right) {
    auto* a = reinterpret_cast<const unsigned char*>(left);
    auto* b = reinterpret_cast<const unsigned char*>(right);
    for (;;) {
        const auto rawA = *a;
        const auto rawB = *b;
        const auto upperA = rawA >= 'a' && rawA <= 'z' ? rawA - 0x20 : rawA;
        const auto upperB = rawB >= 'a' && rawB <= 'z' ? rawB - 0x20 : rawB;
        if (upperA != upperB)
            return (static_cast<std::uint32_t>(upperB) - static_cast<std::uint32_t>(upperA)) >> 31;
        if (!rawA) return 0;
        ++a; ++b;
    }
}
NativeRadioFileNode* insertBefore(NativeRadioFileList* list, NativeRadioFileNode* previous,
    NativeRadioFileNode* next, const NativeScoreString* source) {
    auto* node = allocateNode(list->nodeAllocator, false);
    previous->next = node;
    node->next = next;
    lrc_score_host::assignString(&previous->next->value, track_storage::Text(*source));
    return previous->next;
}
NativeRadioFileNode* __fastcall insertAscending(NativeRadioFileList* list, void*,
    const NativeScoreString* source) {
    auto* previous = list->Sentinel();
    if (previous != list->last) {
        do {
            auto* next = previous->next;
            const auto* left = track_storage::Text(next->value);
            const auto* right = track_storage::Text(*source);
            if (std::strcmp(left, right) == 0 || foldedRightMinusLeftSign(left, right))
                return insertBefore(list, previous, next, source);
            previous = next;
        } while (previous != list->last);
    }
    return list->methods->append(list, source);
}
NativeRadioFileNode* __fastcall insertDescending(NativeRadioFileList* list, void*,
    const NativeScoreString* source) {
    auto* previous = list->Sentinel();
    if (previous != list->last) {
        do {
            auto* next = previous->next;
            if (!foldedRightMinusLeftSign(track_storage::Text(next->value), track_storage::Text(*source)))
                return insertBefore(list, previous, next, source);
            previous = next;
        } while (previous != list->last);
    }
    return list->methods->append(list, source);
}
std::uint32_t __fastcall removeFile(NativeRadioFileList* list, void*, const NativeScoreString* source) {
    auto* last = list->last;
    if (last == list->Sentinel()) return 0;
    auto* previous = list->Sentinel();
    do {
        auto* node = previous->next;
        if (std::strcmp(track_storage::Text(node->value), track_storage::Text(*source)) == 0) {
            if (node == last) list->last = previous;
            if (node == list->current) list->current = previous;
            previous->next = node->next;
            if (node) DestroyGameRadioFileNode(node, nullptr, 1);
            return 1;
        }
        previous = node;
    } while (previous != last);
    return 0;
}
std::int32_t __fastcall countFiles(NativeRadioFileList* list, void*) {
    auto* node = list->Sentinel();
    auto* last = list->last;
    std::int32_t count = 0;
    while (node != last) { node = node->next; ++count; }
    return count;
}
struct LocalRadioPath {
    NativeScoreString value;
    LocalRadioPath(const char* directory, const char* filename) {
        JoinGameRadioFilePath(&value, directory, filename);
    }
    ~LocalRadioPath() noexcept(false) { track_storage::Release(value); }
    const char* Text() const noexcept { return track_storage::Text(value); }
};
struct LocalRadioPathCopy {
    NativeScoreString value;
    explicit LocalRadioPathCopy(const NativeScoreString& source) {
        track_storage::CopyConstruct(value, source);
    }
    ~LocalRadioPathCopy() noexcept(false) { track_storage::Release(value); }
};
}
const NativeRadioFileListMethods gameRadioFileListMethods = {
    reinterpret_cast<decltype(NativeRadioFileListMethods::destroy)>(&destroyFiles),
    reinterpret_cast<decltype(NativeRadioFileListMethods::clear)>(&clearFiles),
    reinterpret_cast<decltype(NativeRadioFileListMethods::remove)>(&removeFile),
    reinterpret_cast<decltype(NativeRadioFileListMethods::append)>(&appendFile),
    reinterpret_cast<decltype(NativeRadioFileListMethods::prepend)>(&prependFile),
    reinterpret_cast<decltype(NativeRadioFileListMethods::insertAscending)>(&insertAscending),
    reinterpret_cast<decltype(NativeRadioFileListMethods::insertDescending)>(&insertDescending),
    reinterpret_cast<decltype(NativeRadioFileListMethods::count)>(&countFiles)
};
void InitializeGameRadioFileList(NativeRadioFileList& list, NativeScoreAllocator* nodes) {
    list.methods = &gameRadioFileListMethods;
    track_storage::Initialize(list.sentinel, true);
    list.last = list.current = list.Sentinel();
    list.nodeAllocator = nodes;
}
void ReleaseGameRadioFileList(NativeRadioFileList& list) { destroyFiles(&list, nullptr, 0); }
void __fastcall DestroyGameRadioFileNode(NativeRadioFileNode* node, void*, std::uint8_t flags) {
    track_storage::Release(node->value);
    if (flags & 1) GameFoundationBridge::Required().ReleaseAnyMemory(node);
}
NativeScoreString* __fastcall JoinGameRadioFilePath(NativeScoreString* result,
    const char* directory, const char* filename) {
    if (filename && *filename && !foundation::paths::HasDrivePrefix(filename) && directory && *directory) {
        //006928e0 formats with a0x400 bound before Engine MakeFilePath. Preserve
        // that native temporary String and its allocator/callback boundary.
        ScoreLocalString formatted;
        const auto length = std::strlen(directory);
        const auto* format = directory[length - 1] == '/' || directory[length - 1] == '\\' ? "%s%s" : "%s\\%s";
        const std::int32_t arguments[]{static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(directory)),
            static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(filename))};
        formatted.format(0x400, format, arguments);
        const auto normalized = foundation::paths::MakeFilePath(formatted.text());
        track_storage::Initialize(*result, false);
        try { lrc_score_host::assignString(result, normalized.c_str()); }
        catch (...) { track_storage::Release(*result); throw; }
        return result;
    }
    if (filename && *filename) {
        const auto normalized = foundation::paths::MakeFilePath(filename);
        track_storage::Initialize(*result, false);
        try { lrc_score_host::assignString(result, normalized.c_str()); }
        catch (...) { track_storage::Release(*result); throw; }
        return result;
    }
    // Existing Engine Join deliberately rejects a null filename, as does the
    // native path's null-dereference domain. All radio callers pass a string.
    const auto normalized = foundation::paths::Join(directory, filename);
    ScoreLocalString temporary;
    temporary.assign(normalized.c_str());
    track_storage::CopyConstruct(*result, temporary.value);
    return result;
}
void __fastcall ScanGameRadioFolder(const char* folder, const char* extension,
    std::uint8_t recursive, NativeRadioFileList* files) {
    auto& registry = GameFoundationBridge::Required().Files();
    foundation::FileSearch search;
    bool found;
    {
        LocalRadioPath pattern(folder, "*.*");
        found = registry.FindFirst(pattern.Text(), 0x10, &search);
    } //native releases the search pattern before inspecting the first result
    while (found) {
        const auto* filename = reinterpret_cast<const char*>(search.backendData.data() + 4); //+f4
        if (search.backendData[92] == 0x10) { //+14c, exact native byte comparison
            if (recursive) {
                LocalRadioPath path(folder, filename);
                ScanGameRadioFolder(path.Text(), extension, recursive, files);
            }
        } else {
            const auto* suffix = GameFileExtension(filename);
            if (suffix && _stricmp(extension, suffix) == 0) {
                LocalRadioPath path(folder, filename);
                LocalRadioPathCopy copy(path.value);
                files->methods->insertAscending(files, &copy.value);
            }
        }
        found = registry.FindNext(search);
    }
    registry.FindClose(search);
}
}
