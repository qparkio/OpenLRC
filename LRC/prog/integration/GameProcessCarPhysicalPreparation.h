#pragma once
#include "game/GameVehicleCarStorage.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameVehicleFactory;
class GameProcessVehicleDamageMaterials;
class GamePlayerServices;
class GamePlayerCarServices;

//Owns only the original0xa20 BaseCar004a2558 preparation/lifetime slice.
//There are no bodies, wheel models, factoryCar0055f14c tail, active-vehicle
//registration or simulation callbacks. This object must never be passed as
//a prepared NativePhysicalFactoryCar0xa5c or published as a drivable car.
class GameProcessCarPhysicalPreparation final {
public:
    GameProcessCarPhysicalPreparation(GameProcessFoundation&,GameVehicleFactory&,
        GameProcessVehicleDamageMaterials&,GamePlayerServices&,GamePlayerCarServices&);
    ~GameProcessCarPhysicalPreparation();
    GameProcessCarPhysicalPreparation(const GameProcessCarPhysicalPreparation&)=delete;
    GameProcessCarPhysicalPreparation& operator=(const GameProcessCarPhysicalPreparation&)=delete;
    void PrepareBase(std::uint8_t constructionMode); //actual004a2558,not0055f14c
    bool BasePrepared() const noexcept;
    const NativePhysicalCarStorage* BaseStorage() const noexcept;
    void Clear(); //004870a4 then actual0048e0e4 deleting destructor
private:
    struct Storage;
    std::unique_ptr<Storage> storage_;
};
}
