#pragma once

#include "game/GameVehicleResourceTypes.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessVehicleDamageMaterials;
class GameProcessCarPhysicalResources;
class GameVehicleFactory;
class GamePlayerServices;
class GamePlayerCarServices;

//Finite original factory construction and0055fb58 body/wheel loading. The
//prepared0xa5c storage retains real Car/Shassi/model/component handles, body
//descriptors and four native wheel SceneInstances. It has no completed visual
//setup/helpers/effects/controller binding and MUST NOT be used as an active
//Car, registered with World, passed to full update/render, or ticked.
class GameProcessFactoryCarPreparation final {
public:
    GameProcessFactoryCarPreparation(GameProcessFoundation&, GameVehicleFactory&,
        GameProcessVehicleDamageMaterials&, GamePlayerServices&,
        GamePlayerCarServices&, GameProcessCarPhysicalResources&);
    ~GameProcessFactoryCarPreparation();
    GameProcessFactoryCarPreparation(const GameProcessFactoryCarPreparation&) = delete;
    GameProcessFactoryCarPreparation& operator=(const GameProcessFactoryCarPreparation&) = delete;

    //Requires the existing genuine CarModel/WheelModel GPU owner. CPU-only
    //graphs are rejected before resource acquisition or physical allocation.
    void PrepareBodyWheelStorage(const char* resourceName,
        std::uint8_t constructionMode = 0, std::uint8_t enabled = 0);
    bool BodyWheelPrepared() const noexcept;
    const NativePhysicalFactoryCar* BodyWheelStorage() const noexcept;
    //Before Car/Shassi/model, ActorEngine, Garage, damage/material and
    //Foundation shutdown. Actual0054b9bc member/resource/deleting lifetime,
    //then the explicitly separate host lease for newly cloned outer visuals.
    void Clear();

private:
    struct Storage;
    std::unique_ptr<Storage> storage_;
};
}
