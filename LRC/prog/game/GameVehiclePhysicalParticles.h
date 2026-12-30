#pragma once
#include "GameVehiclePhysicalRuntime.h"
#include "car/VehicleScoreDamage.h"

namespace lrc::game {
void __fastcall EmitPhysicalContactEffects(NativeVehicleImpactEffects* effects, void*,
        const NativePhysicalContactScratch* hit, int filter);
void __fastcall AdvancePhysicalParticles(NativeVehicleImpactEffects* effects, void*, float dt);
void __fastcall EmitPhysicalBurnSmoke(NativeVehicleImpactEffects* effects, void*, float damage, float dt);
}
