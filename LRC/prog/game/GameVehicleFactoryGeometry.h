#pragma once

#include "GameVehicleFactory.h"
#include "GamePhysicalCapsule.h"

namespace lrc::game {

struct NativePhysicalBounds { NativeScoreVector minimum, maximum; };

void __fastcall BuildPhysicalSegmentElement(NativePhysicalSegmentElement*,
    const NativePhysicalBounds*); //0048a548,ECX/EDX,plainRET
void __fastcall FinishPhysicalObject(NativePhysicalObjectStorage*, void*, void*);
void FinishSimplePhysicalObject(NativePhysicalObjectStorage&, const foundation::DataBlock& settings);
void LoadPhysicalSegmentGeometry(NativePhysicalFactoryCar*,
    const foundation::DataBlock&); //0056be04,complete segment/body/bounds calculation
void __fastcall ConfigurePhysicalDifferential(NativePhysicalFactoryCar*, void*,
    const foundation::DataBlock*); //0056a408,unused document word,RET04
std::int32_t __fastcall PhysicalSegmentMaterial(NativeScoreVehicle*, void*,
    std::int32_t); //004a210c,+b0
std::int32_t __fastcall PhysicalWheelIndexByName(NativeScoreVehicle*, void*,
    const char*); //0049dc14,+b4
void ConfigurePhysicalWheelPresentation(NativePhysicalFactoryCar*,
    const foundation::DataBlock&); //0056ad24
void PostInitializePhysicalFactoryGeometry(NativePhysicalFactoryCar*); //0056e688

}

static_assert(sizeof(lrc::game::NativePhysicalBounds) == 0x18);
