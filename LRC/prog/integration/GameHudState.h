#pragma once
#include "game/GameCarPlayer.h"
#include "recovery/foundation_lifecycle.h"

namespace lrc::game {
struct NativeHudSceneTiming;
struct NativeHudSceneTimingMethods {
    std::uintptr_t unknown00[6];
    void (__thiscall* writeCarPlayers)(NativeHudSceneTiming*, ScoreNativeTable<NativeScoreModifierOwner*>*); //+18,004dabac
};
//Borrowed view of the scene selected by006d1274. Its full world owner supplies
//the methods and values; this adapter never creates a replacement scene.
struct NativeHudSceneTiming {
    const NativeHudSceneTimingMethods* methods;
    std::uint8_t unknown04[0x1c];
    float startDelay; //+20
    std::int32_t laps; //+24
};
struct NativeGameHudState {
    NativeScoreVehicle*& selectedVehicle; //0093237c
    ScoreNativeTable<NativeScorePlayer*>& sortedPlayers; //00932380, output of004de2dc
    std::int32_t& previousSpeedLimitTries; //00932390
    std::uint32_t (&classKeys)[8]; //00932394..009323b3,00521a5c literal initializer
    std::uint8_t& scriptReloadAllowed; //009323e4, same menu/script owner
    NativeHudSceneTiming*& timing; //009a1a40,006d1274
};
class GameHudServices {
public:
    GameHudServices(NativeGameHudState state, foundation::LifecycleExitRegistration exits) noexcept
        : state(state), exits(exits) {}
    ~GameHudServices();
    void Activate();
    void Deactivate() noexcept;
    static GameHudServices& Required();
    NativeGameHudState state;
    foundation::LifecycleExitRegistration exits;
};
void InitializeGameHudState(); //00521a5c
void DestroyGameHudState(); //00521ad0, frees sorted table without resetting it
void __fastcall SelectGameHudVehicle(NativeScoreVehicle*); //0051fbb8
NativeScoreVehicle* SelectedGameHudVehicle(); //0051fbd4
NativeHudSceneTiming* CurrentGameHudTiming(); //006d1274
void __fastcall HiliteSelectedAdrenalinDevice(NativeScoreVehicle*, const char*); //00520100
void LoadGameHudMenu(); //00521a44, release old bonuses then loadhud.gui
}
static_assert(offsetof(lrc::game::NativeHudSceneTiming, startDelay) == 0x20);
static_assert(offsetof(lrc::game::NativeHudSceneTiming, laps) == 0x24);
static_assert(offsetof(lrc::game::NativeHudSceneTimingMethods, writeCarPlayers) == 0x18);
