#pragma once

#include "game/GamePhysicsConfiguration.h"
#include "game/GamePlayerCar.h"
#include "game/GameVehiclePhysicsControls.h"
#include "game/GameVehiclePhysicsWorld.h"
#include "game/ScoreVehicleResetServices.h"
#include <memory>

namespace lrc::game {
class GameProcessFoundation;
class GameProcessScenePreparation;
class GameVehicleFactory;

struct NativeScenePhysicsSettings {
    float (&explosionValues)[3]; //00931728/2c/30
    NativeScoreVector& explosionOffset; //00931734/38/3c
    float& explosionMassScale; //00931740
    float& delay; //0092a7a0
    std::uint8_t& enabled; //00931744
};

//These are required original dependencies of004aa5ac. They have no default
//successful implementation. A future scene owner must supply the actual
//physical object factory00931860 and the real console/control owners.
class GamePhysicsSceneContinuation {
public:
    virtual ~GamePhysicsSceneContinuation() = default;
    //Binding the factory/console/input owner is insufficient while the native
    //physical scene registration and HUD callbacks are still absent.
    virtual bool Ready() const noexcept = 0;
    virtual void RegisterPhysicalObjectFactory() = 0; //004adf34->00699ba0,00931860
    virtual void RegisterPhysicalConsoleProcessor() = 0; //0067df00,00931748
    virtual void AddPhysicalObjectClasses(foundation::IniReader&) = 0; //00699c58
    virtual void InitializePhysicalControls(std::uint8_t enabled) = 0; //004aa820
};

//Finite composition of existing prog World/Controls. It borrows the one
//Garage/Replay/Factory/Camera/Ground storage and owns only the still missing
//physical process cells. Activation/config loading do not construct a car,
//publish a rendered scene, or declare full physical dispatch ready.
class GameProcessPhysics final {
public:
    GameProcessPhysics(GameProcessFoundation&, GameVehicleFactory&,
        GameProcessScenePreparation&, NativeGarageState, NativeVehicleResetState,
        NativeScoreVector& cameraPosition);
    ~GameProcessPhysics();
    GameProcessPhysics(const GameProcessPhysics&) = delete;
    GameProcessPhysics& operator=(const GameProcessPhysics&) = delete;

    void Activate();
    void Shutdown(); //after native players/cars/models; before foundation memory shutdown
    static GameProcessPhysics& Required();
    GameVehiclePhysicsControls& Controls() noexcept;
    GameVehiclePhysicsWorld& World() noexcept;
    NativePhysicalSpatialState& SpatialState() noexcept;
    NativePhysicsConfigurationState ConfigurationState() noexcept;
    NativeScoreVector& Gravity() noexcept;
    std::int32_t& PhysicalMode() noexcept; //same0092a768 for future Dynamics
    NativeScenePhysicsSettings SceneSettings() noexcept;

    bool LoadConfiguration(const char* filename); //local original0048dbbc, independent of lazycarcommon
    void LoadConfiguration(foundation::IniReader&);
    bool LoadDamageConfiguration(); //004aa662..004aa77e, actual cardamage.blk or native defaults
    void LoadDamageConfiguration(const foundation::DataBlock&); //same canonical reset/effect cells
    void BindSceneContinuation(GamePhysicsSceneContinuation&) noexcept;
    bool SceneInitializationAvailable() const noexcept;
    void InitializeScene(const foundation::IniSection&); //full004aa5ac, requires a ready real continuation
private:
    struct State;
    std::unique_ptr<State> state_;
};
}
