#pragma once
#include <cstdint>

namespace lrc::game {
struct GameVideoClockState {
    std::int32_t& ticksPerMicrosecond; //0092d3a4
    std::uint8_t& initialized; //009a225c
    std::uint32_t& randomSeed; //same animation/radio0092d8f4
};
class GameVideoClockServices {
public:
    explicit GameVideoClockServices(GameVideoClockState);
    ~GameVideoClockServices();
    void Activate();
    void Deactivate() noexcept;
    static GameVideoClockServices& Required();
    GameVideoClockState state;
};
void CalibrateGameVideoClock(); //00702b98, native300ms calibration loop
std::uint64_t GameVideoReferenceTicks(); //00702cc8, RDTSC
std::int32_t __stdcall GameVideoElapsedMicroseconds(std::uint64_t reference); //00702ce0,RET8
}
