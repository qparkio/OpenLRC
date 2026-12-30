#pragma once
#include "game/GameEffectTargets.h"
#include "game/GameHdrWaterServices.h"
#include "game/GameScreenQuad.h"

namespace lrc::game::postfx {
namespace dx9 = dagor_native::dx9;
using Renderer = NativeGamePostFXRenderer;
using Color = NativePostFXColor;
using Point = NativePostFXPoint2;
enum Target { Scene, Previous, LowResA, LowResB, Mask };
enum Variable { Source, BlurTexture, TextureSize, Velocity, Level, Mode, ModColor };
inline auto& state() {
    return effect::host().state;
}
class ScopedTarget {
    dx9::SavedRenderTarget saved{};

  public:
    ScopedTarget() { effect::api().SaveRenderTarget(effect::driver(), &saved); }
    ~ScopedTarget() { effect::api().ApplySavedRenderTarget(effect::driver(), &saved); }
    ScopedTarget(const ScopedTarget&) = delete;
    ScopedTarget& operator=(const ScopedTarget&) = delete;
};
void configure(Renderer&, foundation::IniReader&);
void release(Renderer&);
void reloadHdr(Renderer&);
} // namespace lrc::game::postfx
