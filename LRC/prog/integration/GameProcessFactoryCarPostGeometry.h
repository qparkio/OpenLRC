#pragma once

#include "game/GameVehicleResourceTypes.h"
#include <memory>

struct NativeLadaGameMode;
namespace lrc::game {
class GameProcessFoundation;
class GameVehicleFactory;
class GameProcessWheelEffects;
class GameProcessVehicleDamageMaterials;
class GameProcessScenePreparation;
class GameVehicleEngineSounds;
class FactoryCarSegmentGeometryStorage;
class FactoryCarVisualStorage;
struct NativeAudioEventSystem;

//Scoped DATA/resources produced by original0056E688 only. This is not the
//later0056B564 particle/effect tail, an active physical Car, or a World.
//The same Geometry, Visual, body/wheel Car and all borrowed owners outlive it.
class FactoryCarPostGeometryStorage final {
public:
    ~FactoryCarPostGeometryStorage();
    FactoryCarPostGeometryStorage(const FactoryCarPostGeometryStorage&)=delete;
    FactoryCarPostGeometryStorage& operator=(const FactoryCarPostGeometryStorage&)=delete;
    bool PostGeometryPrepared() const noexcept;
    std::int32_t WheelCount() const noexcept;
    std::int32_t WheelEffectsCreated() const noexcept;
    std::int32_t SteeringHistoryCount() const noexcept;
    std::int32_t SoundMode() const noexcept;
    const NativePhysicalFactoryCar* CarStorage() const noexcept;
    //PostGeometry -> Geometry -> Visual -> BodyLinks -> Events -> Attached
    //-> Core -> Car. Releases its actual wheel-effect/sound/history owners,
    //restores original bytes and logical counts. Genuine Tab capacities stay
    //with the Car until its existing native destructor. No world tick/emit.
    void Clear();
private:
    friend class GameProcessFactoryCarPostGeometry;
    struct State;
    explicit FactoryCarPostGeometryStorage(std::unique_ptr<State>) noexcept;
    std::unique_ptr<State> state_;
};

//Reusable component, one scoped lease per actual prepared Car. The supplied
//mode/events are REFERENCES to MenuGame.Mode()/AudioState().events, not copies
//of00931EC0/00930B60. Shader/model owners are already held by the Visual lease;
//physical materials and cached object sounds belong to ScenePreparation.
//Root composes the existing GameVehicleEngineSounds with genuine FMOD event
//imports. Its presence is mandatory for mode1 plus live audio-system branch,
//even when FactoryCar.enabled+A58 is0. No second audio system is created.
class GameProcessFactoryCarPostGeometry final {
public:
    GameProcessFactoryCarPostGeometry(GameProcessFoundation&,GameVehicleFactory&,
        GameProcessWheelEffects&,GameProcessVehicleDamageMaterials&,
        GameProcessScenePreparation&,NativeLadaGameMode*& sharedMode,
        NativeAudioEventSystem*& sharedEvents,
        GameVehicleEngineSounds* borrowedEngineSounds=nullptr) noexcept;
    std::unique_ptr<FactoryCarPostGeometryStorage> PreparePostGeometry(
        FactoryCarSegmentGeometryStorage&,const FactoryCarVisualStorage&);
private:
    GameProcessFoundation& foundation_;
    GameVehicleFactory& factory_;
    GameProcessWheelEffects& wheels_;
    GameProcessVehicleDamageMaterials& damage_;
    GameProcessScenePreparation& scene_;
    NativeLadaGameMode*& mode_;
    NativeAudioEventSystem*& events_;
    GameVehicleEngineSounds* engineSounds_;
};
}
