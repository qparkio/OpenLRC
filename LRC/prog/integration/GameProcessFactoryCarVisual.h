#pragma once
#include "game/GameVehicleFactoryVisual.h"
#include "game/GameVehicleResourceTypes.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameVehicleFactory;
class GameProcessVehicleLighting;
class GameProcessCarModelVisual;
class GameProcessFactoryCarPreparation;

//Scoped lifetime of the original0xd4 visual and its23 retained indicator
//bindings. The Car/model and canonical scene services outlive this lease.
//This stage does not install an active physical controller or tick the Car.
class FactoryCarVisualStorage final {
public:
    ~FactoryCarVisualStorage();
    FactoryCarVisualStorage(const FactoryCarVisualStorage&)=delete;
    FactoryCarVisualStorage& operator=(const FactoryCarVisualStorage&)=delete;
    bool Prepared() const noexcept;
    NativeFactoryVisualSetup* Setup() const noexcept;
    const NativePhysicalFactoryCar* CarStorage() const noexcept;
    //Before later visual replacement and before helper/Car/model teardown.
    //Restores prior native bindings, transferring the saved reference of
    //each old owner back to its original field. The setup is destroyed by
    //its genuine derived SceneInstance table, not by a host substitute.
    void Clear();
private:
    friend class GameProcessFactoryCarVisual;
    FactoryCarVisualStorage(GameProcessFoundation&,NativePhysicalFactoryCar&);
    void CaptureBindings();
    void Prepare();
    GameProcessFoundation& foundation_;
    NativePhysicalFactoryCar* car_;
    NativeFactoryVisualSetup* setup_=nullptr;
    NativeVehicleParameterBinding previousBindings_[23]{};
    bool bindingsCaptured_=false,prepared_=false;
};

//Original constructor tail: ConstructFactoryVisualSetup0041e178,
//ConfigurePhysicalIndicators005663b8 and VehicleProjectorRenderer00420b5c.
//Borrow the SAME Actor/visual/scene/identity/projector and shared LCG cells.
//The normal full constructor orders helper/body links before this step.
class GameProcessFactoryCarVisual final {
public:
    GameProcessFactoryCarVisual(GameProcessFoundation&,GameVehicleFactory&,
        GameProcessVehicleLighting&,GameProcessCarModelVisual&) noexcept;
    std::unique_ptr<FactoryCarVisualStorage> PrepareVisualSetup(NativePhysicalFactoryCar&);
    //Explicit narrow borrow of the preparation owner's mutable reservation.
    //Clear this lease before preparedCar.Clear().
    std::unique_ptr<FactoryCarVisualStorage> PrepareVisualSetup(GameProcessFactoryCarPreparation&);
private:
    GameProcessFoundation& foundation_;
    GameVehicleFactory& factory_;
    GameProcessVehicleLighting& lighting_;
    GameProcessCarModelVisual& models_;
};
}
