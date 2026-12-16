#include "GameVideoClock.h"
#include <Windows.h>
#include <mmsystem.h>
#include <stdexcept>

namespace lrc::game {
namespace {
GameVideoClockServices* videoClock;
std::uint8_t* videoClockInitialized;
std::int32_t* videoClockTicks;
std::uint32_t* videoClockRandom;
#include "GameVideoClockKernels.inc"
}
GameVideoClockServices::GameVideoClockServices(GameVideoClockState value):state(value) {}
GameVideoClockServices::~GameVideoClockServices() { Deactivate(); }
void GameVideoClockServices::Activate() {
    if (videoClock && videoClock != this)
        throw std::logic_error("The native video clock is already active");
    videoClock=this;
    videoClockInitialized=&state.initialized;
    videoClockTicks=&state.ticksPerMicrosecond;
    videoClockRandom=&state.randomSeed;
}
void GameVideoClockServices::Deactivate() noexcept {
    if (videoClock==this) {
        videoClock=nullptr;
        videoClockInitialized=nullptr; videoClockTicks=nullptr; videoClockRandom=nullptr;
    }
}
GameVideoClockServices& GameVideoClockServices::Required() {
    if (!videoClock) throw std::logic_error("The native video clock must be composed");
    return *videoClock;
}
void CalibrateGameVideoClock() {
    GameVideoClockServices::Required();
    videoCalibrateKernel(); //same shared RNG cell, original RDTSC/QPC/300ms loop
}
__declspec(naked) std::uint64_t GameVideoReferenceTicks() {
    __asm {
        RDTSC
        RET
    }
}
std::int32_t __stdcall GameVideoElapsedMicroseconds(std::uint64_t reference) {
    const auto ticks=GameVideoReferenceTicks();
    //00702ce0 uses signed CRT64 division; the difference wraps before the
    //division, and only the low32 result is returned. There is no divisor guard.
    const auto delta=static_cast<std::int64_t>(ticks-reference);
    const auto divisor=static_cast<std::int64_t>(GameVideoClockServices::Required().state.ticksPerMicrosecond);
    auto numerator=static_cast<std::uint64_t>(delta);
    auto denominator=static_cast<std::uint64_t>(divisor);
    if(delta<0)numerator=0u-numerator;
    if(divisor<0)denominator=0u-denominator;
    auto quotient=numerator/denominator;
    if((delta<0)!=(divisor<0))quotient=0u-quotient;
    return static_cast<std::int32_t>(quotient);
}
} //namespace lrc::game
