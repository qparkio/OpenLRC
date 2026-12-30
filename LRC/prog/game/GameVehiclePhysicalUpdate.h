#pragma once
#include "GameVehicleCarStorage.h"

namespace lrc::game {
void __fastcall StartPhysicalCarStep(NativePhysicalCarStorage* car);
void __fastcall FinishPhysicalCarStep(NativePhysicalCarStorage* car);
void __fastcall UpdatePhysicalCarAdrenalin(NativeScoreVehicle* vehicle, void*, float dt);
}
