#include "GameProcessVehicleDamageMaterials.h"
#include "GameProcessFoundation.h"
#include "GameProcessScenePreparation.h"
#include "game/ScoreReplayServices.h"
#include <stdexcept>

namespace lrc::game {
struct GameProcessVehicleDamageMaterials::Storage {
    GameProcessFoundation& foundation;
    GameProcessScenePreparation& preparation;
    ScoreReplayServices& replay;
    NativePhysicalCollisionRegistry* collisionRegistry = nullptr; //0093015c,BSS0
    float collisionCoefficient = 5.0f; //0092a7a8,PE40a00000
    float impulseCoefficient = 0.5f; //0092a7ac,PE3f000000
    std::uint8_t debug = 0; //009319fc,BSS0
    NativeVehicleDamageDebugSink*& debugSink; //borrowed00979960,0067cf4c
    char debugBuffer[4096]{}; //00978860..0097985f,canonical format scratch
    car::VehicleScoreDamageServices services;
    bool active = false;

    Storage(GameProcessFoundation& memory, GameProcessScenePreparation& scene,
        ScoreReplayServices& telemetry, NativeVehicleDamageDebugSink*& output)
        : foundation(memory), preparation(scene), replay(telemetry), debugSink(output),
          services({collisionRegistry, collisionCoefficient, impulseCoefficient,
                    debug, memory.AnimationRandom(), debugSink, debugBuffer},
                   scene.Materials(), telemetry) {}
};

GameProcessVehicleDamageMaterials::GameProcessVehicleDamageMaterials(
    GameProcessFoundation& foundation, GameProcessScenePreparation& preparation,
    ScoreReplayServices& replay, NativeVehicleDamageDebugSink*& debugSink)
    : storage_(std::make_unique<Storage>(foundation, preparation, replay, debugSink)) {}
GameProcessVehicleDamageMaterials::~GameProcessVehicleDamageMaterials() { Shutdown(); }

void GameProcessVehicleDamageMaterials::Activate() {
    auto& state = *storage_;
    if (state.active) return;
    //Do not bind an alternate replay/foundation while native damage code
    //dispatches through their Required endpoints. No data/scene is fabricated.
    if (&GameFoundationBridge::Required() != &state.foundation.Bridge())
        throw std::logic_error("Vehicle damage requires its canonical Foundation owner");
    if (ScoreReplayServices::Bound() != &state.replay)
        throw std::logic_error("Vehicle damage requires its canonical Replay owner");
    state.services.Activate(); //also binds original damage LCG to shared0092d8f4
    state.active = true;
}
void GameProcessVehicleDamageMaterials::Shutdown() noexcept {
    auto& state = *storage_;
    if (!state.active) return;
    state.services.Deactivate();
    state.active = false;
    //Registry/sink are borrowed. Do not destroy them or reset persistent
    //native coefficients mutated by ConfigureFactoryVehicleDamage0055f90c.
}
bool GameProcessVehicleDamageMaterials::Active() const noexcept { return storage_->active; }
car::VehicleScoreDamageServices& GameProcessVehicleDamageMaterials::Services() noexcept {
    return storage_->services;
}
car::VehicleScoreDamageState GameProcessVehicleDamageMaterials::State() noexcept {
    return storage_->services.state;
}
NativePhysicalCollisionRegistry*& GameProcessVehicleDamageMaterials::CollisionRegistry() noexcept {
    return storage_->collisionRegistry;
}
}
