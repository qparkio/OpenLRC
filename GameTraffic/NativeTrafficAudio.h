#pragma once
#include "ITrafficEngineHost.h"

// Horn playback is owned by the game through TrafficHornHostApi.h.
namespace NativeTrafficAudio {
    bool Initialize();
    bool StartHorn(ITrafficCar* car);
    void StopHorn(ITrafficCar* car);
}
