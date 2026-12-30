#pragma once
#include "GameVehicleCarStorage.h"
#include "ScoreReplayServices.h"

namespace lrc::game {
void __fastcall EngineSpeedToRpm(NativePhysicalVehicleStorage* vehicle);
void __fastcall EngineSpeedToRadians(NativePhysicalVehicleStorage* vehicle);
std::uint32_t __fastcall ObjectSegmentMaterial(NativePhysicalObjectStorage* object, void*, int index);
int __fastcall ApplyPhysicalDamage(NativePhysicalObjectStorage* object, void*, float amount);
int __fastcall ApplySegmentDamage(NativePhysicalObjectStorage* object, void*, float amount, int index);
void __fastcall SetPhysicalOwner(NativePhysicalCarStorage* car, void*, NativeScoreModifierOwner* owner);
int __fastcall PhysicalResetRequested(NativePhysicalCarStorage* car);
int __fastcall DetachPhysicalCamera(NativeReplayCameraController* controller);
int __fastcall DetachPhysicalCar(NativePhysicalCarStorage* car);
void __fastcall UpdatePhysicalProjector(NativePhysicalCarStorage* car, void*, std::uint8_t enabled);
int __fastcall PhysicalCarVisible(NativePhysicalCarStorage* car);
void __fastcall SubmitPhysicalObject(NativeScoreVehicle* vehicle, void*, std::uint32_t pass);
void __fastcall PhysicalMaterialContact(NativePhysicalCarStorage* car, void*,
    const NativeScoreVector* impulse, int materialId, NativeReplaySegment* segment);
void __fastcall PhysicalCarContact(NativeScoreVehicle* car, void*, NativeScoreVehicle* other,
    const NativeScoreVector* first, const NativeScoreVector* second);
int __fastcall PhysicalWrongDirection(NativePhysicalCarStorage* car);
void __fastcall PlayPhysicalShiftSound(NativePhysicalVehicleStorage* vehicle, void*, std::uint8_t up);
void __fastcall SetPhysicalDriverVisible(NativeScoreVehicle* vehicle);
int __cdecl PhysicalReplayProgressEnabled();
float __fastcall ReplayPhysicalVehicleSpeed(NativeScoreVehicle* vehicle);
void __fastcall UpdatePhysicalWheelPose(NativeScoreVehicle*, void*, const NativeReplaySegment*);
void __fastcall PositionPhysicalSteeringWheel(NativePhysicalVehicleStorage*);
}
