#pragma once

#include "GameVehicleFactoryPreparation.h"
#include "GameGarageVisualServices.h"

struct NativePhysicalShadowHelper {
    NativeScoreTransform transform;
    NativeDriverTransformOwner* helper; //+30,borrowed from vehicle.helpers
};
struct NativePhysicalHelperBounds { NativeScoreVector minimum, maximum; };

namespace lrc::game {
void ConfigurePhysicalFactorySounds(NativePhysicalFactoryCar*,
    const foundation::DataBlock&); //0056aa98

void LoadPhysicalAttachedHelpers(NativeVehicleImpactEffects*,
    const foundation::DataBlock&); //005652f0
void LoadPhysicalWindowHelpers(NativePhysicalCarPropertyStorage*,
    const foundation::DataBlock&); //005655b0
void ConfigurePhysicalWindows(NativePhysicalCarPropertyStorage*); //004c9abc
std::int32_t __fastcall FindPhysicalWindowVisualName(NativePhysicalCarPropertyStorage*,
    void*, const char*); //004c9a8c,RET04
void __fastcall SetPhysicalVisualNodeExcluded(NativeGarageVisualResource*, void*,
    std::int32_t, std::uint8_t); //0068c814,RET08
std::int32_t __fastcall AddPhysicalExhaustHelper(NativeVehicleImpactEffects*, void*,
    NativeDriverTransformOwner*); //00463000,RET04
std::int32_t __fastcall AddPhysicalShadowHelper(NativeVehicleImpactEffects*, void*,
    NativeDriverTransformOwner*, const NativePhysicalHelperBounds*); //0046317c,RET08

}

static_assert(sizeof(NativePhysicalShadowHelper) == 0x34);
static_assert(offsetof(NativePhysicalShadowHelper, helper) == 0x30);
static_assert(sizeof(NativePhysicalHelperBounds) == 0x18);
