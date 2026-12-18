#pragma once
#include "game/GamePhysicalIniBindings.h"
#include "game/ScoreGameplayNative.h"

extern "C" void* __fastcall createRaceCamera(const lrc::foundation::IniSection* section,
        NativeScoreVehicleController* target, unsigned char useDefault);
