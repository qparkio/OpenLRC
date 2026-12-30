#include "GameNativeNoise.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameNativeNoiseServices* activeNoise;
}
GameNativeNoiseServices::~GameNativeNoiseServices(){Deactivate();}
void GameNativeNoiseServices::Activate() {
    if(activeNoise&&activeNoise!=this)throw std::logic_error("Native noise sampler already active");
    activeNoise=this;
}
void GameNativeNoiseServices::Deactivate() noexcept {
    if(activeNoise==this) activeNoise=nullptr;
}
GameNativeNoiseServices& GameNativeNoiseServices::Required() {
    if(!activeNoise)throw std::logic_error("Canonical process MathTables required for native noise");
    return *activeNoise;
}
double NativeGameNoise1D(float x) {
    // Look up the current process tables on each sample so a reseed is visible.
    return GameNativeNoiseServices::Required().process.MathTables().Sample1D(x);
}
}
