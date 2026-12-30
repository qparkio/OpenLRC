#pragma once

#include "GameVehicleFactory.h"
#include "GameVehicleEffectServices.h"

namespace lrc::game {

void ConfigureGameEffectValueVariation(float* values, const foundation::DataBlock&,
    float defaultValue, float defaultVariation); //0067acb8

void ConfigurePhysicalFactoryParticles(NativeVehicleImpactEffects*,
    const foundation::DataBlock&); //0056af9c
void ConfigurePhysicalTrashParameters(NativeTrashParameters*,
    foundation::DataBlock&); //00465520
void ConfigurePhysicalTrashContainer(NativeVehicleImpactEffectData*,
    foundation::DataBlock&); //004656c4,four records of stride0x70
void ConfigurePhysicalAttachedTrash(NativeVehicleImpactEffects*,
    foundation::DataBlock&); //00466ab8
void ConfigurePhysicalBurnSmoke(NativeVehicleImpactEffects*,
    const foundation::DataBlock&); //00466934
void ConfigurePhysicalNeon(NativeVehicleImpactEffects*,
    const foundation::DataBlock&); //00466878
void ConfigurePhysicalFactoryEffects(NativeVehicleImpactEffects*,
    const foundation::DataBlock& properties, const foundation::DataBlock& projector,
    const foundation::DataBlock& exhaust); //0056b564,three native stack arguments
void __fastcall LoadPhysicalEffects(NativeVehicleImpactEffects*, void*, void* ini);
void PostInitializePhysicalFactoryEffects(NativePhysicalFactoryCar*); //0056ebe0

}

static_assert(sizeof(NativeTrashParameters) == 0x68);
static_assert(sizeof(NativeVehicleImpactEffectData) == 0x1c0);
static_assert(offsetof(NativeVehicleImpactEffectData, trash) == 0x70);
static_assert(offsetof(NativeVehicleImpactEffectData, kill) == 0xe0);
static_assert(offsetof(NativeVehicleImpactEffectData, windows) == 0x150);
