#pragma once
#include "game/ScoreNativeStorage.h"
#include "recovery/foundation_lifecycle.h"
namespace lrc::game {
class GameFoundationBridge;
struct NativeGameInitialization;
struct NativeGameInitializationMethods {
    void (__thiscall* destroy)(NativeGameInitialization*, std::uint32_t);
    void (__thiscall* initialize)(NativeGameInitialization*);
};
struct NativeGameInitialization {
    const NativeGameInitializationMethods* methods;
    std::uint8_t initialized, untouched05[3];
    NativeScoreString name; //+08
};
struct NativeGameInitializationRegistry;
struct NativeGameInitializationRegistryMethods {
    void (__thiscall* destroy)(NativeGameInitializationRegistry*, std::uint32_t); //00437d70
};
struct NativeGameInitializationRegistry {
    const NativeGameInitializationRegistryMethods* methods;
    ScoreNativeTable<NativeGameInitialization*> entries; //+04
    ScoreNativeTable<std::uint8_t> owned; //+14
    void Initialize(); //00437c9c
    void Destroy(); //00437b6c
    std::int32_t Find(const char*) const; //004378fc, CRT _stricmp
    std::int32_t Find(NativeGameInitialization*) const noexcept; //00437958
    void RunPending(); //00437988, sets initialized before virtual call
    void Reset(const char*); //004379d0
    void Register(NativeGameInitialization*, std::uint8_t owned); //004379f8
};
class GameInitializationServices {
public:
    GameInitializationServices(GameFoundationBridge&, NativeGameInitializationRegistry&,
        std::uint8_t& guard, foundation::LifecycleExitRegistration) noexcept;
    ~GameInitializationServices();
    void Activate();
    void Deactivate() noexcept;
    static GameInitializationServices& Required();
    NativeGameInitializationRegistry& Get(); //00437d10
    GameFoundationBridge& foundation;
private:
    NativeGameInitializationRegistry& registry_; //00930b88
    std::uint8_t& guard_; //00930b84
    foundation::LifecycleExitRegistration exits_;
};
void ResetGameInitializationUid(); //00437d44("GameInitUID")
static_assert(sizeof(NativeGameInitialization) == 0x18);
static_assert(offsetof(NativeGameInitialization, name) == 8);
static_assert(sizeof(NativeGameInitializationRegistry) == 0x24);
}
