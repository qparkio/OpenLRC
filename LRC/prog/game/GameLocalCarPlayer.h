#pragma once
#include "GameCarPlayerClasses.h"

namespace lrc::game {
//00467e54 allocates0xf4;00467e84 inlines the existing CarPlayer0xd0 ctor.
//The suffix names describe only their observed reads and writes.
struct NativeLocalGameCarPlayer {
    NativeGameCarPlayer base;
    std::uint8_t initialized,untouchedd1[3]; //d0
    float roadSelectionInterval; //d4, ctor0.5
    float roadSelectionTimer; //d8
    float outsideRoadTime; //dc
    float roadDistanceSampleElapsed; //e0
    float roadDistanceSampleInterval; //e4, ctor0.8
    float maximumRoadDistance; //e8, ctor100; freeRideMaxRoadDist INI
    float previousRoadDistanceSquared; //ec, ctor-1
    std::int32_t warningId; //f0, ctor untouched; initialize sets-1
};
struct NativeLocalCarPhysicalView {
    std::uint8_t unknown00[0x84];
    NativeScoreVector position84; //literal84/88/8c in00469b10, NOT vehicle.position180
    std::uint8_t gate90;
    std::uint8_t unknown91[0x2ff];
    std::uint8_t outsideRoad390; //00469c24 sets1
};
NativeLocalGameCarPlayer* ConstructLocalCarPlayer(NativeLocalGameCarPlayer*,NativeScoreVehicle*,
    NativeScorePlayer*); //00467e84, two stack arguments/RET8
NativeLocalGameCarPlayer* CreateLocalCarPlayer(NativeScoreVehicle*,NativeScorePlayer*); //00467e54
const NativeGameCarPlayerMethods& LocalCarPlayerMethods(); //009c7334
std::uint32_t InitializeLocalCarPlayer(NativeLocalGameCarPlayer*); //00469f7c
void FinishLocalCarPlayer(NativeLocalGameCarPlayer*); //00469d2c
void __fastcall AdvanceLocalCarPlayer(NativeLocalGameCarPlayer*,void*,float); //0046879c,RET4
void __fastcall SelectLocalCarPlayerRoad(NativeLocalGameCarPlayer*,void*,const NativeScoreVector*); //00469cbc,RET4
void __fastcall UpdateLocalCarPlayerRoadParameter(NativeLocalGameCarPlayer*); //00469a98
void __fastcall AdvanceLocalCarPlayerRoadDistance(NativeLocalGameCarPlayer*,void*,float); //00469b10,RET4
}
static_assert(sizeof(lrc::game::NativeLocalGameCarPlayer)==0xf4);
static_assert(offsetof(lrc::game::NativeLocalGameCarPlayer,initialized)==0xd0);
static_assert(offsetof(lrc::game::NativeLocalGameCarPlayer,maximumRoadDistance)==0xe8);
static_assert(offsetof(lrc::game::NativeLocalGameCarPlayer,warningId)==0xf0);
static_assert(offsetof(lrc::game::NativeLocalCarPhysicalView,position84)==0x84);
static_assert(offsetof(lrc::game::NativeLocalCarPhysicalView,gate90)==0x90);
static_assert(offsetof(lrc::game::NativeLocalCarPhysicalView,outsideRoad390)==0x390);
