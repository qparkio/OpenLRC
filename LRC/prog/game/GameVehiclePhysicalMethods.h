#pragma once

#include "GameVehiclePhysicalLifecycle.h"

namespace lrc::game {

// The BaseCar/Car extension is present after the shared0xbc observed prefix.
// Vehicle has only the first extension word; BasePhysObj ends before it.
struct NativePhysicalCompleteCarMethods {
    NativeScoreVehicleMethods common;
    void (__thiscall* updateWheelValues)(NativeScoreVehicle*); //+bc,00467284,RET00
    void (__thiscall* lowerEngineRpm)(NativeScoreVehicle*); //+c0,004a240c,RET00
    void (__thiscall* raiseEngineRpm)(NativeScoreVehicle*); //+c4,004a244c,RET00
    void (__thiscall* updateAdrenalin)(NativeScoreVehicle*, float); //+c8,004a6e44,RET04
};

// These are source-owned native dispatch views. BasePhysObj has45 words,
// Vehicle48 and BaseCar/Car51; no extra entries are appended to the shorter
// native tables. The common observed view is used only for its valid slots.
const NativeScoreVehicleMethods& PhysicalObjectMethods(); //009c7d60,0xb4
const NativeScoreVehicleMethods& PhysicalVehicleBaseMethods(); //009c9460,0xc0
const NativeScoreVehicleMethods& PhysicalCarMethods(); //009c9520,0xcc
const NativeScoreVehicleMethods& PhysicalFactoryCarMethods(); //009dc400,0xcc
const NativeVehicleImpactEffectsMethods& PhysicalAttachedEffectMethods(); //009c6b88,0x10
const NativeVehicleImpactEffectsMethods& PhysicalFactoryEffectMethods(); //009dc6a0,0x10
const VehicleScoreDamageMethods& PhysicalFactoryDamageMethods(); //009dc6b0,0x08
const NativePhysicalCarDispatch& PhysicalCarConstructionDispatch();
const NativePhysicalCompleteCarMethods& CompletePhysicalCarMethods(); //009c9520
const NativePhysicalCompleteCarMethods& CompletePhysicalFactoryCarMethods(); //009dc400

void __fastcall SubmitPhysicalVehicle(NativeScoreVehicle*, void*, std::uint32_t); //0049dae4,RET04
void __fastcall UpdatePhysicalVehicleSounds(NativeScoreVehicle*); //0048f210,RET00
void __fastcall UpdatePhysicalCarAdrenalin(NativeScoreVehicle*, void*, float); //004a6e44,RET04

// Called by the actual factory activation. All references below bind to the
// canonical compiled tables, resource registry and player name-map owner.
void BindPhysicalLifecycleOwners();

}

static_assert(sizeof(lrc::game::NativePhysicalCompleteCarMethods) == 0xcc);
static_assert(offsetof(lrc::game::NativePhysicalCompleteCarMethods, updateWheelValues) == 0xbc);
static_assert(offsetof(lrc::game::NativePhysicalCompleteCarMethods, updateAdrenalin) == 0xc8);
