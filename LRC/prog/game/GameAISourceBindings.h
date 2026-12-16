#pragma once
#include "GameAIPlayer.h"
#include "ScoreGameplayContext.h"
#include "ScoreReplayServices.h"

namespace lrc::game {
// Pointers borrow the mandatory owner references installed by Activate.
// Native kernels load/store the same canonical cells, with no copied globals.
extern std::uint8_t* aiEnabledWord;
extern std::uint32_t* aiRandomWord;
extern std::uint8_t* aiChoiceFlagsWord;
extern float* aiChoiceMinimumWord;
extern float* aiChoiceMaximumWord;
extern float* aiChoiceSearchLimitWord;
NativeScoreRoadRegistry* aiRoadRegistry(); //004566a0
std::int32_t __fastcall aiRoadCount(NativeScoreRoadRegistry*, void*); //004566d0
NativeScoreRoad* __fastcall aiGetRoad(NativeScoreRoadRegistry*, void*, std::int32_t); //00456c8c
NativeScoreSpline* __fastcall aiFindSpline(NativeScoreRoadRegistry*, void*, std::int32_t); //00458324
float __fastcall aiTrackLength(NativeScoreRoadRegistry*, void*, std::int32_t); //00456c1c
float __fastcall aiRoadParameter(NativeScoreRoadRegistry*, void*, const NativeScoreVector*, std::int32_t); //004566d4
void __fastcall aiRoadTangent(NativeScoreRoadRegistry*, void*, NativeScoreVector*, float, std::int32_t); //0045672c
float __fastcall aiPathCurvature(NativeScorePath*, void*, std::int32_t, float); //0043d314
NativeScorePlayer* __fastcall aiActivePlayer(std::int32_t); //004deaa0
std::int32_t aiActivePlayerCount(); //004deab4
NativeScorePlayer* aiLocalPlayer(); //004dad78
NativeScoreVehicle* __fastcall aiPlayerVehicle(NativeScorePlayer*, void*); //004f5584
NativeScoreVector* __fastcall aiVehiclePosition(NativeScoreVehicle*, void*, NativeScoreVector*); //0048297c
void __fastcall aiTorqueCoefficients(NativeScoreVehicle*, void*); //004a9a70
void __fastcall aiBaseAdvance(NativeGameCarPlayer*, void*, float); //00468874
NativeScoreRaceRegistry* aiRaceRegistry(); //00500504
NativeScoreRaceGroup* __fastcall aiRaceGroup(NativeScoreRaceRegistry*, void*, std::int32_t); //005002a4
NativeScoreRace* __fastcall aiGroupRace(NativeScoreRaceGroup*, void*, std::int32_t); //004ff5cc
void __fastcall aiSelectOptionalRoad(NativeAIPlayer*, void*); //004521ac,plainRET
void __fastcall aiAddDebugText(const char*, ScoreDebugCallback, void*, std::uint32_t); //005c06ac
void __cdecl aiChoiceExit(); //00453994 literal RET, registered by00455870
std::int32_t __cdecl aiRegisterExit(void (__cdecl*)()); //007be280
struct NativeAIRoadCurveSample { float first, second; };
NativeAIRoadCurveSample* __fastcall aiRoadCurve(NativeScoreRoadRegistry*, void*, float, std::int32_t); //00456c38
std::int32_t __fastcall aiFindOptionalRoad(NativeScoreRoadRegistry*, void*, float); //00456cbc
}
