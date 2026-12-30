#pragma once

#include "ScoreGameplayNative.h"

namespace lrc::physics { class PhysicalMaterials; }
struct NativeVehicleObjectSound;
struct NativeVehicleEngineSound;
struct NativeVehicleGroundCollectionClone;
struct NativeDriverTransformOwner;
namespace lrc::game { struct NativeGameSectorNode; }

struct NativePhysicalBodyConstraint {
    std::int32_t first, second;
    float length; //00560121, initialized after both body indices are known
};

struct NativePhysicalMaterialSelection;
struct NativePhysicalMaterialSelectionMethods {
    void (__thiscall* destroy)(NativePhysicalMaterialSelection*, std::uint32_t);
};
struct NativePhysicalMaterialSelection {
    const NativePhysicalMaterialSelectionMethods* methods;
};
struct NativePhysicalMaterialSelector {
    ScoreNativeTable<NativePhysicalMaterialSelection*> classes; // +00
    NativePhysicalMaterialSelection* defaultSelection; // +10, separately owned
    std::uint8_t enabled; // +14
    std::uint8_t unknown15[3];
};
struct NativePhysicalScratch {
    NativeScoreVector position;
    float* values; // +0c, five float words allocated by the score getter
    std::int32_t capacity; // +10
    std::int32_t cursor;
    float sum, sample;
};
struct NativePhysicalFixedPoint {
    int index;
    NativeScoreVector position;
};
static_assert(sizeof(NativePhysicalFixedPoint) == 0x10);
struct NativePhysicalRawTable {
    std::int32_t capacity;
    std::int32_t count;
    void* entries;
    NativeScoreAllocator* allocator;
};
struct NativePhysicalMaterialControl {
    NativePhysicalMaterialSelector selectors[3]; // +00/+18/+30
    float slipLevel;
    float rollLevel;
    std::int32_t materialClass;
    std::int32_t rollingWheel;
    float contactValue; //+58
    ScoreNativeTable<std::int32_t> storage; //+5c,0056e688 appends native wheel indices
};

// The 00476efc BasePhysObj constructor writes this exact prefix. Padding and
// the fields marked unknown remain uninitialized when the original does so.
struct NativePhysicalObjectStorage {
    const NativeScoreVehicleMethods* methods;
    std::uint8_t enabled04;
    std::uint8_t enabled05;
    std::uint8_t unknown06[2];
    float aerodynamicState08; //0056ef18 clears this word
    float aerodynamicState0c; //initial CY0 copy
    float aerodynamicState10; //initial CYa copy
    float groundEffectTimeRate; //+14, PhysicsIni
    std::uint8_t field18;
    std::uint8_t unknown19[3];
    NativeScoreTransform initialTransform; //+1c,005602c0 writes basePart axes/position
    ScoreNativeTable<NativeScoreVector> initialBodyPositions; // +4c
    std::uint8_t initiallyActive; // +5c, simple object placement
    std::uint8_t unknown5d[3];
    NativeScoreTransform currentTransform; //+60, facing and origin for traffic steering
    std::uint8_t field90;
    std::uint8_t unknown91[3];
    float impactThreshold;
    float impactPeak;
    float scrapeThreshold;
    float scrapePeak;
    NativeVehicleObjectSound* objectSounds[4]; //+a4/a8/ac/b0,006921b0 owners
    NativePhysicalScratch scratchB4;
    NativePhysicalScratch scratchD4;
    NativeScoreString name; // +f4, native ctor captures score allocator, then lazy string getter
    std::uint32_t lastCollisionPass;
    std::uint32_t collisionMask;
    std::uint32_t availableCollisionMasks;
    float remainingLife;
    float initialLife;
    std::uint8_t constructionMode; // +118
    std::uint8_t unknown119[3];
    NativeScoreModifierOwner* collisionOwner; // +11c
    float objectRadius;
    float visibleDistanceSquared;
    float reflectedVisibleDistanceSquared; //+128
    float activeDistanceSquared; //+12c
    float transparentDistanceSquared; //+130
    float reflectedTransparentDistanceSquared; //+134
    float traceClipRadius; //+138
    float reflectionVisibility; //+13c
    std::uint8_t unknown140[0x18];
    NativeScoreVector lightColor; // +158
    std::uint32_t reflectionRenderState;
    NativeScoreVector velocity; // +168
    NativeScoreVector angularVelocity; // +174
    NativeScoreVector position; // +180
    NativeScoreVector direction, localCenter, localDirection; //+18c, +198, +1a4
    float field1b0;
    float field1b4;
    float field1b8;
    ScoreNativeTable<lrc::game::NativeReplayBody> bodies; // +1bc
    ScoreNativeTable<NativePhysicalFixedPoint> fixedPoints; //+1cc
    ScoreNativeTable<NativePhysicalBodyConstraint> constraints; //+1dc,stride0x0c
    ScoreNativeTable<lrc::game::NativeReplaySegment> segments; // +1ec
    std::int32_t collisionOrder[8]; //+1fc, rotated each step
    float field21c;
    float mass; // +220, ctor does not write
    float inverseTotalWeight; // +224, ctor does not write
    std::uint32_t bodyMaterial;
    std::uint32_t replayParameter;
    void* setup; // +230, concrete factory owner types this later
    NativeVehicleGroundCollectionClone* ground; //+234,006d46dc owns0x34 clone collection
    NativeScoreVector minimum;
    NativeScoreVector maximum;
    std::uint32_t flags;
    float wakeDuration, wakeTimer, wakeRadius; //+254..25c, spatial activation
    std::uint32_t resetField260; // ctor does not write
    std::uint32_t field264;
    std::uint8_t field268;
    std::uint8_t unknown269[3];
    float aeroCYa; //+26c,005666c4 parameter destination
    float aeroCXa;
    float aeroCY0;
    float aeroCX0;
    float aeroCYaFar;
    float aeroCY0Far;
    float groundEffectNear, groundEffectFar;
    std::int32_t spatialMinimum[3];
    std::int32_t spatialMaximum[3];
};

// Vehicle base004a3250 extends BasePhysObj to the first embedded controller.
struct NativePhysicalTurningParameters {
    float steeringAngle, maximumTurn, roll, pitch, jump;
};
struct NativePhysicalVehicleSounds {
    NativeVehicleObjectSound* horn; //+450
    NativeVehicleObjectSound* alarm; //+454
    NativeVehicleObjectSound* upshift; //+458
    NativeVehicleObjectSound* downshift; //+45c
    NativeVehicleEngineSound* engine; //+460
    NativeVehicleEngineSound* exhaust; //+464
};
struct NativePhysicalVehicleStorage {
    NativePhysicalObjectStorage base;
    float gearLimit;
    union {
        std::uint32_t fields2a8[5]; //ctor's five zero stores
        NativePhysicalTurningParameters turning;
    };
    float resetValue; // +2bc
    float resetRates[8];
    std::uint8_t cabrio;
    std::uint8_t unknown2e1[3];
    float halfFrontWidth;
    NativeScoreVector initialCenter, localUp; // +2e8, +2f4
    std::uint8_t boostRequested;
    std::uint8_t unknown301[3];
    float torqueBoost; // +304, fractional increase over the base torque
    float initialEnergy;
    float autoBalanceAcceleration, autoBalanceAngleCosine;
    float autoBalanceControlK, autoBalanceControlD, autoBalanceTurnK;
    NativeScoreVector worldUp; // +320
    float axleRotation, tireHeight;
    float* scratchValues; // +334
    std::int32_t scratchCapacity;
    std::int32_t sampleCursor;
    float sampleSum; // +340, divided by scratchCapacity for controller output
    float shakeFactor;
    int shakeSamples;
    NativeScoreTransform steeringRest; //+34c
    float steeringWheelCoefficient; //+37c
    float* wheelAngleSamples; //+380,0056ad24 allocates zeroed float history
    std::int32_t wheelAngleSampleCount, wheelAngleSampleCursor;
    float wheelAngleSampleValue; //+38c
    std::uint8_t offRoad;
    std::uint8_t unknown391[3];
    NativePhysicalMaterialSelector selector394;
    NativePhysicalMaterialSelector selector3ac;
    ScoreNativeTable<NativePhysicalScratch> classScratch; // +3c4, stride0x20
    ScoreNativeTable<float> peakImpacts; // +3d4, new entries are not cleared
    NativePhysicalMaterialControl materialControl; // +3e4, size0x6c
    union {
        std::uint32_t fields450[6]; //preserves the constructor's original store order
        NativePhysicalVehicleSounds sounds;
    };
    float slipScale;
    float slipDecay;
    float rollScale;
    float rollDecay;
    lrc::game::NativeGameSectorNode* steeringNode; //+478
    NativeDriverTransformOwner* engineHelper; //+47c,0055fb58
    NativeDriverTransformOwner* exhaustHelper; //+480,first helper whose name starts with exhaust
    float travelDistance, accumulatedDistance; //+484,+488
    ScoreNativeTable<NativeDriverTransformOwner*> helpers; //+48c,owned0x60-byte records
    ScoreNativeTable<lrc::game::NativeReplayTransferNode> transferNodes; // +49c
    std::int32_t transferNode; // +4ac, ctor does not write
    std::uint32_t drivenAxles;
    ScoreNativeTable<NativeScoreWheel> wheels; // +4b4
    int wheelMaterial;
    float wheelMaximumDeformation;
    std::int32_t field4cc;
    std::int32_t field4d0;
    float handBrakeTorqueMultiplier;
    std::uint8_t field4d8;
    std::uint8_t unknown4d9[3];
    float axialFriction;
    float wheelFrictionScale; //WheelsFrictionMul
    float wheelFrictionOffset; //WheelsFrictionAdd
    ScoreNativeTable<NativeScoreVector> working; // +4e8
    std::uint32_t gearboxRatioIndex;
    float gearboxSwitchTime;
    float gearShiftRemaining; //+500
    float inverseFullGasTime, inverseFullBrakeTime, brakeTorque;
    float engineMinimumRpm, engineMaximumRpm;
    float engineMinimumTorque, engineMaximumTorque;
    std::uint8_t unknown520[4];
    float engineStartTorque;
    float replayMultiplier;
    float gearboxMinimumTransmission, gearboxMaximumTransmission, gearboxTransmissionSpeed;
    float engineBestRpm, engineRpmLimit;
    float stopRpm, jumpAcceleration, rollAcceleration, engineTorqueAdjustment;
    float torqueFadeStart;
    float torqueFadeEnd;
    std::uint8_t automaticGearbox;
    std::uint8_t unknown559[3];
    float height; // +55c, ctor does not write
    float engineFrictionX, engineFrictionY;
    float gearboxFrictionX, gearboxFrictionY;
    NativeScoreVector filteredVelocity, filteredAngularVelocity; //+570,+57c
    float velocityFilterCoefficient; //+588
    float engineTorqueCoefficients[7]; // +58c..5a4, engine torque curve
    float skidValue;
    std::uint8_t airborne;
    std::uint8_t field5ad;
    std::uint8_t cleanLandingAirborne;
    std::uint8_t unknown5af;
};

namespace lrc::game {

NativePhysicalMaterialSelector* ConstructPhysicalMaterialSelector(
    NativePhysicalMaterialSelector*, std::uint8_t, std::uint32_t,
    physics::PhysicalMaterials&); // 00691080
void DestroyPhysicalMaterialSelector(NativePhysicalMaterialSelector*); // 006911a4
NativePhysicalScratch* ConstructPhysicalScratch(NativePhysicalScratch*);
void DestroyPhysicalScratch(NativePhysicalScratch*);
NativePhysicalMaterialControl* ConstructPhysicalMaterialControl(
    NativePhysicalMaterialControl*, physics::PhysicalMaterials&); // 004a2178
void DestroyPhysicalMaterialControl(NativePhysicalMaterialControl*); // 004a221c

// The constructor's dispatch table is supplied by its concrete compiled class;
// these functions restore member construction, including native allocation and
// partial initialization. The physical virtual method owner is a separate slice.
NativePhysicalObjectStorage* ConstructPhysicalObjectStorage(
    NativePhysicalObjectStorage*, const NativeScoreVehicleMethods&); // 00476efc
NativePhysicalVehicleStorage* ConstructPhysicalVehicleStorage(
    NativePhysicalVehicleStorage*, const NativeScoreVehicleMethods& baseMethods,
    const NativeScoreVehicleMethods& vehicleMethods, physics::PhysicalMaterials&); // 004a3250

}

static_assert(sizeof(NativePhysicalMaterialSelector) == 0x18);
static_assert(sizeof(NativePhysicalBodyConstraint) == 0x0c);
static_assert(sizeof(NativePhysicalScratch) == 0x20);
static_assert(sizeof(NativePhysicalMaterialControl) == 0x6c);
static_assert(sizeof(NativePhysicalObjectStorage) == 0x2a4);
static_assert(offsetof(NativePhysicalObjectStorage, scratchB4) == 0xb4);
static_assert(offsetof(NativePhysicalObjectStorage, name) == 0xf4);
static_assert(offsetof(NativePhysicalObjectStorage, collisionOwner) == 0x11c);
static_assert(offsetof(NativePhysicalObjectStorage, currentTransform) == 0x60);
static_assert(offsetof(NativePhysicalObjectStorage, initialTransform) == 0x1c);
static_assert(offsetof(NativePhysicalObjectStorage, aerodynamicState08) == 0x08);
static_assert(offsetof(NativePhysicalObjectStorage, objectSounds) == 0xa4);
static_assert(offsetof(NativePhysicalObjectStorage, traceClipRadius) == 0x138);
static_assert(offsetof(NativePhysicalObjectStorage, bodies) == 0x1bc);
static_assert(offsetof(NativePhysicalObjectStorage, segments) == 0x1ec);
static_assert(offsetof(NativePhysicalObjectStorage, constraints) == 0x1dc);
static_assert(offsetof(NativePhysicalObjectStorage, flags) == 0x250);
static_assert(offsetof(NativePhysicalObjectStorage, spatialMinimum) == 0x28c);
static_assert(offsetof(NativePhysicalObjectStorage, aeroCYa) == 0x26c);
static_assert(offsetof(NativePhysicalObjectStorage, aeroCY0Far) == 0x280);
static_assert(sizeof(NativePhysicalVehicleStorage) == 0x5b0);
static_assert(sizeof(NativePhysicalVehicleSounds) == 0x18);
static_assert(offsetof(NativePhysicalVehicleStorage, sounds) == 0x450);
static_assert(offsetof(NativePhysicalVehicleSounds, engine) == 0x10);
static_assert(offsetof(NativePhysicalVehicleSounds, exhaust) == 0x14);
static_assert(offsetof(NativePhysicalVehicleStorage, scratchValues) == 0x334);
static_assert(offsetof(NativePhysicalVehicleStorage, autoBalanceAcceleration) == 0x30c);
static_assert(offsetof(NativePhysicalVehicleStorage, axleRotation) == 0x32c);
static_assert(offsetof(NativePhysicalVehicleStorage, steeringWheelCoefficient) == 0x37c);
static_assert(offsetof(NativePhysicalVehicleStorage, inverseFullGasTime) == 0x504);
static_assert(offsetof(NativePhysicalVehicleStorage, engineTorqueAdjustment) == 0x54c);
static_assert(offsetof(NativePhysicalVehicleStorage, velocityFilterCoefficient) == 0x588);
static_assert(offsetof(NativePhysicalVehicleStorage, engineTorqueCoefficients) == 0x58c);
static_assert(offsetof(NativePhysicalVehicleStorage, selector394) == 0x394);
static_assert(offsetof(NativePhysicalVehicleStorage, classScratch) == 0x3c4);
static_assert(offsetof(NativePhysicalVehicleStorage, materialControl) == 0x3e4);
static_assert(offsetof(NativePhysicalVehicleStorage, wheels) == 0x4b4);
static_assert(offsetof(NativePhysicalVehicleStorage, engineHelper) == 0x47c);
static_assert(offsetof(NativePhysicalVehicleStorage, helpers) == 0x48c);
static_assert(offsetof(NativePhysicalVehicleStorage, working) == 0x4e8);
static_assert(offsetof(NativePhysicalVehicleStorage, gearboxSwitchTime) == 0x4fc);
static_assert(offsetof(NativePhysicalVehicleStorage, engineMinimumRpm) == 0x510);
static_assert(offsetof(NativePhysicalVehicleStorage, replayMultiplier) == 0x528);
static_assert(offsetof(NativePhysicalVehicleStorage, engineRpmLimit) == 0x53c);
static_assert(offsetof(NativePhysicalVehicleStorage, automaticGearbox) == 0x558);
static_assert(offsetof(NativePhysicalVehicleStorage, engineFrictionX) == 0x560);
static_assert(offsetof(NativePhysicalVehicleStorage, gearboxFrictionY) == 0x56c);
static_assert(offsetof(NativePhysicalVehicleStorage, skidValue) == 0x5a8);
