#pragma once

#include "game/GameCubemap.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;

// Cold composition of the existing CubTex service. Camera, world/HDR/driver,
// PhysicsIni, roads, preferences, shaders and textures are borrowed canonical
// owners. Activation neither constructs CubTex nor initializes scene/GPU data.
class GameProcessCubemap final {
public:
    GameProcessCubemap(GameProcessFoundation&, GameLazyIniConfiguration,
        dagor_native::dx9::InitializingDriver*&, NativeGameCamera&,
        dagor_native::dx9::MatrixTransform&, float& visibilityCoefficient,
        NativeGameHdrTextureOwner*&, resources::ManagedTextureManager&,
        dagor_native::shaders::ShaderGlobalRuntime&,
        dagor_native::shaders::ShaderNameRegistry&, NativeScoreRoadRegistry&,
        gui::ScreenLog&);
    ~GameProcessCubemap();
    GameProcessCubemap(const GameProcessCubemap&) = delete;
    GameProcessCubemap& operator=(const GameProcessCubemap&) = delete;

    void Activate();
    void Shutdown(); //requires the cold singleton still to be unconstructed
    bool Active() const noexcept;
    GameCubemapServices& Services();
    NativeGameCubemapState State(); //the future World/PhysicalRuntime borrows these refs

private:
    struct Storage;
    std::unique_ptr<Storage> storage_;
};
}
