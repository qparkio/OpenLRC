#pragma once
#include "GameProcessFoundation.h"

namespace lrc::game {
class GameNativeNoiseServices {
public:
    explicit GameNativeNoiseServices(GameProcessFoundation& process) noexcept:process(process) {}
    ~GameNativeNoiseServices();
    void Activate();
    void Deactivate() noexcept;
    static GameNativeNoiseServices& Required();
    GameProcessFoundation& process;
};
double NativeGameNoise1D(float x);
}
