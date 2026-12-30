#pragma once
#include "GameVehiclePhysicalStorage.h"

namespace lrc::game {
std::uint8_t __fastcall SolvePhysicalContacts(NativePhysicalObjectStorage* obj, void*, int stepIndex);
}
