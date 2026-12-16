#pragma once
#include "game/LadaGameMode.h"

struct NativeScoreEquipment;
namespace lrc::game {
struct NativeRaceEntryPreparation;

//004f88b4: pointer membership in the actual class/race-model table.
bool IsNativeClassRaceModel(const NativeScoreEquipment*);

//004e0db0..004e101c, including the out-of-line branches004e1499,
//004e1504 and004e16c3. PreparePlayers/placement loading precede this stage.
//Creates genuine player/garage records; it does not create physical cars,
//activate controllers or publish a completed race/world.
void InitializeNativeRaceParticipants(NativeLadaGameMode&, NativeRaceEntryPreparation&);

//004e101c..004e1069: load the original layout and choose the native path count
//from the selected track mode. The recovered0044403c owns the loaded paths.
void LoadNativeRaceParticipantPaths(const NativeRaceEntryPreparation&);
}
