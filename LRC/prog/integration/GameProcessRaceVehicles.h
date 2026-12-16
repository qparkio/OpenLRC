#pragma once

#include "game/GameVehicleFactory.h"
#include "recovery/foundation_datablock.h"

namespace lrc::game {
//00504118: load only the car matrices in document order into the native
//placement Tab. Does not construct cars, read scene geometry or queue a race.
void LoadNativeRacePlacements(NativeVehiclePlacementRegistry&, const foundation::DataBlock&);
}
