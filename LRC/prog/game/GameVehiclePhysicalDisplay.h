#pragma once
#include "ScoreGameplayNative.h"

namespace lrc::game {
void __fastcall SubmitPhysicalObjectSecondary(NativeScoreVehicle* vehicle, void*, std::uint32_t pass);
void __fastcall SubmitPhysicalCarSecondary(NativeScoreVehicle* vehicle, void*, std::uint32_t pass);
}
