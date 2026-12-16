#pragma once

#include "car/VehicleScoreDamage.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessScenePreparation;
class ScoreReplayServices;

// Process composition for the already recovered004c76f4 damage and the
// material lookup required by physicalCar0055f14c. Materials, Replay and the
// shared0092d8f4 RNG are borrowed from their one existing owners. This is not
// a physical-car/world constructor and does not initialize a rendered scene.
class GameProcessVehicleDamageMaterials final {
public:
    GameProcessVehicleDamageMaterials(GameProcessFoundation&,
        GameProcessScenePreparation&, ScoreReplayServices&,
        NativeVehicleDamageDebugSink*& sharedDebugSink); //one native00979960 cell
    ~GameProcessVehicleDamageMaterials();
    GameProcessVehicleDamageMaterials(const GameProcessVehicleDamageMaterials&) = delete;
    GameProcessVehicleDamageMaterials& operator=(const GameProcessVehicleDamageMaterials&) = delete;

    void Activate();
    void Shutdown() noexcept; //after physical/damage borrowers; before Materials/Replay/Foundation
    bool Active() const noexcept;
    car::VehicleScoreDamageServices& Services() noexcept;
    car::VehicleScoreDamageState State() noexcept;

    //Original0093015c is a nullable borrowed registry. A future genuine
    //collision owner must publish its registry through this same pointer cell;
    //this process never constructs an empty registry or destroys that owner.
    NativePhysicalCollisionRegistry*& CollisionRegistry() noexcept;
private:
    struct Storage;
    std::unique_ptr<Storage> storage_;
};
}
