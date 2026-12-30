#pragma once

#include "GamePlayerCar.h"
#include "GameVehicleGroundTrace.h"
#include "GameVehicleResourceTypes.h"
#include "GameVehicleFactoryParameters.h"
#include "ScoreGameplayNative.h"
#include "recovery/foundation_ini.h"
#include "integration/GameLazyIniConfiguration.h"
#include <cstddef>
#include <cstdint>

namespace lrc::resources { class GameResources; }

struct NativeVehiclePlacement {
    NativeScoreTransform transform; // +00, ctor clears twelve stored words
    NativeScoreVector position; // +30
    NativeScoreVector direction; // +3c
    std::uint8_t enabled; // +48
    std::uint8_t unknown49[3];
};
struct NativeVehiclePlacementRegistry {
    ScoreNativeTable<NativeVehiclePlacement> placements; // 00932034
    NativeScoreVector position; // +10
    NativeScoreVector direction; // +1c
    float angle; // +28
    float rowSpacing; // +2c
    float columnSpacing; // +30
};

namespace lrc::game {

struct NativeVehicleFactoryState {
    std::uint32_t& placementInitialized; // 0093202c, bit1 guards CRT owner
    NativeVehiclePlacementRegistry& placementRegistry; // 00932034
    std::uint8_t& constructing; // 00932a5c
    std::uint8_t& toggleSoundOnCreate; // 0092a778
    float& timestep; // 0092a764, set-transform history spacing
    NativeVehicleGroundMeshes& groundMeshes; // 009309e0, actual006d41d0 owner
    std::int32_t& groundRevision; //00930a00, original ground registry+20
    const char*& physicsConfigFile; // 00930c54, actual lazy PhysicsIni filename
    std::uint8_t& physicsConfigLoaded; // 00930c58, retained by006df378
    const char*& propertyName; // 0092adf8, native mutable literal pointer
    float& windowBreakDamage; // 0092a7b0
    float& windowNoneDamage; // 0092a7b4
    NativeVehicleWheelDefaults& wheelDefaults; //009317f4..00931814
    std::uint8_t& useWheelLimit; //0092a798
    float& physicsVisibilityCoefficient; //0092a744
    NativePhysicalClasses& physicalClasses; //009312c0..cc
    std::uint32_t& indicatorRandom; //0092d8f4,the original shared inline LCG state
};

// These functions own the recovered physical object graph. Definitions are
// kept in separate source slices; none is a supplied success callback.
NativeScoreVehicle* ConstructPhysicalVehicle(NativeScoreVehicle*,
    NativeVehicleFactoryResource*, std::uint8_t, std::uint8_t); // 0055f14c
//Shared original0055f14c..0055f6d3 construction stage. The acquired resource
//lease remains with the caller until the complete storage is adopted. Failure
//unwinds mesh/BaseCar members; the caller still owns the resource/raw block.
NativePhysicalFactoryCar* ConstructPhysicalFactoryCarStoragePrefix(NativePhysicalFactoryCar*,
    NativeVehicleFactoryResource*, std::uint8_t, std::uint8_t);
//Semantic host lifetime for the freshly cloned outer visual resources. The
//literal native prefix leaves these at refs0; later setup/SceneInstances adopt
//them. This lease is acquired AFTER that prefix, never stored in native0xa5c,
//and released after native member unwind/cleanup by finite storage preparation.
//Borrowed source visuals are excluded. Prefix failure deletes unretained clones
//through their real deleting method rather than invoking Release(refs0).
class FactoryCarConstructionCloneLease final {
public:
    ~FactoryCarConstructionCloneLease();
    FactoryCarConstructionCloneLease() = default;
    FactoryCarConstructionCloneLease(const FactoryCarConstructionCloneLease&) = delete;
    FactoryCarConstructionCloneLease& operator=(const FactoryCarConstructionCloneLease&) = delete;
    void Capture(const NativePhysicalFactoryCar&);
    void Clear();
private:
    NativeActorReferenceObject* body_ = nullptr;
    NativeActorReferenceObject* secondary_ = nullptr;
    bool bodyRetained_ = false;
    bool secondaryRetained_ = false;
};
//Native state1 -> state0 cleanup, without the derived resource/raw deleter.
void UnwindPhysicalFactoryCarConstruction(NativePhysicalFactoryCar*);
//Shared0055fb58..0055fbd4: configuration, real segments/bodies/four-wheel data.
//No helpers, visual setup, effects initialization, scene publication or ticks.
void PreparePhysicalFactoryBodyWheelStorage(NativePhysicalFactoryCar*);
void PreparePhysicalFactoryCar(NativePhysicalFactoryCar*); // 0055fb58
void SetPhysicalVehicleParameterMode(NativeScoreVehicle*, std::uint8_t); // 004a23dc
void DestroyPhysicalCarProperty(NativePhysicalCarPropertyStorage*, std::uint32_t); //0048dff0
void BindFactoryDamageVisual(VehicleScoreDamage*, NativeGarageVisualResource*); //0055ee50
VehicleScoreDamage* ConstructFactoryVehicleDamage(VehicleScoreDamage*,
    NativeScoreProfileBlock*, NativeGarageVisualResource*); //0055f78c
void ConfigureFactoryVehicleDamage(VehicleScoreDamage*, const foundation::DataBlock&); //0055f90c
void SetPhysicalVehicleTransformAndVelocity(NativeScoreVehicle*,
    const NativeScoreTransform*, const NativeScoreVector*); // 004864e8
std::uint8_t TracePhysicalGround(const NativeScoreVector*, const NativeScoreVector*,
    float*, std::int32_t*); // 00467c48 -> 006d41d0

class GameVehicleFactory {
public:
    GameVehicleFactory(NativeVehicleFactoryState, GameFoundationBridge&,
        resources::GameResources&, GamePlayerCarServices&) noexcept;
    ~GameVehicleFactory();
    void Activate();
    void Deactivate() noexcept;
    static GameVehicleFactory& Required();
    NativeVehiclePlacementRegistry& PlacementRegistry(); // 00503fcc/00503ffc
    void WritePlacementTransform(std::int32_t, NativeScoreTransform*); // 005043e4
    NativeScoreVehicle* InstantiateModel(NativeScoreEquipment&, std::int32_t, bool); // 004fb24c
    NativeScoreVehicle* Create(const char*, std::int32_t placement, std::uint8_t cabrio,
        std::uint8_t constructionMode, std::uint8_t enabled); // 0049d19c
    NativeScoreVehicle* CreateAt(const char*, const NativeScoreTransform*,
        std::uint8_t constructionMode, std::uint8_t enabled); // 0055ef40
    NativeScoreVehicle* Allocate(const char*, std::uint8_t constructionMode,
        std::uint8_t enabled); // 0055f074
    std::uint8_t EnsurePhysicsConfiguration(); // 006df378, includes after successful load
    foundation::IniReader& PhysicsConfiguration(); // actual reader at native owner+08
    //Borrow the same lazy owner cells without loading its INI during menu boot.
    GameLazyIniConfiguration PhysicsConfigurationView() noexcept;
    resources::GameResources& Resources() noexcept { return resources_; } //canonical006c05e0 registry
    NativeVehicleFactoryState state;
private:
    GameFoundationBridge& foundation_;
    resources::GameResources& resources_;
    GamePlayerCarServices& garage_;
    foundation::IniReader physicsConfiguration_;
};

}

static_assert(sizeof(NativeVehiclePlacement) == 0x4c);
static_assert(offsetof(NativeVehiclePlacement, position) == 0x30);
static_assert(offsetof(NativeVehiclePlacement, enabled) == 0x48);
static_assert(sizeof(NativeVehiclePlacementRegistry) == 0x34);
