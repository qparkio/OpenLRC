#pragma once
#include "GameProcessFoundation.h"

namespace lrc::game {
// The existing process MathTables own the gradients/permutation. This object
// binds their readonly storage for the original live-ST0 native sampler.
class GameNativeNoiseServices {
public:
    explicit GameNativeNoiseServices(GameProcessFoundation& process) noexcept:process(process) {}
    ~GameNativeNoiseServices();
    void Activate();
    void Deactivate() noexcept;
    static GameNativeNoiseServices& Required();
    GameProcessFoundation& process;
};
float __stdcall NativeGameNoise1D(float); //006795f8,RET04,exact x87 floor/NaN/liveST0
}
