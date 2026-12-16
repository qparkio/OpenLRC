#pragma once
#include "game/LadaGameMode.h"
#include <cstddef>

struct NativeScoreRaceGroup;
namespace lrc::game {
struct NativeCareerRace;

// Recovered result of004e09bc..004e0d4d, before native vehicle placement
// loading. These are borrowed owners; this result does not own a race/world.
struct NativeRaceEntryPreparation {
    bool replayAlreadyActive = false;
    bool resourcesOnly = false; //settings.ini[game] no_racers debug branch
    bool noHuman = false;
    std::int32_t opponentCount = 3;
    NativeCareerRace* careerRace = nullptr;
    NativeScoreRaceGroup* track = nullptr;
};
NativeRaceEntryPreparation PrepareNativeRaceEntry(NativeLadaGameMode&);
//004e106e..004e10fd: resolve the original scene INI and call its genuine
//physics owner. A missing continuation throws before physical state changes.
//The no-human loader flag is changed only after004aa5ac actually succeeds.
void InitializeNativeRaceScenePhysics(const NativeRaceEntryPreparation&);

// Reconstruction composition check, before the original deferred action
// clears menus/profiles. It queries real owners without initializing a world,
// changing mode, enqueueing work or claiming successful race entry.
// The original command-line replay query retains its native cached state.
void RequireNativeRaceEntryOwners();

//Only the native race-composition callback guard publishes this bounded
//notice. Consume after WorkCycle has returned normally; no Lua exception,
//stack mutation or call-frame recovery is involved. Copies a NUL-terminated
//message and clears it once. Invalid/empty destination leaves it pending.
bool ConsumeNativeRaceEntryFailure(char* destination, std::size_t capacity) noexcept;
}
