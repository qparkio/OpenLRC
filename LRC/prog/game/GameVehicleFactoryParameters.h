#pragma once
#include "GameVehicleResourceTypes.h"
#include "recovery/foundation_datablock.h"

struct NativeVehicleWheelDefaults {
    float springCoefficient, springOffset; //009317f4/009317f8
    float positiveResistance, negativeResistance, inertia;
    float maximumSpringOffset, maximumAmplitudeSpeed, mobility, maximumSpeed;
};
struct NativePhysicalClassRecord {
    float linearSpeedSquaredThreshold; //0047547b
    float angularSpeedSquaredThreshold; //0047549f
    std::int32_t settlingSteps; //004754df
    float fallEpsilon; //+0c, speed threshold between sliding and rebound
    const char* name; //00489d58 strcmp, not a native String header
};
using NativePhysicalClasses = ScoreNativeTable<NativePhysicalClassRecord>;

struct NativePhysicalObjectStorage;
namespace lrc::game {
void __fastcall LoadPhysicalObjectIni(NativePhysicalObjectStorage*, void*, void* ini); //0048d318
void ConfigurePhysicalBody(NativePhysicalObjectStorage&, const foundation::DataBlock& document,
    const foundation::DataBlock& property, const foundation::DataBlock& settings);
void LoadPhysicalFactoryConfiguration(NativePhysicalFactoryCar*); //0056f994
void LoadPhysicalFactoryBaseConfiguration(NativePhysicalFactoryCar*,
    const foundation::DataBlock&); //0056ef18, segment resource document
void LoadPhysicalVehicleConfiguration(NativePhysicalFactoryCar*,
    const foundation::DataBlock& main, const foundation::DataBlock& secondary,
    const foundation::DataBlock& segment, const foundation::DataBlock& wheel); //00569518
void LoadPhysicalPowertrainConfiguration(NativePhysicalFactoryCar*,
    const foundation::DataBlock& engine, const foundation::DataBlock& gearbox); //00569d90
void LoadPhysicalSteeringConfiguration(NativePhysicalFactoryCar*,
    const foundation::DataBlock&); //00569ae8
void CalculatePhysicalTorqueCoefficients(NativeScoreVehicle*); //004a9a70
std::int32_t FindPhysicalRestClass(const char*); //00489d58
}
static_assert(sizeof(NativeVehicleWheelDefaults) == 0x24);
static_assert(offsetof(NativeVehicleWheelDefaults, mobility) == 0x1c);
static_assert(sizeof(NativePhysicalClassRecord) == 0x14);
