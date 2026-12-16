#pragma once

#include "GameActorEngine.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessCarModelVisual;
class GameProcessTextureResources;

// Canonical native DObject storage. This is not foundation::DObjectRegistry:
// models, native NameMaps and shader objects keep their actual x86 prefixes.
// The renderer arguments are borrowed from the existing process owners.
class GameProcessActorEngine final {
public:
    //Foundation.InitializeRuntimeTables() supplies canonical affine identity
    //009787c8 before this owner is constructed.
    GameProcessActorEngine(GameProcessFoundation&,
        resources::ManagedTextureManager&, dagor_native::shaders::RenderElementCache&,
        NativeScoreVector& cameraPosition,
        dagor_native::dx9::InitializingDriver*& driver,
        const dagor_native::dx9::MatrixTransform& world);
    ~GameProcessActorEngine();
    GameProcessActorEngine(const GameProcessActorEngine&) = delete;
    GameProcessActorEngine& operator=(const GameProcessActorEngine&) = delete;

    void Activate();
    void RegisterSceneResourceFactories(GameProcessCarModelVisual&,GameProcessTextureResources&);
    // Releases the native scene/graph cache references. Keeps the service and
    // DObject registry active: all model/tuner holders must be destroyed next,
    // BEFORE Foundation.RunProcessExits() releases the registry array00688268.
    // This owner and all borrowed renderer/allocator owners outlive those exits.
    void Shutdown();
    GameActorEngineServices& Services() noexcept;
    ScoreNativeTable<NativeActorReferenceObject*>& Objects();
    const std::uint32_t& ObjectClass() const noexcept;
    const std::uint32_t& SceneClass() const noexcept;
    const std::uint32_t& SceneResourceClass() const noexcept;
    std::int32_t LiveObjects() const;

private:
    struct State;
    std::unique_ptr<State> state_;
};
}
