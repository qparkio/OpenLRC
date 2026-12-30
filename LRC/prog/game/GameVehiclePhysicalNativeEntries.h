#pragma once

#include "GameVehicleCarStorage.h"

//Internal compiled entrypoints preserve original ECX/EDX/stack conventions.
//Only opaque native table entries use the generic declaration. Public calls
//have their typed wrappers in GameVehiclePhysicalMethods/Runtime headers.
namespace lrc::game::physical_native {
extern "C" void __stdcall lrcPhysicalIgnoreTwo(std::uint32_t, std::uint32_t);
extern "C" void __stdcall lrcPhysicalIgnoreThree(std::uint32_t, std::uint32_t, std::uint32_t);
extern "C" void __stdcall lrcPhysicalIgnoreOne(std::uint32_t);
extern "C" void __cdecl lrcPhysicalIgnoreEvent();
extern "C" NativeScoreVector* __fastcall lrcPhysicalVelocity(
    NativeScoreVehicle* vehicle, void*, NativeScoreVector* output);
extern "C" NativeScoreVector* __fastcall lrcPhysicalAngularVelocity(
    NativePhysicalObjectStorage* object, void*, NativeScoreVector* output);
extern "C" NativeScoreModifierOwner* __fastcall lrcPhysicalSetOwner(
    NativeScoreVehicle* vehicle, void*, NativeScoreModifierOwner* owner);
extern "C" std::int32_t* __stdcall lrcPhysicalNoMaterial(
    std::uint32_t, std::uint32_t, std::int32_t* material);
extern "C" int __fastcall lrcPhysicalHasSetup(NativePhysicalObjectStorage* object);
extern "C" int __stdcall lrcPhysicalVehicleCommand(std::uint32_t code);
extern "C" NativeVehicleImpactEffects* __fastcall lrcPhysicalImpactEffects(NativePhysicalCarStorage* car);
extern "C" int __stdcall lrcPhysicalCarCommand(std::uint32_t code);
extern "C" int __stdcall lrcPhysicalRejectOne(std::uint32_t);
extern "C" int __stdcall lrcPhysicalRejectThree(std::uint32_t, std::uint32_t, std::uint32_t);
extern "C" int __stdcall lrcPhysicalRejectTwo(std::uint32_t, std::uint32_t);
extern "C" int __cdecl lrcPhysicalTrue();
extern "C" int __cdecl lrcPhysicalFalse();
}
