#include "GameState.h"
#include "GameLiftedGlobalNames.h"
#include <utility>

extern "C" {
// Retain the native implementations for native maps not owned by GamePlayerServices.
void lrcFn_006df4d0();
void lrcFn_006dfa14();
void lrcFn_006dfa3c();
void lrcFn_006dfb6c();
void lrcFn_006dfbb0();
}

namespace {
using lrc::foundation::GlobalNameStorage;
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
    return reinterpret_cast<std::int32_t (__fastcall*)(GlobalNameStorage*, void*, const char*)>(
        &lrcFn_006df4d0)(storage, nullptr, name);
}
extern "C" void __fastcall lrcGlobalNameAddRef(GlobalNameStorage* storage, void*, std::int32_t id) {
    if (auto* owner = canonicalMap(storage)) { owner->AddRef(id); return; }
    reinterpret_cast<void (__fastcall*)(GlobalNameStorage*, void*, std::int32_t)>(
        &lrcFn_006dfa14)(storage, nullptr, id);
}
extern "C" void __fastcall lrcGlobalNameRelease(GlobalNameStorage* storage, void*, std::int32_t id) {
    if (auto* owner = canonicalMap(storage)) { owner->Release(id); return; }
    reinterpret_cast<void (__fastcall*)(GlobalNameStorage*, void*, std::int32_t)>(
        &lrcFn_006dfa3c)(storage, nullptr, id);
}
extern "C" const char* __fastcall lrcGlobalNameText(GlobalNameStorage* storage, void*, std::int32_t id) {
    if (auto* owner = canonicalMap(storage)) return owner->Name(id);
    return reinterpret_cast<const char* (__fastcall*)(GlobalNameStorage*, void*, std::int32_t)>(
        &lrcFn_006dfb6c)(storage, nullptr, id);
}
extern "C" std::int32_t __fastcall lrcGlobalNameReferences(GlobalNameStorage* storage, void*, std::int32_t id) {
    if (auto* owner = canonicalMap(storage)) return owner->ReferenceCount(id);
    return reinterpret_cast<std::int32_t (__fastcall*)(GlobalNameStorage*, void*, std::int32_t)>(
        &lrcFn_006dfbb0)(storage, nullptr, id);
}
