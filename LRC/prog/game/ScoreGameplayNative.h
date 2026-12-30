#pragma once

#include "ScoreNativeStorage.h"
#include <cstddef>
#include <cstdint>

struct ScoreMods;
struct ScoreModifier;
struct ScoreContactEvents;
struct VehicleScoreDamage;
struct NativeVehicleImpactEffects;
struct NativeGamePlayerActor;
struct NativeScoreVehicleTransientState;
struct NativeScoreVehicleController;
struct NativeDriverControlState;
struct NativeDriverTransformOwner;
struct NativeScorePath;
namespace lrc::game {
class ScoreParameters;
struct GamePlayerParameters;
struct NativeReplayBody;
struct NativeReplaySegment;
struct NativeReplayTransferNode;
}

struct NativeScoreVector { float x, y, z; };
struct NativeScoreTransform { float columns[12]; };
struct NativeScoreBoundingBox { NativeScoreVector minimum, maximum; };
struct NativeScoreVehicle;
struct NativeScoreVehicleEventSink;
struct NativeScoreVehicleEventSinkMethods {
    std::uintptr_t unknown00[7];
    void (__thiscall* emit)(NativeScoreVehicleEventSink*, std::int32_t, std::int32_t); // +1c
    void (__thiscall* update)(NativeScoreVehicleEventSink*); // +20
};
struct NativeScoreVehicleEventSink { const NativeScoreVehicleEventSinkMethods* methods; };

// Observed output, scene-update and scoring slots. Unresolved entries retain
// their actual offsets until their owner is recovered.
struct NativeScoreVehicleMethods {
    void (__thiscall* writeTransform)(NativeScoreVehicle*, NativeScoreTransform*); // +00
    void (__thiscall* writeVelocity)(NativeScoreVehicle*, NativeScoreVector*);     // +04
    void (__thiscall* writeAngularVelocity)(NativeScoreVehicle*, NativeScoreVector*); // +08
    std::uintptr_t unknown0c;
    void (__thiscall* destroy)(NativeScoreVehicle*, std::uint32_t); // +10
    std::uintptr_t unknown14[3];
    void (__thiscall* refreshPose)(NativeScoreVehicle*); // +20
    std::uintptr_t unknown24[10];
    void (__thiscall* applyTransform)(NativeScoreVehicle*, const NativeScoreTransform*); // +4c
    std::uintptr_t unknown50;
    void (__thiscall* updateScene)(NativeScoreVehicle*); //+54,004a73f0
    std::uintptr_t unknown58[7];
    NativeVehicleImpactEffects* (__thiscall* impactEffects)(NativeScoreVehicle*); // +74
    std::uint32_t (__thiscall* command)(NativeScoreVehicle*, std::uint32_t); // +78
    void (__thiscall* activate)(NativeScoreVehicle*); //+7c,00487390
    std::uint8_t (__thiscall* visible)(NativeScoreVehicle*); // +80
    void (__thiscall* detach)(NativeScoreVehicle*); // +84
    float (__thiscall* speed)(NativeScoreVehicle*); //+88,00487be0, live ST0
    NativeScoreBoundingBox* (__thiscall* segmentBounds)(NativeScoreVehicle*); //+8c,004720b8
    std::uint8_t (__thiscall* isPhysicalObject)(NativeScoreVehicle*); //+90, false for cars
    std::uintptr_t unknown94[7];
    std::int32_t (__thiscall* segmentMaterial)(NativeScoreVehicle*, std::int32_t); //+b0,004a210c
    std::int32_t (__thiscall* wheelIndexByName)(NativeScoreVehicle*, const char*); //+b4,0049dc14
    void (__thiscall* refreshWheelState)(NativeScoreVehicle*); //+b8,0049feb0
};

struct NativeScoreWheel {
    std::uint8_t unknown00[0xc0];
    float mobility;                   //+c0,005666c4 first-wheel parameter destination
    std::uint8_t unknownc4[8];
    float replayValueCC;              // +cc, 0050b07c
    float driveImpulse; // +d0, cleared with the current wheel rate in traffic mode
    float replayValueD4;              // +d4, 0050b07c
    std::uint8_t unknownd8[0x14];
    float contact;                    // +ec, 004d92c0
    std::uint8_t unknownf0[0x3c];
};
static_assert(offsetof(NativeScoreWheel, mobility) == 0xc0);

struct NativeScoreVehicleControllerMethods {
    std::uintptr_t unknown00;
    void (__thiscall* writeTransform)(NativeScoreVehicleController*, NativeScoreTransform*); // +04
    std::uintptr_t unknown08[2];
    void (__thiscall* setEnabled)(NativeScoreVehicleController*, std::uint8_t); // +10
};
struct NativeScoreVehicleController { const NativeScoreVehicleControllerMethods* methods; };
static_assert(offsetof(NativeScoreVehicleControllerMethods, writeTransform) == 0x04);
static_assert(offsetof(NativeScoreVehicleControllerMethods, setEnabled) == 0x10);

struct NativeScoreVehicle {
    const NativeScoreVehicleMethods* methods;
    std::uint8_t unknown04[0x5c];
    NativeScoreTransform currentTransform; // +60, cached vehicle axes and position
    std::uint8_t activeInRace; // +90
    std::uint8_t unknown91[0x8b];
    NativeScoreModifierOwner* collisionOwner; // +11c, 004d59f8
    float radius;                    // +120, 0042b9b0 reflection culling
    std::uint8_t unknown124[4];
    float farDistanceSquared;        // +128, 0042b9b0
    std::uint8_t unknown12c[8];
    float nearDistanceSquared;       // +134, 0042b9b0
    std::uint8_t unknown138[8];
    NativeScoreVector reflectionPlaneNormal; // +140
    NativeScoreVector reflectionPlanePosition; // +14c
    std::uint8_t unknown158[0x0c];
    std::uint32_t reflectionRenderState; // +164, original values 0/1/2
    NativeScoreVector velocity;       // +168
    NativeScoreVector angularVelocity; // +174
    NativeScoreVector position;       // +180, local branch of 0048297c
    std::uint8_t unknown18c[0x24];
    float boundingRadius; // +1b0, broad phase of the mounted camera sweep
    std::uint8_t unknown1b4[0x0c];
    std::int32_t bodyCount;           // +1c0, 00482614
    lrc::game::NativeReplayBody* bodies; // +1c4
    std::uint8_t unknown1c8[0x28];
    std::int32_t segmentCount;        // +1f0, 0050a57c
    lrc::game::NativeReplaySegment* segments; // +1f4
    std::uint8_t unknown1f8[0x28];
    float mass;                      // +220, 00482cd4
    float inverseTotalWeight;         // +224, 00482614
    std::uint8_t unknown228[4];
    std::uint32_t replayParameter;    // +22c, remote branch of 0048297c
    std::uint8_t unknown230[0x20];
    std::uint32_t flags250;
    std::uint8_t unknown254[0x0c];
    std::uint32_t resetField260;
    std::uint8_t unknown264[0x28];
    std::int32_t spatialMinimum[3]; // +28c, 00473d80
    std::int32_t spatialMaximum[3]; // +298
    std::uint8_t unknown2a4[0x18];
    float resetValue;                // +2bc, 004a8e6c
    float resetRates[8];             // +2c0..2dc, 004a8e6c
    std::uint8_t cabrio;              // +2e0, 004f57cc
    std::uint8_t unknown2e1[0x27];
    float initialEnergy;              // +308, copied to+610 by004f73a0
    std::uint8_t unknown30c[0x84];
    std::uint8_t speedLimitWarning; // +390
    std::uint8_t unknown391[0x113];
    lrc::game::NativeReplayTransferNode* transferNodes; // +4a4
    std::uint8_t unknown4a8[4];
    std::int32_t transferNode;        // +4ac
    std::uint8_t unknown4b0[8];
    std::int32_t wheelCount;          // +4b8
    NativeScoreWheel* wheels;         // +4bc
    std::uint8_t unknown4c0[0x38];
    std::int32_t gearIndex; //+4f8,0051e3d0; shared physical gearbox-ratio index
    std::uint8_t unknown4fc[0x2c];
    float replayMultiplier;          // +528, 0050b07c
    std::uint8_t unknown52c[0x2c];
    std::uint8_t automaticGearbox;     // +558, 004f5504
    std::uint8_t unknown559[0x4f];
    float skidValue;                  // +5a8, 004d1f6c
    std::uint8_t airborne;            // +5ac, 004d1f84
    std::uint8_t unknown5ad;
    std::uint8_t cleanLandingAirborne; // +5ae, 004d9342
    std::uint8_t unknown5af;
    NativeScoreVehicleController controller; // +5b0, embedded observed prefix
    std::uint8_t unknown5b4[0x3b];
    std::uint8_t jumpFlags; //+5ef
    std::uint8_t unknown5f0;
    std::uint8_t turboFlags; //+5f1
    std::uint8_t neonFlags, unknown5f3;
    std::uint8_t flags5f4;            // +5f4, 004d3670
    std::uint8_t flags5f5;            // +5f5, 004d3670
    std::uint8_t unknown5f6;
    std::uint8_t regenFlags; //+5f7
    std::uint8_t unknown5f8[4];
    std::uint8_t deviceRequested, unknown5fd[3];
    std::uint32_t requestedDevice;
    std::uint8_t unknown604[4];
    float rollDirection; // +608
    std::uint8_t unknown60c[4];
    float energy;                    // +610, 004d08a1
    std::uint8_t unknown614[0x168];
    NativeScoreVehicleEventSink* resetEventSink; // +77c, 004a8f57
    std::uint8_t unknown780[0x0c];
    NativeScoreModifierOwner* gameOwner; // +78c, reset/damage notification
    NativeScoreVehicleTransientState* transientState; // +790, 004870a4
    ScoreContactEvents* contacts;     // +794, owned contact accumulator
    VehicleScoreDamage* scoreDamage; // +798, native damage producer
    std::uint8_t unknown79c[0x64];
    std::uint8_t resetting;            // +800, 004d59f8 / 004a8e6c
    std::uint8_t unknown801[3];
    float resetTimer;                // +804, copied from 00931720
    float resetTimerLimit;           // +808, copied from 00931724
    std::uint8_t unknown80c[0x3c];
    float contactScaleGate;          // +848, 004d00fc
    std::uint8_t unknown84c[0x120];
    std::int32_t gestureAnimation;   // +96c, 004a8d40
    std::int32_t crashAnimation;     // +970
    std::int32_t accelerateAnimation; // +974
    std::uint8_t driverFlags[3];     // +978
    std::uint8_t unknown97b;
    std::int32_t wheelAngleParameter; // +97c
    NativeScoreVector driverVelocity; // +980
    NativeDriverControlState* driverControlState; // +98c
    float driverControlValue;        // +990
    std::int32_t gestureStage; //+994, transition in, hold, transition out
    float gestureElapsed, gestureDelay;
    std::uint8_t unknown9a0[0x34];
    NativeDriverTransformOwner* driverTransformOwner; // +9d4
    NativeGamePlayerActor* driver;    // +9d8, 004a8d40
    std::uint8_t unknown9dc[0x30];
    NativeScoreVehicle* resetAttacker; // +a0c
};

struct NativeScoreModifierOwnerMethods {
    std::uintptr_t unknown00[3];
    std::uint32_t (__thiscall* query)(NativeScoreModifierOwner*, std::uint32_t); // +0c, used by005060bc
    std::uintptr_t unknown10[8];
    std::int32_t (__thiscall* roadId)(NativeScoreModifierOwner*); // +30, 004d302f
    float (__thiscall* roadParameter)(NativeScoreModifierOwner*); // +34, 004d74bc
};

// GamePlayerCar prefix used by the modifier family. Unknown fields stay opaque;
// the full owning GamePlayerCar implementation must supply this view.
struct NativeScoreModifierOwner {
    const NativeScoreModifierOwnerMethods* methods; // +00
    std::uint8_t unknown04[4];
    NativeScoreVehicle* vehicle;      // +08
    std::uint8_t unknown0c[4];
    std::uint8_t resetRequested;      // +10, 004a8ebb
    std::uint8_t scorePaused;         // +11, 004d0648
    std::uint8_t unknown12[6];
    std::int32_t knockoutCount;       // +18, 004d5fbc
    float durability;              // +1c, 004a8f6c
    float raceModeScore;             // +20, 004d07e4 / 004dca2c
    NativeScorePath* path;            // +24, 004d8024
    std::int32_t roadSegment;         // +28
    float pathParameter;             // +2c
    std::uint8_t unknown30[0x0c];
    std::int32_t lapCounter;          // +3c
    std::uint8_t unknown40;
    std::uint8_t allDevicesAvailable; // +41, 004f6fe8
    std::uint8_t damageDisabled;     // +42, 00482cd4
    std::uint8_t unknown43[0x25];
    std::int32_t rankingCounter;      // +68, 004dc944
    std::uint8_t unknown6c[8];
    float energyScoreCoefficient;    // +74, 004d08a1
    std::uint8_t unknown78[4];
    ScoreMods* modifiers;            // +7c, 00741e9c
    NativeScorePlayer* player;       // +80
    std::uint8_t unknown84[0x10];
    float progress94;                // +94, travelled progress used by accuracy
    std::uint8_t unknown98[0x2c];
    float progressc4;                // +c4, reference used by went-back/ranking
};

struct NativeScoreRace {
    float adrenalineScoreMultiplier; // +00, adrScoreMul
    float adrenalineTimeGrowth;      // +04, adrTimeGrowK
    std::uint8_t manualGearbox;      // +08, 004f73a0
    std::uint8_t directionBypass;     // +09, 004d1fcc
    std::uint8_t unknown0a[2];
    std::int32_t sprintLength;        // +0c
    NativeScoreString modifierName;   // +10, 004d24f0
    NativeScoreString uiCodeName;     // +20
    std::uint8_t unknown30;
    std::uint8_t unknown31[3];
    NativeScoreString title;          // +34
    std::uint32_t unknown44;
    NativeScoreString description;    // +48
    std::uint8_t opened;              // +58
    std::uint8_t finalRace;            // +59
    std::uint8_t unknown5a[2];
    std::int32_t unknown5c;
    std::int32_t laps;                // +60
    float timeLimit;                  // +64
    float speedLimit;                 // +68
    float speedLimitDelta;            // +6c
    float fallSpeedTime;              // +70
    std::int32_t speedLimitTries;      // +74
    float speedLimitIncreaseTime;     // +78
    std::int32_t fragLimit;            // +7c
    std::int32_t firstPlaceBonusStyle; // +80, stored zero-based
    float firstPlaceBonusPercent;     // +84
    std::int32_t secondPlaceBonusStyle;// +88, stored zero-based
    float secondPlaceBonusPercent;    // +8c
    NativeScoreString condition;      // +90
    struct NativeScoreRaceGroup* track; // +a0, borrowed
    std::int32_t mode;                // +a4
    ScoreNativeTable<std::uint8_t> allowedDevices; // +a8, twelve native device bytes
};

struct NativeScoreRaceGroup {
    std::uint8_t directionBypass;     // +00, 004d1fcc
    std::uint8_t needHeadlights;      // +01
    std::uint8_t unknown02[2];
    ScoreNativeTable<NativeScoreRace*> races; // +04
    NativeScoreString name;           // +14
    std::uint8_t opened;              // +24
    std::uint8_t unknown25[3];
    struct NativeScoreRaceRegistry* registry; // +28, borrowed
    NativeScoreString title;          // +2c
    NativeScoreString description;    // +3c
    NativeScoreString configPath;     // +4c
    NativeScoreString bigIcon;        // +5c
    NativeScoreString smallIcon;      // +6c
    float length;                    // +7c
    std::int32_t openCost;            // +80
    std::int32_t gamePart;            // +84, constructor input
    std::int32_t enemies;             // +88
    std::int32_t selectedRaceIndex;   // +8c

    NativeScoreRace* getRace(std::int32_t) const noexcept; // 004ff5cc
};

struct NativeScoreRaceRegistry {
    std::int32_t field00;
    ScoreNativeTable<NativeScoreString> field04; // +04, game-part name strings
    std::int32_t field14;
    std::int32_t selectedGroupIndex;  // +18
    std::int32_t field1c;
    ScoreNativeTable<NativeScoreRaceGroup*> groups; // +20

    void initialize(NativeScoreAllocator*) noexcept; // host setup helper; native ctor uses two lazy getters
    NativeScoreRaceGroup* getGroup(std::int32_t) const noexcept; // 005002a4
    NativeScoreRace* getCurrentRace() const noexcept; // 00500b94
    std::int32_t currentRaceMode() const noexcept; // 004d1178
    bool directionBypassed() const noexcept {
        const auto* group = getGroup(selectedGroupIndex);
        if (!group || group->directionBypass) return group != nullptr;
        const auto* race = group->getRace(group->selectedRaceIndex);
        return race && race->directionBypass;
    }
};

namespace lrc::game {

bool PlayerWentBack(const NativeScoreModifierOwner&, const NativeScoreRaceRegistry&,
                    const ScoreParameters&); // 004d1fcc
bool PlayerCanScore(const NativeScoreModifierOwner&, const NativeScoreRaceRegistry&,
                    const GamePlayerParameters&); // 00468368
bool ModifierIsLocal(const ScoreModifier&) noexcept; // 004d2068
bool ModifierAirborne(const ScoreModifier&) noexcept; // 004d1f84
float ModifierSkidValue(const ScoreModifier&) noexcept; // 004d1f6c
bool ModifierIsSkidding(const ScoreModifier&, const ScoreParameters&); // 004d1f4c
bool ModifierScoreSuppressed(const ScoreModifier&, const NativeScoreRaceRegistry&,
                            const ScoreParameters&, const GamePlayerParameters&); // 004d1f9c

// Preserve the full velocity magnitude for comparisons before rounding.
double __fastcall ModifierSpeed(const ScoreModifier*) noexcept; // 004d1f10
NativeScoreVector* ModifierVehiclePosition(NativeScoreVehicle*, NativeScoreVector*); // 0048297c

bool ModifierComboActive(const ScoreModifier&, std::int32_t channel,
                         const ScoreParameters&); // 004d21b0
float ModifierDisplayScore(const ScoreModifier&, std::int32_t channel, float raw,
                           const NativeScoreRaceRegistry&, const ScoreParameters&); // 004d2148
}

static_assert(sizeof(NativeScoreVector) == 0x0c);
static_assert(sizeof(NativeScoreTransform) == 0x30);
static_assert(sizeof(NativeScoreWheel) == 0x12c);
static_assert(offsetof(NativeScoreWheel, contact) == 0xec);
static_assert(offsetof(NativeScoreWheel, replayValueCC) == 0xcc);
static_assert(offsetof(NativeScoreWheel, replayValueD4) == 0xd4);
static_assert(offsetof(NativeScoreVehicle, velocity) == 0x168);
static_assert(offsetof(NativeScoreVehicle, radius) == 0x120);
static_assert(offsetof(NativeScoreVehicle, farDistanceSquared) == 0x128);
static_assert(offsetof(NativeScoreVehicle, nearDistanceSquared) == 0x134);
static_assert(offsetof(NativeScoreVehicle, reflectionPlaneNormal) == 0x140);
static_assert(offsetof(NativeScoreVehicle, reflectionPlanePosition) == 0x14c);
static_assert(offsetof(NativeScoreVehicle, reflectionRenderState) == 0x164);
static_assert(offsetof(NativeScoreVehicleMethods, command) == 0x78);
static_assert(offsetof(NativeScoreVehicleMethods, segmentMaterial) == 0xb0);
static_assert(sizeof(NativeScoreVehicleMethods) == 0xbc);
static_assert(offsetof(NativeScoreVehicleMethods, segmentBounds) == 0x8c);
static_assert(offsetof(NativeScoreVehicleMethods, speed) == 0x88);
static_assert(offsetof(NativeScoreVehicle, gearIndex) == 0x4f8);
static_assert(offsetof(NativeScoreVehicleMethods, refreshWheelState) == 0xb8);
static_assert(offsetof(NativeScoreVehicleMethods, wheelIndexByName) == 0xb4);
static_assert(offsetof(NativeScoreVehicleMethods, destroy) == 0x10);
static_assert(offsetof(NativeScoreVehicleMethods, refreshPose) == 0x20);
static_assert(offsetof(NativeScoreVehicleMethods, applyTransform) == 0x4c);
static_assert(offsetof(NativeScoreVehicleMethods, updateScene) == 0x54);
static_assert(offsetof(NativeScoreVehicle, transientState) == 0x790);
static_assert(offsetof(NativeScoreVehicle, automaticGearbox) == 0x558);
static_assert(offsetof(NativeScoreVehicle, spatialMinimum) == 0x28c);
static_assert(offsetof(NativeScoreVehicle, spatialMaximum) == 0x298);
static_assert(offsetof(NativeScoreVehicle, gestureStage) == 0x994);
static_assert(offsetof(NativeScoreVehicle, controller) == 0x5b0);
static_assert(offsetof(NativeScoreVehicleControllerMethods, setEnabled) == 0x10);
static_assert(offsetof(NativeScoreVehicleMethods, impactEffects) == 0x74);
static_assert(offsetof(NativeScoreVehicle, collisionOwner) == 0x11c);
static_assert(offsetof(NativeScoreVehicle, gameOwner) == 0x78c);
static_assert(offsetof(NativeScoreVehicle, contacts) == 0x794);
static_assert(offsetof(NativeScoreVehicle, scoreDamage) == 0x798);
static_assert(offsetof(NativeScoreVehicle, mass) == 0x220);
static_assert(offsetof(NativeScoreVehicle, driver) == 0x9d8);
static_assert(offsetof(NativeScoreVehicle, contactScaleGate) == 0x848);
static_assert(offsetof(NativeScoreVehicle, resetting) == 0x800);
static_assert(offsetof(NativeScoreVehicle, resetValue) == 0x2bc);
static_assert(offsetof(NativeScoreVehicle, resetRates) == 0x2c0);
static_assert(offsetof(NativeScoreVehicle, energy) == 0x610);
static_assert(offsetof(NativeScoreVehicle, resetEventSink) == 0x77c);
static_assert(offsetof(NativeScoreVehicleEventSinkMethods, emit) == 0x1c);
static_assert(offsetof(NativeScoreVehicle, resetTimer) == 0x804);
static_assert(offsetof(NativeScoreVehicle, resetAttacker) == 0xa0c);
static_assert(offsetof(NativeScoreVehicle, position) == 0x180);
static_assert(offsetof(NativeScoreVehicle, boundingRadius) == 0x1b0);
static_assert(offsetof(NativeScoreVehicle, bodyCount) == 0x1c0);
static_assert(offsetof(NativeScoreVehicle, bodies) == 0x1c4);
static_assert(offsetof(NativeScoreVehicle, segmentCount) == 0x1f0);
static_assert(offsetof(NativeScoreVehicle, segments) == 0x1f4);
static_assert(offsetof(NativeScoreVehicle, inverseTotalWeight) == 0x224);
static_assert(offsetof(NativeScoreVehicle, flags250) == 0x250);
static_assert(offsetof(NativeScoreVehicle, transferNodes) == 0x4a4);
static_assert(offsetof(NativeScoreVehicle, transferNode) == 0x4ac);
static_assert(offsetof(NativeScoreVehicle, replayMultiplier) == 0x528);
static_assert(offsetof(NativeScoreVehicle, replayParameter) == 0x22c);
static_assert(offsetof(NativeScoreVehicle, wheelCount) == 0x4b8);
static_assert(offsetof(NativeScoreVehicle, wheels) == 0x4bc);
static_assert(offsetof(NativeScoreVehicle, cleanLandingAirborne) == 0x5ae);
static_assert(offsetof(NativeScoreVehicle, skidValue) == 0x5a8);
static_assert(offsetof(NativeScoreVehicle, currentTransform) == 0x60);
static_assert(offsetof(NativeScoreVehicle, angularVelocity) == 0x174);
static_assert(offsetof(NativeScoreVehicle, requestedDevice) == 0x600);
static_assert(offsetof(NativeScoreVehicle, rollDirection) == 0x608);
static_assert(offsetof(NativeScoreVehicle, activeInRace) == 0x90);
static_assert(offsetof(NativeScoreVehicle, speedLimitWarning) == 0x390);
static_assert(offsetof(NativeScoreVehicle, airborne) == 0x5ac);
static_assert(offsetof(NativeScoreVehicle, flags5f4) == 0x5f4);
static_assert(offsetof(NativeScoreModifierOwner, vehicle) == 0x08);
static_assert(offsetof(NativeScoreModifierOwner, scorePaused) == 0x11);
static_assert(offsetof(NativeScoreModifierOwner, durability) == 0x1c);
static_assert(offsetof(NativeScoreModifierOwner, raceModeScore) == 0x20);
static_assert(offsetof(NativeScoreModifierOwner, rankingCounter) == 0x68);
static_assert(offsetof(NativeScoreModifierOwner, damageDisabled) == 0x42);
static_assert(offsetof(NativeScoreModifierOwner, energyScoreCoefficient) == 0x74);
static_assert(offsetof(NativeScoreModifierOwnerMethods, roadId) == 0x30);
static_assert(offsetof(NativeScoreModifierOwnerMethods, query) == 0x0c);
static_assert(offsetof(NativeScoreModifierOwnerMethods, roadParameter) == 0x34);
static_assert(offsetof(NativeScoreModifierOwner, path) == 0x24);
static_assert(offsetof(NativeScoreModifierOwner, lapCounter) == 0x3c);
static_assert(offsetof(NativeScoreModifierOwner, modifiers) == 0x7c);
static_assert(offsetof(NativeScoreModifierOwner, player) == 0x80);
static_assert(offsetof(NativeScoreModifierOwner, progress94) == 0x94);
static_assert(offsetof(NativeScoreModifierOwner, progressc4) == 0xc4);
static_assert(offsetof(NativeScoreRace, mode) == 0xa4);
static_assert(sizeof(NativeScoreRace) == 0xb8);
static_assert(offsetof(NativeScoreRace, allowedDevices) == 0xa8);
static_assert(offsetof(NativeScoreRace, modifierName) == 0x10);
static_assert(sizeof(NativeScoreRaceGroup) == 0x90);
static_assert(offsetof(NativeScoreRaceGroup, configPath) == 0x4c);
static_assert(offsetof(NativeScoreRaceGroup, selectedRaceIndex) == 0x8c);
static_assert(sizeof(NativeScoreRaceRegistry) == 0x30);
static_assert(offsetof(NativeScoreRaceRegistry, selectedGroupIndex) == 0x18);
static_assert(offsetof(NativeScoreRaceRegistry, groups) == 0x20);
