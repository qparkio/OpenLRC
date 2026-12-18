#include "GameState.h"
#include "GameLiftedGlobalNames.h"
#include <utility>

#include "game/NativeNameString.h"
#include "game/ScoreNativeStorage.h"
#include "GameFoundationBridge.h"

namespace {
using lrc::foundation::GlobalNameStorage;
// The race, GUI and editor records store native allocator vtables in the
// same slots where GlobalNameMap stores ContainerAllocator callbacks.
struct NativeNameEntry {
    NativeScoreString text;
    std::int32_t references;
    const char* name() const {
        return text.characters && text.count > 0 ? text.characters : "";
    }
};
struct NativeNames {
    const char* label;
    ScoreNativeTable<NativeNameEntry> entries;
    ScoreNativeTable<std::int32_t> freeIds;
    NativeNameEntry* find(int id) const {
        return id >= 0 && id < entries.count ? &entries.entries[id] : nullptr;
    }
};
static_assert(sizeof(NativeNameEntry) == sizeof(lrc::foundation::GlobalNameEntry));
static_assert(sizeof(NativeNames) == sizeof(GlobalNameStorage));
static_assert(offsetof(NativeNames, freeIds) == offsetof(GlobalNameStorage, freeIds));

NativeNames& nativeNames(GlobalNameStorage* storage) {
    return *reinterpret_cast<NativeNames*>(storage);
}

int acquireNativeName(NativeNames& names, const char* name) {
    if (!name || !*name) return -1;
    auto& entries = names.entries;
    for (int id = 0; id < entries.count; ++id) {
        auto& entry = entries.entries[id];
        if (entry.references && std::strcmp(entry.name(), name) == 0) {
            // Both lookup and acquisition hold a reference on a hit.
            entry.references = static_cast<int>(static_cast<unsigned>(entry.references) + 2u);
            return id;
        }
    }
    if (names.freeIds.count > 0) {
        const int id = names.freeIds.entries[--names.freeIds.count];
        auto& entry = entries.entries[id];
        lrc::game::AssignNativeName(entry.text, name);
        ++entry.references;
        return id;
    }

    // The native array owns a deep copy. Its allocator may differ from
    // the string allocator, including after IDs are recycled.
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4434>();
    NativeNameEntry source{{0, 0, nullptr, heap}, 1};
    struct Cleanup {
        NativeScoreString& text;
        ~Cleanup() {
            if (text.characters) text.allocator->methods->release(text.allocator, text.characters);
        }
    } cleanup{source.text};
    lrc::game::AssignNativeName(source.text, name);
    int id = entries.count;
    if (id < entries.capacity) {
        ++entries.count;
    } else {
        id = lrc_score_host::insertArray(reinterpret_cast<void**>(&entries.entries),
            &entries.capacity, &entries.count, entries.allocator, id, 1, sizeof(source), &source, 8);
        if (id < 0) return id;
    }
    auto& target = entries.entries[id];
    target = {{0, 0, nullptr, heap}, 1};
    if (source.text.count) {
        auto* copy = static_cast<char*>(heap->methods->allocate(heap, source.text.count));
        if (copy) {
            target.text = {static_cast<int>(heap->methods->blockSize(heap, copy)), source.text.count, copy, heap};
            std::memcpy(copy, source.text.characters, source.text.count);
        }
    }
    return id;
}

lrc::foundation::GlobalNameMap* gameClassOwner = nullptr;
lrc::foundation::GlobalNameMap* deviceOwner = nullptr;
lrc::foundation::GlobalNameMap* inputOwner = nullptr;
lrc::foundation::GlobalNameMap* canonicalMap(GlobalNameStorage* storage) {
    if (!storage) return nullptr;
    for (auto* owner : {gameClassOwner, deviceOwner, inputOwner})
        if (owner && storage == &owner->Raw()) return owner;
    return nullptr;
}
}

namespace lrc::game {
void BindLiftedInputNames(foundation::GlobalNameMap& names) {
    if(inputOwner&&inputOwner!=&names)
        throw std::logic_error("Native input ClassIds require the sole canonical event-name registry");
    inputOwner=&names;
    raceFrame.get<GlobalNameStorage*, 0x14>()=&names.Raw();
}
void UnbindLiftedInputNames(foundation::GlobalNameMap& names) noexcept {
    if(inputOwner!=&names)return;
    auto& cell=raceFrame.get<GlobalNameStorage*, 0x14>();
    if(cell==&names.Raw())cell=nullptr;
    inputOwner=nullptr;
}
void BindLiftedGlobalNames(foundation::GlobalNameMap& gameClasses,
    foundation::GlobalNameMap& devices) {
    if (&gameClasses == &devices || (gameClassOwner && gameClassOwner != &gameClasses)
        || (deviceOwner && deviceOwner != &devices))
        throw std::logic_error("Native game-class and device name registries require distinct canonical owners");
    gameClassOwner = &gameClasses;
    deviceOwner = &devices;
    racePlayers.get<GlobalNameStorage*, 0x8>() = &gameClasses.Raw(); //004DD318
    raceInput.get<GlobalNameStorage*, 0x4>() = &devices.Raw(); //00516A0C
}
void UnbindLiftedGlobalNames(foundation::GlobalNameMap& gameClasses,
    foundation::GlobalNameMap& devices) noexcept {
    auto& classesCell = racePlayers.get<GlobalNameStorage*, 0x8>();
    auto& devicesCell = raceInput.get<GlobalNameStorage*, 0x4>();
    if (classesCell == &gameClasses.Raw()) classesCell = nullptr;
    if (devicesCell == &devices.Raw()) devicesCell = nullptr;
    if (gameClassOwner == &gameClasses) gameClassOwner = nullptr;
    if (deviceOwner == &devices) deviceOwner = nullptr;
}
}

// Native ECX is the 36-byte map, with one stack argument and RET 4. The
// canonical owner stores ContainerAllocator callbacks in that record, so native
// allocator-vtable code must not reinterpret those callbacks as a native IMemAlloc.
extern "C" std::int32_t __fastcall lrcGlobalNameAcquire(GlobalNameStorage* storage, void*, const char* name) {
    if (auto* owner = canonicalMap(storage)) return owner->Acquire(name);
    return acquireNativeName(nativeNames(storage), name);
}
extern "C" void __fastcall lrcGlobalNameAddRef(GlobalNameStorage* storage, void*, std::int32_t id) {
    if (auto* owner = canonicalMap(storage)) { owner->AddRef(id); return; }
    if (auto* entry = nativeNames(storage).find(id); entry && entry->references > 0)
        entry->references = static_cast<int>(static_cast<unsigned>(entry->references) + 1u);
}
extern "C" void __fastcall lrcGlobalNameRelease(GlobalNameStorage* storage, void*, std::int32_t id) {
    if (auto* owner = canonicalMap(storage)) { owner->Release(id); return; }
    auto& names = nativeNames(storage);
    auto* entry = names.find(id);
    if (!entry) return;
    if (entry->references <= 0) {
        auto& diagnostics = lrc::game::GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\prog/engine/core\\GlobNameMap.cpp", 108);
        diagnostics.FatalWithShutdown("attempt to decrement refcount %d of name='%s', id=%d in global name map %s",
            entry->references, entry->name(), id, names.label);
        return;
    }
    if (--entry->references == 0) names.freeIds.append(id);
}
extern "C" const char* __fastcall lrcGlobalNameText(GlobalNameStorage* storage, void*, std::int32_t id) {
    if (auto* owner = canonicalMap(storage)) return owner->Name(id);
    auto* entry = nativeNames(storage).find(id);
    return entry && entry->references > 0 ? entry->name() : "";
}
extern "C" std::int32_t __fastcall lrcGlobalNameReferences(GlobalNameStorage* storage, void*, std::int32_t id) {
    if (auto* owner = canonicalMap(storage)) return owner->ReferenceCount(id);
    auto* entry = nativeNames(storage).find(id);
    return entry ? entry->references : 0;
}
