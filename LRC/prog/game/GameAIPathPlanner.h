#pragma once
#include "GameAIPlayer.h"

namespace lrc::game {
NativeAIPathPlanner* ConstructAIPathPlanner(NativeAIPathPlanner*, NativeAIPathCallback*, std::uint32_t); //00453998
void DestroyAIPathPlanner(NativeAIPathPlanner*, std::uint32_t); //00453a58/00450bbc
const NativeAIPathCallbackMethods& AIPathCallbackMethods(); //009c5b48
void __fastcall SetAIPathPlannerOwner(NativeAIPathPlanner*, void*, NativeAIPlayer*); //00453a7c
void __fastcall AdvanceAIPathPlanner(NativeAIPathPlanner*, void*); //00453b54
struct NativeAIPathInterval { std::int32_t first, last; };
NativeAIPathInterval* __stdcall WriteAIPathInterval(NativeAIPathInterval*, float, float); //00454b48
void __fastcall SetAIPathPlannerOwnerAndRange(NativeAIPathPlanner*, void*, NativeGameCarPlayer*, float); //00453aa8
void __fastcall SetAIPathPlannerVehicleState(NativeAIPathPlanner*, void*, NativeGameCarPlayer*, float, float); //00453ad8
std::uint32_t __fastcall ChooseAIPathPlannerTarget(NativeAIPathPlanner*, void*, float*, float*); //00454de8
std::uint32_t __fastcall AIPathCallbackMinimum(NativeAIPathCallback*, void*, float, float*); //00455738
std::uint32_t __fastcall AIPathCallbackChoose(NativeAIPathCallback*, void*, float*, float*); //00455870
std::uint32_t __fastcall WriteAIPathIntersection(NativeAIPathPlanner*, void*, NativeAIPathInterval*, float,
    const float*, const NativeScoreTransform*, const float*); //00454728,RET14
void __fastcall ApplyAIPathPenalty(NativeAIPathPlanner*, void*, NativeAIPathInterval*, float, float, float, float); //00454c2c,RET14
std::int32_t __fastcall FindAIPathObstruction(NativeAIPathPlanner*, void*, std::int32_t, float, std::int32_t, float, std::int32_t); //00455fec,RET14
}
