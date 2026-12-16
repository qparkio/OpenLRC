#pragma once
#include "recovery/streaming_resources.h"
#include "recovery/managed_textures.h"
#include <memory>

namespace lrc::resources {struct ResourceLoadingRuntime;}
namespace lrc::game {
class GameProcessFoundation;
class GameProcessVideo;
class GameProcessTextureResources;
class GameProcessAsyncFiles;

//Actual DTBP alias factory006A5AF8/006A6130 and async DTX0070F178. The
//process decoder and managed IDs are borrowed; embedded lightmaps are separate.
class GameProcessCityTextures final {
public:
    GameProcessCityTextures(GameProcessFoundation&,GameProcessVideo&,
        resources::ManagedTextureManager&,GameProcessTextureResources&,
        GameProcessAsyncFiles&,resources::ResourceLoadingRuntime&);
    ~GameProcessCityTextures();
    GameProcessCityTextures(const GameProcessCityTextures&)=delete;
    GameProcessCityTextures& operator=(const GameProcessCityTextures&)=delete;
    void LoadPack(const char* actualPath); //real index/async file; GPU is lazy
    bool Loaded()const noexcept;
    const std::vector<std::int32_t>& TextureIds()const;
    std::int32_t ResolvePackIndex(std::int32_t)const; //-1 preserved
    streaming::TexturePack& Factory();
    resources::ManagedTextureFactory& ManagedFactory()noexcept;
    void Shutdown(); //all materials/elements released; manager must outlive owner
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
