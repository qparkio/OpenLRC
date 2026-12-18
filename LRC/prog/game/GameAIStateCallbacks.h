#pragma once
#include "GameAIStrategy.h"
#include "GameAIBehavior.h"

// Shared Win32 entries. The second argument reserves EDX for thiscall methods.
namespace lrc::game::ai_strategy {
void destroyChildren(NativeAIStateStack*, std::uint32_t flags);
void __fastcall strategyDeactivateChild(NativeAIStateStack*, void*);
void __fastcall strategySelectChild(NativeAIStateStack*, void*);
void __fastcall strategyDispatchChildren(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall advanceSelectedAIState(NativeAIStateStack*, void*, float);
void __fastcall advanceStandardRaceAI(NativeAIStateStack*, void*, float);
void __fastcall advanceDeathMatchAI(NativeAIStateStack*, void*, float);

void __fastcall loadBlocking(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadDriftDrive(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadGatherSpeed(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadEvade(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadAirAdjust(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadTurboAlign(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadNormalDrive(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadPush(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadAdrAttack(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadAdrShock(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadStandardRace(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadDriftRace(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadJumpRace(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadMaxTricks(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadDeathMatch(NativeAIStateStack*, void*, const foundation::DataBlock*);
void __fastcall loadAttackRoot(NativeAIStateStack*, void*, const foundation::DataBlock*);

void __fastcall strategyTrackingPoint(NativeAIPathTracking* path, void*, const NativeScoreVector* target);
void __fastcall strategyTrackingRoad(NativeAIPathTracking* path, void*, float distance, std::uint8_t flag);
void __fastcall strategyTrackingTurn(NativeAIPathTracking* path, void*, float turn);
float __fastcall blockingPriority(NativeAIStateStack* state, void*);
float __fastcall attackPriority(NativeAIStateStack* state, void*);
float __fastcall driftDrivePriority(NativeAIStateStack* state, void*);
float __fastcall normalDrivePriority(NativeAIStateStack* state, void*);
void __fastcall activateNormalDrive(NativeAIStateStack* state, void*);
void __fastcall deactivateNormalDrive(NativeAIStateStack* state, void*);
void __fastcall advanceSpringboardJump(NativeAIStateStack* state, void*, float);
void __fastcall advanceTurboAlign(NativeAIStateStack* state, void*, float);
void __fastcall advanceGatherSpeed(NativeAIStateStack* state, void*, float);
} // namespace lrc::game::ai_strategy
