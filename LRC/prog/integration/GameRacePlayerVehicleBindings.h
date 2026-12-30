#pragma once

#include "game/GameCarPlayerPaths.h"
#include "game/GameLocalCarPlayer.h"
#include "game/GamePlayerCar.h"
#include "GameHudState.h"

namespace lrc::game {
void RebuildRaceVehicles(std::uint8_t mode);

// These are native race-entry operations over the existing owners. They do
// not create a second car-player registry, vehicle factory or timing cell.
void __fastcall InstantiateGarageRaceResource(NativeGarageCarResource*, void*,
    std::int32_t placementIndex, std::uint8_t enabled); //004fba80, thiscall shim RET8
NativeScoreVehicle* __fastcall AcquireGarageRaceVehicle(NativeScoreCar*, void*,
    std::int32_t placementIndex, std::uint8_t enabled); //004fba34, thiscall shim RET8
NativeLocalGameCarPlayer* __fastcall CreateLocalRaceCarPlayer(NativeScoreVehicle*,
    NativeScorePlayer*); //0046808c, ECX vehicle/EDX player, RET0
NativeGameCarPlayer* __fastcall CreateRegisteredRaceCarPlayer(NativeScoreVehicle*,
    NativeScorePlayer*, const NativeScoreString* className, const char* definition);
    //0046ea64, ECX vehicle/EDX player, RET8; unmatched class returns native null
void __fastcall SelectRaceSceneTiming(NativeHudSceneTiming*); //006d127c, RET0
void __fastcall AssignGameRacePlayerPath(NativeGameCarPlayer*, void*, NativeScorePath*);
    //0046860c, thiscall shim RET4; retains path+24, does not release an old path

} //namespace lrc::game
