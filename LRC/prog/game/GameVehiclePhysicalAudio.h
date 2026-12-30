#pragma once
#include "GameVehiclePhysicalStorage.h"
#include "ScoreReplayServices.h"

namespace lrc::game {
void __fastcall UpdatePhysicalObjectSounds(NativePhysicalObjectStorage* obj);
void __fastcall UpdatePhysicalVehicleSounds(NativeScoreVehicle* vehicle);
void __fastcall PlayPhysicalImpact(NativePhysicalObjectStorage* obj, void*, float normal,
        float slide, const NativeScoreVector*, const NativeScoreVector* point);
}
