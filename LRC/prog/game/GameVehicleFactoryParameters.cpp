#include "GameVehicleFactory.h"
#include "GameVehiclePhysicalStorage.h"
#include "GameVehicleObjectSounds.h"
#include "integration/GameFoundationBridge.h"
#include "UserPrefs.h"
#include "car/VehicleScoreDamage.h"
#include "memory/MathCpuDispatch.h"
#include "memory/MathFloatSineCosine.h"
#include "recovery/physical_materials.h"
#include <cstring>

namespace {
using namespace lrc;
using namespace lrc::game;
#include "GameVehicleFactoryParameterConstants.inc"

float wordFloat(std::uint32_t bits) { float value; std::memcpy(&value, &bits, 4); return value; }
const foundation::DataBlock& child(const foundation::DataBlock& parent, const char* name) {
    //Each native lookup resets the same lazy empty DataBlock before searching.
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* block = parent.GetBlockByName(name);
    return block ? *block : empty;
}
const foundation::DataBlock& properties(NativeScoreProfileBlock* definition) {
    const auto* name = GameVehicleFactory::Required().state.propertyName;
    return child(ProfileObject(*definition), name);
}
__declspec(noinline) float __fastcall configurationReal(const foundation::DataBlock* block,
    const char* key, float fallback) { return block->GetReal(key, fallback); }

__declspec(naked) float __cdecl halfWidth(float) {
    __asm {
        FLD dword ptr [ESP+4]
        FMUL qword ptr [factoryConstant008fc928]
        RET
    }
}
__declspec(naked) float __cdecl axleRotation(float) {
    __asm {
        FLD dword ptr [ESP+4]
        FMUL dword ptr [factoryConstant008fca58]
        FDIV qword ptr [factoryConstant008fc930]
        RET
    }
}
float multiply(float value, std::uint32_t constant) {
    float result;
    __asm {
        FLD value
        FMUL constant
        FSTP result
    }
    return result;
}
float divide(float value, std::uint32_t constant) {
    float result;
    __asm {
        FLD value
        FDIV constant
        FSTP result
    }
    return result;
}
float reciprocal(float value) {
    float result;
    __asm {
        FLD value
        FDIVR dword ptr [factoryConstant008fca6c]
        FSTP result
    }
    return result;
}
float rpmFallback(float value) {
    float result;
    __asm {
        FLD value
        FMUL dword ptr [factoryConstant008fcb08]
        FDIV dword ptr [factoryConstant008fcb0c]
        FSTP result
    }
    return result;
}
float angleCosine(float value, std::uint32_t coefficient) {
    //007abc50 selects the already recovered libm kernels using009b7508.
    value = multiply(value, coefficient); //the native argument is stored asfloat32
    auto& classification = UserPreferenceServices::Required().mathCpuClassification;
    auto backend = math::SelectMathBackend(classification);
    if (backend == math::MathBackend::Initialize) {
        math::InitializeMathCpu(classification);
        backend = math::SelectMathBackend(classification);
    }
    std::uint32_t bits; std::memcpy(&bits, &value, 4);
    bits = backend == math::MathBackend::Simd ? math::CosFloatSimd(bits) : math::CosFloatBaseline(bits);
    return wordFloat(bits);
}
std::int32_t truncateFloat(float value) {
    std::uint16_t previous, truncating;
    std::int32_t result;
    __asm FNSTCW previous
    truncating = previous | 0x0c00;
    __asm {
        FLD value
        FLDCW truncating
        FISTP result
        FLDCW previous
    }
    return result;
}
bool zeroOrUnordered(float value) {
    unsigned char result;
    __asm {
        FLD value
        FCOMP dword ptr [factoryConstant008fcb00]
        FNSTSW AX
        SAHF
        SETE result
    }
    return result != 0;
}
bool equalOrUnordered(float first, float second) {
    unsigned char result;
    __asm {
        FLD first
        FCOMP second
        FNSTSW AX
        SAHF
        SETE result
    }
    return result != 0;
}
struct FormattedConfigurationString {
    NativeScoreString value{0, 0, nullptr, lrc_score_host::stringAllocator};
    FormattedConfigurationString(std::int32_t maximum, const char* format, const std::int32_t* args) {
        auto* memory = value.allocator; //this native local captures009b6a34 without its lazy getter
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
    float lowBound, highBound;
    __asm {
        FLD dword ptr [factoryConstant008fcae0]
        FLD minimum
        FMUL ST(0),ST(1)
        FILD index
        FMUL dword ptr [factoryConstant008fcb14]
        FADD dword ptr [factoryConstant008fcb10]
        FMULP ST(1),ST(0)
        FSTP lowBound
        FMUL maximum
        FSTP highBound
    }
    ratio.y = lowBound; ratio.z = highBound;
}
struct NativePhysicalSoundQueryMethods {
    std::uintptr_t unknown00[36];
    std::uint8_t (__thiscall* hasObjectSounds)(NativeScoreVehicle*); //+90
};
static_assert(offsetof(NativePhysicalSoundQueryMethods, hasObjectSounds) == 0x90);

//Preserve visible-distance ST0 after its first float32 store: ActiveDistance
//fallback uses that still-live value. The max comparison also preserves the
//original unordered branch. EDI points at the required0092a744 owner.
__declspec(naked) void __fastcall configureClipping(NativePhysicalObjectStorage*,
    const foundation::DataBlock*, const float*) {
    __asm {
        PUSH EBX
        PUSH ESI
        PUSH EDI
        MOV ESI,ECX
        MOV EBX,EDX
        MOV EDI,dword ptr [ESP+0x10]
        MOV ECX,EBX
        MOV EDX,offset factoryString009d9484
        PUSH 0x3c23d70a
        CALL configurationReal
        FSTP dword ptr [ESI+0x138]
        MOV ECX,EBX
        MOV EDX,offset factoryString009d9494
        PUSH 0x3f800000
        CALL configurationReal
        FSTP dword ptr [ESI+0x120]
        MOV ECX,EBX
        MOV EDX,offset factoryString009d94a4
        PUSH 0x42c80000
        CALL configurationReal
        FMUL dword ptr [EDI]
        FST dword ptr [ESI+0x124]
        FMUL qword ptr [factoryConstant008fc948]
        SUB ESP,4
        FSTP dword ptr [ESP]
        MOV ECX,EBX
        MOV EDX,offset factoryString009d94b4
        CALL configurationReal
        FMUL dword ptr [EDI]
        FMUL ST(0),ST(0)
        FLD dword ptr [ESI+0x124]
        FMUL ST(0),ST(0)
        FST dword ptr [ESI+0x124]
        FMUL qword ptr [factoryConstant008fc950]
        FCOM ST(1)
        FNSTSW AX
        SAHF
        JBE useConfiguredActiveDistance
        FSTP ST(1)
        FSTP dword ptr [ESI+0x12c]
        JMP activeDistanceStored
    useConfiguredActiveDistance:
        FSTP ST(0)
        FSTP dword ptr [ESI+0x12c]
    activeDistanceStored:
        MOV ECX,EBX
        MOV EDX,offset factoryString009d94c4
        PUSH 0x40a00000
        CALL configurationReal
        FMUL dword ptr [EDI]
        FMUL ST(0),ST(0)
        FSUBR dword ptr [ESI+0x124]
        FSTP dword ptr [ESI+0x130]
        MOV ECX,EBX
        MOV EDX,offset factoryString009d94d4
        PUSH 0x3f800000
        CALL configurationReal
        FST dword ptr [ESI+0x13c]
        FLD dword ptr [ESI+0x124]
        FMUL ST(0),ST(1)
        FSTP dword ptr [ESI+0x128]
        FLD dword ptr [ESI+0x130]
        FMULP ST(1),ST(0)
        FSTP dword ptr [ESI+0x134]
        POP EDI
        POP ESI
        POP EBX
        RET 4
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
    assignCameraName(self->base.cameraConfig, main.GetStr(factoryString009dccd4, ""));
    vehicle.field2e4 = halfWidth(main.GetReal(factoryString009dccdc, wordFloat(0x3ff33333)));
    vehicle.axleRotation = axleRotation(main.GetReal(factoryString009dcce8, 0));
    vehicle.tireHeight = main.GetReal(factoryString009dccf0, wordFloat(0x3da3d70a));
    vehicle.velocityFilterCoefficient = main.GetReal(factoryString009dccfc, 0);
    state.wheelDefaults.springCoefficient = wheel.GetReal(factoryString009dcd0c, 50000);
    state.wheelDefaults.springOffset = wheel.GetReal(factoryString009dcd18, 0);
    state.wheelDefaults.maximumSpringOffset = wheel.GetReal(factoryString009dcd28, 2);
    state.wheelDefaults.maximumAmplitudeSpeed = wheel.GetReal(factoryString009dcd38, 5);
    state.wheelDefaults.positiveResistance = wheel.GetReal(factoryString009dcd4c, 1);
    state.wheelDefaults.negativeResistance = wheel.GetReal(factoryString009dcd60, 1);
    state.wheelDefaults.inertia = wheel.GetReal(factoryString009dcd74, 4);
    state.wheelDefaults.maximumSpeed = multiply(wheel.GetReal(factoryString009dcd84, 100), factoryConstant008fca78);
    const auto mobility = wheel.GetReal(factoryString009dcd94, 0);
    state.wheelDefaults.mobility = mobility > 1 ? 1 : mobility < 0 ? 0 : mobility; //unordered remainsNaN
    state.useWheelLimit = wheel.GetBool(factoryString009dcda4, 1);
    vehicle.jumpAcceleration = segment.GetReal(factoryString009dcdb4, 15);
    vehicle.rollAcceleration = segment.GetReal(factoryString009dcdc8, 15);
    const auto& balance = child(wheel, factoryString009dcddc);
    vehicle.autoBalanceAcceleration = balance.GetReal(factoryString009dcde8, 0);
    vehicle.autoBalanceTurnK = balance.GetReal(factoryString009dcdfc, 0);
    vehicle.autoBalanceAngleCosine = angleCosine(balance.GetReal(factoryString009dce10, 30), factoryConstant008fca84);
    vehicle.autoBalanceControlK = balance.GetReal(factoryString009dce28, 1);
    vehicle.autoBalanceControlD = balance.GetReal(factoryString009dce3c, 1);
    vehicle.handBrakeTorqueMultiplier = wheel.GetReal(factoryString009dce50, 3);
    const auto& material = child(segment, factoryString009d93d4);
    vehicle.field4c4 = car::VehicleScoreDamageServices::Required().materials.FindMaterial(
        material.GetStr(factoryString009dce74, nullptr));
    const auto deformation = wheel.GetReal(factoryString009dce7c, wordFloat(0x3c23d70a));
    vehicle.wheelMaximumDeformation = deformation > 0 ? deformation : wordFloat(0x358637bd);
    vehicle.steeringWheelCoefficient = wheel.GetReal(factoryString009dce8c, 1);
    vehicle.turning.maximumTurn = multiply(secondary.GetReal(factoryString009dcea0, 45), factoryConstant008fca84);
    vehicle.inverseFullGasTime = reciprocal(secondary.GetReal(factoryString009dcea8, wordFloat(0x3f000000)));
    vehicle.inverseFullBrakeTime = reciprocal(secondary.GetReal(factoryString009dceb4, wordFloat(0x3f000000)));
    vehicle.brakeTorque = wheel.GetReal(factoryString009dcec4, 4000);
    vehicle.stopRpm = multiply(secondary.GetReal(factoryString009dced0, 300), factoryConstant008fcaa4);
}

void LoadPhysicalSteeringConfiguration(NativePhysicalFactoryCar* self, const foundation::DataBlock& block) {
    auto& steering = self->base.steering;
    steering.lowVelocity = divide(block.GetReal(factoryString009dced8, 40), factoryConstant008fcaac);
    steering.highVelocity = divide(block.GetReal(factoryString009dcee0, 100), factoryConstant008fcaac);
    steering.lowWheelAngleSpeed = multiply(block.GetReal(factoryString009dcee8, 30), factoryConstant008fcab8);
    steering.highWheelAngleSpeed = multiply(block.GetReal(factoryString009dcefc, 230), factoryConstant008fcab8);
    steering.lowReturnSpeed = multiply(block.GetReal(factoryString009dcf14, 360), factoryConstant008fcab8);
    steering.highReturnSpeed = multiply(block.GetReal(factoryString009dcf24, 360), factoryConstant008fcab8);
    steering.returnForce = block.GetReal(factoryString009dcf38, 1);
    steering.returnAngleCosine = angleCosine(block.GetReal(factoryString009dcf48, 180), factoryConstant008fcab8);
    const auto speedCount = truncateFloat(block.GetReal(factoryString009dcf60, 5));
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
    const auto keyCount = truncateFloat(block.GetReal(factoryString009dcf74, 10));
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
    steering.longPressWeight = block.GetReal(factoryString009dcf84, 1);
    steering.maximumReturnSpeedDelta = block.GetReal(factoryString009dcf94, wordFloat(0x3f4ccccd));
    steering.field7fc = 0;
}

void LoadPhysicalPowertrainConfiguration(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& engine, const foundation::DataBlock& gearbox) {
    auto& vehicle = self->base.base;
    vehicle.engineMinimumRpm = multiply(engine.GetReal(factoryString009dcfa8, 1000), factoryConstant008fcae0);
    vehicle.engineMaximumRpm = multiply(engine.GetReal(factoryString009dcfb0, 5000), factoryConstant008fcae0);
    vehicle.engineRpmLimit = multiply(engine.GetReal(factoryString009dcfb8, 6000), factoryConstant008fcae0);
    vehicle.engineBestRpm = multiply(engine.GetReal(factoryString009dcfc4, 2000), factoryConstant008fcae0);
    //The native first block is used for all three transmission coefficients.
    vehicle.gearboxMinimumTransmission = engine.GetReal(factoryString009dcfcc, wordFloat(0x3ca3d70a));
    vehicle.gearboxMaximumTransmission = engine.GetReal(factoryString009dcfe0, wordFloat(0x3dcccccd));
    vehicle.gearboxTransmissionSpeed = engine.GetReal(factoryString009dcff4, wordFloat(0x3b83126f));
    vehicle.gearboxSwitchTime = gearbox.GetReal(factoryString009dd00c, wordFloat(0x3e4ccccd));
    vehicle.gearboxSwitchState = 0;
    vehicle.field2a4 = gearbox.GetReal(factoryString009dd018, 5);
    const auto transmissionFriction = engine.GetPoint2(factoryString009dd024,
        {wordFloat(0x3ca3d70a), wordFloat(0x3ca3d70a)});
    vehicle.gearboxFrictionX = transmissionFriction.x;
    vehicle.gearboxFrictionY = transmissionFriction.y;
    vehicle.replayMultiplier = vehicle.gearboxMaximumTransmission;
    const auto minimum = gearbox.GetReal(factoryString009dd03c, rpmFallback(vehicle.engineMinimumRpm));
    const auto maximum = gearbox.GetReal(factoryString009dd04c, rpmFallback(vehicle.engineMaximumRpm));
    const auto mainRatio = gearbox.GetReal(factoryString009dd05c, 1);
    vehicle.working.release();
    for (std::int32_t index = 0; ; ++index) {
        const auto ordinal = index + 1;
        float ratioValue;
        {
            FormattedConfigurationString key(32, factoryString009dd06c, &ordinal);
            ratioValue = gearbox.GetReal(key.text(), 0);
            __asm {
                FLD ratioValue
                FMUL mainRatio
                FSTP ratioValue
            }
        } //String release precedes the native zero/NaN test
        if (zeroOrUnordered(ratioValue)) break;
        NativeScoreVector ratio{ratioValue, 0, 0};
        makeGearRatioBounds(ratio, index, minimum, maximum);
        if (appendGearRatio(vehicle.working, ratio) < 0) {
            auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
            diagnostics.SetContext(factoryString009dc8a0, 0x3b4);
            diagnostics.FatalWithShutdown(factoryString009bdd44, factoryString009dc8a0,
                0x3b4, factoryString009dd074, factoryString009dd094);
        }
    }
    vehicle.gearboxRatioIndex = 0;
    vehicle.engineMinimumTorque = engine.GetReal(factoryString009dd0b0, 400);
    vehicle.engineMaximumTorque = engine.GetReal(factoryString009dd0bc, 500);
    vehicle.engineTorqueAdjustment = 0;
    vehicle.engineStartTorque = engine.GetReal(factoryString009dd0c8, vehicle.engineMinimumTorque);
    const auto friction = engine.GetPoint2(factoryString009dd0d4,
        {wordFloat(0x3da3d70a), wordFloat(0x3da3d70a)});
    vehicle.engineFrictionX = friction.x; vehicle.engineFrictionY = friction.y;
    vehicle.field4e0 = 1; vehicle.field4e4 = 0;
    auto& factory = GameVehicleFactory::Required();
    factory.PhysicsConfiguration().SelectSection(factoryString009bc694);
    const auto speed = factory.PhysicsConfiguration().GetPoint2(factoryString009cde98,
        {multiply(vehicle.field550, factoryConstant008fcb24), multiply(vehicle.field554, factoryConstant008fcb24)});
    vehicle.field550 = divide(speed.x, factoryConstant008fcb24);
    vehicle.field554 = divide(speed.y, factoryConstant008fcb24);
    CalculatePhysicalTorqueCoefficients(reinterpret_cast<NativeScoreVehicle*>(self));
}

void LoadPhysicalFactoryBaseConfiguration(NativePhysicalFactoryCar* self,
    const foundation::DataBlock& document) {
    auto& object = self->base.base.base;
    const auto& property = child(document, GameVehicleFactory::Required().state.propertyName);
    const auto& material = child(document, factoryString009d93d4); //the original uses document, notProperty
    object.field228 = car::VehicleScoreDamageServices::Required().materials.FindMaterial(
        material.GetStr(factoryString009bc630, nullptr));
    const auto& aerodynamic = child(property, factoryString009d93e0);
    object.field21c = aerodynamic.GetReal(factoryString009d93ec, wordFloat(0x3c23d70a));
    object.aerodynamicState10 = object.aeroCYa = aerodynamic.GetReal(factoryString009c8024, wordFloat(0x3ba3d70a));
    object.aeroCYaFar = aerodynamic.GetReal(factoryString009c8028, wordFloat(0x3b449ba6));
    object.aeroCXa = aerodynamic.GetReal(factoryString009c8030, wordFloat(0x39d1b717));
    object.aerodynamicState0c = object.aeroCY0 = aerodynamic.GetReal(factoryString009c8034, wordFloat(0xbc75c28f));
    object.aerodynamicState08 = 0;
    object.aeroCY0Far = aerodynamic.GetReal(factoryString009c8038, wordFloat(0xba83126f));
    object.aeroCX0 = aerodynamic.GetReal(factoryString009c8040, wordFloat(0x3a378034));
    object.groundEffectNear = aerodynamic.GetReal(factoryString009d93f8, wordFloat(0x3f3ae148));
    object.groundEffectFar = aerodynamic.GetReal(factoryString009d940c, wordFloat(0x40200000));
    if (equalOrUnordered(object.groundEffectFar, object.groundEffectNear)) {
        auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
        diagnostics.SetContext(factoryString009dc8a0, 0x323);
        diagnostics.FatalWithShutdown(factoryString009d9448);
    }
    auto& factory = GameVehicleFactory::Required();
    object.groundEffectTimeRate = factory.PhysicsConfiguration().GetReal(factoryString009c8070, wordFloat(0x3dcccccd));
    const auto& clipping = child(property, factoryString009d9478);
    configureClipping(&object, &clipping, &factory.state.physicsVisibilityCoefficient);
    if (clipping.GetBool(factoryString009d94e0, 0)) object.flags |= 0x4000;
    else object.flags &= ~0x4000u;
    if (clipping.GetBool(factoryString009d94ec, 0)) object.flags |= 0x400;
    else object.flags &= ~0x400u;
    const auto life = property.GetReal(factoryString009d94f8, 1000);
    std::memcpy(&object.field114, &life, 4);
    object.field264 = FindPhysicalRestClass(property.GetStr(factoryString009d9500, factoryString009c7e48));
    const auto* methods = reinterpret_cast<const NativePhysicalSoundQueryMethods*>(object.methods);
    if (methods->hasObjectSounds(reinterpret_cast<NativeScoreVehicle*>(self))) {
        if (const auto* soundBase = property.GetStr(factoryString009d9514, nullptr)) {
            const auto argument = static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(soundBase));
            const char* formats[] = {factoryString009c8110, factoryString009c8120,
                                    factoryString009c8134, factoryString009c8148};
            const std::int32_t offsets[] = {1, 3, 0, 2}; //a8,b0,a4,ac native order
            for (std::int32_t index = 0; index < 4; ++index) {
                FormattedConfigurationString name(0x80, formats[index], &argument);
                object.objectSounds[offsets[index]] = GameVehicleObjectSounds::Required().Load(name.text(), index & 1);
            }
        }
    }
}

void LoadPhysicalFactoryConfiguration(NativePhysicalFactoryCar* self) {
    LoadPhysicalFactoryBaseConfiguration(self, ProfileObject(*self->segmentDefinition));
    const auto& main = properties(self->definition);
    const auto& secondary = properties(self->definition28);
    const auto& segment = properties(self->segmentDefinition);
    const auto& wheel = properties(self->wheelDefinition);
    LoadPhysicalVehicleConfiguration(self, main, secondary, segment, wheel);
    GameVehicleFactory::Required().PhysicsConfiguration().SelectSection(factoryString009bc694);
    const auto& engine = properties(self->definition30);
    const auto& gearbox = properties(self->definition34);
    LoadPhysicalPowertrainConfiguration(self, engine, gearbox);
    const auto& helpers = child(ProfileObject(*self->definition), factoryString009dcca8);
    const auto& character = child(helpers, factoryString009dccc0);
    self->base.fielda1c = character.GetBool(factoryString009bff80, self->base.fielda1c);
    const auto& steering = child(properties(self->definition28), factoryString009dcccc);
    LoadPhysicalSteeringConfiguration(self, steering);
}
}
