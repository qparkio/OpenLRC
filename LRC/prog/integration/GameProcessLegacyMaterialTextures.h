#pragma once
#include "game/GameLegacyMaterialTextures.h"
#include <memory>

namespace lrc::resources { class ManagedTextureFactory; }
namespace lrc::game {
class GameProcessFoundation;
class GameProcessVideo;
class GameProcessMovies;
class GameProcessTextureResources;

//One relocated legacy name/cache/factory owner. It borrows the process's
//actual driver, image codecs, DTX decoder and managed texture registry.
class GameProcessLegacyMaterialTextures final {
public:
    GameProcessLegacyMaterialTextures(GameProcessFoundation&,GameProcessVideo&,
        GameProcessMovies&,GameProcessTextureResources&);
    ~GameProcessLegacyMaterialTextures();
    GameProcessLegacyMaterialTextures(const GameProcessLegacyMaterialTextures&)=delete;
    GameProcessLegacyMaterialTextures& operator=(const GameProcessLegacyMaterialTextures&)=delete;
    void Activate();
    void Shutdown(); //after source materials/wheel buffers; before the driver
    GameLegacyMaterialTextureServices& Services() noexcept;
    resources::ManagedTextureFactory& ManagedFileFactory() noexcept; //007030d4,00703110,007031ec
    std::size_t LiveAnimations() const noexcept;
    std::size_t LiveManagedTextures() const noexcept;
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
