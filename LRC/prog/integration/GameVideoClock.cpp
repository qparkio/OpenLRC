#include "GameVideoClock.h"
#include "include/renderer_bootstrap.h"
#include <intrin.h>
#include <stdexcept>

namespace lrc::game {
namespace {
GameVideoClockServices* videoClock;
}
GameVideoClockServices::GameVideoClockServices(GameVideoClockState value):state(value) {}
GameVideoClockServices::~GameVideoClockServices() { Deactivate(); }
void GameVideoClockServices::Activate() {
    if (videoClock && videoClock != this)
        throw std::logic_error("The native video clock is already active");
    videoClock=this;
}
void GameVideoClockServices::Deactivate() noexcept {
    if (videoClock==this) videoClock=nullptr;
}
GameVideoClockServices& GameVideoClockServices::Required() {
    if (!videoClock) throw std::logic_error("The native video clock must be composed");
    return *videoClock;
}
std::uint64_t GameVideoReferenceTicks() {
    return __rdtsc();
}

void CalibrateGameVideoClock() {
    auto& state = GameVideoClockServices::Required().state;
    dagor_native::dx9::Win32RendererCalibrationPlatform platform;
    dagor_native::dx9::RendererCalibration clock{
        state.initialized, state.ticksPerMicrosecond, state.randomSeed, platform};
    dagor_native::dx9::CalibrateRendererClock(clock);
}

std::int32_t __stdcall GameVideoElapsedMicroseconds(std::uint64_t reference) {
    // Subtract modulo 2^64, divide as signed ticks, then retain the low 32 bits.
    const auto delta = static_cast<std::int64_t>(GameVideoReferenceTicks() - reference);
    const int rate = GameVideoClockServices::Required().state.ticksPerMicrosecond;
    return static_cast<std::int32_t>(delta / (rate > 0 ? rate : 1));
}
} // namespace lrc::game
