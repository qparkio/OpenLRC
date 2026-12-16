#pragma once
#include "ScoreGameplayContext.h"

struct NativeAIPathPlanner;

namespace lrc::game {
std::uint32_t __fastcall AIBehaviorDebug(std::uint32_t, gui::ScreenLogEntry*); //00450e60
std::uint32_t __fastcall AIControlDebug(std::uint32_t, gui::ScreenLogEntry*); //00451168
void __fastcall DrawAIPlannerPolyline(const NativeScoreVector*, std::int32_t, std::uint32_t); //0067f820,parent canonical Engine adapter
void __fastcall DrawAIPathPlanner(NativeAIPathPlanner*, void*); //00454e00,source geometry
}
