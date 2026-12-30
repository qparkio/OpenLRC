#pragma once

#include "GameVehiclePhysicalStorage.h"
#include "GameVehicleAttachedEffects.h"
#include "car/VehicleDriver.h"

struct NativeVehicleParameterOwner;
struct NativeGarageVisualResource;
struct NativeActorReferenceObject;
struct NativeVehicleScenePresentation;
struct NativePhysicalCarPropertyStorage;

struct NativeVehicleParameterBinding {
    std::int32_t handle;
    float scale;
    NativeVehicleParameterOwner* owner;
};
struct NativePhysicalWindowStorage {
    std::int32_t visualNames[3]; //unbroken,broken,third state;005655b0/004c9abc
    std::int32_t state;
    NativeScoreVector position, normal;
};
struct NativePhysicalCarPropertyStorage {
    NativeScoreVehicle* vehicle; //004c98e8 only stores this first word
    NativePhysicalWindowStorage windows[4]; //+04/front,+2c/left,+54/right,+7c/rear
};
struct NativePhysicalCarResetStorage {
    std::uint8_t unknown00[0xc0];
    NativeScoreVector minimum; //vehicle+8cc, later cleared with the whole block
    NativeScoreVector maximum; //vehicle+8d8
    std::uint8_t unknownd8[0x1c];
};
struct NativePhysicalCarAuxiliary {
    NativeScoreVehicle* vehicle; //004c5158,allocation0x1c
    float countdown;
    float stationaryTime;
    std::uint8_t pending;
    std::uint8_t unknown0d[3];
    NativeScoreVector lastPosition;
};
struct NativePhysicalSteeringConfiguration {
    float lowVelocity, highVelocity; //vehicle+79c/7a0
    float lowWheelAngleSpeed, highWheelAngleSpeed;
    float lowReturnSpeed, highReturnSpeed, returnForce, returnAngleCosine;
    NativeScoreVector* speedSamples; //+7bc
    std::int32_t speedSampleCount, speedCursor;
    NativeScoreVector speedState;
    float* firstKeySamples; //+7d4
    std::int32_t firstKeySampleCount, firstKeyCursor;
    float firstKeyState;
    float* secondKeySamples; //+7e4
    std::int32_t secondKeySampleCount, secondKeyCursor;
    float secondKeyState, longPressWeight, maximumReturnSpeedDelta, field7fc;
};

// Full native BaseCar004a2558 allocation prefix. Factory Car extends this
// 0xa20-byte owner to0xa5c; unknown regions retain their native write behavior.
struct NativePhysicalCarStorage {
    NativePhysicalVehicleStorage base;
    NativeScoreVehicleController controller; //+5b0
    NativeScoreVehicleController secondaryController; //+5b4
    std::uint32_t field5b8;
    std::int32_t deviceNames[12]; //+5bc, native GlobalNameMap handles
    std::uint32_t fields5ec[9];
    float energy; //+610
    ScoreNativeTable<NativeVehicleDamageParameter> parameters; //+614
    ScoreNativeTable<NativeScoreVector> sourceValues; //+624
    ScoreNativeTable<NativeScoreString> overrideNames; //+634
    ScoreNativeTable<NativeVehicleDamageOverride> overrideValues; //+644
    NativeGarageVisualResource* additionalResource; //+654
    NativeActorReferenceObject* resource; //+658
    NativeVehicleDamageParameterSource* parameterSource; //+65c
    NativeVehicleScenePresentation* scene; //+660
    std::uint8_t field664;
    std::uint8_t unknown665[3];
    NativeVehicleParameterBinding bindings[23]; //+668, end+77c
    NativeScoreVehicleEventSink* eventSink;
    std::uint8_t soundEnabled;
    std::uint8_t unknown781[3];
    NativePhysicalCarPropertyStorage* property;
    std::uint32_t unknown788;
    NativeScoreModifierOwner* gameOwner;
    NativeVehicleImpactEffects* effects;
    ScoreContactEvents* contacts;
    VehicleScoreDamage* damage;
    NativePhysicalSteeringConfiguration steering; //+79c..7ff
    std::uint32_t resetting;
    float resetTimer;
    float resetTimerLimit;
    NativePhysicalCarResetStorage resetBlock; //+80c
    float* scratchValues; //+900, thirty float32 words
    std::int32_t scratchCapacity;
    std::uint32_t scratchFields[2];
    std::uint8_t driftEnabled;
    std::uint8_t unknown911[3];
    struct DriftParameters {
        float sideSpeed, steeringLimit, yawLimit;
        float friction, correction, gasLimit, impactLimit;
    } drift;
    std::uint8_t drifting;
    std::uint8_t unknown931[3];
    std::uint32_t fields934[2];
    float offRoadTime; //+93c
    std::uint8_t touchingResetSurface, controlsDisabled;
    std::uint8_t unknown942[2];
    NativeScoreString cameraConfig; //+944
    std::uint32_t driverFields954[6];
    std::int32_t gestureAnimation, crashAnimation, accelerateAnimation;
    std::uint8_t driverFlags[3];
    std::uint8_t unknown97b;
    std::int32_t wheelAngleParameter;
    NativeScoreVector driverVelocity;
    NativeDriverControlState* driverControlState;
    float driverControlValue;
    int gestureStage;
    float gestureElapsed, gestureDelay;
    std::uint32_t field9a0;
    std::uint8_t unknown9a4[0x14];
    NativePhysicalCarAuxiliary* field9b8;
    std::int32_t resetRoad;
    float resetRoadParameter;
    NativeScoreVector minimum9c4;
    float invertedTime;
    NativeDriverTransformOwner* driverTransform;
    NativeGamePlayerActor* driver;
    NativeScoreTransform transform9dc;
    NativeScoreVehicle* resetAttacker;
    float groundCheckTime, groundCheckInterval; //+a10,+a14
    NativeVehicleScenePresentation* alternateScene;
    std::uint8_t fielda1c, fielda1d;
    std::uint8_t unknowna1e[2];
};

namespace lrc::game {

// Actual class tables, supplied by the physical class source while member
// construction retains each original dispatch assignment stage.
struct NativePhysicalCarDispatch {
    const NativeScoreVehicleMethods& physicalBase; //009c7d60
    const NativeScoreVehicleMethods& vehicleBase; //009c9460
    const NativeScoreVehicleMethods& car; //009c9520
    const NativeScoreVehicleControllerMethods& controllerBase; //009c9388
    const NativeScoreVehicleControllerMethods& secondaryBase; //009bf800
    const NativeScoreVehicleControllerMethods& controller; //009c9600
    const NativeScoreVehicleControllerMethods& secondary; //009c96e0
    const NativeVehicleImpactEffectsMethods& effects; //009c6b88
};
NativePhysicalCarStorage* ConstructPhysicalCarStorage(NativePhysicalCarStorage*,
    std::uint8_t constructionMode, const NativePhysicalCarDispatch&,
    physics::PhysicalMaterials&); //004a2558
void LoadPhysicalCarDriftConfiguration(NativePhysicalCarStorage*); //00493e54

}

static_assert(sizeof(NativeVehicleParameterBinding) == 0x0c);
static_assert(sizeof(NativePhysicalCarPropertyStorage) == 0xa4);
static_assert(sizeof(NativePhysicalWindowStorage) == 0x28);
static_assert(offsetof(NativePhysicalWindowStorage, position) == 0x10);
static_assert(offsetof(NativePhysicalWindowStorage, normal) == 0x1c);
static_assert(offsetof(NativePhysicalCarPropertyStorage, windows) == 0x04);
static_assert(sizeof(NativePhysicalCarResetStorage) == 0xf4);
static_assert(sizeof(NativePhysicalCarAuxiliary) == 0x1c);
static_assert(offsetof(NativePhysicalCarAuxiliary, lastPosition) == 0x10);
static_assert(sizeof(NativePhysicalSteeringConfiguration) == 0x64);
static_assert(sizeof(NativePhysicalCarStorage) == 0xa20);
static_assert(offsetof(NativePhysicalCarStorage, controller) == 0x5b0);
static_assert(offsetof(NativePhysicalCarStorage, deviceNames) == 0x5bc);
static_assert(offsetof(NativePhysicalCarStorage, parameters) == 0x614);
static_assert(offsetof(NativePhysicalCarStorage, bindings) == 0x668);
static_assert(offsetof(NativePhysicalCarStorage, eventSink) == 0x77c);
static_assert(offsetof(NativePhysicalCarStorage, effects) == 0x790);
static_assert(offsetof(NativePhysicalCarStorage, steering) == 0x79c);
static_assert(offsetof(NativePhysicalSteeringConfiguration, speedSamples) == 0x20);
static_assert(offsetof(NativePhysicalSteeringConfiguration, firstKeySamples) == 0x38);
static_assert(offsetof(NativePhysicalSteeringConfiguration, secondKeySamples) == 0x48);
static_assert(offsetof(NativePhysicalCarStorage, resetBlock) == 0x80c);
static_assert(offsetof(NativePhysicalCarStorage, scratchValues) == 0x900);
static_assert(offsetof(NativePhysicalCarStorage, driftEnabled) == 0x910);
static_assert(offsetof(NativePhysicalCarStorage, cameraConfig) == 0x944);
static_assert(offsetof(NativePhysicalCarStorage, minimum9c4) == 0x9c4);
static_assert(offsetof(NativePhysicalCarStorage, driverTransform) == 0x9d4);
static_assert(offsetof(NativePhysicalCarStorage, transform9dc) == 0x9dc);
static_assert(offsetof(NativePhysicalCarStorage, alternateScene) == 0xa18);

static_assert(offsetof(NativePhysicalCarStorage, energy) == 0x610);
static_assert(offsetof(NativePhysicalCarStorage, drifting) == 0x930);
static_assert(offsetof(NativePhysicalCarStorage, offRoadTime) == 0x93c);
static_assert(offsetof(NativePhysicalCarStorage, gestureStage) == 0x994);
static_assert(offsetof(NativePhysicalCarStorage, invertedTime) == 0x9d0);
