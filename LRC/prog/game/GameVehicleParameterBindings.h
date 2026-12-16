#pragma once

#include "GameVehicleCarStorage.h"

namespace lrc::game {

NativeScoreString* __fastcall ConstructCapturedGameString(NativeScoreString*,void*,
    const char*); //00569344,RET04; captures009b6a34 before allocation
NativeVehicleDamageParameter* ConstructVehicleParameter(NativeVehicleDamageParameter*,
    const NativeScoreString*, float*); //00569414, copies words, no float arithmetic
void BindPhysicalVehicleParameters(NativeScoreVehicle*); //005666c4

}
