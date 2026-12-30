#pragma once
#include "GameVehiclePhysicalStorage.h"
#include "ScoreReplayServices.h"

namespace lrc::game {
void __fastcall VehicleWeightedState(NativeScoreVehicle* vehicle, void*, NativeScoreVector* center,
        NativeScoreVector* previous, float* inertia, NativeScoreVector* momentum);
void __fastcall SegmentWeightedState(const NativeReplaySegment* segment, void*, NativeScoreVector* center,
        NativeScoreVector* previous, float* inertia, NativeScoreVector* momentum, const NativeReplayBody* bodies);
void __fastcall UpdatePhysicalVelocities(NativeScoreVehicle* vehicle, void*, float dt);
void __fastcall IntegrateWheelSpeed(NativePhysicalVehicleStorage* vehicle);
void __fastcall ApplyPhysicalWheelTorque(NativeScoreVehicle* vehicle, void*, float impulse, int index);
void __fastcall AdvancePhysicalTransmission(NativeScoreVehicle* vehicle);
}
