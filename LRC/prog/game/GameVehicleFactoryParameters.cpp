#include "GameVehicleFactory.h"
#include "GameVehiclePhysicalStorage.h"
#include "GameVehicleObjectSounds.h"
#include "integration/GameFoundationBridge.h"
#include "GamePhysicalMath.h"
#include "GamePhysicalIniBindings.h"
#include "car/VehicleScoreDamage.h"
#include <cmath>
#include "recovery/physical_materials.h"
#include <cstring>

namespace {
using namespace lrc;
using namespace lrc::game;

constexpr float pi = 3.14159265358979323846f;
constexpr float fullTurn = 6.283185307179586f;
constexpr float degreesToRadians = 0.01745329252f;
constexpr float rpmToRadiansPerSecond = 0.10471975512f;
constexpr float kphPerMps = 3.6f;

const foundation::DataBlock& child(const foundation::DataBlock& parent, const char* name) {
    // Each native lookup resets the same lazy empty DataBlock before searching.
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* block = parent.GetBlockByName(name);
    return block ? *block : empty;
}
const foundation::DataBlock& properties(NativeScoreProfileBlock* definition) {
    const auto* name = GameVehicleFactory::Required().state.propertyName;
    return child(ProfileObject(*definition), name);
}

float axleRotation(float degrees) { return float(double(degrees) * pi / 180.0); }
float rpmFallback(float velocity) { return float(double(velocity) * 60 / fullTurn); }

std::int32_t sampleCount(float value, unsigned stride) {
    // Invalid and overflowing counts must not wrap a byte size during allocation.
    return value > 1 && value < 2147483648.0f && value <= double(UINT32_MAX) / stride ? static_cast<std::int32_t>(value) : 0;
}

struct FormattedConfigurationString {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    FormattedConfigurationString(std::int32_t maximum, const char* format, const std::int32_t* args) {
        auto* memory = value.allocator;
        auto* characters = static_cast<char*>(memory->methods->reallocate(memory, nullptr, 1));
        const auto size = memory->methods->blockSize(memory, characters);
        if (characters) {
            value = {static_cast<std::int32_t>(size), 1, characters, memory};
            *characters = 0;
            lrc_score_host::formatString(&value, maximum, format, args);
        }
    }
    ~FormattedConfigurationString() {
        if (value.characters) value.allocator->methods->release(value.allocator, value.characters);
    }
    const char* text() const { return value.characters && value.count > 0 ? value.characters : ""; }
};
void assignCameraName(NativeScoreString& value, const char* source) {
    const auto count = source ? static_cast<std::int32_t>(std::strlen(source)) + 1 : 1;
    if (count > value.capacity) {
        auto* allocator = value.allocator;
        auto* characters = static_cast<char*>(allocator->methods->reallocate(allocator, value.characters, count));
        const auto size = allocator->methods->blockSize(allocator, characters);
        if (!characters) return;
        value.capacity = size;
        value.characters = characters;
    }
    value.count = count;
    if (source) std::memcpy(value.characters, source, count);
    else *value.characters = 0;
}
std::int32_t appendGearRatio(ScoreNativeTable<NativeScoreVector>& table, const NativeScoreVector& value) {
    if (table.capacity < table.count + 1) {
        const auto required = ((table.count + 8) / 8) * 8;
        auto* allocator = table.allocator;
        auto* replacement = static_cast<NativeScoreVector*>(allocator->methods->reallocate(
            allocator, table.entries, required * 12));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (!replacement) return lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries),
            &table.capacity, &table.count, table.allocator, table.count, 1, 12, &value, 8);
        table.capacity = bytes / 12;
        table.entries = replacement;
    }
    const auto at = table.count; //native reloads count after allocator calls
    table.entries[at] = value;
    table.count = at + 1;
    return at;
}
void makeGearRatioBounds(NativeScoreVector& ratio, std::int32_t index, float minimum, float maximum) {
    ratio.y = float(double(minimum) * rpmToRadiansPerSecond * (1.0 + index * double(.05f)));
    ratio.z = maximum * rpmToRadiansPerSecond;
}

template<class Read>
void configureClipping(NativePhysicalObjectStorage& object, float scale, Read real) {
    object.traceClipRadius = float(real("TraceClipRadius", "tracecliprad", .01f));
    object.objectRadius = float(real("ObjectRadius", "obj_rad", 1));

    // The fallback uses the unrounded, scaled distance. ActiveDistance is scaled
    // again whether it comes from the block or from the fallback.
    const double visible = double(real("VisibleDistance", "vis_dist", 100)) * scale;
    const double active = double(real("ActiveDistance", "act_dist", float(visible * 1.2))) * scale;
    const double squared = double(float(visible)) * float(visible);
    const double lowerBound = squared * 1.05;
    object.visibleDistanceSquared = float(squared);
    object.activeDistanceSquared = float(lowerBound > active*active ? lowerBound : active*active);

    const double zone = double(real("TranspZoneSize", "transp_zone_size", 5)) * scale;
    object.transparentDistanceSquared = float(object.visibleDistanceSquared - zone*zone);
    const double reflection = real("KReflectVis", "kreflect_vis", 1);
    object.reflectionVisibility = float(reflection);
    object.reflectedVisibleDistanceSquared = float(reflection * object.visibleDistanceSquared);
    object.reflectedTransparentDistanceSquared = float(reflection * object.transparentDistanceSquared);
}

void configureObjectSounds(NativePhysicalObjectStorage& object, const char* soundBase) {
    if (!soundBase) return;
    const auto argument = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(soundBase));
    const char* formats[] = {"objects_%s_wav", "objects_s_%s_wav",
                            "objects_w_%s_wav", "objects_w_s_%s_wav"};
    const std::int32_t offsets[] = {1, 3, 0, 2}; //a8,b0,a4,ac native order
    for (std::int32_t index = 0; index < 4; ++index) {
        FormattedConfigurationString name(0x80, formats[index], &argument);
        object.objectSounds[offsets[index]] = GameVehicleObjectSounds::Required().Load(name.text(), index & 1);
    }
}

}

namespace lrc::game {
void CalculatePhysicalTorqueCoefficients(NativeScoreVehicle* self) {
    auto& engine = *reinterpret_cast<NativePhysicalVehicleStorage*>(self);
    const double low = engine.engineMinimumRpm;
    const double high = engine.engineMaximumRpm;
    const double limit = engine.engineRpmLimit;
    const double minTorque = engine.engineMinimumTorque + double(0.7f) * engine.engineTorqueAdjustment;
    const double maxTorque = double(engine.engineMaximumTorque) + engine.engineTorqueAdjustment;
    const double slope = (maxTorque - minTorque) / (high - low);
    const double span = high - limit;
    const double square = span * span;

    auto& curve = engine.engineTorqueCoefficients;
    curve[0] = float(slope);
    curve[1] = float(minTorque - low * slope);
    curve[2] = float((minTorque - engine.engineStartTorque) / low);
    curve[3] = engine.engineStartTorque;
    curve[4] = float((span * slope - maxTorque) / square);
    curve[5] = float(((limit * limit - high * high) * slope + 2 * high * maxTorque) / square);
    curve[6] = float(((limit * maxTorque - 2 * high * maxTorque) + high * slope * float(span)) / square);
}

std::int32_t FindPhysicalRestClass(const char* name) {
    //00489d58 captures both count and the table pointer before the scan.
    const auto& classes = GameVehicleFactory::Required().state.physicalClasses;
    const auto count = classes.count;
    const auto* entries = classes.entries;
    for (std::int32_t index = 0; index < count; ++index)
        if (entries[index].name && std::strcmp(entries[index].name, name) == 0) return index;
    return 0;
}

void LoadPhysicalVehicleConfiguration(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& main, const foundation::DataBlock& secondary,
    const foundation::DataBlock& segment, const foundation::DataBlock& wheel) {
    auto& vehicle = self->base.base;
    auto& state = GameVehicleFactory::Required().state;
    assignCameraName(self->base.cameraConfig, main.GetStr("Cameras", ""));
    vehicle.halfFrontWidth = main.GetReal("FrontWidth", 1.9f) * .5f;
    vehicle.axleRotation = axleRotation(main.GetReal("ax_rot", 0));
    vehicle.tireHeight = main.GetReal("tire_height", 0.08f);
    vehicle.velocityFilterCoefficient = main.GetReal("vel_filter_k", 0);
    state.wheelDefaults.springCoefficient = wheel.GetReal("Spring_k", 50000);
    state.wheelDefaults.springOffset = wheel.GetReal("SpringOffset", 0);
    state.wheelDefaults.maximumSpringOffset = wheel.GetReal("MaxSpringOffset", 2);
    state.wheelDefaults.maximumAmplitudeSpeed = wheel.GetReal("MaxWheelAmtSpeed", 5);
    state.wheelDefaults.positiveResistance = wheel.GetReal("ResistancePositive", 1);
    state.wheelDefaults.negativeResistance = wheel.GetReal("ResistanceNegative", 1);
    state.wheelDefaults.inertia = wheel.GetReal("WheelInertia_k", 4);
    state.wheelDefaults.maximumSpeed = wheel.GetReal("wheel_maxwspeed", 100) * fullTurn;
    const auto mobility = wheel.GetReal("WheelMobility", 0);
    state.wheelDefaults.mobility = mobility > 1 ? 1 : mobility < 0 ? 0 : mobility;
    state.useWheelLimit = wheel.GetBool("UseWheelLimit", 1);
    vehicle.jumpAcceleration = segment.GetReal("JumpAcceleration", 15);
    vehicle.rollAcceleration = segment.GetReal("RollAcceleration", 15);
    const auto& balance = child(wheel, "Autobalance");
    vehicle.autoBalanceAcceleration = balance.GetReal("autobalance.accel", 0);
    vehicle.autoBalanceTurnK = balance.GetReal("autobalance.turnk", 0);
    vehicle.autoBalanceAngleCosine = nativeCos(balance.GetReal("autobalance.maxangle", 30) * degreesToRadians);
    vehicle.autoBalanceControlK = balance.GetReal("autobalance.ctrlK", 1);
    vehicle.autoBalanceControlD = balance.GetReal("autobalance.ctrlD", 1);
    vehicle.handBrakeTorqueMultiplier = wheel.GetReal("HandBrake_BrakeTorque_Multiplier", 3);
    const auto& material = child(segment, "Material");
    vehicle.wheelMaterial = car::VehicleScoreDamageServices::Required().materials.FindMaterial(
        material.GetStr("Wheels", nullptr));
    const auto deformation = wheel.GetReal("WheelDeformMax", 0.01f);
    vehicle.wheelMaximumDeformation = deformation > 0 ? deformation : 1e-06f;
    vehicle.steeringWheelCoefficient = wheel.GetReal("steering_wheel_k", 1);
    vehicle.turning.maximumTurn = secondary.GetReal("MaxTurn", 45) * degreesToRadians;
    vehicle.inverseFullGasTime = 1.f / secondary.GetReal("FullGasTime", 0.5f);
    vehicle.inverseFullBrakeTime = 1.f / secondary.GetReal("FullBrakeTime", 0.5f);
    vehicle.brakeTorque = wheel.GetReal("BrakeTorque", 4000);
    vehicle.stopRpm = secondary.GetReal("StopRPM", 300) * rpmToRadiansPerSecond;
}

void LoadPhysicalSteeringConfiguration(NativePhysicalFactoryCar* self, const foundation::DataBlock& block) {
    auto& steering = self->base.steering;
    steering.lowVelocity = block.GetReal("LowVel", 40) / kphPerMps;
    steering.highVelocity = block.GetReal("HighVel", 100) / kphPerMps;
    steering.lowWheelAngleSpeed = block.GetReal("Low_WheelAngleSpeed", 30) * degreesToRadians;
    steering.highWheelAngleSpeed = block.GetReal("High_WheelAngleSpeed", 230) * degreesToRadians;
    steering.lowReturnSpeed = block.GetReal("Low_ReturnSpeed", 360) * degreesToRadians;
    steering.highReturnSpeed = block.GetReal("High_ReturnSpeed", 360) * degreesToRadians;
    steering.returnForce = block.GetReal("ReturnForce_k", 1);
    steering.returnAngleCosine = nativeCos(block.GetReal("ReturnForceAngleRange", 180) * degreesToRadians);
    const auto speedCount = sampleCount(block.GetReal("SpeedFilterOrder", 5), sizeof(NativeScoreVector));
    if (speedCount > 1) {
        if (steering.speedSamples) lrc_score_host::releaseAnyMemory(steering.speedSamples);
        auto* allocator = lrc_score_host::requiredScoreAllocator();
        const auto bytes = static_cast<std::uint32_t>(speedCount) * 12u;
        steering.speedSamples = static_cast<NativeScoreVector*>(allocator->methods->allocate(allocator, bytes));
        std::memset(steering.speedSamples, 0, bytes); //native does not guard allocation failure
        steering.speedSampleCount = speedCount;
        steering.speedCursor = 0;
        steering.speedState = {0, 0, 0};
    }
    const auto keyCount = sampleCount(block.GetReal("KeysFilterOrder", 10), sizeof(float));
    if (keyCount > 1) {
        if (steering.firstKeySamples) lrc_score_host::releaseAnyMemory(steering.firstKeySamples);
        auto* allocator = lrc_score_host::requiredScoreAllocator();
        const auto bytes = static_cast<std::uint32_t>(keyCount) * 4u;
        steering.firstKeySamples = static_cast<float*>(allocator->methods->allocate(allocator, bytes));
        std::memset(steering.firstKeySamples, 0, bytes);
        steering.firstKeySampleCount = keyCount;
        steering.firstKeyCursor = 0;
        steering.firstKeyState = 0;
    }
    if (keyCount > 1) {
        if (steering.secondKeySamples) lrc_score_host::releaseAnyMemory(steering.secondKeySamples);
        auto* allocator = lrc_score_host::requiredScoreAllocator();
        const auto bytes = static_cast<std::uint32_t>(keyCount) * 4u;
        steering.secondKeySamples = static_cast<float*>(allocator->methods->allocate(allocator, bytes));
        std::memset(steering.secondKeySamples, 0, bytes);
        steering.secondKeySampleCount = keyCount;
        steering.secondKeyCursor = 0;
        steering.secondKeyState = 0;
    }
    steering.longPressWeight = block.GetReal("LongPressWeight", 1);
    steering.maximumReturnSpeedDelta = block.GetReal("RetSpeedMaxDelta", 0.8f);
    steering.field7fc = 0;
}

void LoadPhysicalPowertrainConfiguration(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& engine, const foundation::DataBlock& gearbox) {
    auto& vehicle = self->base.base;
    vehicle.engineMinimumRpm = engine.GetReal("MinRPM", 1000) * rpmToRadiansPerSecond;
    vehicle.engineMaximumRpm = engine.GetReal("MaxRPM", 5000) * rpmToRadiansPerSecond;
    vehicle.engineRpmLimit = engine.GetReal("RPM_Limit", 6000) * rpmToRadiansPerSecond;
    vehicle.engineBestRpm = engine.GetReal("BestRPM", 2000) * rpmToRadiansPerSecond;
    // The native first block is used for all three transmission coefficients.
    vehicle.gearboxMinimumTransmission = engine.GetReal("MinTransmission_k", 0.02f);
    vehicle.gearboxMaximumTransmission = engine.GetReal("MaxTransmission_k", 0.1f);
    vehicle.gearboxTransmissionSpeed = engine.GetReal("Transmission_k_Speed", 0.004f);
    vehicle.gearboxSwitchTime = gearbox.GetReal("SwitchTime", 0.2f);
    vehicle.gearShiftRemaining = 0;
    vehicle.gearLimit = gearbox.GetReal("GearLimit", 5);
    const auto transmissionFriction = engine.GetPoint2("TransmissionFriction",
        {0.02f, 0.02f});
    vehicle.gearboxFrictionX = transmissionFriction.x;
    vehicle.gearboxFrictionY = transmissionFriction.y;
    vehicle.replayMultiplier = vehicle.gearboxMaximumTransmission;
    const auto minimum = gearbox.GetReal("MinGearboxRPM", rpmFallback(vehicle.engineMinimumRpm));
    const auto maximum = gearbox.GetReal("MaxGearboxRPM", rpmFallback(vehicle.engineMaximumRpm));
    const auto mainRatio = gearbox.GetReal("MainGearRatio", 1);
    vehicle.working.release();
    for (std::int32_t index = 0; ; ++index) {
        const auto ordinal = index + 1;
        float ratioValue;
        {
            FormattedConfigurationString key(32, "Ratio%d", &ordinal);
            ratioValue = gearbox.GetReal(key.text(), 0) * mainRatio;
        }
        if (ratioValue == 0 || std::isnan(ratioValue)) break;
        NativeScoreVector ratio{ratioValue, 0, 0};
        makeGearRatioBounds(ratio, index, minimum, maximum);
        if (appendGearRatio(vehicle.working, ratio) < 0) {
            auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
            diagnostics.SetContext("../..\\LRC/prog/resFactory\\Car.cpp", 0x3b4);
            diagnostics.FatalWithShutdown("verify failed in %s:%i,%s() :\n\"%s\"\n", "../..\\LRC/prog/resFactory\\Car.cpp",
                0x3b4, "Car::Loader::loadPhysParams2", "gearboxratio.push (r) >= 0");
        }
    }
    vehicle.gearboxRatioIndex = 0;
    vehicle.engineMinimumTorque = engine.GetReal("MinTorque", 400);
    vehicle.engineMaximumTorque = engine.GetReal("MaxTorque", 500);
    vehicle.engineTorqueAdjustment = 0;
    vehicle.engineStartTorque = engine.GetReal("StartTorque", vehicle.engineMinimumTorque);
    const auto friction = engine.GetPoint2("EngineFriction",
        {0.08f, 0.08f});
    vehicle.engineFrictionX = friction.x; vehicle.engineFrictionY = friction.y;
    vehicle.wheelFrictionScale = 1; vehicle.wheelFrictionOffset = 0;
    auto& factory = GameVehicleFactory::Required();
    factory.PhysicsConfiguration().SelectSection("car");
    const auto speed = factory.PhysicsConfiguration().GetPoint2("max_speed",
        {vehicle.torqueFadeStart * kphPerMps, vehicle.torqueFadeEnd * kphPerMps});
    vehicle.torqueFadeStart = speed.x / kphPerMps;
    vehicle.torqueFadeEnd = speed.y / kphPerMps;
    CalculatePhysicalTorqueCoefficients(reinterpret_cast<NativeScoreVehicle*>(self));
}

void LoadPhysicalFactoryBaseConfiguration(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& document) {
    const auto& property = child(document, GameVehicleFactory::Required().state.propertyName);
    ConfigurePhysicalBody(self->base.base.base, document, property, property);
}

// Cars nest the clipping and aerodynamic settings in Property. Simple
// physics objects look them up at the root of their segment document.
void ConfigurePhysicalBody(NativePhysicalObjectStorage& object, const foundation::DataBlock& document,
        const foundation::DataBlock& property, const foundation::DataBlock& settings) {
    const auto& material = child(document, "Material");
    object.bodyMaterial = car::VehicleScoreDamageServices::Required().materials.FindMaterial(
        material.GetStr("Body", nullptr));
    const auto& aerodynamic = child(settings, "Aerodynamic");
    object.field21c = aerodynamic.GetReal("AirFriction", 0.01f);
    object.aerodynamicState10 = object.aeroCYa = aerodynamic.GetReal("Cya", 0.005f);
    object.aeroCYaFar = aerodynamic.GetReal("Cya_far", 0.003f);
    object.aeroCXa = aerodynamic.GetReal("Cxa", 0.0004f);
    object.aerodynamicState0c = object.aeroCY0 = aerodynamic.GetReal("Cy0", -0.015f);
    object.aerodynamicState08 = 0;
    object.aeroCY0Far = aerodynamic.GetReal("Cy0_far", -0.001f);
    object.aeroCX0 = aerodynamic.GetReal("Cx0", 0.0007f);
    object.groundEffectNear = aerodynamic.GetReal("GroundEffectNear", 0.73f);
    object.groundEffectFar = aerodynamic.GetReal("GroundEffectFar", 2.5f);
    if (object.groundEffectNear == object.groundEffectFar ||
        std::isnan(object.groundEffectNear) || std::isnan(object.groundEffectFar)) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\LRC/prog/resFactory\\Car.cpp", 0x323);
        diagnostics.FatalWithShutdown("Obj config, GroundEffectNear==GroundEffectFar");
    }
    auto& factory = GameVehicleFactory::Required();
    object.groundEffectTimeRate = factory.PhysicsConfiguration().GetReal("ground_effect_time_rate", 0.1f);
    const auto& clipping = child(settings, "Clipping");
    configureClipping(object, factory.state.physicsVisibilityCoefficient,
        [&](const char* key, const char*, float fallback) { return clipping.GetReal(key, fallback); });
    if (clipping.GetBool("SimpleClip", 0)) object.flags |= 0x4000;
    else object.flags &= ~0x4000u;
    if (clipping.GetBool("ClipMethod2", 0)) object.flags |= 0x400;
    else object.flags &= ~0x400u;
    const auto life = property.GetReal("Life", 1000);
    object.initialLife = life;
    object.field264 = FindPhysicalRestClass(property.GetStr("RestPhysicsClass", "common"));
    if (object.methods->isPhysicalObject(reinterpret_cast<NativeScoreVehicle*>(&object)))
        configureObjectSounds(object, property.GetStr("SoundBase", nullptr));
}

void __fastcall LoadPhysicalObjectIni(NativePhysicalObjectStorage* self, void*, void* ini) {
    if (!ini) return;
    auto& object = *self;
    auto real = [ini](const char* key, float fallback) {
        return PhysicalIniReal(ini, nullptr, key, fallback);
    };
    auto text = [ini](const char* key, const char* fallback = nullptr) {
        return PhysicalIniString(ini, nullptr, key, fallback);
    };
    object.bodyMaterial = car::VehicleScoreDamageServices::Required().materials.FindMaterial(text("obj_phmat"));
    object.field21c = float(real("airfk", .01f));
    object.aerodynamicState10 = object.aeroCYa = float(real("Cya", .005f));
    object.aeroCYaFar = float(real("Cya_far", .003f));
    object.aeroCXa = float(real("Cxa", .0004f));
    object.aerodynamicState0c = object.aeroCY0 = float(real("Cy0", -.015f));
    object.aerodynamicState08 = 0;
    object.aeroCY0Far = float(real("Cy0_far", -.001f));
    object.aeroCX0 = float(real("Cx0", .0007f));
    object.groundEffectNear = float(real("gd_near", .73f));
    const double farDistance = real("gd_far", 2.5f);
    object.groundEffectFar = float(farDistance);
    if (farDistance == object.groundEffectNear ||
        std::isnan(farDistance) || std::isnan(object.groundEffectNear)) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext("../..\\LRC/prog/car\\physobj.cpp", 0x7e1);
        diagnostics.FatalWithShutdown("Obj config, gd_near==gd_far");
    }
    auto& factory = GameVehicleFactory::Required();
    object.groundEffectTimeRate = factory.PhysicsConfiguration().GetReal("ground_effect_time_rate", .1f);
    configureClipping(object, factory.state.physicsVisibilityCoefficient,
        [&](const char*, const char* key, float fallback) { return real(key, fallback); });
    auto flag = [&](const char* key, std::uint32_t bit) {
        if (PhysicalIniBool(ini, nullptr, key, 0)) object.flags |= bit;
        else object.flags &= ~bit;
    };
    flag("simple_clip", 0x4000);
    flag("clipmethod2", 0x400);
    object.initialLife = float(real("life", 1000));
    object.field264 = FindPhysicalRestClass(text("rest_phys_class", "common"));
    if (object.methods->isPhysicalObject(reinterpret_cast<NativeScoreVehicle*>(self)))
        configureObjectSounds(object, text("soundBase"));
}

void LoadPhysicalFactoryConfiguration(NativePhysicalFactoryCar* self) {
    LoadPhysicalFactoryBaseConfiguration(self, ProfileObject(*self->segmentDefinition));
    const auto& main = properties(self->definition);
    const auto& secondary = properties(self->definition28);
    const auto& segment = properties(self->segmentDefinition);
    const auto& wheel = properties(self->wheelDefinition);
    LoadPhysicalVehicleConfiguration(self, main, secondary, segment, wheel);
    GameVehicleFactory::Required().PhysicsConfiguration().SelectSection("car");
    const auto& engine = properties(self->definition30);
    const auto& gearbox = properties(self->definition34);
    LoadPhysicalPowertrainConfiguration(self, engine, gearbox);
    const auto& helpers = child(ProfileObject(*self->definition), "helpers");
    const auto& character = child(helpers, "character");
    self->base.fielda1c = character.GetBool("use", self->base.fielda1c);
    const auto& steering = child(properties(self->definition28), "Steer");
    LoadPhysicalSteeringConfiguration(self, steering);
}
}
