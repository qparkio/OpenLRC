#pragma once
#include "GameVehiclePhysicalStorage.h"

namespace lrc::game {
int __fastcall ResolvePhysicalWheelContact(NativePhysicalVehicleStorage* vehicle, void*, int index,
        const NativeScoreVector* from, NativeScoreVector* to);
void __fastcall BeginPhysicalVehicleStep(NativePhysicalVehicleStorage* vehicle);
}
