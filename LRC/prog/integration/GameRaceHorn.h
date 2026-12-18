#pragma once
#include "game/GameVehicleObjectSounds.h"
#include "game/GameVehiclePhysicalStorage.h"

namespace lrc::game {
// The original snd event dispatch (0070310c) only popped its arguments.
// Sound playback and the traffic thread's handle validation remain separate.
inline void __fastcall startRaceHorn(NativePhysicalVehicleStorage* car) {
    auto* horn = car->sounds.horn;
    if (horn && !IsVehicleObjectSoundPlaying(horn))
        PlayVehicleObjectSound(horn, nullptr, 0);
}
inline void __fastcall stopRaceHorn(NativePhysicalVehicleStorage* car) {
    auto* horn = car->sounds.horn;
    if (horn && IsVehicleObjectSoundPlaying(horn)) StopVehicleObjectSound(horn);
}
} // namespace lrc::game
