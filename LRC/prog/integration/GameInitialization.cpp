#include "GameInitialization.h"
#include "GameFoundationBridge.h"
#include "game/GameTrackStorage.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameInitializationServices* activeInitialization = nullptr;
void __fastcall deleteRegistry(NativeGameInitializationRegistry* self, void*, std::uint32_t flags) {
    self->Destroy();
    if (flags & 1) GameInitializationServices::Required().foundation.ReleaseAnyMemory(self);
}
const NativeGameInitializationRegistryMethods methods{
    reinterpret_cast<decltype(NativeGameInitializationRegistryMethods::destroy)>(&deleteRegistry)}; //009c3668
void releaseRegistry(void* registry) {
    static_cast<NativeGameInitializationRegistry*>(registry)->Destroy(); //004378d8
}
}
void NativeGameInitializationRegistry::Initialize() { //00437c9c
    methods = &lrc::game::methods;
    auto& foundation = GameInitializationServices::Required().foundation;
    entries.initialize(foundation.RequiredScoreAllocator());
    owned.initialize(foundation.RequiredScoreAllocator());
}
void NativeGameInitializationRegistry::Destroy() { //00437b6c
    methods = &lrc::game::methods;
    try {
        for (std::int32_t i = 0; i < entries.count; ++i) {
            auto* entry = entries.entries[i];
            if (entry && owned.entries[i]) entry->methods->destroy(entry, 1);
        }
    } catch (...) { owned.release(); entries.release(); throw; }
    entries.release();
    owned.release();
}
std::int32_t NativeGameInitializationRegistry::Find(const char* name) const { //004378fc
    for (std::int32_t i = 0; i < entries.count; ++i) {
        auto* entry = entries.entries[i];
        if (entry && _stricmp(track_storage::Text(entry->name), name) == 0) return i;
    }
    return -1;
}
std::int32_t NativeGameInitializationRegistry::Find(NativeGameInitialization* target) const noexcept { //00437958
    if (target)
        for (std::int32_t i = 0; i < entries.count; ++i)
            if (entries.entries[i] == target) return i;
    return -1;
}
void NativeGameInitializationRegistry::RunPending() { //00437988
    for (std::int32_t i = 0; i < entries.count; ++i) {
        auto* entry = entries.entries[i];
        if (entry && !entry->initialized) {
            entry->initialized = 1;
            entry->methods->initialize(entry);
        }
    }
}
void NativeGameInitializationRegistry::Reset(const char* name) { //004379d0
    const auto index = Find(name);
    if (index >= 0)
        if (auto* entry = entries.entries[index]) entry->initialized = 0;
}
void NativeGameInitializationRegistry::Register(NativeGameInitialization* entry, std::uint8_t takeOwnership) { //004379f8
    if (Find(entry) >= 0) return;
    // Independent native appends: a failed first append still reaches owned.
    entries.append(entry);
    owned.append(takeOwnership);
}
GameInitializationServices::GameInitializationServices(GameFoundationBridge& foundation,
    NativeGameInitializationRegistry& registry, std::uint8_t& guard,
    foundation::LifecycleExitRegistration exits) noexcept
    : foundation(foundation), registry_(registry), guard_(guard), exits_(exits) {}
GameInitializationServices::~GameInitializationServices() { Deactivate(); }
void GameInitializationServices::Activate() {
    if (activeInitialization && activeInitialization != this)
        throw std::logic_error("Game initialization already composed");
    activeInitialization = this;
}
void GameInitializationServices::Deactivate() noexcept {
    if (activeInitialization == this) activeInitialization = nullptr;
}
GameInitializationServices& GameInitializationServices::Required() {
    if (!activeInitialization) throw std::logic_error("Game initialization is not composed");
    return *activeInitialization;
}
NativeGameInitializationRegistry& GameInitializationServices::Get() { //00437d10
    if (!(guard_ & 1)) {
        guard_ |= 1;
        registry_.Initialize();
        exits_.add(exits_.context, &releaseRegistry, &registry_);
    }
    return registry_;
}
void ResetGameInitializationUid() { //00437d44, argument009c13a0
    GameInitializationServices::Required().Get().Reset("GameInitUID");
}
}
