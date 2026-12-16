#include "GameNativeNoise.h"
#include <stdexcept>

namespace lrc::game {
namespace {
GameNativeNoiseServices* activeNoise;
const std::uint32_t* noisePermutationBase;
const std::array<float,2>* noiseGradientBase;
void __cdecl bindNoiseTables() {
    // Resolve the existing process owner at consumption time: the core module
    // initializes these tables after services have been composed. Reseeding
    // and process reconstruction therefore remain visible to the same sampler.
    auto& tables=GameNativeNoiseServices::Required().process.MathTables();
    noisePermutationBase=tables.Permutation().data();
    noiseGradientBase=tables.Gradients().data();
}
#include "GameNativeNoiseMath.inc"
}
GameNativeNoiseServices::~GameNativeNoiseServices(){Deactivate();}
void GameNativeNoiseServices::Activate() {
    if(activeNoise&&activeNoise!=this)throw std::logic_error("Native noise sampler already active");
    activeNoise=this;
}
void GameNativeNoiseServices::Deactivate() noexcept {
    if(activeNoise==this) {
        activeNoise=nullptr;noisePermutationBase=nullptr;noiseGradientBase=nullptr;
    }
}
GameNativeNoiseServices& GameNativeNoiseServices::Required() {
    if(!activeNoise)throw std::logic_error("Canonical process MathTables required for native noise");
    return *activeNoise;
}
__declspec(naked) float __stdcall NativeGameNoise1D(float) {
    __asm {
        PUSHFD
        PUSHAD
        CALL bindNoiseTables
        POPAD
        POPFD
        JMP noiseNative006795f8
    }
}
}
#include "GameNativeNoise.lifted_thunks.inc"
