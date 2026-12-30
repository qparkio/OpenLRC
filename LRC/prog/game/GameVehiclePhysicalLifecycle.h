#pragma once

#include "GameVehicleCarStorage.h"

struct NativeActorPresentationData;

namespace lrc::game {

// Both interfaces are embedded in BaseCar. Their native table lengths differ;
// the secondary interface is not a second primary-controller vtable.
struct NativePhysicalPrimaryController {
    const struct NativePhysicalPrimaryControllerMethods* methods;
};
struct NativePhysicalPrimaryControllerMethods {
    void (__thiscall* destroy)(NativePhysicalPrimaryController*, std::uint32_t); //00,RET04
    void (__thiscall* writeTransform)(NativePhysicalPrimaryController*, NativeScoreTransform*); //04,RET04
    void (__thiscall* writeVelocity)(NativePhysicalPrimaryController*, NativeScoreVector*); //08,RET04
    void (__thiscall* writeAngularVelocity)(NativePhysicalPrimaryController*, NativeScoreVector*); //0c,RET04
    void (__thiscall* setEnabled)(NativePhysicalPrimaryController*, std::uint8_t); //10,RET04
    NativeScoreVehicle* (__thiscall* vehicle)(NativePhysicalPrimaryController*); //14,RET00
    float (__thiscall* queryValue)(NativePhysicalPrimaryController*); //18,RET00/liveST0
};
struct NativePhysicalSecondaryController {
    const struct NativePhysicalSecondaryControllerMethods* methods;
    std::uint32_t field04; //vehicle+5b8; used by the inherited getter/setter
};
struct NativePhysicalControllerBounds {
    NativeScoreVector position;
    float radius;
    float radiusSquared;
};
struct NativePhysicalSecondaryControllerMethods {
    void (__thiscall* writeBounds)(NativePhysicalSecondaryController*, NativePhysicalControllerBounds*); //00,RET04
    std::uint8_t (__thiscall* queryState)(NativePhysicalSecondaryController*); //04,RET00
    void (__thiscall* writePresentation)(NativePhysicalSecondaryController*, NativeActorPresentationData*); //08,RET04
    void (__thiscall* submit)(NativePhysicalSecondaryController*, std::uint32_t); //0c,RET04
    std::uint8_t (__thiscall* field04IsSet)(NativePhysicalSecondaryController*); //10,RET00
    void (__thiscall* setField04)(NativePhysicalSecondaryController*, std::uint32_t); //14,RET04
};

const NativePhysicalPrimaryControllerMethods& PhysicalPrimaryBaseMethods(); //009c9388
const NativePhysicalPrimaryControllerMethods& PhysicalPrimaryCarMethods(); //009c9600
const NativePhysicalPrimaryControllerMethods& PhysicalPrimaryFactoryMethods(); //009dc4e0
const NativePhysicalSecondaryControllerMethods& PhysicalSecondaryBaseMethods(); //009bf800
const NativePhysicalSecondaryControllerMethods& PhysicalSecondaryCarMethods(); //009c96e0
const NativePhysicalSecondaryControllerMethods& PhysicalSecondaryFactoryMethods(); //009dc5c0

// A deleting destructor owns the allocation only when flags & 1 is set.
// Member cleanup also runs for placement objects during exception unwinding.
void __fastcall DestroyPhysicalObject(NativeScoreVehicle*, void*, std::uint32_t); //00471aa8
void __fastcall DestroyPhysicalVehicle(NativeScoreVehicle*, void*, std::uint32_t); //0048e0c4
void __fastcall DestroyPhysicalCar(NativeScoreVehicle*, void*, std::uint32_t); //0048e0e4
void __fastcall DestroyPhysicalFactoryCar(NativeScoreVehicle*, void*, std::uint32_t); //0054b9bc
void __fastcall DestroyFactoryVehicleDamage(VehicleScoreDamage*, void*, std::uint32_t); //0054ba7c
void __fastcall DestroyFactoryVehicleEffects(NativeVehicleImpactEffects*, void*, std::uint32_t); //0054badc
void __fastcall DestroyPhysicalCarMembers(NativePhysicalCarStorage*); //0048e104
void __fastcall DestroyPhysicalVehicleMembers(NativePhysicalVehicleStorage*); //0048eb44
void __fastcall DestroyPhysicalObjectMembers(NativePhysicalObjectStorage*); //00471ac8
void __fastcall DestroyPhysicalDamageMembers(VehicleScoreDamage*); //004c759c
void __fastcall DestroyPhysicalAttachedEffectMembers(NativeVehicleImpactEffects*); //00462a10
void __fastcall DestroyPhysicalDamageGroup(NativeVehicleDamageGroup*, void*, std::uint32_t); //004c7244
void __fastcall DestroyPhysicalMaterialControlMembers(NativePhysicalMaterialControl*); //004a221c

// Source-owned destructor iterator. The compiler's SEH boundary is the one
// used by007be388/007be32a: remaining elements unwind backwards; a second C++
// exception during that unwind terminates through the linked CRT.
using NativePhysicalElementDestructor = void (__thiscall*)(void*);
void __stdcall DestroyPhysicalArray(void*, std::int32_t stride, std::int32_t count,
    NativePhysicalElementDestructor); //007be388,RET10

}

static_assert(sizeof(lrc::game::NativePhysicalPrimaryControllerMethods) == 0x1c);
static_assert(offsetof(lrc::game::NativePhysicalPrimaryControllerMethods, queryValue) == 0x18);
static_assert(sizeof(lrc::game::NativePhysicalSecondaryControllerMethods) == 0x18);
static_assert(offsetof(lrc::game::NativePhysicalSecondaryControllerMethods, submit) == 0x0c);
static_assert(offsetof(lrc::game::NativePhysicalSecondaryControllerMethods, setField04) == 0x14);
static_assert(sizeof(lrc::game::NativePhysicalControllerBounds) == 0x14);
static_assert(sizeof(lrc::game::NativePhysicalPrimaryController) == 4);
static_assert(sizeof(lrc::game::NativePhysicalSecondaryController) == 8);
