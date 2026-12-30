#pragma once
#include "GameHdrWaterServices.h"
#include "GameEffectTargets.h"
#include "GameScreenQuad.h"

namespace lrc::game::hdr_pass {
using Owner = NativeGameHdrTextureOwner;
using Texture = effect::Texture;
namespace dx9 = dagor_native::dx9;
constexpr const char* hdrFile = "../..\\prog/engine/Shaders\\HdrRender.cpp";
enum Target {
    Scene,
    Opaque,
    Color256,
    Average256,
    Average64,
    Average16,
    Average4,
    History,
    Quarter = History + 16,
    Bloom1,
    Bloom2,
    BloomRgb
};
static_assert(BloomRgb + 1 == 27);
enum Shader { LogLuminance, Average, Bright, Blur, ToneMap, Compose };
inline int sample(int frame, int channel) {
    return History + frame * 4 + channel;
}
inline GameHdrWaterServices& services() {
    return GameHdrWaterServices::Required();
}
inline void destination(Texture* texture, bool depth, int textureLine, int backbufferLine) {
    if (texture)
        effect::setTarget(texture, depth, hdrFile, textureLine);
    else
        effect::check(effect::api().RestoreBackbuffer(effect::driver()) != 0, hdrFile, backbufferLine);
}
} // namespace lrc::game::hdr_pass
