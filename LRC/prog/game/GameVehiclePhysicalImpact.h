#pragma once
#include "GameVehiclePhysicalStorage.h"

namespace lrc::game {
// Six borrowed solver temporaries are passed through the virtual contact slots.
// The base object handlers use the two contact points and relative velocity.
struct PhysicalContactFrames {
    const void* values[6];
};
static_assert(sizeof(PhysicalContactFrames) == 24);
}

namespace lrc::game {
NativeScoreVector* __fastcall RespondToObject(NativePhysicalObjectStorage* obj, void*,
        NativeScoreVector* result, int, NativePhysicalObjectStorage* other, int, float dt,
        const NativeScoreVector* first, const NativeScoreVector* second,
        const NativeScoreVector* normal, PhysicalContactFrames,
        const float* matrix, const NativeScoreVector* relative, int, int);
NativeScoreVector* __fastcall RespondToGround(NativePhysicalObjectStorage* obj, void*,
        NativeScoreVector* result, int, float dt, const NativeScoreVector* first,
        const NativeScoreVector* second, const NativeScoreVector* normal, PhysicalContactFrames,
        const float* matrix, const NativeScoreVector* relative, int material, int objectMaterial);
NativeScoreVector* __fastcall CarAgainstGround(NativePhysicalVehicleStorage* car, void*,
        NativeScoreVector* result, int index, float dt, const NativeScoreVector* first,
        const NativeScoreVector* second, const NativeScoreVector* normal, PhysicalContactFrames,
        const float* matrix, NativeScoreVector* relative, int material, int objectMaterial);
NativeScoreVector* __fastcall CarAgainstObject(NativePhysicalVehicleStorage* car, void*,
        NativeScoreVector* result, int index, NativePhysicalObjectStorage* other, int otherIndex, float dt,
        const NativeScoreVector* first, const NativeScoreVector* second,
        const NativeScoreVector* normal, PhysicalContactFrames,
        const float* matrix, NativeScoreVector* relative, int material, int objectMaterial);
}
