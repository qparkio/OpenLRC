#pragma once

#include "GameProcessCarModelResources.h"
#include "GameProcessCarPhysicalResources.h"

namespace lrc::game {
class GameProcessCarModelVisual;
class GameProcessModelSceneRenderer;
class GameProcessTextureResources;
class GameProcessPaintResources;
class GameProcessTunerResources;

// Composes the original definition reader and0055BA28 with the sole live
// graph, texture, paint and tuner owners. It owns no second graphics runtime.
class GameProcessCarModelBackend final : public GameCarModelVisualBackend {
public:
    GameProcessCarModelBackend(GameProcessCarModelResources&,GameProcessCarModelVisual&,
        GameProcessModelSceneRenderer&,resources::GameResources&,
        GameProcessTextureResources&,GameProcessPaintResources&,GameProcessTunerResources&,
        resources::ManagedTextureManager&) noexcept;
    void Activate(); //after real driver/cache and native scene submission
    GameCarPhysicalVisualBindings PhysicalVisualBindings();
    NativeGarageVisualResource* BuildVisual(const CarModelPreparedData&) override;
    void InitializeVisual(NativeGarageVisualResource&,const CarModelPreparedData&,
        resources::GameResources&,const std::int32_t*,std::int32_t) override;
private:
    void RequireGraphics() const;
    static NativeGarageVisualResource& RequireOwnedVisual(void*,resources::ResourceHandle,std::uint32_t);
    GameProcessCarModelResources& models_;
    GameProcessCarModelVisual& graph_;
    GameProcessModelSceneRenderer& renderer_;
    resources::GameResources& resources_;
    GameProcessTextureResources& textures_;
    GameProcessPaintResources& paints_;
    GameProcessTunerResources& tuners_;
    resources::ManagedTextureManager& managed_;
    bool active_=false;
};
}
