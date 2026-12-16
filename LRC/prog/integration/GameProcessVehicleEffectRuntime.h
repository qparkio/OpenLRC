#pragma once

#include "GameProcessVehicleEffectPBlocks.h"
#include "game/GameVehicleEffectServices.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessVehicleEffectClasses;
class GameProcessVehicleEffectPrototypes;
class GameProcessVehicleEffectParticles;
class GameProcessVehicleEffectParticleRenderer;
class GameProcessVehicleEffectParticleMaterial;

struct NativeVehicleEffectRuntimeInterface;
struct NativeVehicleEffectRuntimeInterfaceMethods {
    NativeVehicleEffectPropertyBlockData* (__thiscall* create)(
        NativeVehicleEffectRuntimeInterface*,const NativeScoreString*); //00753A9C RET4
    void (__thiscall* ensureEditor)(NativeVehicleEffectRuntimeInterface*,
        NativeVehicleEffectPropertyBlockData*); //00753AA8 RET4, editor is a separate borrowed owner
    std::int32_t (__thiscall* write)(NativeVehicleEffectRuntimeInterface*,
        const NativeVehicleEffectPropertyBlockData*,foundation::FileHandle*); //00753AB4 RET8
    std::int32_t (__thiscall* read)(NativeVehicleEffectRuntimeInterface*,
        NativeVehicleEffectPropertyBlockData*,foundation::FileHandle*); //00753AC4 RET8
    void (__thiscall* registerPrototype)(NativeVehicleEffectRuntimeInterface*,
        NativeVehicleEffectPrototype*); //00753AD4 RET4 ->006D09C8
    void* (__thiscall* settings)(NativeVehicleEffectRuntimeInterface*); //00753AE0 ->009B315C/table00A0CDE8
    void* (__thiscall* warning)(NativeVehicleEffectRuntimeInterface*); //00753AE8 ->009B3160/table00A0CE20
    void* (__thiscall* textureCache)(NativeVehicleEffectRuntimeInterface*); //00753AF0 ->009A14F0
};
struct NativeVehicleEffectRuntimeInterface {
    const NativeVehicleEffectRuntimeInterfaceMethods* methods;
};

// This table is the genuine009B2B90/00A09AB8 interface shape, not a second
// PBlock/registry/texture cache. Its process owner borrows those allocations.
// The owner and engine-particle registration are defined only when all native
// families and their renderer have real callable methods; binding class CRT
// storage alone never publishes singleton0092D940 or module readiness.
static_assert(sizeof(NativeVehicleEffectRuntimeInterface)==4);
static_assert(sizeof(NativeVehicleEffectRuntimeInterfaceMethods)==0x20);
static_assert(offsetof(NativeVehicleEffectRuntimeInterfaceMethods,registerPrototype)==0x10);
}
