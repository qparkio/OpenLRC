#pragma once
#include "GameVehicleCarStorage.h"
#include "car/VehicleScoreDamage.h"

namespace lrc::game {
int __fastcall DamagePhysicalCarSegment(NativePhysicalVehicleStorage*, void*, float amount, int index);
void __fastcall SetPhysicalWindow(NativePhysicalCarPropertyStorage* property, void*,
                                 int index, int state);
void __fastcall RepairPhysicalVehicle(VehicleScoreDamage* damage, void*, std::uint8_t keepDamage);
void __fastcall EmitPhysicalFlares(NativeVehicleImpactEffects* effects, int vehicleIndex);
void __fastcall ExplodePhysicalCar(NativeVehicleImpactEffects* effects, void*,
        const NativeScoreVector* point, const NativeScoreVector* normal);
void __fastcall FilterPhysicalVelocity(NativePhysicalVehicleStorage* vehicle);
void __fastcall CheckPhysicalGroundBelow(NativePhysicalCarStorage* car, void*, float dt);
void __fastcall UpdatePhysicalAutoReset(NativePhysicalCarAuxiliary* aux, void*, float dt);
void __fastcall AdvancePhysicalExplosion(NativePhysicalCarStorage* car, void*, float dt);
}
