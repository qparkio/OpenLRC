#include "GameLocalCarPlayer.h"
#include "GameCarPlayerPaths.h"
#include "GamePlayer.h"
#include "LadaGameMode.h"
#include "ScoreGameplayContext.h"
#include "GameVehiclePhysicsControls.h"
#include "integration/GameCarPlayerLuaNotifications.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include <cstring>

namespace lrc::game {
namespace {
const std::uint32_t localTimerZero=0x00000000u; //008fa88c
const std::uint32_t localOutsideRoadLimit=0x40a00000u; //008fa8c0, five seconds
const std::uint32_t localSampleZero=0x00000000u; //008fa8c4
//009c7414: the menu receives the original CP1251 bytes, including its newline.
const char localOutsideRoadText[]="\xc2\xe5\xf0\xed\xe8\xf2\xe5\xf1\xfc\n\xed\xe0 \xf2\xf0\xe0\xf1\xf1\xf3!";

void __fastcall localDestroy(NativeScoreModifierOwner* value,void*,std::uint32_t flags) { //00467c60
    DestroyGameCarPlayer(GameCarPlayerStorage(value),flags); //00467cc0; no suffix owns memory
}
void __fastcall localRelease(NativeScoreModifierOwner* value,void*) { //004b3f04
    if(value)CarPlayerMethods(value).destroy(value,1);
}
std::uint32_t __fastcall localQuery(NativeScoreModifierOwner*,void*,std::uint32_t id) { //00467e24
    return id==0x434364ebu||id==0x5a845c54u;
}
std::uint32_t __fastcall localInitialize(NativeScoreModifierOwner* value,void*) {
    return InitializeLocalCarPlayer(reinterpret_cast<NativeLocalGameCarPlayer*>(value));
}
void __fastcall localFinish(NativeScoreModifierOwner* value,void*) {
    FinishLocalCarPlayer(reinterpret_cast<NativeLocalGameCarPlayer*>(value));
}
void __fastcall advanceLocalBaseThunk(NativeLocalGameCarPlayer* value,void*,float dt) {
    AdvanceGameCarPlayer(&value->base,dt); //00468874, same native CarPlayer prefix
}
NativeScoreRoadRegistry* __fastcall localRoadRegistry() { //004566a0
    return &ScoreGameplayContext::Required().roads.Registry();
}
std::int32_t __fastcall localRoadCount(NativeScoreRoadRegistry* value,void*) { //004566d0
    return value->roads.count;
}
void __fastcall selectLocalBaseRoad(NativeLocalGameCarPlayer* value,void*,const NativeScoreVector* point) {
    BaseCarPlayerMethods().selectRoad(ScoreCarOwner(&value->base),point); //00469cf8
}
NativeLadaGameMode* __fastcall localGameMode() {
    return GameModeServices::Required().state.mode; //same00931ec0; source kernel dereferences it
}
//Single-inheritance x86 member pointer is the method code word. JMP preserves
//the caller's stack arguments and the existing method's live ST0 result.
const auto localPositionMethod=&NativeScoreRoadRegistry::PositionParameter;
static_assert(sizeof(localPositionMethod)==4);
__declspec(naked) float __fastcall localPositionParameter(NativeScoreRoadRegistry*,void*,
    const NativeScoreVector*,std::int32_t) {
    __asm { JMP dword ptr [localPositionMethod] }
}
const NativeGameCarPlayerMethods localMethods=[] { //009c7334, complete15slots
    auto value=BaseCarPlayerMethods();
    value.destroy=reinterpret_cast<decltype(value.destroy)>(&localDestroy);
    value.release=reinterpret_cast<decltype(value.release)>(&localRelease);
    value.advance=reinterpret_cast<decltype(value.advance)>(&AdvanceLocalCarPlayer);
    value.query=reinterpret_cast<decltype(value.query)>(&localQuery);
    value.initialize=reinterpret_cast<decltype(value.initialize)>(&localInitialize);
    value.finish=reinterpret_cast<decltype(value.finish)>(&localFinish);
    value.selectRoad=reinterpret_cast<decltype(value.selectRoad)>(&SelectLocalCarPlayerRoad);
    return value;
}();
void storeFloatWord(float* output,std::uint32_t word) {std::memcpy(output,&word,4);}
}

const NativeGameCarPlayerMethods& LocalCarPlayerMethods() {return localMethods;}
NativeLocalGameCarPlayer* ConstructLocalCarPlayer(NativeLocalGameCarPlayer* value,
    NativeScoreVehicle* vehicle,NativeScorePlayer* player) { //00467e84
    //The original inlines004680bc with classWord0; both paths share the same
    //rating, allocator, live-player binding, and partial-byte initialization.
    ConstructGameCarPlayer(&value->base,vehicle,player,0);
    value->base.methods=&localMethods;
    value->initialized=0;
    storeFloatWord(&value->roadSelectionInterval,0x3f000000u);
    storeFloatWord(&value->roadSelectionTimer,0);
    storeFloatWord(&value->outsideRoadTime,0);
    storeFloatWord(&value->roadDistanceSampleElapsed,0);
    storeFloatWord(&value->roadDistanceSampleInterval,0x3f4ccccdu);
    storeFloatWord(&value->maximumRoadDistance,0x42c80000u);
    storeFloatWord(&value->previousRoadDistanceSquared,0xbf800000u);
    //warningId+f0 and three bytes after initialized are untouched by this ctor.
    return value;
}
NativeLocalGameCarPlayer* CreateLocalCarPlayer(NativeScoreVehicle* vehicle,
    NativeScorePlayer* player) { //00467e54; class thunk ignores its third stack word
    auto* memory=lrc_score_host::scoreAllocator; //009b6a30
    auto* value=static_cast<NativeLocalGameCarPlayer*>(memory->methods->allocate(memory,0xf4));
    return value?ConstructLocalCarPlayer(value,vehicle,player):nullptr;
}
std::uint32_t InitializeLocalCarPlayer(NativeLocalGameCarPlayer* value) { //00469f7c
    storeFloatWord(&value->outsideRoadTime,0);
    InitializeGameCarPlayer(&value->base); //native discards its return value
    foundation::IniReader reader;
    GameIniFiles files(GameFoundationBridge::Required().Files());
    reader.LoadFileAndSelect("resources/game/local_player.cfg","game",files); //009bc6f4="game"
    value->maximumRoadDistance=static_cast<float>(ScoreIniReal(reader,"freeRideMaxRoadDist",
        value->maximumRoadDistance));
    value->warningId=-1;
    return 1;
}
void FinishLocalCarPlayer(NativeLocalGameCarPlayer* value) { //00469d2c
    FinishGameCarPlayer(&value->base);
    value->base.scorePaused=1;
    value->base.resetRequested=1;
    if(value->base.vehicle) {
        SetPhysicalVehicleResetValue(value->base.vehicle,nullptr,0);
        SetPhysicalVehicleResetRates(value->base.vehicle,nullptr,1);
    }
    if(value->base.player)value->base.player->finished=1;
}

//Complete control flow with direct Capstone x87 destinations and original
//stores. No helper evaluates these timers or geometric comparisons in C++.
#include "GameLocalCarPlayerKernels.inc"
}
