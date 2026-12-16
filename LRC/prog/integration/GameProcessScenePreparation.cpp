#include "GameProcessScenePreparation.h"
#include "game/GamePlayerCar.h"
#include "LrcLog.h"
#include <new>
#include <stdexcept>

namespace lrc::game {
struct GameProcessScenePreparation::State final : physics::PhysicalMaterialServices {
    GameProcessFoundation& foundation;
    NativeVehicleObjectSoundDefinitions soundDefinitions{};
    GameVehicleObjectSounds sounds;
    physics::PhysicalMaterials materials;
    GamePhysicalMaterialViews materialViews;
    NativeVehicleGroundRegistry groundRegistry{};
    GameGroundRegistryServices groundServices;
    bool active = false, initialized = false;
    State(GameProcessFoundation& memory, GameAudioState& audio, const GameAudioImports& imports)
        : foundation(memory), sounds({audio.system, soundDefinitions}, imports),
          materials(*this), materialViews(materials),
          groundServices(groundRegistry, memory.Bridge(), materialViews) {}
    void ResetCollisionSounds() override { sounds.ClearDefinitions(); } //006924b8
};
GameProcessScenePreparation::GameProcessScenePreparation(GameProcessFoundation& foundation,
    GameAudioState& audio, const GameAudioImports& imports)
    : state_(std::make_unique<State>(foundation, audio, imports)) {}
GameProcessScenePreparation::~GameProcessScenePreparation() = default;
void GameProcessScenePreparation::Activate() {
    auto& state = *state_;
    if (state.active) return;
    //00692380 calls the real score-allocator getter007a7e44 before publishing
    //the sound-definition Tab's captured allocator009a1364.
    state.soundDefinitions.initialize(state.foundation.Bridge().RequiredScoreAllocator());
    state.sounds.Activate();
    state.active = true;
}
void GameProcessScenePreparation::InitializeGround() {
    auto& state = *state_;
    if (!state.active) throw std::logic_error("Scene material/sound owners must be active before loading");
    if (state.groundServices.Initialized()) return;
    //006d4e90 is called from 004360bc, the process static initializer; it does
    //not belong to the adrenalin_mod_once module that loads the materials.
    state.groundServices.Initialize(); //one canonical native registry
    LrcLog("[GROUND] Native registry initialized: meshes=%d resources=%d revision=%d\n",
        state.groundRegistry.meshes.count, state.groundRegistry.resourceIds.count,
        state.groundRegistry.revision);
}
void GameProcessScenePreparation::Initialize() {
    auto& state = *state_;
    if (!state.active) throw std::logic_error("Scene material/sound owners must be active before loading");
    if (state.initialized) return;
    state.materialViews.Invalidate();
    foundation::DataBlock configuration;
    const bool loaded = LoadGameDataBlockFile(configuration, "resources/physmat.blk");
    state.materials.Initialize(loaded ? &configuration : nullptr); //006b8c68
    state.sounds.LoadDefinitions("resources/ph_sounds.blk"); //00691a08
    InitializeGround();
    state.initialized = true;
    LrcLog("[SCENE_DATA] Native material tables loaded: file=%u materials=%u classes=%u interactions=%u effects=%u soundDefinitions=%d\n",
        loaded ? 1u : 0u, static_cast<unsigned>(state.materials.Materials().size()),
        static_cast<unsigned>(state.materials.Classes().size()),
        static_cast<unsigned>(state.materials.Interactions().size()),
        static_cast<unsigned>(state.materials.Effects().size()), state.soundDefinitions.count);
}
void GameProcessScenePreparation::Shutdown() {
    auto& state = *state_;
    if (!state.active) return;
    if (state.groundServices.Initialized()) {
        LrcLog("[GROUND] Native registry shutdown: meshes=%d resources=%d revision=%d\n",
            state.groundRegistry.meshes.count, state.groundRegistry.resourceIds.count,
            state.groundRegistry.revision);
        //006d4ce8 destroys actual meshes/dumps before material views or their
        //foundation allocators can be invalidated. World/Factory only borrow.
        state.groundServices.Destroy();
        LrcLog("[GROUND] Native registry destroyed: meshes=%d resources=%d revision=%d\n",
            state.groundRegistry.meshes.count, state.groundRegistry.resourceIds.count,
            state.groundRegistry.revision);
    }
    state.materialViews.Invalidate();
    state.sounds.ClearDefinitions();
    //006b7910 clears all material/effect arrays without installing a default.
    //Keep the canonical owner's address stable for its already borrowed views.
    state.materials.~PhysicalMaterials();
    ::new (&state.materials) physics::PhysicalMaterials(state);
    state.initialized = false;
}
bool GameProcessScenePreparation::Initialized() const noexcept { return state_->initialized; }
physics::PhysicalMaterials& GameProcessScenePreparation::Materials() noexcept { return state_->materials; }
physics::PhysicalMaterialServices& GameProcessScenePreparation::MaterialServices() noexcept { return *state_; }
GamePhysicalMaterialViews& GameProcessScenePreparation::MaterialViews() noexcept { return state_->materialViews; }
GameVehicleObjectSounds& GameProcessScenePreparation::ObjectSounds() noexcept { return state_->sounds; }
NativeVehicleGroundRegistry& GameProcessScenePreparation::GroundRegistry() noexcept { return state_->groundRegistry; }
GameGroundRegistryServices& GameProcessScenePreparation::GroundServices() noexcept { return state_->groundServices; }
}
