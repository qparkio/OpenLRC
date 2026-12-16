#pragma once

#include "game/GameVehicleFactory.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessScenePreparation;

// Composes the recovered physical factory. It owns the original process cells
// and borrows the one ground registry, garage, resources and shared LCG.
// Activation does not construct a vehicle or initialize a scene/physics world.
class GameProcessVehicleFactory final {
public:
    GameProcessVehicleFactory(GameProcessFoundation&, resources::GameResources&,
        GamePlayerCarServices&, GameProcessScenePreparation&);
    ~GameProcessVehicleFactory();
    GameProcessVehicleFactory(const GameProcessVehicleFactory&) = delete;
    GameProcessVehicleFactory& operator=(const GameProcessVehicleFactory&) = delete;

    void Activate(); //after GamePlayerServices and garage activation
    void Shutdown(); //while the captured score allocator remains alive
    GameVehicleFactory& Factory() noexcept;
    NativeVehiclePlacementRegistry& PlacementRegistry(); //native lazy00503fcc

private:
    struct State;
    std::unique_ptr<State> state_;
};
}
