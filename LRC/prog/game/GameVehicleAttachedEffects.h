#pragma once

#include "car/VehicleScoreDamage.h"

namespace lrc::game {

// The concrete compiled class provides the observed four-slot dispatch table.
// Constructors restore only native stores, including fields left unwritten.
NativeVehicleImpactEffects* ConstructVehicleAttachedEffects(
    NativeVehicleImpactEffects*, NativeScoreVehicle*,
    const NativeVehicleImpactEffectsMethods&); //00462930
void ReleaseVehicleAttachedTrash(NativeVehicleImpactEffects*); //00461170
void ReleaseVehicleAttachedParticles(NativeVehicleImpactEffects*); //0046119c
void DestroyVehicleAttachedEffects(NativeVehicleImpactEffects*, std::uint32_t,
    const NativeVehicleImpactEffectsMethods& baseMethods); //00461034/00462a10

}
