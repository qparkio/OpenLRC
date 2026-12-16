#include "GameAIStrategy.h"
#include "GameAIRoadMarkup.h"
#include "GameAIBehavior.h"
#include "GameAISourceBindings.h"
#include "GamePlayerInput.h"
#include "GamePlayer.h"
#include "GamePlayerActors.h"
#include "GamePlayerCar.h"
#include "GameCarPlayerPaths.h"
#include "GameVehicleGroundTrace.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameLuaStrings.h"
#include "memory/MathFloatSineCosine.h"
#include "memory/MathCpuDispatch.h"
#include <cstring>
#include <stdexcept>

extern "C" int __cdecl _purecall();

namespace lrc::game {
namespace {
GameAIStrategyServices* activeStrategy = nullptr;
float* strategyBrakeLookupStart = nullptr;
float* strategyBrakeLookupEnd = nullptr;
float* strategyBrakeMaximumSpeed = nullptr;
float* strategyCell9315e0 = nullptr;
float* strategyCell9315e4 = nullptr;
float* strategyCell931600 = nullptr;
float* strategyCell93166c = nullptr;
float* strategyCell9316bc = nullptr;
float* strategyCell9316c8 = nullptr;
std::int32_t* strategyStraightCount = nullptr;
NativeAIRoadMarkupSection** strategyStraightEntries = nullptr;
std::int32_t* strategyHandbrakeCount = nullptr;
NativeAIRoadMarkupSection** strategyHandbrakeEntries = nullptr;
float* strategyJumpParameter = nullptr;
std::int32_t* strategyJumpCount = nullptr;
NativeAIJumpMarkupRecord** strategyJumpEntries = nullptr;

enum class StateKind {
    Abstract, StandardRaceRoot, Blocking, RaceAttack, NormalDrive, AirAutoAdjust,
    SpringboardJump, TurboSkidAlign, DriftRaceRoot, DriftDrive, JumpRaceRoot,
    JumpDrive, JumpByHelper, JumpFlyRoll, TwoWheelTrick, DMRoot, DMSeek, DMEvade,
    DMGatherSpeed, DMAttackRoot, DMPush, DMAdrAttack, DMAdrShockWave,
    MaxSpeedRoot, MaxSpeedDriveNoHurry, MaxSpeedAccel, MaxTricksRoot
};
const NativeAIStateStackMethods& stateMethods(StateKind);
void __fastcall strategyPushDispatch(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall strategyDispatchChildren(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
__declspec(naked) void __fastcall strategyEmptyLoad(NativeAIStateStack*, void*, const foundation::DataBlock*) { //004010c4
    __asm RET 4
}
__declspec(naked) std::uint32_t __fastcall strategyZeroArgument(NativeAIStateStack*, void*, std::uint32_t) { //0048fda8
    __asm {
        xor eax, eax
        ret 4
    }
}
__declspec(naked) std::uint32_t __fastcall strategyZeroResult(NativeAIStateStack*, void*) { //007ef7e8
    __asm {
        xor eax, eax
        ret
    }
}
float __cdecl strategyCosFloat(float value) { //007abc50 dispatch to actual read-only Engine math kernels
    auto& classification = UserPreferenceServices::Required().mathCpuClassification;
    auto backend = math::SelectMathBackend(classification);
    if (backend == math::MathBackend::Initialize) {
        math::InitializeMathCpu(classification);
        backend = math::SelectMathBackend(classification);
    }
    std::uint32_t bits;
    std::memcpy(&bits, &value, 4);
    bits = backend == math::MathBackend::Simd ? math::CosFloatSimd(bits) : math::CosFloatBaseline(bits);
    std::memcpy(&value, &bits, 4);
    return value;
}

template<class T> T& stateView(NativeAIStateStack* value) {
    return *reinterpret_cast<T*>(value); //borrowed extension of the same native allocation
}
struct DeviceName {
    std::int32_t value;
    explicit DeviceName(const char* text)
        : value(GamePlayerServices::Required().names->Acquire(text)) {}
    ~DeviceName() noexcept(false) {
        if (value != -1) GamePlayerServices::Required().names->Release(value);
    }
};
bool hasDevice(NativeScorePlayer* player, const char* text) {
    DeviceName handle(text);
    return player->hasDevice(&handle.value);
}
bool hasEitherDevice(NativeScorePlayer* player, const char* const& first, const char* const& second) {
    DeviceName a(first);
    if (player->hasDevice(&a.value)) return true;
    DeviceName b(second); //native keeps the first handle alive until after the second release
    return player->hasDevice(&b.value);
}

void constructState(NativeAIStateStack* value, NativeAIPlayer* owner, StateKind kind) {
    value->methods = &stateMethods(StateKind::Abstract);
    value->owner = owner;
    value->children.entries = nullptr;
    value->children.count = value->children.capacity = 0;
    value->children.allocator = lrc_score_host::scoreAllocator; //009b6a30
    value->activeChild = nullptr;
    value->stateWord = 0;
    value->methods = &stateMethods(kind);
    // All suffix words remain untouched until their actual load/activation body.
}
NativeAIStateStack* createState(NativeAIPlayer* owner, StateKind kind, std::uint32_t size) {
    auto* allocator = lrc_score_host::temporaryAllocator; //009b6a38
    auto* value = static_cast<NativeAIStateStack*>(allocator->methods->allocate(allocator, size));
    if (value) constructState(value, owner, kind);
    return value;
}
void __fastcall destroyState(NativeAIStateStack* value, void*, std::uint32_t flags) {
    // The derived body first writes its own table, then enters the common
    // abstract destructor. Every child deleting destructor uses the same owner.
    value->methods = &stateMethods(StateKind::Abstract); //009c4640
    {
        struct TabLifetime {
            ScoreNativeTable<NativeAIStateStack*>& table;
            ~TabLifetime() noexcept(false) {
                if (table.entries) table.allocator->methods->release(table.allocator, table.entries);
            }
        } lifetime{value->children};
        auto count = value->children.count;
        auto** entries = value->children.entries;
        for (std::int32_t index = 0; index < count; ++index) {
            if (auto* child = entries[index]) {
                child->methods->destroy(child, 1);
                entries = value->children.entries;
                entries[index] = nullptr;
                count = value->children.count; //native reloads only after an actual child callback
            }
        }
        if (entries) value->children.allocator->methods->release(value->children.allocator, entries);
        value->children.entries = nullptr;
        value->children.count = value->children.capacity = 0;
    }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}

void appendChild(NativeAIStateStack* value, StateKind kind, std::uint32_t size) {
    auto* child = createState(value->owner, kind, size);
    struct ChildLifetime {
        NativeAIStateStack* child;
        ~ChildLifetime() noexcept(false) { if (child) child->methods->destroy(child, 1); }
    } lifetime{child};
    auto& table = value->children;
    auto required = static_cast<std::int32_t>(static_cast<std::uint32_t>(table.count) + 1u);
    if (table.capacity < required) {
        const auto sum = static_cast<std::int32_t>(static_cast<std::uint32_t>(table.count) + 8u);
        const auto capacity = (sum / 8) * 8;
        auto* storage = static_cast<NativeAIStateStack**>(table.allocator->methods->reallocate(
            table.allocator, table.entries, static_cast<std::uint32_t>(capacity) * 4u));
        const auto bytes = table.allocator->methods->blockSize(table.allocator, storage);
        if (!storage) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
                &table.count, table.allocator, table.count, 1, 4, &child, 8);
            lifetime.child = nullptr; //native commits even after the fallback returns failure
            return;
        }
        table.capacity = bytes >> 2;
        table.entries = storage;
    }
    table.entries[table.count] = child; //count is reloaded after allocation/size callbacks
    table.count = static_cast<std::int32_t>(static_cast<std::uint32_t>(table.count) + 1u);
    lifetime.child = nullptr;
}
void loadChildren(NativeAIStateStack* value, const foundation::DataBlock* block) {
    for (std::int32_t index = 0; index < value->children.count; ++index) {
        auto* child = value->children.entries[index];
        child->methods->load(child, block); //allocation-null children are not skipped in the original
    }
}
const foundation::DataBlock& namedBlock(NativeAIStateStack* value, const foundation::DataBlock* block) {
    return AIBehaviorChild(*block, value->methods->name(value));
}
const foundation::DataBlock& selectedSkill(const foundation::DataBlock& block, std::int32_t skill) {
    GameLuaString name(""); //captures009b6a34, with no initialization getter in this inline owner
    if (name.value.characters) lrc_score_host::formatString(&name.value, 0x20, "skill%d", &skill);
    const auto& selected = AIBehaviorChild(block, name.CStr());
    return selected; //String is released before any parameter read, matching the native owner
}
const std::uint32_t velocityDivisor = 0x40666666u;
const std::uint32_t inverseRandomMaximum = 0x38000000u; //008f9fa4,1/32768
float divideVelocity(float value) {
    float result;
    __asm {
        fld value
        fdiv dword ptr [velocityDivisor]
        fstp result
    }
    return result;
}
float squaredVelocity(float value) {
    float result;
    __asm {
        fld value
        fdiv dword ptr [velocityDivisor]
        fmul st(0), st(0)
        fstp result
    }
    return result;
}
float multiplyVelocity(float value) {
    float result;
    __asm {
        fld value
        fmul dword ptr [velocityDivisor]
        fstp result
    }
    return result;
}
float randomizedTime(float base, float scale, std::int32_t sample) {
    float result;
    __asm {
        fild sample
        fmul dword ptr [inverseRandomMaximum]
        fmul scale
        fadd base
        fstp result
    }
    return result;
}

void __fastcall loadBlocking(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //00444f6c
    stateView<NativeAIBlockingState>(value).maximumLateralVelocity = namedBlock(value, block).GetReal("maxLateralVel", 5);
}
void __fastcall loadDriftDrive(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //00445bc8
    stateView<NativeAIDriftState>(value).minimumSpeedSquared = squaredVelocity(namedBlock(value, block).GetReal("minSpeed", 100));
}
void __fastcall loadGatherSpeed(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044ba98
    auto& state = stateView<NativeAIDMGatherState>(value);
    state.neededDistance = namedBlock(value, block).GetReal("neededDistance", 10);
    const std::uint16_t zero = 0;
    std::memcpy(&state.word20, &zero, 2); //native clears only the low two bytes
}
void __fastcall loadEvade(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044bb78
    auto& state = stateView<NativeAIDMEvadeState>(value);
    state.activeTime = namedBlock(value, block).GetReal("activeTime", 1);
    state.words24[0] = state.words24[1] = 0;
}
void __fastcall loadSeek(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044bc5c
    auto& state = stateView<NativeAIDMSeekState>(value);
    state.selectionRate = namedBlock(value, block).GetReal("selTargetRate", 1);
    state.words20[0] = state.words20[1] = 0;
}
void __fastcall loadAirAdjust(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044ebc0
    auto& state = stateView<NativeAIAirAdjustState>(value);
    state.word20 = 0;
    state.minimumGroundRotationVelocity = namedBlock(value, block).GetReal("minGroundRotateWVel", 0.5f);
}
void __fastcall loadTurboAlign(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044eabc
    auto& state = stateView<NativeAITurboAlignState>(value);
    const auto& selected = namedBlock(value, block);
    state.sideSpeed = divideVelocity(selected.GetReal("skidSideSpeed", 5));
    state.lookupDistance = selected.GetReal("lookupDist", 20);
    *reinterpret_cast<std::uint8_t*>(&state.word20) = 0;
}
void __fastcall loadNoHurry(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044d310
    auto& state = stateView<NativeAINoHurryState>(value);
    state.word20 = 0;
    const auto& selected = namedBlock(value, block);
    state.bumpedResetWorldImpulse = selected.GetReal("bumpedResetWorldImpulse", 1);
    state.minimumVelocityBeforeReset = divideVelocity(selected.GetReal("minVelBeforeReset", 10));
    const auto& skill = selectedSkill(selected, NativeUserOptions()->difficulty);
    state.resetInterval = skill.GetReal("resetInterval", -1);
}
void __fastcall loadNormalDrive(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044eca8
    auto& state = stateView<NativeAINormalDriveState>(value);
    state.words20[0] = state.words20[1] = 0;
    const auto& selected = namedBlock(value, block);
    const auto& skill = selectedSkill(selected, NativeUserOptions()->difficulty);
    const auto distance = skill.GetPoint2("sportAccelDist", {20, 40});
    state.sportAccelerationDistance = value->owner->stylePreference[0] > 0.5f ? distance.y : distance.x;
    auto* human = aiLocalPlayer(); //004dad78 occurs before the literal turbo handle is acquired
    state.turboUseInterval = skill.GetReal(hasDevice(human, "turbo") ?
        "turboUseInterval" : "noHumanDevTurboUseInterval", 0);
    auto& globals = GameAIStrategyServices::Required().state;
    const auto brakes = selected.GetPoint2("brakeLookupDist", {globals.brakeLookupStart, globals.brakeLookupEnd});
    globals.brakeLookupStart = brakes.x;
    globals.brakeLookupEnd = brakes.y;
    globals.brakeMaximumSpeed = divideVelocity(selected.GetReal("brakeMaxSpeed",
        multiplyVelocity(globals.brakeMaximumSpeed)));
}
void __fastcall loadPush(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044b3b8
    auto& state = stateView<NativeAIDMPushState>(value);
    const auto& selected = namedBlock(value, block);
    state.pushTime = selected.GetReal("pushTime", 0.5f);
    state.releaseTime = selected.GetReal("releaseTime", 0.2f);
    state.accumulatedFallSpeed = selected.GetReal("accumFallSpeed", 0.5f);
    state.words2c[0] = state.words2c[1] = 0;
    // Set by the source-kernel declaration below, not a pointer into the EXE.
    void __fastcall strategyPushDispatch(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    value->stateWord = reinterpret_cast<std::uint32_t>(&strategyPushDispatch); //00449ab0
}
void __fastcall loadAdrAttack(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044b05c
    auto& state = stateView<NativeAIDMAdrAttackState>(value);
    const auto& selected = namedBlock(value, block);
    state.attackDistance = selected.GetReal("attackDistance", 20);
    auto skill = NativeUserOptions()->difficulty;
    auto* human = aiLocalPlayer();
    // The native second human getter is performed only on the first false branch.
    bool owned;
    { DeviceName first("attack1");
      owned = human->hasDevice(&first.value);
      if (!owned) { human = aiLocalPlayer(); DeviceName second("attack2"); owned = human->hasDevice(&second.value); }
    }
    if (!owned) skill = 0;
    state.usageTimeout = selectedSkill(selected, skill).GetReal("usageTimeout", 0);
    state.word28 = 0;
}
void __fastcall loadAdrShock(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044ad8c
    auto& state = stateView<NativeAIDMAdrShockState>(value);
    const auto& selected = namedBlock(value, block);
    auto skill = NativeUserOptions()->difficulty;
    auto* human = aiLocalPlayer();
    if (!hasDevice(human, "shock_wave")) skill = 0;
    state.usageTimeout = selectedSkill(selected, skill).GetReal("usageTimeout", 5);
}
void __fastcall loadTwoWheel(NativeAIStateStack* value, void*, const foundation::DataBlock*) { //00447b70
    auto& state = stateView<NativeAITwoWheelState>(value);
    state.words20[0] = state.words20[1] = 0;
}

void __fastcall loadStandardRace(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //00445044
    appendChild(value, StateKind::NormalDrive, 0x30);
    appendChild(value, StateKind::Blocking, 0x24);
    const auto difficulty = NativeUserOptions()->difficulty;
    if (difficulty >= 1 && value->owner->stylePreference[1] >= 0.4f) //008f9dd8
        appendChild(value, StateKind::RaceAttack, 0x20);
    if (value->owner->stylePreference[2] >= 0.3f) //008f9ddc
        appendChild(value, StateKind::SpringboardJump, 0x20);
    auto& names = GameAIStrategyServices::Required().state;
    if (hasEitherDevice(value->owner->base.player, names.airAutoAdjust, names.flyRotate))
        appendChild(value, StateKind::AirAutoAdjust, 0x28);
    bool turboAllowed = difficulty >= 2;
    if (!turboAllowed) { auto* human = aiLocalPlayer(); turboAllowed = hasDevice(human, "turbo"); }
    if (turboAllowed && hasDevice(value->owner->base.player, names.turbo))
        appendChild(value, StateKind::TurboSkidAlign, 0x2c);
    loadChildren(value, block);
}
void __fastcall loadDriftRace(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //00445cd0
    appendChild(value, StateKind::DriftDrive, 0x24);
    loadChildren(value, block);
}
void __fastcall loadJumpRace(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //00446fe8
    appendChild(value, StateKind::JumpDrive, 0x20);
    appendChild(value, StateKind::JumpByHelper, 0x20);
    auto& names = GameAIStrategyServices::Required().state;
    if (value->owner->stylePreference[2] >= 0.4f && //008f9e44
        hasDevice(value->owner->base.player, names.flyRotate) && NativeUserOptions()->difficulty >= 1)
        appendChild(value, StateKind::JumpFlyRoll, 0x20);
    else if (hasEitherDevice(value->owner->base.player, names.airAutoAdjust, names.flyRotate))
        appendChild(value, StateKind::AirAutoAdjust, 0x28);
    loadChildren(value, block);
}
void __fastcall loadMaxTricks(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //00447b80
    loadJumpRace(value, nullptr, block);
    auto& names = GameAIStrategyServices::Required().state;
    if (!hasDevice(value->owner->base.player, names.twoWheel)) return;
    // This family loads the new child BEFORE appending it. Its load is allowed
    // to change the existing table and, on failure, the original leaks it.
    auto* child = createState(value->owner, StateKind::TwoWheelTrick, 0x28);
    child->methods->load(child, block);
    auto& table = value->children;
    const auto required = static_cast<std::int32_t>(static_cast<std::uint32_t>(table.count) + 1u);
    if (table.capacity < required) {
        const auto sum = static_cast<std::int32_t>(static_cast<std::uint32_t>(table.count) + 8u);
        auto* replacement = static_cast<NativeAIStateStack**>(table.allocator->methods->reallocate(
            table.allocator, table.entries, static_cast<std::uint32_t>((sum / 8) * 8) * 4u));
        const auto bytes = table.allocator->methods->blockSize(table.allocator, replacement);
        if (!replacement) {
            lrc_score_host::insertArray(reinterpret_cast<void**>(&table.entries), &table.capacity,
                &table.count, table.allocator, table.count, 1, 4, &child, 8);
            return;
        }
        table.capacity = bytes >> 2;
        table.entries = replacement;
    }
    table.entries[table.count] = child;
    table.count = static_cast<std::int32_t>(static_cast<std::uint32_t>(table.count) + 1u);
}
void __fastcall loadDeathMatch(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044bd40
    auto& state = stateView<NativeAIDMRootState>(value);
    const auto& selected = namedBlock(value, block);
    state.maximumFarFromHumanTime = selected.GetReal("maxFarFromHumanTime", 10);
    const auto scale = selected.GetReal("maxFarFromHumanTimeRnd", 0);
    auto& random = GamePlayerActorServices::Required().animationRandom;
    random = random * 0x41c64e6du + 0x3039u;
    const auto sample = static_cast<std::int32_t>((random >> 16) & 0x7fffu);
    state.maximumFarFromHumanTime = randomizedTime(state.maximumFarFromHumanTime, scale, sample);
    appendChild(value, StateKind::DMSeek, 0x2c);
    appendChild(value, StateKind::DMGatherSpeed, 0x28);
    appendChild(value, StateKind::DMAttackRoot, 0x24);
    auto& names = GameAIStrategyServices::Required().state;
    if (value->owner->stylePreference[2] > 0.5f && hasDevice(value->owner->base.player, names.brakedOverturn))
        appendChild(value, StateKind::DMEvade, 0x2c);
    if (hasEitherDevice(value->owner->base.player, names.airAutoAdjust, names.flyRotate))
        appendChild(value, StateKind::AirAutoAdjust, 0x28);
    loadChildren(value, block);
    void __fastcall strategyDispatchChildren(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    value->stateWord = reinterpret_cast<std::uint32_t>(&strategyDispatchChildren); //004443cc
}
void __fastcall loadAttackRoot(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044b4d8
    stateView<NativeAIDMAttackRootState>(value).attackDistance = namedBlock(value, block).GetReal("attackDistance", 20);
    appendChild(value, StateKind::DMPush, 0x34);
    auto& names = GameAIStrategyServices::Required().state;
    if (hasEitherDevice(value->owner->base.player, names.attack1, names.attack2))
        appendChild(value, StateKind::DMAdrAttack, 0x2c);
    if (hasDevice(value->owner->base.player, names.shockWave))
        appendChild(value, StateKind::DMAdrShockWave, 0x24);
    loadChildren(value, block);
    void __fastcall strategyDispatchChildren(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
    value->stateWord = reinterpret_cast<std::uint32_t>(&strategyDispatchChildren);
}
void __fastcall loadMaximumSpeed(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044d5c0
    appendChild(value, StateKind::MaxSpeedDriveNoHurry, 0x30);
    appendChild(value, StateKind::MaxSpeedAccel, 0x20);
    auto& names = GameAIStrategyServices::Required().state;
    if (hasDevice(value->owner->base.player, names.turbo) && NativeUserOptions()->difficulty >= 1)
        appendChild(value, StateKind::TurboSkidAlign, 0x2c);
    loadChildren(value, block);
}

// BEGIN AI STRATEGY SOURCE KERNELS
void __fastcall strategyDeactivateChild(NativeAIStateStack*, void*);
void __fastcall stateKernel_00444928(NativeAIStateStack*, void*, float);
void __fastcall stateKernel_0044c9ec(NativeAIStateStack*, void*);
float __fastcall stateKernel_00444968(NativeAIStateStack*, void*);
void __fastcall stateKernel_00444970(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00444af8(NativeAIStateStack*, void*);
void __fastcall stateKernel_00444b14(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00444e18(NativeAIStateStack*, void*);
void __fastcall stateKernel_0044dda8(NativeAIStateStack*, void*, float);
void __fastcall stateKernel_0044e2e8(NativeAIStateStack*, void*);
void __fastcall stateKernel_0044e304(NativeAIStateStack*, void*);
float __fastcall stateKernel_0044e32c(NativeAIStateStack*, void*);
void __fastcall stateKernel_0044e364(NativeAIStateStack*, void*, float);
void __fastcall stateKernel_0044e684(NativeAIStateStack*, void*);
float __fastcall stateKernel_0044e68c(NativeAIStateStack*, void*);
void __fastcall stateKernel_0044e730(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_0044e768(NativeAIStateStack*, void*);
void __fastcall stateKernel_0044e85c(NativeAIStateStack*, void*, float);
void __fastcall stateKernel_0044e894(NativeAIStateStack*, void*);
void __fastcall stateKernel_004492a0(NativeAIStateStack*, void*);
float __fastcall stateKernel_0044e89c(NativeAIStateStack*, void*);
void __fastcall stateKernel_00445cb0(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00445ca8(NativeAIStateStack*, void*);
void __fastcall stateKernel_00445afc(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00445b54(NativeAIStateStack*, void*);
void __fastcall stateKernel_00446398(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00446908(NativeAIStateStack*, void*);
void __fastcall stateKernel_00446910(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00446cc0(NativeAIStateStack*, void*);
void __fastcall stateKernel_00446cec(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00446d3c(NativeAIStateStack*, void*);
void __fastcall stateKernel_00446d58(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00446f40(NativeAIStateStack*, void*);
void __fastcall stateKernel_00447778(NativeAIStateStack*, void*, float);
void __fastcall stateKernel_004477d0(NativeAIStateStack*, void*);
void __fastcall stateKernel_00447858(NativeAIStateStack*, void*);
float __fastcall stateKernel_0044787c(NativeAIStateStack*, void*);
void __fastcall stateKernel_004485b8(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_004486cc(NativeAIStateStack*, void*);
void __fastcall stateKernel_004486d4(NativeAIStateStack*, void*, float);
void __fastcall stateKernel_00448d7c(NativeAIStateStack*, void*);
void __fastcall stateKernel_00448d88(NativeAIStateStack*, void*);
float __fastcall stateKernel_00448dd0(NativeAIStateStack*, void*);
void __fastcall stateKernel_00448e00(NativeAIStateStack*, void*, float);
void __fastcall stateKernel_00448ef0(NativeAIStateStack*, void*);
void __fastcall stateKernel_00448efc(NativeAIStateStack*, void*);
float __fastcall stateKernel_00448f18(NativeAIStateStack*, void*);
void __fastcall stateKernel_004491e0(NativeAIStateStack*, void*, float);
void __fastcall stateKernel_00449208(NativeAIStateStack*, void*);
float __fastcall stateKernel_004492a8(NativeAIStateStack*, void*);
void __fastcall stateKernel_00449840(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00449888(NativeAIStateStack*, void*);
void __fastcall stateKernel_004499bc(NativeAIStateStack*, void*, float);
void __fastcall stateKernel_00449a9c(NativeAIStateStack*, void*);
float __fastcall stateKernel_00449aa8(NativeAIStateStack*, void*);
void __fastcall stateKernel_00449abc(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00449b88(NativeAIStateStack*, void*);
void __fastcall stateKernel_00449d98(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00449e2c(NativeAIStateStack*, void*);
void __fastcall stateKernel_0044c924(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_0044c9f4(NativeAIStateStack*, void*);
void __fastcall stateKernel_0044c9fc(NativeAIStateStack*, void*, float);
void __fastcall stateKernel_0044cf48(NativeAIStateStack*, void*);
float __fastcall stateKernel_0044cf64(NativeAIStateStack*, void*);
void __fastcall stateKernel_0044cf84(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_0044d234(NativeAIStateStack*, void*);
void __fastcall strategyDispatchChildren(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall strategyPushDispatch(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall strategySelectChild(NativeAIStateStack*, void*);
void __fastcall strategyTrackingPoint(NativeAIPathTracking*, void*, const NativeScoreVector*);
void __fastcall strategyTrackingRoad(NativeAIPathTracking*, void*, float, std::uint8_t);
void __fastcall strategyTrackingTurn(NativeAIPathTracking*, void*, float);
std::uint32_t __fastcall strategyClaimSharedFlag(std::uint32_t, void*, NativeAISharedState*);
void __fastcall strategyReleaseSharedFlag(std::uint32_t, void*, NativeAISharedState*);
std::uint32_t __fastcall strategySharedFlagFree(std::uint32_t, void*, NativeAISharedState*);
void __fastcall strategyResetBumpedVehicle(NativeAIStateStack*, void*, float);
const std::uint32_t strategyLiteral_008f9da4 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9da8 = 0x3f800000u;
const std::uint32_t strategyLiteral_008f9dac = 0x00000000u;
const std::uint32_t strategyLiteral_008f9db0 = 0xc1200000u;
const std::uint32_t strategyLiteral_008f9db8 = 0x3e99999au;
const std::uint32_t strategyLiteral_008f9db4 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9dbc = 0x00000000u;
const std::uint32_t strategyLiteral_008f9dc0 = 0x3f800000u;
const std::uint32_t strategyLiteral_008f9dc4 = 0x41200000u;
const std::uint32_t strategyLiteral_008f9dc8 = 0x3db2b8c2u;
const std::uint32_t strategyLiteral_008f9dd0 = 0x3f333333u;
const std::uint32_t strategyLiteral_008f9dcc = 0x00000000u;
const std::uint32_t strategyLiteral_008fa000 = 0x00000000u;
const std::uint32_t strategyLiteral_008fa004 = 0x3f4ccccdu;
const std::uint32_t strategyLiteral_008fa010 = 0x40000000u;
const std::uint32_t strategyLiteral_008fa00c = 0x41000000u;
const std::uint32_t strategyLiteral_008fa018 = 0x42480000u;
const std::uint32_t strategyLiteral_008fa024 = 0x3f7d70a4u;
const std::uint32_t strategyLiteral_008fa020 = 0x3f733333u;
const std::uint32_t strategyLiteral_008fa01c = 0x3e4ccccdu;
const std::uint32_t strategyLiteral_008fa030 = 0x38d1b717u;
const std::uint32_t strategyLiteral_008fa02c = 0x00000000u;
const std::uint32_t strategyLiteral_008fa038 = 0x3fc90fdbu;
const std::uint32_t strategyLiteral_008fa034 = 0xbfc90fdbu;
const std::uint32_t strategyLiteral_008fa03c = 0x3d0efa35u;
const std::uint32_t strategyLiteral_008fa028 = 0x3e4ccccdu;
const std::uint32_t strategyLiteral_008fa054 = 0x00000000u;
const std::uint32_t strategyLiteral_008fa058 = 0x3f666666u;
const std::uint32_t strategyLiteral_008fa048 = 0x40000000u;
const std::uint32_t strategyLiteral_008fa04c = 0x3e4ccccdu;
const std::uint32_t strategyLiteral_008fa050 = 0x3ecccccdu;
const std::uint32_t strategyLiteral_008fa05c = 0x43bd0b10u;
const std::uint32_t strategyLiteral_008fa060 = 0x41200000u;
const std::uint32_t strategyLiteral_008fa064 = 0x3f59999au;
const std::uint32_t strategyLiteral_008fa068 = 0x00000000u;
const std::uint32_t strategyLiteral_008fa06c = 0x00000000u;
const std::uint32_t strategyLiteral_008fa070 = 0x3db2b8c2u;
const std::uint32_t strategyLiteral_008fa074 = 0x3f63d70au;
const std::uint32_t strategyLiteral_008f9df0 = 0x3f800000u;
const std::uint32_t strategyLiteral_008f9de4 = 0x3f733333u;
const std::uint32_t strategyLiteral_008f9de0 = 0x3e4ccccdu;
const std::uint32_t strategyLiteral_008f9df4 = 0x3e800000u;
const std::uint32_t strategyLiteral_008f9df8 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9dfc = 0x3f800000u;
const std::uint32_t strategyLiteral_008f9e00 = 0x3f800000u;
const std::uint32_t strategyLiteral_008f9e04 = 0x3e32b8c2u;
const std::uint32_t strategyLiteral_008f9e08 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9e0c = 0x41200000u;
const std::uint32_t strategyLiteral_008f9e10 = 0xbdcccccdu;
const std::uint32_t strategyLiteral_008f9e14 = 0x42055556u;
const std::uint32_t strategyLiteral_008f9e1c = 0x3f733333u;
const std::uint32_t strategyLiteral_008f9e20 = 0x3e4ccccdu;
const std::uint32_t strategyLiteral_008f9e24 = 0x3f59999au;
const std::uint32_t strategyLiteral_008f9e28 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9e30 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9e34 = 0x3f000000u;
const std::uint32_t strategyLiteral_008f9e40 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9e38 = 0x3e4ccccdu;
const std::uint32_t strategyLiteral_008f9e3c = 0x3f75c28fu;
const std::uint32_t strategyLiteral_008f9e48 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9e4c = 0x3e32b8c2u;
const std::uint32_t strategyLiteral_008f9e50 = 0x3f7851ecu;
const std::uint32_t strategyLiteral_008f9e54 = 0x461c4000u;
const std::uint32_t strategyLiteral_008f9e58 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9e5c = 0x3f800000u;
const std::uint32_t strategyLiteral_008f9e60 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9e68 = 0x3f800000u;
const std::uint32_t strategyLiteral_008f9e6c = 0x42c80000u;
const std::uint32_t strategyLiteral_008f9e70 = 0xbf800000u;
const std::uint32_t strategyLiteral_008f9e74 = 0x41200000u;
const std::uint32_t strategyLiteral_008f9e80 = 0x40200000u;
const std::uint32_t strategyLiteral_008f9e78 = 0x38000000u;
const std::uint32_t strategyLiteral_008f9e7c = 0x3f4ccccdu;
const std::uint32_t strategyLiteral_008f9e8c = 0x43160000u;
const std::uint32_t strategyLiteral_008f9e84 = 0x43100000u;
const std::uint32_t strategyLiteral_008f9e88 = 0x3f000000u;
const std::uint32_t strategyLiteral_008f9e94 = 0x42a00000u;
const std::uint32_t strategyLiteral_008f9e98 = 0x41a00000u;
const std::uint32_t strategyLiteral_008f9e90 = 0x4340e6b8u;
const std::uint32_t strategyLiteral_008f9ea0 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9ea8 = 0x3f59999au;
const std::uint32_t strategyLiteral_008f9ea4 = 0x3dcccccdu;
const std::uint32_t strategyLiteral_008f9eac = 0x3f733333u;
const std::uint32_t strategyLiteral_008f9ed4 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9ed8 = 0x40a00000u;
const std::uint32_t strategyLiteral_008f9edc = 0x00000000u;
const std::uint32_t strategyLiteral_008f9ef4 = 0x3f19999au;
const std::uint32_t strategyLiteral_008f9ee0 = 0x41b1c71du;
const std::uint32_t strategyLiteral_008f9ee4 = 0x44610000u;
const std::uint32_t strategyLiteral_008f9ee8 = 0x41800000u;
const std::uint32_t strategyLiteral_008f9eec = 0x3e32b8c2u;
const std::uint32_t strategyLiteral_008f9ef0 = 0x3f666666u;
const std::uint32_t strategyLiteral_008f9ef8 = 0x3f000000u;
const std::uint32_t strategyLiteral_008f9efc = 0x00000000u;
const std::uint32_t strategyLiteral_008f9f04 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9f10 = 0x3f4ccccdu;
const std::uint32_t strategyLiteral_008f9f00 = 0x43610000u;
const std::uint32_t strategyLiteral_008f9f08 = 0x3f060a92u;
const std::uint32_t strategyLiteral_008f9f0c = 0x3dcccccdu;
const std::uint32_t strategyLiteral_008f9f18 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9f14 = 0x41c80000u;
const std::uint32_t strategyLiteral_008f9f1c = 0x3f000000u;
const std::uint32_t strategyLiteral_008f9f20 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9f2c = 0x3dcccccdu;
const std::uint32_t strategyLiteral_008f9f34 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9f38 = 0x3db2b8c2u;
const std::uint32_t strategyLiteral_008f9f3c = 0x3f000000u;
const std::uint32_t strategyLiteral_008f9f40 = 0x41200000u;
const std::uint32_t strategyLiteral_008f9f44 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9f48 = 0x415e38e4u;
const std::uint32_t strategyLiteral_008f9f54 = 0x40a00000u;
const std::uint32_t strategyLiteral_008f9f58 = 0x40000000u;
const std::uint32_t strategyLiteral_008f9f60 = 0x2edbe6ffu;
const std::uint32_t strategyLiteral_008f9f64 = 0x3f800000u;
const std::uint32_t strategyLiteral_008f9f70 = 0x3f333333u;
const std::uint32_t strategyLiteral_008f9f6c = 0x3ecccccdu;
const std::uint32_t strategyLiteral_008f9f68 = 0x3f000000u;
const std::uint32_t strategyLiteral_008f9fac = 0x00000000u;
const std::uint32_t strategyLiteral_008f9fb0 = 0x3f800000u;
const std::uint32_t strategyLiteral_008f9fb4 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9fb8 = 0x3f4ccccdu;
const std::uint32_t strategyLiteral_008f9fbc = 0x3e99999au;
const std::uint32_t strategyLiteral_008f9fc0 = 0x3db2b8c2u;
const std::uint32_t strategyLiteral_008f9fd4 = 0x3f733333u;
const std::uint32_t strategyLiteral_008f9fd0 = 0x3e4ccccdu;
const std::uint32_t strategyLiteral_008f9fd8 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9fdc = 0x3f860a92u;
const std::uint32_t strategyLiteral_008f9fe0 = 0x3e4ccccdu;
const std::uint32_t strategyLiteral_008f9fe4 = 0x3f000000u;
const std::uint32_t strategyLiteral_008f9fe8 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9fec = 0x3f800000u;
const std::uint32_t strategyLiteral_008f9da0 = 0xc47a0000u;
const std::uint32_t strategyLiteral_008f9fc4 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9fc8 = 0x3e99999au;
const std::uint32_t strategyLiteral_008f9fcc = 0x3dcccccdu;
const char strategyString_009c4aa8[] = "\x73\x65\x6c\x65\x63\x74\x65\x64\x20\x63\x61\x70\x73\x75\x6c\x65";
const char strategyString_009c4abc[] = "\x75\x6e\x62\x6f\x75\x6e\x64";
const char strategyString_009c50a4[] = "\x65\x76\x61\x73\x69\x6f\x6e\x3a\x20\x6a\x75\x6d\x70\x69\x6e\x67";
const char strategyString_009c5324[] = "\x67\x6f\x20\x62\x61\x63\x6b\x20\x72\x65\x73\x65\x74";
const char strategyString_009c5334[] = "\x62\x75\x6d\x70\x65\x64\x20\x72\x65\x73\x65\x74";
const char strategyString_009c5344[] = "\x6f\x76\x65\x72\x74\x75\x72\x6e\x20\x72\x65\x73\x65\x74";
__declspec(naked) void __fastcall strategyDeactivateChild(NativeAIStateStack*, void*) { //004443b4
    __asm {
    strategyDeactivateChild_004443b4:
        PUSH ebx
    strategyDeactivateChild_004443b5:
        MOV ebx, ecx
    strategyDeactivateChild_004443b7:
        MOV ecx, dword ptr [ebx + 0x1c]
    strategyDeactivateChild_004443ba:
        TEST ecx, ecx
    strategyDeactivateChild_004443bc:
        JE strategyDeactivateChild_004443ca
    strategyDeactivateChild_004443be:
        MOV eax, dword ptr [ecx]
    strategyDeactivateChild_004443c0:
        CALL dword ptr [eax + 0x14]
    strategyDeactivateChild_004443c3:
        MOV dword ptr [ebx + 0x1c], 0
    strategyDeactivateChild_004443ca:
        POP ebx
    strategyDeactivateChild_004443cb:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00444928(NativeAIStateStack*, void*, float) { //00444928
    __asm {
    stateKernel_00444928_00444928:
        PUSH ebp
    stateKernel_00444928_00444929:
        MOV ebp, ecx
    stateKernel_00444928_0044492b:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_00444928_0044492e:
        FLD dword ptr [edx + 0x16c]
    stateKernel_00444928_00444934:
        FCOM dword ptr [strategyLiteral_008f9da4]
    stateKernel_00444928_0044493a:
        FNSTSW ax
    stateKernel_00444928_0044493c:
        SAHF
    stateKernel_00444928_0044493d:
        JE stateKernel_00444928_0044494b
    stateKernel_00444928_0044493f:
        FLD dword ptr [esp + 8]
    stateKernel_00444928_00444943:
        FSUBP st(1), st(0)
    stateKernel_00444928_00444945:
        FST dword ptr [edx + 0x16c]
    stateKernel_00444928_0044494b:
        FSTP st(0)
    stateKernel_00444928_0044494d:
        MOV ecx, ebp
    stateKernel_00444928_0044494f:
        CALL strategySelectChild
    stateKernel_00444928_00444954:
        MOV ecx, dword ptr [ebp + 0x1c]
    stateKernel_00444928_00444957:
        TEST ecx, ecx
    stateKernel_00444928_00444959:
        JE stateKernel_00444928_00444964
    stateKernel_00444928_0044495b:
        MOV eax, dword ptr [ecx]
    stateKernel_00444928_0044495d:
        PUSH dword ptr [esp + 8]
    stateKernel_00444928_00444961:
        CALL dword ptr [eax + 0xc]
    stateKernel_00444928_00444964:
        POP ebp
    stateKernel_00444928_00444965:
        RET 4
    }
}
__declspec(naked) void __fastcall stateKernel_0044c9ec(NativeAIStateStack*, void*) { //0044c9ec
    __asm {
    stateKernel_0044c9ec_0044c9ec:
        CALL strategyDeactivateChild
    stateKernel_0044c9ec_0044c9f1:
        RET
    }
}
__declspec(naked) float __fastcall stateKernel_00444968(NativeAIStateStack*, void*) { //00444968
    __asm {
    stateKernel_00444968_00444968:
        FLD dword ptr [strategyLiteral_008f9da8]
    stateKernel_00444968_0044496e:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00444970(NativeAIStateStack*, void*, float) { //00444970
    __asm {
    stateKernel_00444970_00444970:
        PUSH edi
    stateKernel_00444970_00444971:
        PUSH esi
    stateKernel_00444970_00444972:
        PUSH ebp
    stateKernel_00444970_00444973:
        PUSH ebx
    stateKernel_00444970_00444974:
        SUB esp, 0x10
    stateKernel_00444970_00444977:
        MOV ebp, ecx
    stateKernel_00444970_00444979:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00444970_0044497c:
        MOV ebx, dword ptr [ecx + 0x164]
    stateKernel_00444970_00444982:
        TEST ebx, ebx
    stateKernel_00444970_00444984:
        JE stateKernel_00444970_00444abe
    stateKernel_00444970_0044498a:
        LEA edx, [esp + 0xc]
    stateKernel_00444970_0044498e:
        LEA eax, [esp + 8]
    stateKernel_00444970_00444992:
        PUSH eax
    stateKernel_00444970_00444993:
        PUSH edx
    stateKernel_00444970_00444994:
        PUSH dword ptr [ebx + 0x94]
    stateKernel_00444970_0044499a:
        CALL CompareAIPlayerRoadPositions
    stateKernel_00444970_0044499f:
        MOVZX eax, al
    stateKernel_00444970_004449a2:
        TEST eax, eax
    stateKernel_00444970_004449a4:
        JE stateKernel_00444970_00444abb
    stateKernel_00444970_004449aa:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00444970_004449ad:
        MOV eax, dword ptr [ecx]
    stateKernel_00444970_004449af:
        CALL dword ptr [eax + 0x30]
    stateKernel_00444970_004449b2:
        MOV dword ptr [esp + 4], eax
    stateKernel_00444970_004449b6:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00444970_004449b9:
        MOV eax, dword ptr [ecx]
    stateKernel_00444970_004449bb:
        CALL dword ptr [eax + 0x34]
    stateKernel_00444970_004449be:
        XOR edi, edi
    stateKernel_00444970_004449c0:
        PUSH edx
        MOV edx, dword ptr [strategyHandbrakeCount]
        MOV esi, dword ptr [edx]
        POP edx
    stateKernel_00444970_004449c6:
        TEST esi, esi
    stateKernel_00444970_004449c8:
        JLE stateKernel_00444970_00444af0
    stateKernel_00444970_004449ce:
        PUSH edx
        MOV edx, dword ptr [strategyHandbrakeEntries]
        MOV ecx, dword ptr [edx]
        POP edx
    stateKernel_00444970_004449d4:
        LEA eax, [edi + edi]
    stateKernel_00444970_004449d7:
        ADD eax, eax
    stateKernel_00444970_004449d9:
        LEA edx, [eax + eax]
    stateKernel_00444970_004449dc:
        ADD edx, eax
    stateKernel_00444970_004449de:
        MOV dword ptr [esp], ebp
    stateKernel_00444970_004449e1:
        MOV ebp, dword ptr [esp + 4]
    stateKernel_00444970_004449e5:
        CMP ebp, dword ptr [edx + ecx]
    stateKernel_00444970_004449e8:
        JNE stateKernel_00444970_00444a03
    stateKernel_00444970_004449ea:
        FCOM dword ptr [edx + ecx + 4]
    stateKernel_00444970_004449ee:
        FNSTSW ax
    stateKernel_00444970_004449f0:
        SAHF
    stateKernel_00444970_004449f1:
        JBE stateKernel_00444970_00444a03
    stateKernel_00444970_004449f3:
        FCOM dword ptr [edx + ecx + 8]
    stateKernel_00444970_004449f7:
        FNSTSW ax
    stateKernel_00444970_004449f9:
        SAHF
    stateKernel_00444970_004449fa:
        JAE stateKernel_00444970_00444a03
    stateKernel_00444970_004449fc:
        MOV eax, 1
    stateKernel_00444970_00444a01:
        JMP stateKernel_00444970_00444a05
    stateKernel_00444970_00444a03:
        XOR eax, eax
    stateKernel_00444970_00444a05:
        TEST eax, eax
    stateKernel_00444970_00444a07:
        JNE stateKernel_00444970_00444ae6
    stateKernel_00444970_00444a0d:
        ADD edx, 0xc
    stateKernel_00444970_00444a10:
        INC edi
    stateKernel_00444970_00444a11:
        CMP edi, esi
    stateKernel_00444970_00444a13:
        JL stateKernel_00444970_004449e5
    stateKernel_00444970_00444a15:
        FSTP st(0)
    stateKernel_00444970_00444a17:
        MOV ebp, dword ptr [esp]
    stateKernel_00444970_00444a1a:
        MOV edi, 0xffffffff
    stateKernel_00444970_00444a1f:
        TEST edi, edi
    stateKernel_00444970_00444a21:
        JL stateKernel_00444970_00444ab6
    stateKernel_00444970_00444a27:
        FLD dword ptr [esp + 0xc]
    stateKernel_00444970_00444a2b:
        FCOM dword ptr [strategyLiteral_008f9dac]
    stateKernel_00444970_00444a31:
        FNSTSW ax
    stateKernel_00444970_00444a33:
        SAHF
    stateKernel_00444970_00444a34:
        JBE stateKernel_00444970_00444a3d
    stateKernel_00444970_00444a36:
        FSTP st(0)
    stateKernel_00444970_00444a38:
        MOV esi, dword ptr [ebp + 4]
    stateKernel_00444970_00444a3b:
        JMP stateKernel_00444970_00444a56
    stateKernel_00444970_00444a3d:
        MOV esi, dword ptr [ebp + 4]
    stateKernel_00444970_00444a40:
        MOV edx, dword ptr [esi + 0x144]
    stateKernel_00444970_00444a46:
        FLD dword ptr [strategyLiteral_008f9db0]
    stateKernel_00444970_00444a4c:
        FSUB dword ptr [edx + 8]
    stateKernel_00444970_00444a4f:
        FCOMPP
    stateKernel_00444970_00444a51:
        FNSTSW ax
    stateKernel_00444970_00444a53:
        SAHF
    stateKernel_00444970_00444a54:
        JBE stateKernel_00444970_00444a65
    stateKernel_00444970_00444a56:
        MOV dword ptr [esi + 0x164], 0
    stateKernel_00444970_00444a60:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00444970_00444a63:
        JMP stateKernel_00444970_00444abe
    stateKernel_00444970_00444a65:
        MOV edx, dword ptr [ebx + 0x94]
    stateKernel_00444970_00444a6b:
        FLD dword ptr [esi + 0xc]
    stateKernel_00444970_00444a6e:
        FLD dword ptr [edx + 0xc]
    stateKernel_00444970_00444a71:
        FSUB st(0), st(1)
    stateKernel_00444970_00444a73:
        FLD dword ptr [ebp + 0x20]
    stateKernel_00444970_00444a76:
        FMUL dword ptr [esp + 0x24]
    stateKernel_00444970_00444a7a:
        FCOM st(1)
    stateKernel_00444970_00444a7c:
        FNSTSW ax
    stateKernel_00444970_00444a7e:
        SAHF
    stateKernel_00444970_00444a7f:
        JAE stateKernel_00444970_00444a85
    stateKernel_00444970_00444a81:
        FSTP st(1)
    stateKernel_00444970_00444a83:
        JMP stateKernel_00444970_00444a94
    stateKernel_00444970_00444a85:
        FCHS
    stateKernel_00444970_00444a87:
        FCOM st(1)
    stateKernel_00444970_00444a89:
        FNSTSW ax
    stateKernel_00444970_00444a8b:
        SAHF
    stateKernel_00444970_00444a8c:
        FXCH st(1)
    stateKernel_00444970_00444a8e:
        JA stateKernel_00444970_00444a92
    stateKernel_00444970_00444a90:
        FST st(1)
    stateKernel_00444970_00444a92:
        FSTP st(0)
    stateKernel_00444970_00444a94:
        ADD esp, -8
    stateKernel_00444970_00444a97:
        FADDP st(1), st(0)
    stateKernel_00444970_00444a99:
        MOV ecx, dword ptr [esi + 0x134]
    stateKernel_00444970_00444a9f:
        FSTP dword ptr [esp]
    stateKernel_00444970_00444aa2:
        MOV byte ptr [esp + 4], 0
    stateKernel_00444970_00444aa7:
        CALL strategyTrackingRoad
    stateKernel_00444970_00444aac:
        ADD esp, 0x10
    stateKernel_00444970_00444aaf:
        POP ebx
    stateKernel_00444970_00444ab0:
        POP ebp
    stateKernel_00444970_00444ab1:
        POP esi
    stateKernel_00444970_00444ab2:
        POP edi
    stateKernel_00444970_00444ab3:
        RET 4
    stateKernel_00444970_00444ab6:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00444970_00444ab9:
        JMP stateKernel_00444970_00444abe
    stateKernel_00444970_00444abb:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00444970_00444abe:
        CALL AIPlayerPathClearance
    stateKernel_00444970_00444ac3:
        ADD esp, -8
    stateKernel_00444970_00444ac6:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00444970_00444ac9:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_00444970_00444acf:
        FSTP dword ptr [esp]
    stateKernel_00444970_00444ad2:
        MOV byte ptr [esp + 4], 0
    stateKernel_00444970_00444ad7:
        CALL strategyTrackingRoad
    stateKernel_00444970_00444adc:
        ADD esp, 0x10
    stateKernel_00444970_00444adf:
        POP ebx
    stateKernel_00444970_00444ae0:
        POP ebp
    stateKernel_00444970_00444ae1:
        POP esi
    stateKernel_00444970_00444ae2:
        POP edi
    stateKernel_00444970_00444ae3:
        RET 4
    stateKernel_00444970_00444ae6:
        FSTP st(0)
    stateKernel_00444970_00444ae8:
        MOV ebp, dword ptr [esp]
    stateKernel_00444970_00444aeb:
        JMP stateKernel_00444970_00444a1f
    stateKernel_00444970_00444af0:
        FSTP st(0)
    stateKernel_00444970_00444af2:
        JMP stateKernel_00444970_00444a1a
    }
}
__declspec(naked) float __fastcall stateKernel_00444af8(NativeAIStateStack*, void*) { //00444af8
    __asm {
    stateKernel_00444af8_00444af8:
        MOV eax, dword ptr [ecx + 4]
    stateKernel_00444af8_00444afb:
        CMP dword ptr [eax + 0x164], 0
    stateKernel_00444af8_00444b02:
        JE stateKernel_00444af8_00444b0b
    stateKernel_00444af8_00444b04:
        FLD dword ptr [strategyLiteral_008f9db8]
    stateKernel_00444af8_00444b0a:
        RET
    stateKernel_00444af8_00444b0b:
        FLD dword ptr [strategyLiteral_008f9db4]
    stateKernel_00444af8_00444b11:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00444b14(NativeAIStateStack*, void*, float) { //00444b14
    __asm {
    stateKernel_00444b14_00444b14:
        PUSH edi
    stateKernel_00444b14_00444b15:
        PUSH esi
    stateKernel_00444b14_00444b16:
        PUSH ebp
    stateKernel_00444b14_00444b17:
        PUSH ebx
    stateKernel_00444b14_00444b18:
        SUB esp, 0x20
    stateKernel_00444b14_00444b1b:
        MOV esi, ecx
    stateKernel_00444b14_00444b1d:
        MOV ecx, dword ptr [esi + 4]
    stateKernel_00444b14_00444b20:
        MOV ebx, dword ptr [ecx + 0x168]
    stateKernel_00444b14_00444b26:
        TEST ebx, ebx
    stateKernel_00444b14_00444b28:
        JE stateKernel_00444b14_00444dae
    stateKernel_00444b14_00444b2e:
        LEA edx, [esp + 0x14]
    stateKernel_00444b14_00444b32:
        LEA eax, [esp + 0x10]
    stateKernel_00444b14_00444b36:
        PUSH eax
    stateKernel_00444b14_00444b37:
        PUSH edx
    stateKernel_00444b14_00444b38:
        PUSH dword ptr [ebx + 0x94]
    stateKernel_00444b14_00444b3e:
        CALL CompareAIPlayerRoadPositions
    stateKernel_00444b14_00444b43:
        MOVZX eax, al
    stateKernel_00444b14_00444b46:
        TEST eax, eax
    stateKernel_00444b14_00444b48:
        JE stateKernel_00444b14_00444dab
    stateKernel_00444b14_00444b4e:
        FLD dword ptr [esp + 0x14]
    stateKernel_00444b14_00444b52:
        FCOM dword ptr [strategyLiteral_008f9dbc]
    stateKernel_00444b14_00444b58:
        FNSTSW ax
    stateKernel_00444b14_00444b5a:
        SAHF
    stateKernel_00444b14_00444b5b:
        JAE stateKernel_00444b14_00444b64
    stateKernel_00444b14_00444b5d:
        FSTP st(0)
    stateKernel_00444b14_00444b5f:
        MOV ebp, dword ptr [esi + 4]
    stateKernel_00444b14_00444b62:
        JMP stateKernel_00444b14_00444b75
    stateKernel_00444b14_00444b64:
        MOV ebp, dword ptr [esi + 4]
    stateKernel_00444b14_00444b67:
        MOV edx, dword ptr [ebp + 0x148]
    stateKernel_00444b14_00444b6d:
        FCOMP dword ptr [edx + 8]
    stateKernel_00444b14_00444b70:
        FNSTSW ax
    stateKernel_00444b14_00444b72:
        SAHF
    stateKernel_00444b14_00444b73:
        JBE stateKernel_00444b14_00444b87
    stateKernel_00444b14_00444b75:
        MOV dword ptr [ebp + 0x168], 0
    stateKernel_00444b14_00444b7f:
        MOV ecx, dword ptr [esi + 4]
    stateKernel_00444b14_00444b82:
        JMP stateKernel_00444b14_00444dae
    stateKernel_00444b14_00444b87:
        MOV ecx, ebx
    stateKernel_00444b14_00444b89:
        CALL aiPlayerVehicle
    stateKernel_00444b14_00444b8e:
        MOV ebx, eax
    stateKernel_00444b14_00444b90:
        MOV edi, dword ptr [esi + 4]
    stateKernel_00444b14_00444b93:
        MOV ebp, dword ptr [edi + 0xd0]
    stateKernel_00444b14_00444b99:
        FLD dword ptr [ebp + 0x168]
    stateKernel_00444b14_00444b9f:
        FMUL st(0), st(0)
    stateKernel_00444b14_00444ba1:
        FLD dword ptr [ebp + 0x16c]
    stateKernel_00444b14_00444ba7:
        FMUL st(0), st(0)
    stateKernel_00444b14_00444ba9:
        FADDP st(1), st(0)
    stateKernel_00444b14_00444bab:
        FLD dword ptr [ebp + 0x170]
    stateKernel_00444b14_00444bb1:
        FMUL st(0), st(0)
    stateKernel_00444b14_00444bb3:
        FADDP st(1), st(0)
    stateKernel_00444b14_00444bb5:
        FSQRT
    stateKernel_00444b14_00444bb7:
        FLD dword ptr [strategyLiteral_008f9dbc]
    stateKernel_00444b14_00444bbd:
        FLD dword ptr [ebx + 0x180]
    stateKernel_00444b14_00444bc3:
        FLD dword ptr [ebp + 0x180]
    stateKernel_00444b14_00444bc9:
        FSUBR st(0), st(1)
    stateKernel_00444b14_00444bcb:
        FMUL st(0), st(0)
    stateKernel_00444b14_00444bcd:
        FLD dword ptr [ebx + 0x184]
    stateKernel_00444b14_00444bd3:
        FLD dword ptr [ebp + 0x184]
    stateKernel_00444b14_00444bd9:
        FSUBR st(0), st(1)
    stateKernel_00444b14_00444bdb:
        FMUL st(0), st(0)
    stateKernel_00444b14_00444bdd:
        FADDP st(2), st(0)
    stateKernel_00444b14_00444bdf:
        FLD dword ptr [ebx + 0x188]
    stateKernel_00444b14_00444be5:
        FLD dword ptr [ebp + 0x188]
    stateKernel_00444b14_00444beb:
        FSUBR st(0), st(1)
    stateKernel_00444b14_00444bed:
        FMUL st(0), st(0)
    stateKernel_00444b14_00444bef:
        FADDP st(3), st(0)
    stateKernel_00444b14_00444bf1:
        FXCH st(2)
    stateKernel_00444b14_00444bf3:
        FSQRT
    stateKernel_00444b14_00444bf5:
        FSTP dword ptr [esp + 0x18]
    stateKernel_00444b14_00444bf9:
        FXCH st(4)
    stateKernel_00444b14_00444bfb:
        FCOM dword ptr [strategyLiteral_008f9dc0]
    stateKernel_00444b14_00444c01:
        FNSTSW ax
    stateKernel_00444b14_00444c03:
        SAHF
    stateKernel_00444b14_00444c04:
        JBE stateKernel_00444b14_00444c10
    stateKernel_00444b14_00444c06:
        FSTP st(3)
    stateKernel_00444b14_00444c08:
        FLD dword ptr [esp + 0x18]
    stateKernel_00444b14_00444c0c:
        FDIV st(0), st(3)
    stateKernel_00444b14_00444c0e:
        FXCH st(3)
    stateKernel_00444b14_00444c10:
        FSTP st(0)
    stateKernel_00444b14_00444c12:
        FLD dword ptr [ebx + 0x168]
    stateKernel_00444b14_00444c18:
        FMUL st(0), st(3)
    stateKernel_00444b14_00444c1a:
        FADDP st(2), st(0)
    stateKernel_00444b14_00444c1c:
        FLD dword ptr [ebx + 0x16c]
    stateKernel_00444b14_00444c22:
        FMUL st(0), st(3)
    stateKernel_00444b14_00444c24:
        FADDP st(4), st(0)
    stateKernel_00444b14_00444c26:
        FLD dword ptr [ebx + 0x170]
    stateKernel_00444b14_00444c2c:
        FMULP st(3), st(0)
    stateKernel_00444b14_00444c2e:
        FADDP st(2), st(0)
    stateKernel_00444b14_00444c30:
        FSTP dword ptr [esp + 4]
    stateKernel_00444b14_00444c34:
        LEA edx, [esp + 4]
    stateKernel_00444b14_00444c38:
        FXCH st(1)
    stateKernel_00444b14_00444c3a:
        FSTP dword ptr [esp + 8]
    stateKernel_00444b14_00444c3e:
        FSTP dword ptr [esp + 0xc]
    stateKernel_00444b14_00444c42:
        PUSH edx
    stateKernel_00444b14_00444c43:
        MOV ecx, dword ptr [edi + 0x134]
    stateKernel_00444b14_00444c49:
        CALL strategyTrackingPoint
    stateKernel_00444b14_00444c4e:
        MOV edx, dword ptr [esi + 4]
    stateKernel_00444b14_00444c51:
        MOV edi, dword ptr [edx + 0x134]
    stateKernel_00444b14_00444c57:
        MOV byte ptr [edi + 8], 1
    stateKernel_00444b14_00444c5b:
        FLD dword ptr [esp + 0x18]
    stateKernel_00444b14_00444c5f:
        FCOMP dword ptr [strategyLiteral_008f9dc4]
    stateKernel_00444b14_00444c65:
        FNSTSW ax
    stateKernel_00444b14_00444c67:
        SAHF
    stateKernel_00444b14_00444c68:
        JBE stateKernel_00444b14_00444da1
    stateKernel_00444b14_00444c6e:
        MOV edx, dword ptr [esi + 4]
    stateKernel_00444b14_00444c71:
        MOV edi, dword ptr [edx + 0xd0]
    stateKernel_00444b14_00444c77:
        FLD dword ptr [edi + 0x168]
    stateKernel_00444b14_00444c7d:
        FST dword ptr [esp + 0x1c]
    stateKernel_00444b14_00444c81:
        FLD dword ptr [edi + 0x16c]
    stateKernel_00444b14_00444c87:
        FXCH st(1)
    stateKernel_00444b14_00444c89:
        FMUL st(0), st(0)
    stateKernel_00444b14_00444c8b:
        FLD dword ptr [edi + 0x170]
    stateKernel_00444b14_00444c91:
        FLD st(2)
    stateKernel_00444b14_00444c93:
        FMUL st(0), st(0)
    stateKernel_00444b14_00444c95:
        FADDP st(2), st(0)
    stateKernel_00444b14_00444c97:
        FLD st(0)
    stateKernel_00444b14_00444c99:
        FMUL st(0), st(0)
    stateKernel_00444b14_00444c9b:
        FADDP st(2), st(0)
    stateKernel_00444b14_00444c9d:
        FXCH st(1)
    stateKernel_00444b14_00444c9f:
        FSQRT
    stateKernel_00444b14_00444ca1:
        FLD dword ptr [strategyLiteral_008f9dbc]
    stateKernel_00444b14_00444ca7:
        FCOM st(1)
    stateKernel_00444b14_00444ca9:
        FNSTSW ax
    stateKernel_00444b14_00444cab:
        SAHF
    stateKernel_00444b14_00444cac:
        JE stateKernel_00444b14_00444df1
    stateKernel_00444b14_00444cb2:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00444b14_00444cb6:
        FDIV st(0), st(2)
    stateKernel_00444b14_00444cb8:
        FXCH st(2)
    stateKernel_00444b14_00444cba:
        FDIV st(4), st(0)
    stateKernel_00444b14_00444cbc:
        FXCH st(2)
    stateKernel_00444b14_00444cbe:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_00444b14_00444cc2:
        FXCH st(1)
    stateKernel_00444b14_00444cc4:
        FDIVP st(2), st(0)
    stateKernel_00444b14_00444cc6:
        FLD dword ptr [ebx + 0x180]
    stateKernel_00444b14_00444ccc:
        FSUB dword ptr [ebp + 0x180]
    stateKernel_00444b14_00444cd2:
        FST dword ptr [esp + 0x18]
    stateKernel_00444b14_00444cd6:
        FMUL st(0), st(0)
    stateKernel_00444b14_00444cd8:
        FLD dword ptr [ebx + 0x184]
    stateKernel_00444b14_00444cde:
        FSUB dword ptr [ebp + 0x184]
    stateKernel_00444b14_00444ce4:
        FLD dword ptr [ebx + 0x188]
    stateKernel_00444b14_00444cea:
        FLD st(1)
    stateKernel_00444b14_00444cec:
        FMUL st(0), st(0)
    stateKernel_00444b14_00444cee:
        FXCH st(1)
    stateKernel_00444b14_00444cf0:
        FSUB dword ptr [ebp + 0x188]
    stateKernel_00444b14_00444cf6:
        FXCH st(1)
    stateKernel_00444b14_00444cf8:
        FADDP st(3), st(0)
    stateKernel_00444b14_00444cfa:
        FLD st(0)
    stateKernel_00444b14_00444cfc:
        FMUL st(0), st(0)
    stateKernel_00444b14_00444cfe:
        FADDP st(3), st(0)
    stateKernel_00444b14_00444d00:
        FXCH st(2)
    stateKernel_00444b14_00444d02:
        FSQRT
    stateKernel_00444b14_00444d04:
        FCOM st(3)
    stateKernel_00444b14_00444d06:
        FNSTSW ax
    stateKernel_00444b14_00444d08:
        SAHF
    stateKernel_00444b14_00444d09:
        JE stateKernel_00444b14_00444dd6
    stateKernel_00444b14_00444d0f:
        FSTP st(3)
    stateKernel_00444b14_00444d11:
        FLD dword ptr [esp + 0x18]
    stateKernel_00444b14_00444d15:
        FDIV st(0), st(3)
    stateKernel_00444b14_00444d17:
        FXCH st(1)
    stateKernel_00444b14_00444d19:
        FDIV st(0), st(3)
    stateKernel_00444b14_00444d1b:
        FXCH st(3)
    stateKernel_00444b14_00444d1d:
        FDIVP st(2), st(0)
    stateKernel_00444b14_00444d1f:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00444b14_00444d23:
        FMULP st(1), st(0)
    stateKernel_00444b14_00444d25:
        FXCH st(2)
    stateKernel_00444b14_00444d27:
        FMULP st(4), st(0)
    stateKernel_00444b14_00444d29:
        FXCH st(3)
    stateKernel_00444b14_00444d2b:
        FADDP st(1), st(0)
    stateKernel_00444b14_00444d2d:
        FXCH st(2)
    stateKernel_00444b14_00444d2f:
        FMULP st(1), st(0)
    stateKernel_00444b14_00444d31:
        FADDP st(1), st(0)
    stateKernel_00444b14_00444d33:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_00444b14_00444d37:
        FLD dword ptr [strategyLiteral_008f9dc8]
    stateKernel_00444b14_00444d3d:
        FSTP dword ptr [esp]
    stateKernel_00444b14_00444d40:
        CALL strategyCosFloat
    stateKernel_00444b14_00444d45:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00444b14_00444d49:
        FCOMPP
    stateKernel_00444b14_00444d4b:
        FNSTSW ax
    stateKernel_00444b14_00444d4d:
        SAHF
    stateKernel_00444b14_00444d4e:
        JBE stateKernel_00444b14_00444da1
    stateKernel_00444b14_00444d50:
        PUSH 8
    stateKernel_00444b14_00444d52:
        MOV ecx, edi
    stateKernel_00444b14_00444d54:
        CALL strategyZeroArgument
    stateKernel_00444b14_00444d59:
        MOVZX eax, al
    stateKernel_00444b14_00444d5c:
        TEST eax, eax
    stateKernel_00444b14_00444d5e:
        JE stateKernel_00444b14_00444d7a
    stateKernel_00444b14_00444d60:
        MOV eax, dword ptr [esi + 4]
    stateKernel_00444b14_00444d63:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_00444b14_00444d69:
        MOV dword ptr [edx + 0x2c], 8
    stateKernel_00444b14_00444d70:
        ADD esp, 0x20
    stateKernel_00444b14_00444d73:
        POP ebx
    stateKernel_00444b14_00444d74:
        POP ebp
    stateKernel_00444b14_00444d75:
        POP esi
    stateKernel_00444b14_00444d76:
        POP edi
    stateKernel_00444b14_00444d77:
        RET 4
    stateKernel_00444b14_00444d7a:
        MOV eax, dword ptr [esi + 4]
    stateKernel_00444b14_00444d7d:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_00444b14_00444d83:
        PUSH 9
    stateKernel_00444b14_00444d85:
        CALL strategyZeroArgument
    stateKernel_00444b14_00444d8a:
        MOVZX eax, al
    stateKernel_00444b14_00444d8d:
        TEST eax, eax
    stateKernel_00444b14_00444d8f:
        JE stateKernel_00444b14_00444da1
    stateKernel_00444b14_00444d91:
        MOV eax, dword ptr [esi + 4]
    stateKernel_00444b14_00444d94:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_00444b14_00444d9a:
        MOV dword ptr [edx + 0x2c], 9
    stateKernel_00444b14_00444da1:
        ADD esp, 0x20
    stateKernel_00444b14_00444da4:
        POP ebx
    stateKernel_00444b14_00444da5:
        POP ebp
    stateKernel_00444b14_00444da6:
        POP esi
    stateKernel_00444b14_00444da7:
        POP edi
    stateKernel_00444b14_00444da8:
        RET 4
    stateKernel_00444b14_00444dab:
        MOV ecx, dword ptr [esi + 4]
    stateKernel_00444b14_00444dae:
        CALL AIPlayerPathClearance
    stateKernel_00444b14_00444db3:
        ADD esp, -8
    stateKernel_00444b14_00444db6:
        MOV eax, dword ptr [esi + 4]
    stateKernel_00444b14_00444db9:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_00444b14_00444dbf:
        FSTP dword ptr [esp]
    stateKernel_00444b14_00444dc2:
        MOV byte ptr [esp + 4], 0
    stateKernel_00444b14_00444dc7:
        CALL strategyTrackingRoad
    stateKernel_00444b14_00444dcc:
        ADD esp, 0x20
    stateKernel_00444b14_00444dcf:
        POP ebx
    stateKernel_00444b14_00444dd0:
        POP ebp
    stateKernel_00444b14_00444dd1:
        POP esi
    stateKernel_00444b14_00444dd2:
        POP edi
    stateKernel_00444b14_00444dd3:
        RET 4
    stateKernel_00444b14_00444dd6:
        FSTP st(2)
    stateKernel_00444b14_00444dd8:
        FSTP st(0)
    stateKernel_00444b14_00444dda:
        FSTP st(0)
    stateKernel_00444b14_00444ddc:
        FLD dword ptr [strategyLiteral_008f9dbc]
    stateKernel_00444b14_00444de2:
        FLD dword ptr [strategyLiteral_008f9dbc]
    stateKernel_00444b14_00444de8:
        FXCH st(1)
    stateKernel_00444b14_00444dea:
        FXCH st(2)
    stateKernel_00444b14_00444dec:
        JMP stateKernel_00444b14_00444d1f
    stateKernel_00444b14_00444df1:
        FSTP st(1)
    stateKernel_00444b14_00444df3:
        FSTP st(2)
    stateKernel_00444b14_00444df5:
        FSTP st(0)
    stateKernel_00444b14_00444df7:
        FLD dword ptr [strategyLiteral_008f9dbc]
    stateKernel_00444b14_00444dfd:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_00444b14_00444e01:
        FLD dword ptr [strategyLiteral_008f9dbc]
    stateKernel_00444b14_00444e07:
        FLD dword ptr [strategyLiteral_008f9dbc]
    stateKernel_00444b14_00444e0d:
        FXCH st(1)
    stateKernel_00444b14_00444e0f:
        FXCH st(2)
    stateKernel_00444b14_00444e11:
        JMP stateKernel_00444b14_00444cc6
    }
}
__declspec(naked) float __fastcall stateKernel_00444e18(NativeAIStateStack*, void*) { //00444e18
    __asm {
    stateKernel_00444e18_00444e18:
        MOV eax, dword ptr [ecx + 4]
    stateKernel_00444e18_00444e1b:
        CMP dword ptr [eax + 0x168], 0
    stateKernel_00444e18_00444e22:
        JE stateKernel_00444e18_00444e2b
    stateKernel_00444e18_00444e24:
        FLD dword ptr [strategyLiteral_008f9dd0]
    stateKernel_00444e18_00444e2a:
        RET
    stateKernel_00444e18_00444e2b:
        FLD dword ptr [strategyLiteral_008f9dcc]
    stateKernel_00444e18_00444e31:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_0044dda8(NativeAIStateStack*, void*, float) { //0044dda8
    __asm {
    stateKernel_0044dda8_0044dda8:
        PUSH edi
    stateKernel_0044dda8_0044dda9:
        PUSH esi
    stateKernel_0044dda8_0044ddaa:
        PUSH ebx
    stateKernel_0044dda8_0044ddab:
        SUB esp, 0x38
    stateKernel_0044dda8_0044ddae:
        MOV ebx, ecx
    stateKernel_0044dda8_0044ddb0:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044ddb3:
        CALL AIPlayerPathClearance
    stateKernel_0044dda8_0044ddb8:
        ADD esp, -8
    stateKernel_0044dda8_0044ddbb:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044ddbe:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_0044dda8_0044ddc4:
        FSTP dword ptr [esp]
    stateKernel_0044dda8_0044ddc7:
        MOV byte ptr [esp + 4], 0
    stateKernel_0044dda8_0044ddcc:
        CALL strategyTrackingRoad
    stateKernel_0044dda8_0044ddd1:
        XOR esi, esi
    stateKernel_0044dda8_0044ddd3:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044ddd6:
        MOV edx, dword ptr [ecx + 0x14c]
    stateKernel_0044dda8_0044dddc:
        TEST edx, edx
    stateKernel_0044dda8_0044ddde:
        JE stateKernel_0044dda8_0044ddf8
    stateKernel_0044dda8_0044dde0:
        MOVZX eax, byte ptr [edx + 1]
    stateKernel_0044dda8_0044dde4:
        TEST eax, eax
    stateKernel_0044dda8_0044dde6:
        JE stateKernel_0044dda8_0044ddf6
    stateKernel_0044dda8_0044dde8:
        MOVZX eax, byte ptr [edx]
    stateKernel_0044dda8_0044ddeb:
        TEST eax, eax
    stateKernel_0044dda8_0044dded:
        JNE stateKernel_0044dda8_0044ddf6
    stateKernel_0044dda8_0044ddef:
        MOV esi, 1
    stateKernel_0044dda8_0044ddf4:
        JMP stateKernel_0044dda8_0044ddf8
    stateKernel_0044dda8_0044ddf6:
        XOR esi, esi
    stateKernel_0044dda8_0044ddf8:
        TEST esi, esi
    stateKernel_0044dda8_0044ddfa:
        JNE stateKernel_0044dda8_0044de04
    stateKernel_0044dda8_0044ddfc:
        FLD dword ptr [strategyLiteral_008fa000]
    stateKernel_0044dda8_0044de02:
        JMP stateKernel_0044dda8_0044de4b
    stateKernel_0044dda8_0044de04:
        MOV edi, dword ptr [ecx + 0xd0]
    stateKernel_0044dda8_0044de0a:
        FLD dword ptr [edi + 0x168]
    stateKernel_0044dda8_0044de10:
        FLD dword ptr [edi + 0x16c]
    stateKernel_0044dda8_0044de16:
        FXCH st(1)
    stateKernel_0044dda8_0044de18:
        FMUL st(0), st(0)
    stateKernel_0044dda8_0044de1a:
        FXCH st(1)
    stateKernel_0044dda8_0044de1c:
        FMUL st(0), st(0)
    stateKernel_0044dda8_0044de1e:
        FLD dword ptr [edi + 0x170]
    stateKernel_0044dda8_0044de24:
        FXCH st(1)
    stateKernel_0044dda8_0044de26:
        FADDP st(2), st(0)
    stateKernel_0044dda8_0044de28:
        FMUL st(0), st(0)
    stateKernel_0044dda8_0044de2a:
        FADDP st(1), st(0)
    stateKernel_0044dda8_0044de2c:
        FSQRT
    stateKernel_0044dda8_0044de2e:
        FLD dword ptr [strategyLiteral_008fa000]
    stateKernel_0044dda8_0044de34:
        FXCH st(1)
    stateKernel_0044dda8_0044de36:
        FCOMP dword ptr [edx + 8]
    stateKernel_0044dda8_0044de39:
        FNSTSW ax
    stateKernel_0044dda8_0044de3b:
        SAHF
    stateKernel_0044dda8_0044de3c:
        JBE stateKernel_0044dda8_0044de4b
    stateKernel_0044dda8_0044de3e:
        MOV edx, dword ptr [ecx + 0x134]
    stateKernel_0044dda8_0044de44:
        XOR eax, eax
    stateKernel_0044dda8_0044de46:
        MOV dword ptr [edx], eax
    stateKernel_0044dda8_0044de48:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044de4b:
        FLD dword ptr [ebx + 0x24]
    stateKernel_0044dda8_0044de4e:
        FCOM st(1)
    stateKernel_0044dda8_0044de50:
        FXCH st(1)
    stateKernel_0044dda8_0044de52:
        FSTP st(0)
    stateKernel_0044dda8_0044de54:
        FNSTSW ax
    stateKernel_0044dda8_0044de56:
        SAHF
    stateKernel_0044dda8_0044de57:
        JBE stateKernel_0044dda8_0044de62
    stateKernel_0044dda8_0044de59:
        FLD dword ptr [esp + 0x48]
    stateKernel_0044dda8_0044de5d:
        FSUBP st(1), st(0)
    stateKernel_0044dda8_0044de5f:
        FST dword ptr [ebx + 0x24]
    stateKernel_0044dda8_0044de62:
        FSTP st(0)
    stateKernel_0044dda8_0044de64:
        MOV ecx, dword ptr [ecx + 0xd0]
    stateKernel_0044dda8_0044de6a:
        CALL PhysicalVehicleDirectionNegative
    stateKernel_0044dda8_0044de6f:
        MOVZX eax, al
    stateKernel_0044dda8_0044de72:
        TEST eax, eax
    stateKernel_0044dda8_0044de74:
        JNE stateKernel_0044dda8_0044e2a5
    stateKernel_0044dda8_0044de7a:
        TEST esi, esi
    stateKernel_0044dda8_0044de7c:
        JE stateKernel_0044dda8_0044de90
    stateKernel_0044dda8_0044de7e:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044de81:
        MOV eax, dword ptr [edx + 0x134]
    stateKernel_0044dda8_0044de87:
        MOVZX eax, byte ptr [eax + 8]
    stateKernel_0044dda8_0044de8b:
        JMP stateKernel_0044dda8_0044e2b2
    stateKernel_0044dda8_0044de90:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044de93:
        MOV ecx, dword ptr [eax + 0x13c]
    stateKernel_0044dda8_0044de99:
        PUSH dword ptr [esp + 0x48]
    stateKernel_0044dda8_0044de9d:
        CALL AdvanceAIHandbrakeTurn
    stateKernel_0044dda8_0044dea2:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044dea5:
        MOV ecx, dword ptr [edx + 0x13c]
    stateKernel_0044dda8_0044deab:
        XOR esi, esi
    stateKernel_0044dda8_0044dead:
        FLD dword ptr [ecx + 8]
    stateKernel_0044dda8_0044deb0:
        MOV edi, 1
    stateKernel_0044dda8_0044deb5:
        FCOMP dword ptr [strategyLiteral_008fa000]
    stateKernel_0044dda8_0044debb:
        FNSTSW ax
    stateKernel_0044dda8_0044debd:
        SAHF
    stateKernel_0044dda8_0044debe:
        JNE stateKernel_0044dda8_0044dec2
    stateKernel_0044dda8_0044dec0:
        MOV edi, esi
    stateKernel_0044dda8_0044dec2:
        AND edi, 0xff
    stateKernel_0044dda8_0044dec8:
        TEST edi, edi
    stateKernel_0044dda8_0044deca:
        JNE stateKernel_0044dda8_0044e264
    stateKernel_0044dda8_0044ded0:
        XOR esi, esi
    stateKernel_0044dda8_0044ded2:
        MOV ecx, dword ptr [edx + 0x24]
    stateKernel_0044dda8_0044ded5:
        TEST ecx, ecx
    stateKernel_0044dda8_0044ded7:
        JE stateKernel_0044dda8_0044e18d
    stateKernel_0044dda8_0044dedd:
        MOV edi, dword ptr [edx + 8]
    stateKernel_0044dda8_0044dee0:
        FLD dword ptr [edi + 0x70]
    stateKernel_0044dda8_0044dee3:
        FCOMP dword ptr [strategyLiteral_008fa004]
    stateKernel_0044dda8_0044dee9:
        FNSTSW ax
    stateKernel_0044dda8_0044deeb:
        SAHF
    stateKernel_0044dda8_0044deec:
        JBE stateKernel_0044dda8_0044e18d
    stateKernel_0044dda8_0044def2:
        FLD dword ptr [edi + 0x168]
    stateKernel_0044dda8_0044def8:
        FMUL st(0), st(0)
    stateKernel_0044dda8_0044defa:
        FLD dword ptr [edi + 0x16c]
    stateKernel_0044dda8_0044df00:
        FMUL st(0), st(0)
    stateKernel_0044dda8_0044df02:
        FADDP st(1), st(0)
    stateKernel_0044dda8_0044df04:
        FLD dword ptr [edi + 0x170]
    stateKernel_0044dda8_0044df0a:
        FMUL st(0), st(0)
    stateKernel_0044dda8_0044df0c:
        FADDP st(1), st(0)
    stateKernel_0044dda8_0044df0e:
        PUSH edx
        MOV edx, dword ptr [strategyBrakeMaximumSpeed]
        FLD dword ptr [edx]
        POP edx
    stateKernel_0044dda8_0044df14:
        FMUL st(0), st(0)
    stateKernel_0044dda8_0044df16:
        FCOMPP
    stateKernel_0044dda8_0044df18:
        FNSTSW ax
    stateKernel_0044dda8_0044df1a:
        SAHF
    stateKernel_0044dda8_0044df1b:
        JAE stateKernel_0044dda8_0044e18d
    stateKernel_0044dda8_0044df21:
        ADD esp, -0xc
    stateKernel_0044dda8_0044df24:
        LEA eax, [esp + 0x18]
    stateKernel_0044dda8_0044df28:
        MOV edi, dword ptr [edx + 0x28]
    stateKernel_0044dda8_0044df2b:
        MOV dword ptr [esp], eax
    stateKernel_0044dda8_0044df2e:
        MOV dword ptr [esp + 4], edi
    stateKernel_0044dda8_0044df32:
        PUSH edx
        MOV edx, dword ptr [strategyBrakeLookupEnd]
        FLD dword ptr [edx]
        POP edx
    stateKernel_0044dda8_0044df38:
        FADD dword ptr [edx + 0x2c]
    stateKernel_0044dda8_0044df3b:
        FSTP dword ptr [esp + 8]
    stateKernel_0044dda8_0044df3f:
        CALL WriteGameCarPathPosition
    stateKernel_0044dda8_0044df44:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044df47:
        MOV edi, dword ptr [edx + 8]
    stateKernel_0044dda8_0044df4a:
        FLD dword ptr [edi + 0x70]
    stateKernel_0044dda8_0044df4d:
        FLD dword ptr [edi + 0x60]
    stateKernel_0044dda8_0044df50:
        FMUL st(0), st(1)
    stateKernel_0044dda8_0044df52:
        FST dword ptr [esp + 0x18]
    stateKernel_0044dda8_0044df56:
        FLD dword ptr [edi + 0x64]
    stateKernel_0044dda8_0044df59:
        FLD st(0)
    stateKernel_0044dda8_0044df5b:
        FMUL dword ptr [edi + 0x74]
    stateKernel_0044dda8_0044df5e:
        FST dword ptr [esp + 0x1c]
    stateKernel_0044dda8_0044df62:
        FLD dword ptr [edi + 0x6c]
    stateKernel_0044dda8_0044df65:
        FLD st(0)
    stateKernel_0044dda8_0044df67:
        FMUL dword ptr [edi + 0x7c]
    stateKernel_0044dda8_0044df6a:
        FST dword ptr [esp + 0x20]
    stateKernel_0044dda8_0044df6e:
        FLD dword ptr [edi + 0x80]
    stateKernel_0044dda8_0044df74:
        FMULP st(5), st(0)
    stateKernel_0044dda8_0044df76:
        FLD dword ptr [edi + 0x78]
    stateKernel_0044dda8_0044df79:
        FLD st(0)
    stateKernel_0044dda8_0044df7b:
        FMULP st(4), st(0)
    stateKernel_0044dda8_0044df7d:
        FXCH st(3)
    stateKernel_0044dda8_0044df7f:
        FADDP st(5), st(0)
    stateKernel_0044dda8_0044df81:
        FLD dword ptr [edi + 0x68]
    stateKernel_0044dda8_0044df84:
        FLD st(0)
    stateKernel_0044dda8_0044df86:
        FMULP st(2), st(0)
    stateKernel_0044dda8_0044df88:
        FXCH st(1)
    stateKernel_0044dda8_0044df8a:
        FADDP st(5), st(0)
    stateKernel_0044dda8_0044df8c:
        FMUL st(0), st(5)
    stateKernel_0044dda8_0044df8e:
        FMULP st(2), st(0)
    stateKernel_0044dda8_0044df90:
        FXCH st(1)
    stateKernel_0044dda8_0044df92:
        FSUBP st(3), st(0)
    stateKernel_0044dda8_0044df94:
        FLD st(1)
    stateKernel_0044dda8_0044df96:
        FMULP st(1), st(0)
    stateKernel_0044dda8_0044df98:
        FLD dword ptr [edi + 0x80]
    stateKernel_0044dda8_0044df9e:
        FMUL st(1), st(0)
    stateKernel_0044dda8_0044dfa0:
        FXCH st(1)
    stateKernel_0044dda8_0044dfa2:
        FSUBP st(3), st(0)
    stateKernel_0044dda8_0044dfa4:
        FLD dword ptr [edi + 0x74]
    stateKernel_0044dda8_0044dfa7:
        FLD st(0)
    stateKernel_0044dda8_0044dfa9:
        FLD st(5)
    stateKernel_0044dda8_0044dfab:
        FLD dword ptr [edi + 0x7c]
    stateKernel_0044dda8_0044dfae:
        FMUL st(2), st(0)
    stateKernel_0044dda8_0044dfb0:
        FXCH st(1)
    stateKernel_0044dda8_0044dfb2:
        FMUL st(0), st(4)
    stateKernel_0044dda8_0044dfb4:
        FXCH st(2)
    stateKernel_0044dda8_0044dfb6:
        FMUL dword ptr [edi + 0x60]
    stateKernel_0044dda8_0044dfb9:
        FSUBP st(6), st(0)
    stateKernel_0044dda8_0044dfbb:
        FLD st(0)
    stateKernel_0044dda8_0044dfbd:
        FMUL st(0), st(3)
    stateKernel_0044dda8_0044dfbf:
        FSUBP st(2), st(0)
    stateKernel_0044dda8_0044dfc1:
        FXCH st(1)
    stateKernel_0044dda8_0044dfc3:
        FDIV st(0), st(5)
    stateKernel_0044dda8_0044dfc5:
        FSTP dword ptr [esp + 0x24]
    stateKernel_0044dda8_0044dfc9:
        FXCH st(3)
    stateKernel_0044dda8_0044dfcb:
        FCHS
    stateKernel_0044dda8_0044dfcd:
        FMUL st(0), st(2)
    stateKernel_0044dda8_0044dfcf:
        FLD dword ptr [edi + 0x68]
    stateKernel_0044dda8_0044dfd2:
        FMUL st(4), st(0)
    stateKernel_0044dda8_0044dfd4:
        FXCH st(4)
    stateKernel_0044dda8_0044dfd6:
        FADDP st(1), st(0)
    stateKernel_0044dda8_0044dfd8:
        FDIV st(0), st(4)
    stateKernel_0044dda8_0044dfda:
        FXCH st(3)
    stateKernel_0044dda8_0044dfdc:
        FMUL st(5), st(0)
    stateKernel_0044dda8_0044dfde:
        FXCH st(3)
    stateKernel_0044dda8_0044dfe0:
        FSTP dword ptr [esp + 0x28]
    stateKernel_0044dda8_0044dfe4:
        FLD dword ptr [esp + 0x1c]
    stateKernel_0044dda8_0044dfe8:
        FSUBRP st(5), st(0)
    stateKernel_0044dda8_0044dfea:
        FXCH st(3)
    stateKernel_0044dda8_0044dfec:
        FDIV st(4), st(0)
    stateKernel_0044dda8_0044dfee:
        FXCH st(4)
    stateKernel_0044dda8_0044dff0:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_0044dda8_0044dff4:
        FLD dword ptr [edi + 0x6c]
    stateKernel_0044dda8_0044dff7:
        FLD st(0)
    stateKernel_0044dda8_0044dff9:
        FCHS
    stateKernel_0044dda8_0044dffb:
        FMUL st(0), st(2)
    stateKernel_0044dda8_0044dffd:
        FLD dword ptr [edi + 0x78]
    stateKernel_0044dda8_0044e000:
        FLD st(0)
    stateKernel_0044dda8_0044e002:
        FMUL st(0), st(6)
    stateKernel_0044dda8_0044e004:
        FADDP st(2), st(0)
    stateKernel_0044dda8_0044e006:
        FXCH st(1)
    stateKernel_0044dda8_0044e008:
        FDIV st(0), st(6)
    stateKernel_0044dda8_0044e00a:
        FLD st(1)
    stateKernel_0044dda8_0044e00c:
        FXCH st(1)
    stateKernel_0044dda8_0044e00e:
        FSTP dword ptr [esp + 0x2c]
    stateKernel_0044dda8_0044e012:
        FMUL st(0), st(4)
    stateKernel_0044dda8_0044e014:
        FXCH st(2)
    stateKernel_0044dda8_0044e016:
        FMUL st(4), st(0)
    stateKernel_0044dda8_0044e018:
        FLD dword ptr [edi + 0x60]
    stateKernel_0044dda8_0044e01b:
        FMUL st(4), st(0)
    stateKernel_0044dda8_0044e01d:
        FXCH st(3)
    stateKernel_0044dda8_0044e01f:
        FSUBP st(4), st(0)
    stateKernel_0044dda8_0044e021:
        FXCH st(3)
    stateKernel_0044dda8_0044e023:
        FDIV st(0), st(6)
    stateKernel_0044dda8_0044e025:
        FXCH st(2)
    stateKernel_0044dda8_0044e027:
        FCHS
    stateKernel_0044dda8_0044e029:
        FMUL st(5), st(0)
    stateKernel_0044dda8_0044e02b:
        FXCH st(4)
    stateKernel_0044dda8_0044e02d:
        FADDP st(5), st(0)
    stateKernel_0044dda8_0044e02f:
        FXCH st(4)
    stateKernel_0044dda8_0044e031:
        FDIV st(0), st(5)
    stateKernel_0044dda8_0044e033:
        FSTP dword ptr [esp + 0x30]
    stateKernel_0044dda8_0044e037:
        FLD dword ptr [edi + 0x70]
    stateKernel_0044dda8_0044e03a:
        FMUL st(0), st(4)
    stateKernel_0044dda8_0044e03c:
        FLD dword ptr [esp + 0x20]
    stateKernel_0044dda8_0044e040:
        FSUBRP st(1), st(0)
    stateKernel_0044dda8_0044e042:
        FDIV st(0), st(5)
    stateKernel_0044dda8_0044e044:
        FST dword ptr [esp + 0x20]
    stateKernel_0044dda8_0044e048:
        FXCH st(3)
    stateKernel_0044dda8_0044e04a:
        FMUL dword ptr [edi + 0x7c]
    stateKernel_0044dda8_0044e04d:
        FLD dword ptr [edi + 0x64]
    stateKernel_0044dda8_0044e050:
        FMUL st(5), st(0)
    stateKernel_0044dda8_0044e052:
        FXCH st(5)
    stateKernel_0044dda8_0044e054:
        FADDP st(1), st(0)
    stateKernel_0044dda8_0044e056:
        FDIV st(0), st(5)
    stateKernel_0044dda8_0044e058:
        FXCH st(4)
    stateKernel_0044dda8_0044e05a:
        FMULP st(2), st(0)
    stateKernel_0044dda8_0044e05c:
        FXCH st(3)
    stateKernel_0044dda8_0044e05e:
        FST dword ptr [esp + 0x34]
    stateKernel_0044dda8_0044e062:
        FLD dword ptr [esp + 0x18]
    stateKernel_0044dda8_0044e066:
        FSUBRP st(2), st(0)
    stateKernel_0044dda8_0044e068:
        FXCH st(4)
    stateKernel_0044dda8_0044e06a:
        FDIVP st(1), st(0)
    stateKernel_0044dda8_0044e06c:
        FLD dword ptr [edi + 0x8c]
    stateKernel_0044dda8_0044e072:
        FLD st(0)
    stateKernel_0044dda8_0044e074:
        FMULP st(3), st(0)
    stateKernel_0044dda8_0044e076:
        FLD dword ptr [edi + 0x88]
    stateKernel_0044dda8_0044e07c:
        FLD st(0)
    stateKernel_0044dda8_0044e07e:
        FLD dword ptr [esp + 0x2c]
    stateKernel_0044dda8_0044e082:
        FMUL st(1), st(0)
    stateKernel_0044dda8_0044e084:
        FXCH st(1)
    stateKernel_0044dda8_0044e086:
        FADDP st(5), st(0)
    stateKernel_0044dda8_0044e088:
        FXCH st(4)
    stateKernel_0044dda8_0044e08a:
        FCHS
    stateKernel_0044dda8_0044e08c:
        FLD dword ptr [esp + 0x24]
    stateKernel_0044dda8_0044e090:
        FCHS
    stateKernel_0044dda8_0044e092:
        FMUL dword ptr [edi + 0x84]
    stateKernel_0044dda8_0044e098:
        FADDP st(1), st(0)
    stateKernel_0044dda8_0044e09a:
        FLD st(2)
    stateKernel_0044dda8_0044e09c:
        FMULP st(7), st(0)
    stateKernel_0044dda8_0044e09e:
        FLD st(1)
    stateKernel_0044dda8_0044e0a0:
        FMUL st(0), st(6)
    stateKernel_0044dda8_0044e0a2:
        FADDP st(7), st(0)
    stateKernel_0044dda8_0044e0a4:
        FXCH st(6)
    stateKernel_0044dda8_0044e0a6:
        FCHS
    stateKernel_0044dda8_0044e0a8:
        FXCH st(2)
    stateKernel_0044dda8_0044e0aa:
        FMUL st(0), st(3)
    stateKernel_0044dda8_0044e0ac:
        FLD dword ptr [esp + 0x28]
    stateKernel_0044dda8_0044e0b0:
        FCHS
    stateKernel_0044dda8_0044e0b2:
        FMUL dword ptr [edi + 0x84]
    stateKernel_0044dda8_0044e0b8:
        FADDP st(3), st(0)
    stateKernel_0044dda8_0044e0ba:
        FLD dword ptr [esp + 0x30]
    stateKernel_0044dda8_0044e0be:
        FMUL st(2), st(0)
    stateKernel_0044dda8_0044e0c0:
        FXCH st(2)
    stateKernel_0044dda8_0044e0c2:
        FADDP st(1), st(0)
    stateKernel_0044dda8_0044e0c4:
        FCHS
    stateKernel_0044dda8_0044e0c6:
        FLD dword ptr [esp + 0x1c]
    stateKernel_0044dda8_0044e0ca:
        FCHS
    stateKernel_0044dda8_0044e0cc:
        FMUL dword ptr [edi + 0x84]
    stateKernel_0044dda8_0044e0d2:
        FADDP st(1), st(0)
    stateKernel_0044dda8_0044e0d4:
        FLD dword ptr [esp + 0x14]
    stateKernel_0044dda8_0044e0d8:
        FMUL dword ptr [esp + 0x20]
    stateKernel_0044dda8_0044e0dc:
        FADDP st(7), st(0)
    stateKernel_0044dda8_0044e0de:
        FLD dword ptr [esp + 0x10]
    stateKernel_0044dda8_0044e0e2:
        FMULP st(5), st(0)
    stateKernel_0044dda8_0044e0e4:
        FXCH st(4)
    stateKernel_0044dda8_0044e0e6:
        FADDP st(6), st(0)
    stateKernel_0044dda8_0044e0e8:
        FLD dword ptr [esp + 0xc]
    stateKernel_0044dda8_0044e0ec:
        FMUL dword ptr [esp + 0x24]
    stateKernel_0044dda8_0044e0f0:
        FADDP st(6), st(0)
    stateKernel_0044dda8_0044e0f2:
        FXCH st(5)
    stateKernel_0044dda8_0044e0f4:
        FST dword ptr [esp]
    stateKernel_0044dda8_0044e0f7:
        FLD dword ptr [esp + 0x14]
    stateKernel_0044dda8_0044e0fb:
        FXCH st(1)
    stateKernel_0044dda8_0044e0fd:
        FABS
    stateKernel_0044dda8_0044e0ff:
        FXCH st(1)
    stateKernel_0044dda8_0044e101:
        FMUL dword ptr [esp + 0x34]
    stateKernel_0044dda8_0044e105:
        FADDP st(2), st(0)
    stateKernel_0044dda8_0044e107:
        FLD dword ptr [esp + 0x10]
    stateKernel_0044dda8_0044e10b:
        FMULP st(5), st(0)
    stateKernel_0044dda8_0044e10d:
        FXCH st(4)
    stateKernel_0044dda8_0044e10f:
        FADDP st(1), st(0)
    stateKernel_0044dda8_0044e111:
        FLD dword ptr [esp + 0xc]
    stateKernel_0044dda8_0044e115:
        FMUL dword ptr [esp + 0x28]
    stateKernel_0044dda8_0044e119:
        FADDP st(1), st(0)
    stateKernel_0044dda8_0044e11b:
        FSTP dword ptr [esp + 4]
    stateKernel_0044dda8_0044e11f:
        FLD dword ptr [esp + 0x14]
    stateKernel_0044dda8_0044e123:
        FMULP st(1), st(0)
    stateKernel_0044dda8_0044e125:
        FADDP st(1), st(0)
    stateKernel_0044dda8_0044e127:
        FLD dword ptr [esp + 0x10]
    stateKernel_0044dda8_0044e12b:
        FMULP st(3), st(0)
    stateKernel_0044dda8_0044e12d:
        FADDP st(2), st(0)
    stateKernel_0044dda8_0044e12f:
        FLD dword ptr [esp + 0xc]
    stateKernel_0044dda8_0044e133:
        FMUL dword ptr [esp + 0x1c]
    stateKernel_0044dda8_0044e137:
        FADDP st(2), st(0)
    stateKernel_0044dda8_0044e139:
        FXCH st(1)
    stateKernel_0044dda8_0044e13b:
        FSTP dword ptr [esp + 8]
    stateKernel_0044dda8_0044e13f:
        MOV eax, dword ptr [esp]
    stateKernel_0044dda8_0044e142:
        MOV dword ptr [esp + 0xc], eax
    stateKernel_0044dda8_0044e146:
        MOV eax, dword ptr [esp + 4]
    stateKernel_0044dda8_0044e14a:
        MOV dword ptr [esp + 0x10], eax
    stateKernel_0044dda8_0044e14e:
        MOV eax, dword ptr [esp + 8]
    stateKernel_0044dda8_0044e152:
        MOV dword ptr [esp + 0x14], eax
    stateKernel_0044dda8_0044e156:
        PUSH edx
        MOV edx, dword ptr [strategyBrakeLookupStart]
        FCOMP dword ptr [edx]
        POP edx
    stateKernel_0044dda8_0044e15c:
        FNSTSW ax
    stateKernel_0044dda8_0044e15e:
        SAHF
    stateKernel_0044dda8_0044e15f:
        JBE stateKernel_0044dda8_0044e18a
    stateKernel_0044dda8_0044e161:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044e164:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_0044dda8_0044e16a:
        MOV dword ptr [edx], 0
    stateKernel_0044dda8_0044e170:
        MOV esi, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044e173:
        MOV edi, dword ptr [esi + 0x134]
    stateKernel_0044dda8_0044e179:
        MOV dword ptr [edi + 4], 0x3e99999a
    stateKernel_0044dda8_0044e180:
        MOV esi, 1
    stateKernel_0044dda8_0044e185:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044e188:
        JMP stateKernel_0044dda8_0044e18d
    stateKernel_0044dda8_0044e18a:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044e18d:
        MOVZX eax, byte ptr [ebx + 0x20]
    stateKernel_0044dda8_0044e191:
        TEST eax, eax
    stateKernel_0044dda8_0044e193:
        JE stateKernel_0044dda8_0044e19d
    stateKernel_0044dda8_0044e195:
        FLD dword ptr [strategyLiteral_008fa010]
    stateKernel_0044dda8_0044e19b:
        JMP stateKernel_0044dda8_0044e1a3
    stateKernel_0044dda8_0044e19d:
        FLD dword ptr [strategyLiteral_008fa00c]
    stateKernel_0044dda8_0044e1a3:
        MOV edi, dword ptr [edx + 0xd0]
    stateKernel_0044dda8_0044e1a9:
        XOR ecx, ecx
    stateKernel_0044dda8_0044e1ab:
        PUSH edx
        MOV edx, dword ptr [strategyCell9315e0]
        FMUL dword ptr [edx]
        POP edx
    stateKernel_0044dda8_0044e1b1:
        FCOMP dword ptr [edi + 0x610]
    stateKernel_0044dda8_0044e1b7:
        FNSTSW ax
    stateKernel_0044dda8_0044e1b9:
        SAHF
    stateKernel_0044dda8_0044e1ba:
        MOV eax, 1
    stateKernel_0044dda8_0044e1bf:
        JB stateKernel_0044dda8_0044e1c3
    stateKernel_0044dda8_0044e1c1:
        MOV eax, ecx
    stateKernel_0044dda8_0044e1c3:
        MOVZX eax, al
    stateKernel_0044dda8_0044e1c6:
        TEST esi, esi
    stateKernel_0044dda8_0044e1c8:
        JNE stateKernel_0044dda8_0044e258
    stateKernel_0044dda8_0044e1ce:
        TEST eax, eax
    stateKernel_0044dda8_0044e1d0:
        JNE stateKernel_0044dda8_0044e1e1
    stateKernel_0044dda8_0044e1d2:
        MOV eax, dword ptr [edx + 0x134]
    stateKernel_0044dda8_0044e1d8:
        MOVZX eax, byte ptr [eax + 8]
    stateKernel_0044dda8_0044e1dc:
        JMP stateKernel_0044dda8_0044e2b2
    stateKernel_0044dda8_0044e1e1:
        CALL aiLocalPlayer
    stateKernel_0044dda8_0044e1e6:
        CMP dword ptr [eax + 0x94], 0
    stateKernel_0044dda8_0044e1ed:
        JE stateKernel_0044dda8_0044e249
    stateKernel_0044dda8_0044e1ef:
        CALL aiLocalPlayer
    stateKernel_0044dda8_0044e1f4:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044e1f7:
        MOV esi, dword ptr [eax + 0x94]
    stateKernel_0044dda8_0044e1fd:
        XOR edi, edi
    stateKernel_0044dda8_0044e1ff:
        FLD dword ptr [edx + 0x90]
    stateKernel_0044dda8_0044e205:
        FSUB dword ptr [esi + 0x90]
    stateKernel_0044dda8_0044e20b:
        FCOMP dword ptr [ebx + 0x28]
    stateKernel_0044dda8_0044e20e:
        FNSTSW ax
    stateKernel_0044dda8_0044e210:
        SAHF
    stateKernel_0044dda8_0044e211:
        MOV esi, 1
    stateKernel_0044dda8_0044e216:
        JB stateKernel_0044dda8_0044e21a
    stateKernel_0044dda8_0044e218:
        MOV esi, edi
    stateKernel_0044dda8_0044e21a:
        AND esi, 0xff
    stateKernel_0044dda8_0044e220:
        MOV edi, dword ptr [edx + 0x134]
    stateKernel_0044dda8_0044e226:
        MOVZX eax, byte ptr [edi + 8]
    stateKernel_0044dda8_0044e22a:
        TEST eax, eax
    stateKernel_0044dda8_0044e22c:
        JNE stateKernel_0044dda8_0044e2b2
    stateKernel_0044dda8_0044e232:
        TEST esi, esi
    stateKernel_0044dda8_0044e234:
        JE stateKernel_0044dda8_0044e2b2
    stateKernel_0044dda8_0044e236:
        MOV byte ptr [edi + 8], 1
    stateKernel_0044dda8_0044e23a:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044e23d:
        MOV eax, dword ptr [edx + 0x134]
    stateKernel_0044dda8_0044e243:
        MOVZX eax, byte ptr [eax + 8]
    stateKernel_0044dda8_0044e247:
        JMP stateKernel_0044dda8_0044e2b2
    stateKernel_0044dda8_0044e249:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044e24c:
        MOV eax, dword ptr [edx + 0x134]
    stateKernel_0044dda8_0044e252:
        MOVZX eax, byte ptr [eax + 8]
    stateKernel_0044dda8_0044e256:
        JMP stateKernel_0044dda8_0044e2b2
    stateKernel_0044dda8_0044e258:
        MOV eax, dword ptr [edx + 0x134]
    stateKernel_0044dda8_0044e25e:
        MOVZX eax, byte ptr [eax + 8]
    stateKernel_0044dda8_0044e262:
        JMP stateKernel_0044dda8_0044e2b2
    stateKernel_0044dda8_0044e264:
        FLD dword ptr [ecx + 0x10]
    stateKernel_0044dda8_0044e267:
        FLD dword ptr [ecx + 0x84]
    stateKernel_0044dda8_0044e26d:
        FCOM st(1)
    stateKernel_0044dda8_0044e26f:
        FNSTSW ax
    stateKernel_0044dda8_0044e271:
        SAHF
    stateKernel_0044dda8_0044e272:
        JAE stateKernel_0044dda8_0044e278
    stateKernel_0044dda8_0044e274:
        FSTP st(1)
    stateKernel_0044dda8_0044e276:
        JMP stateKernel_0044dda8_0044e287
    stateKernel_0044dda8_0044e278:
        FCHS
    stateKernel_0044dda8_0044e27a:
        FCOM st(1)
    stateKernel_0044dda8_0044e27c:
        FNSTSW ax
    stateKernel_0044dda8_0044e27e:
        SAHF
    stateKernel_0044dda8_0044e27f:
        FXCH st(1)
    stateKernel_0044dda8_0044e281:
        JA stateKernel_0044dda8_0044e285
    stateKernel_0044dda8_0044e283:
        FST st(1)
    stateKernel_0044dda8_0044e285:
        FSTP st(0)
    stateKernel_0044dda8_0044e287:
        PUSH edi
    stateKernel_0044dda8_0044e288:
        MOV ecx, dword ptr [edx + 0x134]
    stateKernel_0044dda8_0044e28e:
        FSTP dword ptr [esp]
    stateKernel_0044dda8_0044e291:
        CALL strategyTrackingTurn
    stateKernel_0044dda8_0044e296:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044e299:
        MOV eax, dword ptr [edx + 0x134]
    stateKernel_0044dda8_0044e29f:
        MOVZX eax, byte ptr [eax + 8]
    stateKernel_0044dda8_0044e2a3:
        JMP stateKernel_0044dda8_0044e2b2
    stateKernel_0044dda8_0044e2a5:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044e2a8:
        MOV eax, dword ptr [edx + 0x134]
    stateKernel_0044dda8_0044e2ae:
        MOVZX eax, byte ptr [eax + 8]
    stateKernel_0044dda8_0044e2b2:
        MOV byte ptr [ebx + 0x20], al
    stateKernel_0044dda8_0044e2b5:
        MOV eax, dword ptr [edx + 0x140]
    stateKernel_0044dda8_0044e2bb:
        MOVZX esi, byte ptr [eax]
    stateKernel_0044dda8_0044e2be:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_0044dda8_0044e2c4:
        CALL PhysicalVehicleDirectionNegative
    stateKernel_0044dda8_0044e2c9:
        MOVZX eax, al
    stateKernel_0044dda8_0044e2cc:
        CMP esi, eax
    stateKernel_0044dda8_0044e2ce:
        JE stateKernel_0044dda8_0044e2de
    stateKernel_0044dda8_0044e2d0:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_0044dda8_0044e2d3:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_0044dda8_0044e2d9:
        CALL ReversePhysicalVehicleDirection
    stateKernel_0044dda8_0044e2de:
        ADD esp, 0x38
    stateKernel_0044dda8_0044e2e1:
        POP ebx
    stateKernel_0044dda8_0044e2e2:
        POP esi
    stateKernel_0044dda8_0044e2e3:
        POP edi
    stateKernel_0044dda8_0044e2e4:
        RET 4
    }
}
__declspec(naked) void __fastcall stateKernel_0044e2e8(NativeAIStateStack*, void*) { //0044e2e8
    __asm {
    stateKernel_0044e2e8_0044e2e8:
        PUSH ebx
    stateKernel_0044e2e8_0044e2e9:
        MOV ebx, ecx
    stateKernel_0044e2e8_0044e2eb:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_0044e2e8_0044e2ee:
        MOV ecx, dword ptr [eax + 0x13c]
    stateKernel_0044e2e8_0044e2f4:
        CALL ResetAIHandbrakeSamples
    stateKernel_0044e2e8_0044e2f9:
        XOR eax, eax
    stateKernel_0044e2e8_0044e2fb:
        MOV byte ptr [ebx + 0x20], al
    stateKernel_0044e2e8_0044e2fe:
        MOV dword ptr [ebx + 0x24], eax
    stateKernel_0044e2e8_0044e301:
        POP ebx
    stateKernel_0044e2e8_0044e302:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_0044e304(NativeAIStateStack*, void*) { //0044e304
    __asm {
    stateKernel_0044e304_0044e304:
        PUSH ebp
    stateKernel_0044e304_0044e305:
        MOV ebp, ecx
    stateKernel_0044e304_0044e307:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044e304_0044e30a:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_0044e304_0044e310:
        CALL PhysicalVehicleDirectionNegative
    stateKernel_0044e304_0044e315:
        MOVZX eax, al
    stateKernel_0044e304_0044e318:
        TEST eax, eax
    stateKernel_0044e304_0044e31a:
        JE stateKernel_0044e304_0044e32a
    stateKernel_0044e304_0044e31c:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044e304_0044e31f:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_0044e304_0044e325:
        CALL ReversePhysicalVehicleDirection
    stateKernel_0044e304_0044e32a:
        POP ebp
    stateKernel_0044e304_0044e32b:
        RET
    }
}
__declspec(naked) float __fastcall stateKernel_0044e32c(NativeAIStateStack*, void*) { //0044e32c
    __asm {
    stateKernel_0044e32c_0044e32c:
        MOV edx, dword ptr [ecx + 4]
    stateKernel_0044e32c_0044e32f:
        FLD dword ptr [edx + 0xc4]
    stateKernel_0044e32c_0044e335:
        FCOMP dword ptr [strategyLiteral_008fa018]
    stateKernel_0044e32c_0044e33b:
        FNSTSW ax
    stateKernel_0044e32c_0044e33d:
        SAHF
    stateKernel_0044e32c_0044e33e:
        JAE stateKernel_0044e32c_0044e347
    stateKernel_0044e32c_0044e340:
        FLD dword ptr [strategyLiteral_008fa024]
    stateKernel_0044e32c_0044e346:
        RET
    stateKernel_0044e32c_0044e347:
        MOV eax, dword ptr [edx + 0x140]
    stateKernel_0044e32c_0044e34d:
        MOVZX edx, byte ptr [eax]
    stateKernel_0044e32c_0044e350:
        TEST edx, edx
    stateKernel_0044e32c_0044e352:
        JE stateKernel_0044e32c_0044e35b
    stateKernel_0044e32c_0044e354:
        FLD dword ptr [strategyLiteral_008fa020]
    stateKernel_0044e32c_0044e35a:
        RET
    stateKernel_0044e32c_0044e35b:
        FLD dword ptr [strategyLiteral_008fa01c]
    stateKernel_0044e32c_0044e361:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_0044e364(NativeAIStateStack*, void*, float) { //0044e364
    __asm {
    stateKernel_0044e364_0044e364:
        PUSH ebp
    stateKernel_0044e364_0044e365:
        SUB esp, 0x2c
    stateKernel_0044e364_0044e368:
        MOV ebp, ecx
    stateKernel_0044e364_0044e36a:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044e364_0044e36d:
        CALL AIPlayerPathClearance
    stateKernel_0044e364_0044e372:
        ADD esp, -8
    stateKernel_0044e364_0044e375:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044e364_0044e378:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_0044e364_0044e37e:
        FSTP dword ptr [esp]
    stateKernel_0044e364_0044e381:
        MOV byte ptr [esp + 4], 0
    stateKernel_0044e364_0044e386:
        CALL strategyTrackingRoad
    stateKernel_0044e364_0044e38b:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_0044e364_0044e38e:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_0044e364_0044e394:
        MOVZX eax, byte ptr [ecx + 0x5ac]
    stateKernel_0044e364_0044e39b:
        TEST eax, eax
    stateKernel_0044e364_0044e39d:
        JE stateKernel_0044e364_0044e493
    stateKernel_0044e364_0044e3a3:
        MOV edx, dword ptr [edx + 8]
    stateKernel_0044e364_0044e3a6:
        FLD dword ptr [edx + 0x78]
    stateKernel_0044e364_0044e3a9:
        FLD dword ptr [edx + 0x7c]
    stateKernel_0044e364_0044e3ac:
        FXCH st(1)
    stateKernel_0044e364_0044e3ae:
        FMUL st(0), st(0)
    stateKernel_0044e364_0044e3b0:
        FLD dword ptr [edx + 0x80]
    stateKernel_0044e364_0044e3b6:
        FMUL st(0), st(0)
    stateKernel_0044e364_0044e3b8:
        FADDP st(1), st(0)
    stateKernel_0044e364_0044e3ba:
        FSQRT
    stateKernel_0044e364_0044e3bc:
        FCOM dword ptr [strategyLiteral_008fa030]
    stateKernel_0044e364_0044e3c2:
        FNSTSW ax
    stateKernel_0044e364_0044e3c4:
        SAHF
    stateKernel_0044e364_0044e3c5:
        JA stateKernel_0044e364_0044e3ec
    stateKernel_0044e364_0044e3c7:
        FSTP st(0)
    stateKernel_0044e364_0044e3c9:
        FCOMP dword ptr [strategyLiteral_008fa02c]
    stateKernel_0044e364_0044e3cf:
        FNSTSW ax
    stateKernel_0044e364_0044e3d1:
        SAHF
    stateKernel_0044e364_0044e3d2:
        JBE stateKernel_0044e364_0044e3e0
    stateKernel_0044e364_0044e3d4:
        FLD dword ptr [strategyLiteral_008fa038]
    stateKernel_0044e364_0044e3da:
        FSTP dword ptr [esp + 8]
    stateKernel_0044e364_0044e3de:
        JMP stateKernel_0044e364_0044e3f2
    stateKernel_0044e364_0044e3e0:
        FLD dword ptr [strategyLiteral_008fa034]
    stateKernel_0044e364_0044e3e6:
        FSTP dword ptr [esp + 8]
    stateKernel_0044e364_0044e3ea:
        JMP stateKernel_0044e364_0044e3f2
    stateKernel_0044e364_0044e3ec:
        FPATAN
    stateKernel_0044e364_0044e3ee:
        FSTP dword ptr [esp + 8]
    stateKernel_0044e364_0044e3f2:
        FLD dword ptr [esp + 8]
    stateKernel_0044e364_0044e3f6:
        FCHS
    stateKernel_0044e364_0044e3f8:
        FSTP dword ptr [esp + 8]
    stateKernel_0044e364_0044e3fc:
        FLD dword ptr [edx + 0x60]
    stateKernel_0044e364_0044e3ff:
        FLD dword ptr [edx + 0x64]
    stateKernel_0044e364_0044e402:
        FXCH st(1)
    stateKernel_0044e364_0044e404:
        FMUL st(0), st(0)
    stateKernel_0044e364_0044e406:
        FLD dword ptr [edx + 0x68]
    stateKernel_0044e364_0044e409:
        FMUL st(0), st(0)
    stateKernel_0044e364_0044e40b:
        FADDP st(1), st(0)
    stateKernel_0044e364_0044e40d:
        FSQRT
    stateKernel_0044e364_0044e40f:
        FCOM dword ptr [strategyLiteral_008fa030]
    stateKernel_0044e364_0044e415:
        FNSTSW ax
    stateKernel_0044e364_0044e417:
        SAHF
    stateKernel_0044e364_0044e418:
        JA stateKernel_0044e364_0044e437
    stateKernel_0044e364_0044e41a:
        FSTP st(0)
    stateKernel_0044e364_0044e41c:
        FCOMP dword ptr [strategyLiteral_008fa02c]
    stateKernel_0044e364_0044e422:
        FNSTSW ax
    stateKernel_0044e364_0044e424:
        SAHF
    stateKernel_0044e364_0044e425:
        JBE stateKernel_0044e364_0044e42f
    stateKernel_0044e364_0044e427:
        FLD dword ptr [strategyLiteral_008fa038]
    stateKernel_0044e364_0044e42d:
        JMP stateKernel_0044e364_0044e439
    stateKernel_0044e364_0044e42f:
        FLD dword ptr [strategyLiteral_008fa034]
    stateKernel_0044e364_0044e435:
        JMP stateKernel_0044e364_0044e439
    stateKernel_0044e364_0044e437:
        FPATAN
    stateKernel_0044e364_0044e439:
        FLD dword ptr [esp + 8]
    stateKernel_0044e364_0044e43d:
        FABS
    stateKernel_0044e364_0044e43f:
        FLD dword ptr [strategyLiteral_008fa03c]
    stateKernel_0044e364_0044e445:
        FXCH st(1)
    stateKernel_0044e364_0044e447:
        FCOMP st(1)
    stateKernel_0044e364_0044e449:
        FNSTSW ax
    stateKernel_0044e364_0044e44b:
        SAHF
    stateKernel_0044e364_0044e44c:
        JAE stateKernel_0044e364_0044e466
    stateKernel_0044e364_0044e44e:
        FXCH st(1)
    stateKernel_0044e364_0044e450:
        FABS
    stateKernel_0044e364_0044e452:
        FCOM st(1)
    stateKernel_0044e364_0044e454:
        FNSTSW ax
    stateKernel_0044e364_0044e456:
        SAHF
    stateKernel_0044e364_0044e457:
        FXCH st(1)
    stateKernel_0044e364_0044e459:
        JAE stateKernel_0044e364_0044e466
    stateKernel_0044e364_0044e45b:
        FSTP st(1)
    stateKernel_0044e364_0044e45d:
        FSTP st(0)
    stateKernel_0044e364_0044e45f:
        ADD esp, 0x2c
    stateKernel_0044e364_0044e462:
        POP ebp
    stateKernel_0044e364_0044e463:
        RET 4
    stateKernel_0044e364_0044e466:
        FSTP st(0)
    stateKernel_0044e364_0044e468:
        FSTP st(0)
    stateKernel_0044e364_0044e46a:
        PUSH 7
    stateKernel_0044e364_0044e46c:
        CALL strategyZeroArgument
    stateKernel_0044e364_0044e471:
        MOVZX eax, al
    stateKernel_0044e364_0044e474:
        TEST eax, eax
    stateKernel_0044e364_0044e476:
        JE stateKernel_0044e364_0044e67c
    stateKernel_0044e364_0044e47c:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044e364_0044e47f:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_0044e364_0044e485:
        MOV dword ptr [edx + 0x2c], 7
    stateKernel_0044e364_0044e48c:
        ADD esp, 0x2c
    stateKernel_0044e364_0044e48f:
        POP ebp
    stateKernel_0044e364_0044e490:
        RET 4
    stateKernel_0044e364_0044e493:
        MOV edx, dword ptr [edx + 8]
    stateKernel_0044e364_0044e496:
        FLD dword ptr [edx + 0x70]
    stateKernel_0044e364_0044e499:
        FCOM dword ptr [strategyLiteral_008fa028]
    stateKernel_0044e364_0044e49f:
        FNSTSW ax
    stateKernel_0044e364_0044e4a1:
        SAHF
    stateKernel_0044e364_0044e4a2:
        JAE stateKernel_0044e364_0044e670
    stateKernel_0044e364_0044e4a8:
        FSTP st(0)
    stateKernel_0044e364_0044e4aa:
        FLD dword ptr [edx + 0x70]
    stateKernel_0044e364_0044e4ad:
        FLD dword ptr [edx + 0x60]
    stateKernel_0044e364_0044e4b0:
        FMUL st(0), st(1)
    stateKernel_0044e364_0044e4b2:
        FST dword ptr [esp + 8]
    stateKernel_0044e364_0044e4b6:
        FLD dword ptr [edx + 0x64]
    stateKernel_0044e364_0044e4b9:
        FLD st(0)
    stateKernel_0044e364_0044e4bb:
        FMUL dword ptr [edx + 0x74]
    stateKernel_0044e364_0044e4be:
        FST dword ptr [esp + 0xc]
    stateKernel_0044e364_0044e4c2:
        FLD dword ptr [edx + 0x6c]
    stateKernel_0044e364_0044e4c5:
        FLD st(0)
    stateKernel_0044e364_0044e4c7:
        FMUL dword ptr [edx + 0x7c]
    stateKernel_0044e364_0044e4ca:
        FST dword ptr [esp + 0x10]
    stateKernel_0044e364_0044e4ce:
        FLD dword ptr [edx + 0x80]
    stateKernel_0044e364_0044e4d4:
        FMULP st(5), st(0)
    stateKernel_0044e364_0044e4d6:
        FLD dword ptr [edx + 0x78]
    stateKernel_0044e364_0044e4d9:
        FLD st(0)
    stateKernel_0044e364_0044e4db:
        FMULP st(4), st(0)
    stateKernel_0044e364_0044e4dd:
        FXCH st(3)
    stateKernel_0044e364_0044e4df:
        FADDP st(5), st(0)
    stateKernel_0044e364_0044e4e1:
        FLD dword ptr [edx + 0x68]
    stateKernel_0044e364_0044e4e4:
        FLD st(0)
    stateKernel_0044e364_0044e4e6:
        FMULP st(2), st(0)
    stateKernel_0044e364_0044e4e8:
        FXCH st(1)
    stateKernel_0044e364_0044e4ea:
        FADDP st(5), st(0)
    stateKernel_0044e364_0044e4ec:
        FMUL st(0), st(5)
    stateKernel_0044e364_0044e4ee:
        FMULP st(2), st(0)
    stateKernel_0044e364_0044e4f0:
        FXCH st(1)
    stateKernel_0044e364_0044e4f2:
        FSUBP st(3), st(0)
    stateKernel_0044e364_0044e4f4:
        FLD st(1)
    stateKernel_0044e364_0044e4f6:
        FMULP st(1), st(0)
    stateKernel_0044e364_0044e4f8:
        FLD dword ptr [edx + 0x80]
    stateKernel_0044e364_0044e4fe:
        FMUL st(1), st(0)
    stateKernel_0044e364_0044e500:
        FXCH st(1)
    stateKernel_0044e364_0044e502:
        FSUBP st(3), st(0)
    stateKernel_0044e364_0044e504:
        FLD dword ptr [edx + 0x74]
    stateKernel_0044e364_0044e507:
        FLD st(0)
    stateKernel_0044e364_0044e509:
        FLD st(5)
    stateKernel_0044e364_0044e50b:
        FLD dword ptr [edx + 0x7c]
    stateKernel_0044e364_0044e50e:
        FMUL st(2), st(0)
    stateKernel_0044e364_0044e510:
        FXCH st(1)
    stateKernel_0044e364_0044e512:
        FMUL st(0), st(4)
    stateKernel_0044e364_0044e514:
        FXCH st(2)
    stateKernel_0044e364_0044e516:
        FMUL dword ptr [edx + 0x60]
    stateKernel_0044e364_0044e519:
        FSUBP st(6), st(0)
    stateKernel_0044e364_0044e51b:
        FLD st(0)
    stateKernel_0044e364_0044e51d:
        FMUL st(0), st(3)
    stateKernel_0044e364_0044e51f:
        FSUBP st(2), st(0)
    stateKernel_0044e364_0044e521:
        FXCH st(1)
    stateKernel_0044e364_0044e523:
        FDIV st(0), st(5)
    stateKernel_0044e364_0044e525:
        FSTP dword ptr [esp + 0x14]
    stateKernel_0044e364_0044e529:
        FXCH st(3)
    stateKernel_0044e364_0044e52b:
        FCHS
    stateKernel_0044e364_0044e52d:
        FMUL st(0), st(2)
    stateKernel_0044e364_0044e52f:
        FLD dword ptr [edx + 0x68]
    stateKernel_0044e364_0044e532:
        FMUL st(4), st(0)
    stateKernel_0044e364_0044e534:
        FXCH st(4)
    stateKernel_0044e364_0044e536:
        FADDP st(1), st(0)
    stateKernel_0044e364_0044e538:
        FDIV st(0), st(4)
    stateKernel_0044e364_0044e53a:
        FXCH st(3)
    stateKernel_0044e364_0044e53c:
        FMUL st(5), st(0)
    stateKernel_0044e364_0044e53e:
        FXCH st(3)
    stateKernel_0044e364_0044e540:
        FSTP dword ptr [esp + 0x18]
    stateKernel_0044e364_0044e544:
        FLD dword ptr [esp + 0xc]
    stateKernel_0044e364_0044e548:
        FSUBRP st(5), st(0)
    stateKernel_0044e364_0044e54a:
        FXCH st(3)
    stateKernel_0044e364_0044e54c:
        FDIV st(4), st(0)
    stateKernel_0044e364_0044e54e:
        FXCH st(4)
    stateKernel_0044e364_0044e550:
        FSTP dword ptr [esp + 0xc]
    stateKernel_0044e364_0044e554:
        FLD dword ptr [edx + 0x6c]
    stateKernel_0044e364_0044e557:
        FLD st(0)
    stateKernel_0044e364_0044e559:
        FCHS
    stateKernel_0044e364_0044e55b:
        FMUL st(0), st(2)
    stateKernel_0044e364_0044e55d:
        FLD dword ptr [edx + 0x78]
    stateKernel_0044e364_0044e560:
        FLD st(0)
    stateKernel_0044e364_0044e562:
        FMUL st(0), st(6)
    stateKernel_0044e364_0044e564:
        FADDP st(2), st(0)
    stateKernel_0044e364_0044e566:
        FXCH st(1)
    stateKernel_0044e364_0044e568:
        FDIV st(0), st(6)
    stateKernel_0044e364_0044e56a:
        FLD st(1)
    stateKernel_0044e364_0044e56c:
        FXCH st(1)
    stateKernel_0044e364_0044e56e:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_0044e364_0044e572:
        FMUL st(0), st(4)
    stateKernel_0044e364_0044e574:
        FXCH st(2)
    stateKernel_0044e364_0044e576:
        FMUL st(4), st(0)
    stateKernel_0044e364_0044e578:
        FLD dword ptr [edx + 0x60]
    stateKernel_0044e364_0044e57b:
        FMUL st(4), st(0)
    stateKernel_0044e364_0044e57d:
        FXCH st(3)
    stateKernel_0044e364_0044e57f:
        FSUBP st(4), st(0)
    stateKernel_0044e364_0044e581:
        FXCH st(3)
    stateKernel_0044e364_0044e583:
        FDIV st(0), st(6)
    stateKernel_0044e364_0044e585:
        FXCH st(2)
    stateKernel_0044e364_0044e587:
        FCHS
    stateKernel_0044e364_0044e589:
        FMUL st(5), st(0)
    stateKernel_0044e364_0044e58b:
        FXCH st(4)
    stateKernel_0044e364_0044e58d:
        FADDP st(5), st(0)
    stateKernel_0044e364_0044e58f:
        FXCH st(4)
    stateKernel_0044e364_0044e591:
        FDIV st(0), st(5)
    stateKernel_0044e364_0044e593:
        FLD dword ptr [edx + 0x70]
    stateKernel_0044e364_0044e596:
        FMUL st(0), st(5)
    stateKernel_0044e364_0044e598:
        FLD dword ptr [esp + 0x10]
    stateKernel_0044e364_0044e59c:
        FSUBRP st(1), st(0)
    stateKernel_0044e364_0044e59e:
        FDIV st(0), st(6)
    stateKernel_0044e364_0044e5a0:
        FXCH st(4)
    stateKernel_0044e364_0044e5a2:
        FMUL dword ptr [edx + 0x7c]
    stateKernel_0044e364_0044e5a5:
        FLD dword ptr [edx + 0x64]
    stateKernel_0044e364_0044e5a8:
        FMUL st(6), st(0)
    stateKernel_0044e364_0044e5aa:
        FXCH st(6)
    stateKernel_0044e364_0044e5ac:
        FADDP st(1), st(0)
    stateKernel_0044e364_0044e5ae:
        FDIV st(0), st(6)
    stateKernel_0044e364_0044e5b0:
        FXCH st(5)
    stateKernel_0044e364_0044e5b2:
        FMULP st(3), st(0)
    stateKernel_0044e364_0044e5b4:
        FLD dword ptr [esp + 8]
    stateKernel_0044e364_0044e5b8:
        FSUBRP st(3), st(0)
    stateKernel_0044e364_0044e5ba:
        FXCH st(5)
    stateKernel_0044e364_0044e5bc:
        FDIVP st(2), st(0)
    stateKernel_0044e364_0044e5be:
        FXCH st(2)
    stateKernel_0044e364_0044e5c0:
        FMUL dword ptr [ecx + 0x17c]
    stateKernel_0044e364_0044e5c6:
        FLD dword ptr [esp + 0x1c]
    stateKernel_0044e364_0044e5ca:
        FMUL dword ptr [ecx + 0x178]
    stateKernel_0044e364_0044e5d0:
        FADDP st(1), st(0)
    stateKernel_0044e364_0044e5d2:
        FLD dword ptr [esp + 0x14]
    stateKernel_0044e364_0044e5d6:
        FMUL dword ptr [ecx + 0x174]
    stateKernel_0044e364_0044e5dc:
        FADDP st(1), st(0)
    stateKernel_0044e364_0044e5de:
        FSTP dword ptr [esp + 0x20]
    stateKernel_0044e364_0044e5e2:
        FXCH st(2)
    stateKernel_0044e364_0044e5e4:
        FMUL dword ptr [ecx + 0x17c]
    stateKernel_0044e364_0044e5ea:
        FXCH st(1)
    stateKernel_0044e364_0044e5ec:
        FMUL dword ptr [ecx + 0x178]
    stateKernel_0044e364_0044e5f2:
        FADDP st(1), st(0)
    stateKernel_0044e364_0044e5f4:
        FLD dword ptr [esp + 0x18]
    stateKernel_0044e364_0044e5f8:
        FMUL dword ptr [ecx + 0x174]
    stateKernel_0044e364_0044e5fe:
        FADDP st(1), st(0)
    stateKernel_0044e364_0044e600:
        FSTP dword ptr [esp + 0x24]
    stateKernel_0044e364_0044e604:
        FMUL dword ptr [ecx + 0x17c]
    stateKernel_0044e364_0044e60a:
        FXCH st(1)
    stateKernel_0044e364_0044e60c:
        FMUL dword ptr [ecx + 0x178]
    stateKernel_0044e364_0044e612:
        FADDP st(1), st(0)
    stateKernel_0044e364_0044e614:
        FLD dword ptr [esp + 0xc]
    stateKernel_0044e364_0044e618:
        FMUL dword ptr [ecx + 0x174]
    stateKernel_0044e364_0044e61e:
        FADDP st(1), st(0)
    stateKernel_0044e364_0044e620:
        FLD st(0)
    stateKernel_0044e364_0044e622:
        FABS
    stateKernel_0044e364_0044e624:
        FXCH st(1)
    stateKernel_0044e364_0044e626:
        FST dword ptr [esp + 0x28]
    stateKernel_0044e364_0044e62a:
        FXCH st(1)
    stateKernel_0044e364_0044e62c:
        FCOMP dword ptr [ebp + 0x24]
    stateKernel_0044e364_0044e62f:
        FNSTSW ax
    stateKernel_0044e364_0044e631:
        SAHF
    stateKernel_0044e364_0044e632:
        JBE stateKernel_0044e364_0044e670
    stateKernel_0044e364_0044e634:
        FCOMP dword ptr [strategyLiteral_008fa02c]
    stateKernel_0044e364_0044e63a:
        FNSTSW ax
    stateKernel_0044e364_0044e63c:
        SAHF
    stateKernel_0044e364_0044e63d:
        JBE stateKernel_0044e364_0044e646
    stateKernel_0044e364_0044e63f:
        MOV eax, 0xffffffff
    stateKernel_0044e364_0044e644:
        JMP stateKernel_0044e364_0044e64b
    stateKernel_0044e364_0044e646:
        MOV eax, 1
    stateKernel_0044e364_0044e64b:
        MOV dword ptr [esp], eax
    stateKernel_0044e364_0044e64e:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044e364_0044e651:
        MOV edx, dword ptr [eax + 0xd0]
    stateKernel_0044e364_0044e657:
        FILD dword ptr [esp]
    stateKernel_0044e364_0044e65a:
        FST dword ptr [edx + 0x608]
    stateKernel_0044e364_0044e660:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044e364_0044e663:
        MOV eax, dword ptr [eax + 0x134]
    stateKernel_0044e364_0044e669:
        MOV dword ptr [eax + 0x2c], 4
    stateKernel_0044e364_0044e670:
        FSTP st(0)
    stateKernel_0044e364_0044e672:
        FLD dword ptr [ebp + 0x20]
    stateKernel_0044e364_0044e675:
        FADD dword ptr [esp + 0x34]
    stateKernel_0044e364_0044e679:
        FSTP dword ptr [ebp + 0x20]
    stateKernel_0044e364_0044e67c:
        ADD esp, 0x2c
    stateKernel_0044e364_0044e67f:
        POP ebp
    stateKernel_0044e364_0044e680:
        RET 4
    }
}
__declspec(naked) void __fastcall stateKernel_0044e684(NativeAIStateStack*, void*) { //0044e684
    __asm {
    stateKernel_0044e684_0044e684:
        MOV dword ptr [ecx + 0x20], 0
    stateKernel_0044e684_0044e68b:
        RET
    }
}
__declspec(naked) float __fastcall stateKernel_0044e68c(NativeAIStateStack*, void*) { //0044e68c
    __asm {
    stateKernel_0044e68c_0044e68c:
        PUSH ebx
    stateKernel_0044e68c_0044e68d:
        MOV ebx, ecx
    stateKernel_0044e68c_0044e68f:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044e68c_0044e692:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_0044e68c_0044e698:
        MOVZX eax, byte ptr [ecx + 0x5ac]
    stateKernel_0044e68c_0044e69f:
        TEST eax, eax
    stateKernel_0044e68c_0044e6a1:
        JE stateKernel_0044e68c_0044e6df
    stateKernel_0044e68c_0044e6a3:
        FLD dword ptr [strategyLiteral_008fa054]
    stateKernel_0044e68c_0044e6a9:
        FCOM dword ptr [ecx + 0x16c]
    stateKernel_0044e68c_0044e6af:
        FNSTSW ax
    stateKernel_0044e68c_0044e6b1:
        SAHF
    stateKernel_0044e68c_0044e6b2:
        JBE stateKernel_0044e68c_0044e72d
    stateKernel_0044e68c_0044e6b4:
        FCOM dword ptr [edx + 0x178]
    stateKernel_0044e68c_0044e6ba:
        FNSTSW ax
    stateKernel_0044e68c_0044e6bc:
        SAHF
    stateKernel_0044e68c_0044e6bd:
        JB stateKernel_0044e68c_0044e72d
    stateKernel_0044e68c_0044e6bf:
        FSTP st(0)
    stateKernel_0044e68c_0044e6c1:
        PUSH 7
    stateKernel_0044e68c_0044e6c3:
        CALL strategyZeroArgument
    stateKernel_0044e68c_0044e6c8:
        MOVZX eax, al
    stateKernel_0044e68c_0044e6cb:
        TEST eax, eax
    stateKernel_0044e68c_0044e6cd:
        JNE stateKernel_0044e68c_0044e6d7
    stateKernel_0044e68c_0044e6cf:
        FLD dword ptr [strategyLiteral_008fa054]
    stateKernel_0044e68c_0044e6d5:
        POP ebx
    stateKernel_0044e68c_0044e6d6:
        RET
    stateKernel_0044e68c_0044e6d7:
        FLD dword ptr [strategyLiteral_008fa058]
    stateKernel_0044e68c_0044e6dd:
        POP ebx
    stateKernel_0044e68c_0044e6de:
        RET
    stateKernel_0044e68c_0044e6df:
        FLD dword ptr [ebx + 0x20]
    stateKernel_0044e68c_0044e6e2:
        FCOMP dword ptr [strategyLiteral_008fa048]
    stateKernel_0044e68c_0044e6e8:
        FNSTSW ax
    stateKernel_0044e68c_0044e6ea:
        SAHF
    stateKernel_0044e68c_0044e6eb:
        JBE stateKernel_0044e68c_0044e6f5
    stateKernel_0044e68c_0044e6ed:
        FLD dword ptr [strategyLiteral_008fa054]
    stateKernel_0044e68c_0044e6f3:
        POP ebx
    stateKernel_0044e68c_0044e6f4:
        RET
    stateKernel_0044e68c_0044e6f5:
        PUSH 4
    stateKernel_0044e68c_0044e6f7:
        CALL strategyZeroArgument
    stateKernel_0044e68c_0044e6fc:
        MOVZX eax, al
    stateKernel_0044e68c_0044e6ff:
        TEST eax, eax
    stateKernel_0044e68c_0044e701:
        JNE stateKernel_0044e68c_0044e70b
    stateKernel_0044e68c_0044e703:
        FLD dword ptr [strategyLiteral_008fa054]
    stateKernel_0044e68c_0044e709:
        POP ebx
    stateKernel_0044e68c_0044e70a:
        RET
    stateKernel_0044e68c_0044e70b:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044e68c_0044e70e:
        MOV ecx, dword ptr [edx + 8]
    stateKernel_0044e68c_0044e711:
        FLD dword ptr [ecx + 0x70]
    stateKernel_0044e68c_0044e714:
        FCOMP dword ptr [strategyLiteral_008fa04c]
    stateKernel_0044e68c_0044e71a:
        FNSTSW ax
    stateKernel_0044e68c_0044e71c:
        SAHF
    stateKernel_0044e68c_0044e71d:
        JAE stateKernel_0044e68c_0044e727
    stateKernel_0044e68c_0044e71f:
        FLD dword ptr [strategyLiteral_008fa050]
    stateKernel_0044e68c_0044e725:
        POP ebx
    stateKernel_0044e68c_0044e726:
        RET
    stateKernel_0044e68c_0044e727:
        FLD dword ptr [strategyLiteral_008fa054]
    stateKernel_0044e68c_0044e72d:
        POP ebx
    stateKernel_0044e68c_0044e72e:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_0044e730(NativeAIStateStack*, void*, float) { //0044e730
    __asm {
    stateKernel_0044e730_0044e730:
        PUSH ebp
    stateKernel_0044e730_0044e731:
        MOV ebp, ecx
    stateKernel_0044e730_0044e733:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044e730_0044e736:
        CALL AIPlayerPathClearance
    stateKernel_0044e730_0044e73b:
        ADD esp, -8
    stateKernel_0044e730_0044e73e:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044e730_0044e741:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_0044e730_0044e747:
        FSTP dword ptr [esp]
    stateKernel_0044e730_0044e74a:
        MOV byte ptr [esp + 4], 0
    stateKernel_0044e730_0044e74f:
        CALL strategyTrackingRoad
    stateKernel_0044e730_0044e754:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044e730_0044e757:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_0044e730_0044e75d:
        MOV dword ptr [edx + 0x2c], 3
    stateKernel_0044e730_0044e764:
        POP ebp
    stateKernel_0044e730_0044e765:
        RET 4
    }
}
__declspec(naked) float __fastcall stateKernel_0044e768(NativeAIStateStack*, void*) { //0044e768
    __asm {
    stateKernel_0044e768_0044e768:
        PUSH edi
    stateKernel_0044e768_0044e769:
        PUSH esi
    stateKernel_0044e768_0044e76a:
        PUSH ebx
    stateKernel_0044e768_0044e76b:
        PUSH esi
    stateKernel_0044e768_0044e76c:
        MOV ebx, ecx
    stateKernel_0044e768_0044e76e:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_0044e768_0044e771:
        MOV eax, dword ptr [ecx]
    stateKernel_0044e768_0044e773:
        CALL dword ptr [eax + 0x34]
    stateKernel_0044e768_0044e776:
        FSTP dword ptr [esp]
    stateKernel_0044e768_0044e779:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_0044e768_0044e77c:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_0044e768_0044e782:
        FLD dword ptr [ecx + 0x168]
    stateKernel_0044e768_0044e788:
        FMUL st(0), st(0)
    stateKernel_0044e768_0044e78a:
        FLD dword ptr [ecx + 0x16c]
    stateKernel_0044e768_0044e790:
        FMUL st(0), st(0)
    stateKernel_0044e768_0044e792:
        FADDP st(1), st(0)
    stateKernel_0044e768_0044e794:
        FLD dword ptr [ecx + 0x170]
    stateKernel_0044e768_0044e79a:
        FMUL st(0), st(0)
    stateKernel_0044e768_0044e79c:
        FADDP st(1), st(0)
    stateKernel_0044e768_0044e79e:
        FCOMP dword ptr [strategyLiteral_008fa05c]
    stateKernel_0044e768_0044e7a4:
        FNSTSW ax
    stateKernel_0044e768_0044e7a6:
        SAHF
    stateKernel_0044e768_0044e7a7:
        JBE stateKernel_0044e768_0044e84d
    stateKernel_0044e768_0044e7ad:
        PUSH 3
    stateKernel_0044e768_0044e7af:
        CALL strategyZeroArgument
    stateKernel_0044e768_0044e7b4:
        MOVZX eax, al
    stateKernel_0044e768_0044e7b7:
        TEST eax, eax
    stateKernel_0044e768_0044e7b9:
        JE stateKernel_0044e768_0044e84d
    stateKernel_0044e768_0044e7bf:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_0044e768_0044e7c2:
        MOV eax, dword ptr [ecx]
    stateKernel_0044e768_0044e7c4:
        CALL dword ptr [eax + 0x30]
    stateKernel_0044e768_0044e7c7:
        MOV esi, eax
    stateKernel_0044e768_0044e7c9:
        XOR edi, edi
    stateKernel_0044e768_0044e7cb:
        PUSH edx
        MOV edx, dword ptr [strategyStraightCount]
        MOV ebx, dword ptr [edx]
        POP edx
    stateKernel_0044e768_0044e7d1:
        TEST ebx, ebx
    stateKernel_0044e768_0044e7d3:
        JLE stateKernel_0044e768_0044e816
    stateKernel_0044e768_0044e7d5:
        PUSH edx
        MOV edx, dword ptr [strategyStraightEntries]
        MOV ecx, dword ptr [edx]
        POP edx
    stateKernel_0044e768_0044e7db:
        LEA eax, [edi + edi]
    stateKernel_0044e768_0044e7de:
        ADD eax, eax
    stateKernel_0044e768_0044e7e0:
        LEA edx, [eax + eax]
    stateKernel_0044e768_0044e7e3:
        ADD edx, eax
    stateKernel_0044e768_0044e7e5:
        FLD dword ptr [esp]
    stateKernel_0044e768_0044e7e8:
        CMP esi, dword ptr [edx + ecx]
    stateKernel_0044e768_0044e7eb:
        JNE stateKernel_0044e768_0044e806
    stateKernel_0044e768_0044e7ed:
        FCOM dword ptr [edx + ecx + 4]
    stateKernel_0044e768_0044e7f1:
        FNSTSW ax
    stateKernel_0044e768_0044e7f3:
        SAHF
    stateKernel_0044e768_0044e7f4:
        JBE stateKernel_0044e768_0044e806
    stateKernel_0044e768_0044e7f6:
        FCOM dword ptr [edx + ecx + 8]
    stateKernel_0044e768_0044e7fa:
        FNSTSW ax
    stateKernel_0044e768_0044e7fc:
        SAHF
    stateKernel_0044e768_0044e7fd:
        JAE stateKernel_0044e768_0044e806
    stateKernel_0044e768_0044e7ff:
        MOV eax, 1
    stateKernel_0044e768_0044e804:
        JMP stateKernel_0044e768_0044e808
    stateKernel_0044e768_0044e806:
        XOR eax, eax
    stateKernel_0044e768_0044e808:
        TEST eax, eax
    stateKernel_0044e768_0044e80a:
        JNE stateKernel_0044e768_0044e858
    stateKernel_0044e768_0044e80c:
        ADD edx, 0xc
    stateKernel_0044e768_0044e80f:
        INC edi
    stateKernel_0044e768_0044e810:
        CMP edi, ebx
    stateKernel_0044e768_0044e812:
        JL stateKernel_0044e768_0044e7e8
    stateKernel_0044e768_0044e814:
        FSTP st(0)
    stateKernel_0044e768_0044e816:
        MOV edi, 0xffffffff
    stateKernel_0044e768_0044e81b:
        TEST edi, edi
    stateKernel_0044e768_0044e81d:
        JL stateKernel_0044e768_0044e84d
    stateKernel_0044e768_0044e81f:
        ADD edi, edi
    stateKernel_0044e768_0044e821:
        ADD edi, edi
    stateKernel_0044e768_0044e823:
        LEA edx, [edi + edi]
    stateKernel_0044e768_0044e826:
        ADD edx, edi
    stateKernel_0044e768_0044e828:
        PUSH edx
        MOV edx, dword ptr [strategyStraightEntries]
        MOV ecx, dword ptr [edx]
        POP edx
    stateKernel_0044e768_0044e82e:
        FLD dword ptr [strategyLiteral_008fa060]
    stateKernel_0044e768_0044e834:
        FADD dword ptr [edx + ecx + 4]
    stateKernel_0044e768_0044e838:
        FLD dword ptr [esp]
    stateKernel_0044e768_0044e83b:
        FCOMPP
    stateKernel_0044e768_0044e83d:
        FNSTSW ax
    stateKernel_0044e768_0044e83f:
        SAHF
    stateKernel_0044e768_0044e840:
        JAE stateKernel_0044e768_0044e84d
    stateKernel_0044e768_0044e842:
        FLD dword ptr [strategyLiteral_008fa064]
    stateKernel_0044e768_0044e848:
        POP ecx
    stateKernel_0044e768_0044e849:
        POP ebx
    stateKernel_0044e768_0044e84a:
        POP esi
    stateKernel_0044e768_0044e84b:
        POP edi
    stateKernel_0044e768_0044e84c:
        RET
    stateKernel_0044e768_0044e84d:
        FLD dword ptr [strategyLiteral_008fa068]
    stateKernel_0044e768_0044e853:
        POP ecx
    stateKernel_0044e768_0044e854:
        POP ebx
    stateKernel_0044e768_0044e855:
        POP esi
    stateKernel_0044e768_0044e856:
        POP edi
    stateKernel_0044e768_0044e857:
        RET
    stateKernel_0044e768_0044e858:
        FSTP st(0)
    stateKernel_0044e768_0044e85a:
        JMP stateKernel_0044e768_0044e81b
    }
}
__declspec(naked) void __fastcall stateKernel_0044e85c(NativeAIStateStack*, void*, float) { //0044e85c
    __asm {
    stateKernel_0044e85c_0044e85c:
        PUSH ebp
    stateKernel_0044e85c_0044e85d:
        MOV ebp, ecx
    stateKernel_0044e85c_0044e85f:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044e85c_0044e862:
        CALL AIPlayerPathClearance
    stateKernel_0044e85c_0044e867:
        ADD esp, -8
    stateKernel_0044e85c_0044e86a:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044e85c_0044e86d:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_0044e85c_0044e873:
        FSTP dword ptr [esp]
    stateKernel_0044e85c_0044e876:
        MOV byte ptr [esp + 4], 0
    stateKernel_0044e85c_0044e87b:
        CALL strategyTrackingRoad
    stateKernel_0044e85c_0044e880:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044e85c_0044e883:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_0044e85c_0044e889:
        MOV dword ptr [edx + 0x2c], 5
    stateKernel_0044e85c_0044e890:
        POP ebp
    stateKernel_0044e85c_0044e891:
        RET 4
    }
}
__declspec(naked) void __fastcall stateKernel_0044e894(NativeAIStateStack*, void*) { //0044e894
    __asm {
    stateKernel_0044e894_0044e894:
        MOV byte ptr [ecx + 0x20], 1
    stateKernel_0044e894_0044e898:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_004492a0(NativeAIStateStack*, void*) { //004492a0
    __asm {
    stateKernel_004492a0_004492a0:
        MOV byte ptr [ecx + 0x20], 0
    stateKernel_004492a0_004492a4:
        RET
    }
}
__declspec(naked) float __fastcall stateKernel_0044e89c(NativeAIStateStack*, void*) { //0044e89c
    __asm {
    stateKernel_0044e89c_0044e89c:
        PUSH edi
    stateKernel_0044e89c_0044e89d:
        PUSH ebp
    stateKernel_0044e89c_0044e89e:
        SUB esp, 0x20
    stateKernel_0044e89c_0044e8a1:
        MOV ebp, ecx
    stateKernel_0044e89c_0044e8a3:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_0044e89c_0044e8a6:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_0044e89c_0044e8ac:
        FLD dword ptr [ecx + 0x610]
    stateKernel_0044e89c_0044e8b2:
        PUSH edx
        MOV edx, dword ptr [strategyCell93166c]
        FCOMP dword ptr [edx]
        POP edx
    stateKernel_0044e89c_0044e8b8:
        FNSTSW ax
    stateKernel_0044e89c_0044e8ba:
        SAHF
    stateKernel_0044e89c_0044e8bb:
        JAE stateKernel_0044e89c_0044e8c9
    stateKernel_0044e89c_0044e8bd:
        FLD dword ptr [strategyLiteral_008fa06c]
    stateKernel_0044e89c_0044e8c3:
        ADD esp, 0x20
    stateKernel_0044e89c_0044e8c6:
        POP ebp
    stateKernel_0044e89c_0044e8c7:
        POP edi
    stateKernel_0044e89c_0044e8c8:
        RET
    stateKernel_0044e89c_0044e8c9:
        PUSH 5
    stateKernel_0044e89c_0044e8cb:
        CALL strategyZeroArgument
    stateKernel_0044e89c_0044e8d0:
        MOVZX eax, al
    stateKernel_0044e89c_0044e8d3:
        TEST eax, eax
    stateKernel_0044e89c_0044e8d5:
        JNE stateKernel_0044e89c_0044e8e3
    stateKernel_0044e89c_0044e8d7:
        FLD dword ptr [strategyLiteral_008fa06c]
    stateKernel_0044e89c_0044e8dd:
        ADD esp, 0x20
    stateKernel_0044e89c_0044e8e0:
        POP ebp
    stateKernel_0044e89c_0044e8e1:
        POP edi
    stateKernel_0044e89c_0044e8e2:
        RET
    stateKernel_0044e89c_0044e8e3:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_0044e89c_0044e8e6:
        MOV edi, dword ptr [edx + 8]
    stateKernel_0044e89c_0044e8e9:
        FLD dword ptr [edi + 0x60]
    stateKernel_0044e89c_0044e8ec:
        FLD dword ptr [edi + 0x64]
    stateKernel_0044e89c_0044e8ef:
        FLD dword ptr [edi + 0x68]
    stateKernel_0044e89c_0044e8f2:
        FXCH st(2)
    stateKernel_0044e89c_0044e8f4:
        FMUL dword ptr [edi + 0x168]
    stateKernel_0044e89c_0044e8fa:
        FXCH st(1)
    stateKernel_0044e89c_0044e8fc:
        FMUL dword ptr [edi + 0x16c]
    stateKernel_0044e89c_0044e902:
        FADDP st(1), st(0)
    stateKernel_0044e89c_0044e904:
        FXCH st(1)
    stateKernel_0044e89c_0044e906:
        FMUL dword ptr [edi + 0x170]
    stateKernel_0044e89c_0044e90c:
        FADDP st(1), st(0)
    stateKernel_0044e89c_0044e90e:
        FABS
    stateKernel_0044e89c_0044e910:
        FCOMP dword ptr [ebp + 0x24]
    stateKernel_0044e89c_0044e913:
        FNSTSW ax
    stateKernel_0044e89c_0044e915:
        SAHF
    stateKernel_0044e89c_0044e916:
        JB stateKernel_0044e89c_0044e9d9
    stateKernel_0044e89c_0044e91c:
        MOV ecx, dword ptr [edx + 0x24]
    stateKernel_0044e89c_0044e91f:
        TEST ecx, ecx
    stateKernel_0044e89c_0044e921:
        JE stateKernel_0044e89c_0044ea03
    stateKernel_0044e89c_0044e927:
        ADD esp, -0xc
    stateKernel_0044e89c_0044e92a:
        LEA eax, [esp + 0x1c]
    stateKernel_0044e89c_0044e92e:
        MOV edi, dword ptr [edx + 0x28]
    stateKernel_0044e89c_0044e931:
        MOV dword ptr [esp], eax
    stateKernel_0044e89c_0044e934:
        MOV dword ptr [esp + 4], edi
    stateKernel_0044e89c_0044e938:
        FLD dword ptr [edx + 0x2c]
    stateKernel_0044e89c_0044e93b:
        FADD dword ptr [ebp + 0x28]
    stateKernel_0044e89c_0044e93e:
        FSTP dword ptr [esp + 8]
    stateKernel_0044e89c_0044e942:
        CALL WriteGameCarPathTangent
    stateKernel_0044e89c_0044e947:
        FLD dword ptr [esp + 0x10]
    stateKernel_0044e89c_0044e94b:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_0044e89c_0044e94f:
        FLD dword ptr [esp + 0x14]
    stateKernel_0044e89c_0044e953:
        FLD dword ptr [esp + 0x18]
    stateKernel_0044e89c_0044e957:
        FLD dword ptr [esp + 0x1c]
    stateKernel_0044e89c_0044e95b:
        FMUL st(0), st(0)
    stateKernel_0044e89c_0044e95d:
        FLD st(2)
    stateKernel_0044e89c_0044e95f:
        FMUL st(0), st(0)
    stateKernel_0044e89c_0044e961:
        FADDP st(1), st(0)
    stateKernel_0044e89c_0044e963:
        FLD st(1)
    stateKernel_0044e89c_0044e965:
        FMUL st(0), st(0)
    stateKernel_0044e89c_0044e967:
        FADDP st(1), st(0)
    stateKernel_0044e89c_0044e969:
        FSQRT
    stateKernel_0044e89c_0044e96b:
        FCOM dword ptr [strategyLiteral_008fa06c]
    stateKernel_0044e89c_0044e971:
        FNSTSW ax
    stateKernel_0044e89c_0044e973:
        SAHF
    stateKernel_0044e89c_0044e974:
        JE stateKernel_0044e89c_0044e9e5
    stateKernel_0044e89c_0044e976:
        FLD dword ptr [esp + 0x1c]
    stateKernel_0044e89c_0044e97a:
        FDIV st(0), st(1)
    stateKernel_0044e89c_0044e97c:
        FXCH st(1)
    stateKernel_0044e89c_0044e97e:
        FDIV st(3), st(0)
    stateKernel_0044e89c_0044e980:
        FXCH st(1)
    stateKernel_0044e89c_0044e982:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_0044e89c_0044e986:
        FDIVP st(1), st(0)
    stateKernel_0044e89c_0044e988:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044e89c_0044e98b:
        MOV edx, dword ptr [eax + 8]
    stateKernel_0044e89c_0044e98e:
        FLD dword ptr [esp + 0x1c]
    stateKernel_0044e89c_0044e992:
        FMUL dword ptr [edx + 0x78]
    stateKernel_0044e89c_0044e995:
        FXCH st(2)
    stateKernel_0044e89c_0044e997:
        FMUL dword ptr [edx + 0x7c]
    stateKernel_0044e89c_0044e99a:
        FADDP st(2), st(0)
    stateKernel_0044e89c_0044e99c:
        FMUL dword ptr [edx + 0x80]
    stateKernel_0044e89c_0044e9a2:
        FADDP st(1), st(0)
    stateKernel_0044e89c_0044e9a4:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_0044e89c_0044e9a8:
        FLD dword ptr [strategyLiteral_008fa070]
    stateKernel_0044e89c_0044e9ae:
        FSTP dword ptr [esp]
    stateKernel_0044e89c_0044e9b1:
        CALL strategyCosFloat
    stateKernel_0044e89c_0044e9b6:
        FLD dword ptr [esp + 0x1c]
    stateKernel_0044e89c_0044e9ba:
        FCOMPP
    stateKernel_0044e89c_0044e9bc:
        FNSTSW ax
    stateKernel_0044e89c_0044e9be:
        SAHF
    stateKernel_0044e89c_0044e9bf:
        JAE stateKernel_0044e89c_0044e9cd
    stateKernel_0044e89c_0044e9c1:
        FLD dword ptr [strategyLiteral_008fa06c]
    stateKernel_0044e89c_0044e9c7:
        ADD esp, 0x20
    stateKernel_0044e89c_0044e9ca:
        POP ebp
    stateKernel_0044e89c_0044e9cb:
        POP edi
    stateKernel_0044e89c_0044e9cc:
        RET
    stateKernel_0044e89c_0044e9cd:
        FLD dword ptr [strategyLiteral_008fa074]
    stateKernel_0044e89c_0044e9d3:
        ADD esp, 0x20
    stateKernel_0044e89c_0044e9d6:
        POP ebp
    stateKernel_0044e89c_0044e9d7:
        POP edi
    stateKernel_0044e89c_0044e9d8:
        RET
    stateKernel_0044e89c_0044e9d9:
        FLD dword ptr [strategyLiteral_008fa06c]
    stateKernel_0044e89c_0044e9df:
        ADD esp, 0x20
    stateKernel_0044e89c_0044e9e2:
        POP ebp
    stateKernel_0044e89c_0044e9e3:
        POP edi
    stateKernel_0044e89c_0044e9e4:
        RET
    stateKernel_0044e89c_0044e9e5:
        FSTP st(0)
    stateKernel_0044e89c_0044e9e7:
        FSTP st(1)
    stateKernel_0044e89c_0044e9e9:
        FSTP st(0)
    stateKernel_0044e89c_0044e9eb:
        FLD dword ptr [strategyLiteral_008fa06c]
    stateKernel_0044e89c_0044e9f1:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_0044e89c_0044e9f5:
        FLD dword ptr [strategyLiteral_008fa06c]
    stateKernel_0044e89c_0044e9fb:
        FLD dword ptr [strategyLiteral_008fa06c]
    stateKernel_0044e89c_0044ea01:
        JMP stateKernel_0044e89c_0044e988
    stateKernel_0044e89c_0044ea03:
        CALL aiRoadRegistry
    stateKernel_0044e89c_0044ea08:
        MOV edi, eax
    stateKernel_0044e89c_0044ea0a:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044e89c_0044ea0d:
        MOV edx, dword ptr [ecx]
    stateKernel_0044e89c_0044ea0f:
        CALL dword ptr [edx + 0x34]
    stateKernel_0044e89c_0044ea12:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_0044e89c_0044ea16:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044e89c_0044ea19:
        MOV edx, dword ptr [ecx]
    stateKernel_0044e89c_0044ea1b:
        CALL dword ptr [edx + 0x30]
    stateKernel_0044e89c_0044ea1e:
        ADD esp, -0xc
    stateKernel_0044e89c_0044ea21:
        LEA edx, [esp + 0x10]
    stateKernel_0044e89c_0044ea25:
        MOV ecx, edi
    stateKernel_0044e89c_0044ea27:
        MOV dword ptr [esp], edx
    stateKernel_0044e89c_0044ea2a:
        FLD dword ptr [ebp + 0x28]
    stateKernel_0044e89c_0044ea2d:
        FADD dword ptr [esp + 0x28]
    stateKernel_0044e89c_0044ea31:
        FSTP dword ptr [esp + 4]
    stateKernel_0044e89c_0044ea35:
        MOV dword ptr [esp + 8], eax
    stateKernel_0044e89c_0044ea39:
        CALL aiRoadTangent
    stateKernel_0044e89c_0044ea3e:
        FLD dword ptr [esp + 4]
    stateKernel_0044e89c_0044ea42:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_0044e89c_0044ea46:
        FLD dword ptr [esp + 8]
    stateKernel_0044e89c_0044ea4a:
        FLD dword ptr [esp + 0xc]
    stateKernel_0044e89c_0044ea4e:
        JMP stateKernel_0044e89c_0044e957
    }
}
__declspec(naked) void __fastcall stateKernel_00445cb0(NativeAIStateStack*, void*, float) { //00445cb0
    __asm {
    stateKernel_00445cb0_00445cb0:
        PUSH edi
    stateKernel_00445cb0_00445cb1:
        MOV edi, ecx
    stateKernel_00445cb0_00445cb3:
        MOV ecx, edi
    stateKernel_00445cb0_00445cb5:
        CALL strategySelectChild
    stateKernel_00445cb0_00445cba:
        MOV ecx, dword ptr [edi + 0x1c]
    stateKernel_00445cb0_00445cbd:
        TEST ecx, ecx
    stateKernel_00445cb0_00445cbf:
        JE stateKernel_00445cb0_00445cca
    stateKernel_00445cb0_00445cc1:
        MOV eax, dword ptr [ecx]
    stateKernel_00445cb0_00445cc3:
        PUSH dword ptr [esp + 8]
    stateKernel_00445cb0_00445cc7:
        CALL dword ptr [eax + 0xc]
    stateKernel_00445cb0_00445cca:
        POP edi
    stateKernel_00445cb0_00445ccb:
        RET 4
    }
}
__declspec(naked) float __fastcall stateKernel_00445ca8(NativeAIStateStack*, void*) { //00445ca8
    __asm {
    stateKernel_00445ca8_00445ca8:
        FLD dword ptr [strategyLiteral_008f9df0]
    stateKernel_00445ca8_00445cae:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00445afc(NativeAIStateStack*, void*, float) { //00445afc
    __asm {
    stateKernel_00445afc_00445afc:
        PUSH edi
    stateKernel_00445afc_00445afd:
        PUSH ebx
    stateKernel_00445afc_00445afe:
        MOV edi, ecx
    stateKernel_00445afc_00445b00:
        MOV ecx, dword ptr [edi + 4]
    stateKernel_00445afc_00445b03:
        CALL AIPlayerPathClearance
    stateKernel_00445afc_00445b08:
        ADD esp, -8
    stateKernel_00445afc_00445b0b:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00445afc_00445b0e:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_00445afc_00445b14:
        FSTP dword ptr [esp]
    stateKernel_00445afc_00445b17:
        MOV byte ptr [esp + 4], 0
    stateKernel_00445afc_00445b1c:
        CALL strategyTrackingRoad
    stateKernel_00445afc_00445b21:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00445afc_00445b24:
        MOV ebx, dword ptr [eax + 0x140]
    stateKernel_00445afc_00445b2a:
        MOVZX ebx, byte ptr [ebx]
    stateKernel_00445afc_00445b2d:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_00445afc_00445b33:
        CALL PhysicalVehicleDirectionNegative
    stateKernel_00445afc_00445b38:
        MOVZX eax, al
    stateKernel_00445afc_00445b3b:
        CMP ebx, eax
    stateKernel_00445afc_00445b3d:
        JE stateKernel_00445afc_00445b4d
    stateKernel_00445afc_00445b3f:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00445afc_00445b42:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_00445afc_00445b48:
        CALL ReversePhysicalVehicleDirection
    stateKernel_00445afc_00445b4d:
        POP ebx
    stateKernel_00445afc_00445b4e:
        POP edi
    stateKernel_00445afc_00445b4f:
        RET 4
    }
}
__declspec(naked) float __fastcall stateKernel_00445b54(NativeAIStateStack*, void*) { //00445b54
    __asm {
    stateKernel_00445b54_00445b54:
        MOV eax, dword ptr [ecx + 4]
    stateKernel_00445b54_00445b57:
        MOV edx, dword ptr [eax + 0x140]
    stateKernel_00445b54_00445b5d:
        MOVZX eax, byte ptr [edx]
    stateKernel_00445b54_00445b60:
        TEST eax, eax
    stateKernel_00445b54_00445b62:
        JE stateKernel_00445b54_00445b6b
    stateKernel_00445b54_00445b64:
        FLD dword ptr [strategyLiteral_008f9de4]
    stateKernel_00445b54_00445b6a:
        RET
    stateKernel_00445b54_00445b6b:
        FLD dword ptr [strategyLiteral_008f9de0]
    stateKernel_00445b54_00445b71:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00446398(NativeAIStateStack*, void*, float) { //00446398
    __asm {
    stateKernel_00446398_00446398:
        PUSH edi
    stateKernel_00446398_00446399:
        PUSH esi
    stateKernel_00446398_0044639a:
        PUSH ebp
    stateKernel_00446398_0044639b:
        PUSH ebx
    stateKernel_00446398_0044639c:
        SUB esp, 0x58
    stateKernel_00446398_0044639f:
        MOV ebx, ecx
    stateKernel_00446398_004463a1:
        PUSH edx
        MOV edx, dword ptr [strategyJumpParameter]
        FLD dword ptr [edx]
        POP edx
    stateKernel_00446398_004463a7:
        XOR ebp, ebp
    stateKernel_00446398_004463a9:
        MOV edi, dword ptr [ebx + 4]
    stateKernel_00446398_004463ac:
        FLD dword ptr [strategyLiteral_008f9df4]
    stateKernel_00446398_004463b2:
        FMUL st(0), st(1)
    stateKernel_00446398_004463b4:
        MOV esi, dword ptr [edi + 8]
    stateKernel_00446398_004463b7:
        FLD dword ptr [esi + 0x168]
    stateKernel_00446398_004463bd:
        FLD st(0)
    stateKernel_00446398_004463bf:
        FMUL st(0), st(0)
    stateKernel_00446398_004463c1:
        FLD dword ptr [esi + 0x16c]
    stateKernel_00446398_004463c7:
        FLD st(0)
    stateKernel_00446398_004463c9:
        FMUL st(0), st(0)
    stateKernel_00446398_004463cb:
        FADDP st(2), st(0)
    stateKernel_00446398_004463cd:
        FLD dword ptr [esi + 0x170]
    stateKernel_00446398_004463d3:
        FLD st(0)
    stateKernel_00446398_004463d5:
        FMUL st(0), st(0)
    stateKernel_00446398_004463d7:
        FADDP st(3), st(0)
    stateKernel_00446398_004463d9:
        FXCH st(2)
    stateKernel_00446398_004463db:
        FSQRT
    stateKernel_00446398_004463dd:
        FCOM st(5)
    stateKernel_00446398_004463df:
        FXCH st(5)
    stateKernel_00446398_004463e1:
        FSTP st(0)
    stateKernel_00446398_004463e3:
        FNSTSW ax
    stateKernel_00446398_004463e5:
        SAHF
    stateKernel_00446398_004463e6:
        FXCH st(2)
    stateKernel_00446398_004463e8:
        FXCH st(1)
    stateKernel_00446398_004463ea:
        FXCH st(3)
    stateKernel_00446398_004463ec:
        JBE stateKernel_00446398_004466ab
    stateKernel_00446398_004463f2:
        XOR ecx, ecx
    stateKernel_00446398_004463f4:
        PUSH edx
        MOV edx, dword ptr [strategyJumpCount]
        MOV eax, dword ptr [edx]
        POP edx
    stateKernel_00446398_004463f9:
        TEST eax, eax
    stateKernel_00446398_004463fb:
        MOV dword ptr [esp + 0x44], eax
    stateKernel_00446398_004463ff:
        JLE stateKernel_00446398_004466ab
    stateKernel_00446398_00446405:
        FLD dword ptr [strategyLiteral_008f9df8]
    stateKernel_00446398_0044640b:
        FLDZ
    stateKernel_00446398_0044640d:
        PUSH edx
        MOV edx, dword ptr [strategyJumpEntries]
        MOV eax, dword ptr [edx]
        POP edx
    stateKernel_00446398_00446412:
        LEA edx, [ecx + ecx*4]
    stateKernel_00446398_00446415:
        ADD edx, edx
    stateKernel_00446398_00446417:
        ADD edx, edx
    stateKernel_00446398_00446419:
        SUB edx, ecx
    stateKernel_00446398_0044641b:
        ADD edx, edx
    stateKernel_00446398_0044641d:
        ADD edx, edx
    stateKernel_00446398_0044641f:
        ADD edx, edx
    stateKernel_00446398_00446421:
        LEA edx, [eax + edx + 0x48]
    stateKernel_00446398_00446425:
        MOV dword ptr [esp + 0x48], edx
    stateKernel_00446398_00446429:
        LEA edx, [ecx + ecx*4]
    stateKernel_00446398_0044642c:
        ADD edx, edx
    stateKernel_00446398_0044642e:
        ADD edx, edx
    stateKernel_00446398_00446430:
        SUB edx, ecx
    stateKernel_00446398_00446432:
        ADD edx, edx
    stateKernel_00446398_00446434:
        ADD edx, edx
    stateKernel_00446398_00446436:
        ADD edx, edx
    stateKernel_00446398_00446438:
        ADD edx, eax
    stateKernel_00446398_0044643a:
        MOV dword ptr [esp + 0x10], edi
    stateKernel_00446398_0044643e:
        MOV edi, dword ptr [esp + 0x44]
    stateKernel_00446398_00446442:
        MOV dword ptr [esp + 0xc], ebx
    stateKernel_00446398_00446446:
        MOV ebx, dword ptr [esp + 0x48]
    stateKernel_00446398_0044644a:
        FSTP dword ptr [esp + 0x14]
    stateKernel_00446398_0044644e:
        FSTP st(0)
    stateKernel_00446398_00446450:
        FXCH st(4)
    stateKernel_00446398_00446452:
        FSTP dword ptr [esp + 8]
    stateKernel_00446398_00446456:
        FXCH st(2)
    stateKernel_00446398_00446458:
        FSTP dword ptr [esp + 0x2c]
    stateKernel_00446398_0044645c:
        FSTP dword ptr [esp + 0x34]
    stateKernel_00446398_00446460:
        FSTP dword ptr [esp + 0x30]
    stateKernel_00446398_00446464:
        FSTP dword ptr [esp + 4]
    stateKernel_00446398_00446468:
        FLD dword ptr [ebx]
    stateKernel_00446398_0044646a:
        FLD dword ptr [ebx + 4]
    stateKernel_00446398_0044646d:
        FLD dword ptr [ebx + 8]
    stateKernel_00446398_00446470:
        FLD dword ptr [esp + 0x30]
    stateKernel_00446398_00446474:
        FMUL st(0), st(3)
    stateKernel_00446398_00446476:
        FLD dword ptr [esp + 0x34]
    stateKernel_00446398_0044647a:
        FMUL st(0), st(3)
    stateKernel_00446398_0044647c:
        FADDP st(1), st(0)
    stateKernel_00446398_0044647e:
        FLD dword ptr [esp + 0x2c]
    stateKernel_00446398_00446482:
        FMUL st(0), st(2)
    stateKernel_00446398_00446484:
        FADD st(1), st(0)
    stateKernel_00446398_00446486:
        FXCH st(1)
    stateKernel_00446398_00446488:
        FCOMP dword ptr [strategyLiteral_008f9df8]
    stateKernel_00446398_0044648e:
        FNSTSW ax
    stateKernel_00446398_00446490:
        SAHF
    stateKernel_00446398_00446491:
        JA stateKernel_00446398_0044649e
    stateKernel_00446398_00446493:
        FSTP st(1)
    stateKernel_00446398_00446495:
        FSTP st(2)
    stateKernel_00446398_00446497:
        FSTP st(0)
    stateKernel_00446398_00446499:
        JMP stateKernel_00446398_00446678
    stateKernel_00446398_0044649e:
        FSTP st(0)
    stateKernel_00446398_004464a0:
        FLD dword ptr [ebx - 0x24]
    stateKernel_00446398_004464a3:
        FST dword ptr [esp + 0x38]
    stateKernel_00446398_004464a7:
        FLD dword ptr [esi + 0x180]
    stateKernel_00446398_004464ad:
        FSUBRP st(1), st(0)
    stateKernel_00446398_004464af:
        FLD dword ptr [ebx - 0x20]
    stateKernel_00446398_004464b2:
        FST dword ptr [esp + 0x3c]
    stateKernel_00446398_004464b6:
        FLD dword ptr [esi + 0x184]
    stateKernel_00446398_004464bc:
        FSUBRP st(1), st(0)
    stateKernel_00446398_004464be:
        FLD dword ptr [ebx - 0x1c]
    stateKernel_00446398_004464c1:
        FST dword ptr [esp + 0x40]
    stateKernel_00446398_004464c5:
        FLD dword ptr [esi + 0x188]
    stateKernel_00446398_004464cb:
        FSUBRP st(1), st(0)
    stateKernel_00446398_004464cd:
        FLD dword ptr [ebx + 0xc]
    stateKernel_00446398_004464d0:
        FMUL st(0), st(3)
    stateKernel_00446398_004464d2:
        FLD dword ptr [ebx + 0x10]
    stateKernel_00446398_004464d5:
        FMUL st(0), st(3)
    stateKernel_00446398_004464d7:
        FADDP st(1), st(0)
    stateKernel_00446398_004464d9:
        FLD dword ptr [ebx + 0x14]
    stateKernel_00446398_004464dc:
        FMUL st(0), st(2)
    stateKernel_00446398_004464de:
        FADDP st(1), st(0)
    stateKernel_00446398_004464e0:
        FCOM dword ptr [strategyLiteral_008f9df8]
    stateKernel_00446398_004464e6:
        FNSTSW ax
    stateKernel_00446398_004464e8:
        SAHF
    stateKernel_00446398_004464e9:
        JAE stateKernel_00446398_004464f5
    stateKernel_00446398_004464eb:
        FSTP st(0)
    stateKernel_00446398_004464ed:
        FLD dword ptr [strategyLiteral_008f9df8]
    stateKernel_00446398_004464f3:
        JMP stateKernel_00446398_00446506
    stateKernel_00446398_004464f5:
        FLD dword ptr [strategyLiteral_008f9dfc]
    stateKernel_00446398_004464fb:
        FCOM st(1)
    stateKernel_00446398_004464fd:
        FNSTSW ax
    stateKernel_00446398_004464ff:
        SAHF
    stateKernel_00446398_00446500:
        JAE stateKernel_00446398_00446504
    stateKernel_00446398_00446502:
        FST st(1)
    stateKernel_00446398_00446504:
        FSTP st(0)
    stateKernel_00446398_00446506:
        MOV dword ptr [esp + 0x4c], edx
    stateKernel_00446398_0044650a:
        MOV edx, 0
    stateKernel_00446398_0044650f:
        FXCH st(5)
    stateKernel_00446398_00446511:
        FSTP dword ptr [esp + 0x50]
    stateKernel_00446398_00446515:
        FXCH st(3)
    stateKernel_00446398_00446517:
        FSTP dword ptr [esp + 0x54]
    stateKernel_00446398_0044651b:
        FLD dword ptr [ebx - 0xc]
    stateKernel_00446398_0044651e:
        FMUL st(0), st(4)
    stateKernel_00446398_00446520:
        FSUBP st(2), st(0)
    stateKernel_00446398_00446522:
        FLD dword ptr [ebx - 8]
    stateKernel_00446398_00446525:
        FMUL st(0), st(4)
    stateKernel_00446398_00446527:
        FSUBP st(1), st(0)
    stateKernel_00446398_00446529:
        FLD dword ptr [ebx - 4]
    stateKernel_00446398_0044652c:
        FMULP st(4), st(0)
    stateKernel_00446398_0044652e:
        FXCH st(3)
    stateKernel_00446398_00446530:
        FSUBP st(2), st(0)
    stateKernel_00446398_00446532:
        FMUL st(0), st(0)
    stateKernel_00446398_00446534:
        FXCH st(2)
    stateKernel_00446398_00446536:
        FMUL st(0), st(0)
    stateKernel_00446398_00446538:
        FADDP st(2), st(0)
    stateKernel_00446398_0044653a:
        FMUL st(0), st(0)
    stateKernel_00446398_0044653c:
        FADD st(1), st(0)
    stateKernel_00446398_0044653e:
        FLD dword ptr [ebx + 0x1c]
    stateKernel_00446398_00446541:
        FXCH st(2)
    stateKernel_00446398_00446543:
        FCOMP st(2)
    stateKernel_00446398_00446545:
        FNSTSW ax
    stateKernel_00446398_00446547:
        SAHF
    stateKernel_00446398_00446548:
        MOV eax, 1
    stateKernel_00446398_0044654d:
        JBE stateKernel_00446398_00446551
    stateKernel_00446398_0044654f:
        MOV eax, edx
    stateKernel_00446398_00446551:
        MOVZX eax, al
    stateKernel_00446398_00446554:
        TEST eax, eax
    stateKernel_00446398_00446556:
        MOV edx, dword ptr [esp + 0x4c]
    stateKernel_00446398_0044655a:
        FLD dword ptr [esp + 0x54]
    stateKernel_00446398_0044655e:
        FLD dword ptr [esp + 0x50]
    stateKernel_00446398_00446562:
        JNE stateKernel_00446398_00446571
    stateKernel_00446398_00446564:
        FSTP st(1)
    stateKernel_00446398_00446566:
        FSTP st(2)
    stateKernel_00446398_00446568:
        FSTP st(2)
    stateKernel_00446398_0044656a:
        FSTP st(0)
    stateKernel_00446398_0044656c:
        JMP stateKernel_00446398_00446678
    stateKernel_00446398_00446571:
        FSTP st(2)
    stateKernel_00446398_00446573:
        FLD dword ptr [esi + 0x184]
    stateKernel_00446398_00446579:
        FST dword ptr [esp + 0x24]
    stateKernel_00446398_0044657d:
        FLD dword ptr [esp + 0x38]
    stateKernel_00446398_00446581:
        FSUBR dword ptr [esi + 0x180]
    stateKernel_00446398_00446587:
        FST dword ptr [esp + 0x1c]
    stateKernel_00446398_0044658b:
        FLD dword ptr [esp + 0x3c]
    stateKernel_00446398_0044658f:
        FSUBP st(2), st(0)
    stateKernel_00446398_00446591:
        FLD st(5)
    stateKernel_00446398_00446593:
        FMULP st(1), st(0)
    stateKernel_00446398_00446595:
        FXCH st(1)
    stateKernel_00446398_00446597:
        FST dword ptr [esp + 0x18]
    stateKernel_00446398_0044659b:
        FLD st(3)
    stateKernel_00446398_0044659d:
        FMULP st(1), st(0)
    stateKernel_00446398_0044659f:
        FLD dword ptr [esp + 0x40]
    stateKernel_00446398_004465a3:
        FXCH st(1)
    stateKernel_00446398_004465a5:
        FADDP st(2), st(0)
    stateKernel_00446398_004465a7:
        FLD st(2)
    stateKernel_00446398_004465a9:
        FXCH st(1)
    stateKernel_00446398_004465ab:
        FSUBR dword ptr [esi + 0x188]
    stateKernel_00446398_004465b1:
        FMUL st(1), st(0)
    stateKernel_00446398_004465b3:
        FXCH st(1)
    stateKernel_00446398_004465b5:
        FADDP st(2), st(0)
    stateKernel_00446398_004465b7:
        FSTP dword ptr [esp + 0x28]
    stateKernel_00446398_004465bb:
        FST dword ptr [esp + 0x20]
    stateKernel_00446398_004465bf:
        FCOMP dword ptr [strategyLiteral_008f9df8]
    stateKernel_00446398_004465c5:
        FNSTSW ax
    stateKernel_00446398_004465c7:
        SAHF
    stateKernel_00446398_004465c8:
        FLD dword ptr [esi + 0x180]
    stateKernel_00446398_004465ce:
        FLD dword ptr [esi + 0x188]
    stateKernel_00446398_004465d4:
        JB stateKernel_00446398_00446641
    stateKernel_00446398_004465d6:
        FLD dword ptr [esp + 0x20]
    stateKernel_00446398_004465da:
        FCOMP dword ptr [ebx + 0x20]
    stateKernel_00446398_004465dd:
        FNSTSW ax
    stateKernel_00446398_004465df:
        SAHF
    stateKernel_00446398_004465e0:
        JBE stateKernel_00446398_00446609
    stateKernel_00446398_004465e2:
        FSTP st(2)
    stateKernel_00446398_004465e4:
        FSTP st(4)
    stateKernel_00446398_004465e6:
        FSTP st(1)
    stateKernel_00446398_004465e8:
        FXCH st(2)
    stateKernel_00446398_004465ea:
        FSUB dword ptr [ebx - 0x18]
    stateKernel_00446398_004465ed:
        FMUL st(0), st(0)
    stateKernel_00446398_004465ef:
        FLD dword ptr [esp + 0x24]
    stateKernel_00446398_004465f3:
        FSUB dword ptr [ebx - 0x14]
    stateKernel_00446398_004465f6:
        FXCH st(3)
    stateKernel_00446398_004465f8:
        FSUB dword ptr [ebx - 0x10]
    stateKernel_00446398_004465fb:
        FXCH st(3)
    stateKernel_00446398_004465fd:
        FMUL st(0), st(0)
    stateKernel_00446398_004465ff:
        FADDP st(1), st(0)
    stateKernel_00446398_00446601:
        FXCH st(2)
    stateKernel_00446398_00446603:
        FMUL st(0), st(0)
    stateKernel_00446398_00446605:
        FADDP st(2), st(0)
    stateKernel_00446398_00446607:
        JMP stateKernel_00446398_00446663
    stateKernel_00446398_00446609:
        FLD dword ptr [esp + 0x20]
    stateKernel_00446398_0044660d:
        FMUL st(6), st(0)
    stateKernel_00446398_0044660f:
        FMUL st(4), st(0)
    stateKernel_00446398_00446611:
        FMULP st(3), st(0)
    stateKernel_00446398_00446613:
        FXCH st(5)
    stateKernel_00446398_00446615:
        FADD dword ptr [esp + 0x38]
    stateKernel_00446398_00446619:
        FXCH st(3)
    stateKernel_00446398_0044661b:
        FADD dword ptr [esp + 0x3c]
    stateKernel_00446398_0044661f:
        FXCH st(1)
    stateKernel_00446398_00446621:
        FSUBP st(3), st(0)
    stateKernel_00446398_00446623:
        FXCH st(2)
    stateKernel_00446398_00446625:
        FMUL st(0), st(0)
    stateKernel_00446398_00446627:
        FXCH st(1)
    stateKernel_00446398_00446629:
        FADD dword ptr [esp + 0x40]
    stateKernel_00446398_0044662d:
        FSUBRP st(4), st(0)
    stateKernel_00446398_0044662f:
        FXCH st(3)
    stateKernel_00446398_00446631:
        FMUL st(0), st(0)
    stateKernel_00446398_00446633:
        FXCH st(1)
    stateKernel_00446398_00446635:
        FSUB dword ptr [esp + 0x24]
    stateKernel_00446398_00446639:
        FMUL st(0), st(0)
    stateKernel_00446398_0044663b:
        FADDP st(3), st(0)
    stateKernel_00446398_0044663d:
        FADDP st(2), st(0)
    stateKernel_00446398_0044663f:
        JMP stateKernel_00446398_00446663
    stateKernel_00446398_00446641:
        FSTP st(2)
    stateKernel_00446398_00446643:
        FSTP st(4)
    stateKernel_00446398_00446645:
        FSTP st(1)
    stateKernel_00446398_00446647:
        FSTP st(2)
    stateKernel_00446398_00446649:
        FSTP st(1)
    stateKernel_00446398_0044664b:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00446398_0044664f:
        FMUL st(0), st(0)
    stateKernel_00446398_00446651:
        FLD dword ptr [esp + 0x18]
    stateKernel_00446398_00446655:
        FMUL st(0), st(0)
    stateKernel_00446398_00446657:
        FADDP st(1), st(0)
    stateKernel_00446398_00446659:
        FLD dword ptr [esp + 0x28]
    stateKernel_00446398_0044665d:
        FMUL st(0), st(0)
    stateKernel_00446398_0044665f:
        FADDP st(1), st(0)
    stateKernel_00446398_00446661:
        FXCH st(1)
    stateKernel_00446398_00446663:
        FDIVP st(1), st(0)
    stateKernel_00446398_00446665:
        TEST ebp, ebp
    stateKernel_00446398_00446667:
        JE stateKernel_00446398_00446672
    stateKernel_00446398_00446669:
        FCOM dword ptr [esp + 0x14]
    stateKernel_00446398_0044666d:
        FNSTSW ax
    stateKernel_00446398_0044666f:
        SAHF
    stateKernel_00446398_00446670:
        JAE stateKernel_00446398_00446678
    stateKernel_00446398_00446672:
        MOV ebp, edx
    stateKernel_00446398_00446674:
        FST dword ptr [esp + 0x14]
    stateKernel_00446398_00446678:
        FSTP st(0)
    stateKernel_00446398_0044667a:
        ADD ebx, 0x98
    stateKernel_00446398_00446680:
        ADD edx, 0x98
    stateKernel_00446398_00446686:
        INC ecx
    stateKernel_00446398_00446687:
        CMP ecx, edi
    stateKernel_00446398_00446689:
        JL stateKernel_00446398_00446468
    stateKernel_00446398_0044668f:
        MOV edi, dword ptr [esp + 0x10]
    stateKernel_00446398_00446693:
        MOV ebx, dword ptr [esp + 0xc]
    stateKernel_00446398_00446697:
        FLD dword ptr [esp + 8]
    stateKernel_00446398_0044669b:
        FLD dword ptr [esp + 0x2c]
    stateKernel_00446398_0044669f:
        FLD dword ptr [esp + 0x34]
    stateKernel_00446398_004466a3:
        FLD dword ptr [esp + 0x30]
    stateKernel_00446398_004466a7:
        FLD dword ptr [esp + 4]
    stateKernel_00446398_004466ab:
        MOV edx, dword ptr [edi + 0x170]
    stateKernel_00446398_004466b1:
        TEST ebp, ebp
    stateKernel_00446398_004466b3:
        JE stateKernel_00446398_004467b9
    stateKernel_00446398_004466b9:
        FSTP st(1)
    stateKernel_00446398_004466bb:
        FSTP st(0)
    stateKernel_00446398_004466bd:
        FSTP st(2)
    stateKernel_00446398_004466bf:
        FSTP st(0)
    stateKernel_00446398_004466c1:
        FSTP st(0)
    stateKernel_00446398_004466c3:
        CMP ebp, edx
    stateKernel_00446398_004466c5:
        JE stateKernel_00446398_004467ae
    stateKernel_00446398_004466cb:
        MOVZX eax, byte ptr [edi + 0xe4]
    stateKernel_00446398_004466d2:
        TEST eax, eax
    stateKernel_00446398_004466d4:
        JE stateKernel_00446398_00446706
    stateKernel_00446398_004466d6:
        MOV eax, 0xff
    stateKernel_00446398_004466db:
        TEST ebp, ebp
    stateKernel_00446398_004466dd:
        MOV byte ptr [esp], al
    stateKernel_00446398_004466e0:
        MOV byte ptr [esp + 1], al
    stateKernel_00446398_004466e4:
        MOV byte ptr [esp + 2], al
    stateKernel_00446398_004466e8:
        MOV byte ptr [esp + 3], al
    stateKernel_00446398_004466ec:
        JE stateKernel_00446398_004467a4
    stateKernel_00446398_004466f2:
        MOV ecx, OFFSET strategyString_009c4aa8
    stateKernel_00446398_004466f7:
        PUSH dword ptr [esp]
    stateKernel_00446398_004466fa:
        XOR edx, edx
    stateKernel_00446398_004466fc:
        PUSH 0
    stateKernel_00446398_004466fe:
        CALL aiAddDebugText
    stateKernel_00446398_00446703:
        MOV edi, dword ptr [ebx + 4]
    stateKernel_00446398_00446706:
        MOV dword ptr [edi + 0x170], ebp
    stateKernel_00446398_0044670c:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_00446398_0044670f:
        FLD dword ptr [strategyLiteral_008f9df8]
    stateKernel_00446398_00446715:
        MOV dword ptr [eax + 0x174], 0
    stateKernel_00446398_0044671f:
        MOV edi, dword ptr [ebx + 4]
    stateKernel_00446398_00446722:
        MOV edx, dword ptr [edi + 0x170]
    stateKernel_00446398_00446728:
        TEST edx, edx
    stateKernel_00446398_0044672a:
        JE stateKernel_00446398_0044673f
    stateKernel_00446398_0044672c:
        FLD dword ptr [edi + 0x174]
    stateKernel_00446398_00446732:
        FADD dword ptr [esp + 0x6c]
    stateKernel_00446398_00446736:
        FSTP dword ptr [edi + 0x174]
    stateKernel_00446398_0044673c:
        MOV edi, dword ptr [ebx + 4]
    stateKernel_00446398_0044673f:
        FLD dword ptr [edi + 0x178]
    stateKernel_00446398_00446745:
        FCOM st(1)
    stateKernel_00446398_00446747:
        FNSTSW ax
    stateKernel_00446398_00446749:
        SAHF
    stateKernel_00446398_0044674a:
        JBE stateKernel_00446398_00446759
    stateKernel_00446398_0044674c:
        FSUB dword ptr [esp + 0x6c]
    stateKernel_00446398_00446750:
        FST dword ptr [edi + 0x178]
    stateKernel_00446398_00446756:
        MOV edi, dword ptr [ebx + 4]
    stateKernel_00446398_00446759:
        FSTP st(0)
    stateKernel_00446398_0044675b:
        MOV eax, dword ptr [edi + 8]
    stateKernel_00446398_0044675e:
        MOVZX edx, byte ptr [eax + 0x5ac]
    stateKernel_00446398_00446765:
        TEST edx, edx
    stateKernel_00446398_00446767:
        JE stateKernel_00446398_0044677d
    stateKernel_00446398_00446769:
        FSTP st(0)
    stateKernel_00446398_0044676b:
        FLD dword ptr [edi + 0x17c]
    stateKernel_00446398_00446771:
        FADD dword ptr [esp + 0x6c]
    stateKernel_00446398_00446775:
        FSTP dword ptr [edi + 0x17c]
    stateKernel_00446398_0044677b:
        JMP stateKernel_00446398_00446783
    stateKernel_00446398_0044677d:
        FSTP dword ptr [edi + 0x17c]
    stateKernel_00446398_00446783:
        MOV ecx, ebx
    stateKernel_00446398_00446785:
        CALL strategySelectChild
    stateKernel_00446398_0044678a:
        MOV ecx, dword ptr [ebx + 0x1c]
    stateKernel_00446398_0044678d:
        TEST ecx, ecx
    stateKernel_00446398_0044678f:
        JE stateKernel_00446398_0044679a
    stateKernel_00446398_00446791:
        MOV eax, dword ptr [ecx]
    stateKernel_00446398_00446793:
        PUSH dword ptr [esp + 0x6c]
    stateKernel_00446398_00446797:
        CALL dword ptr [eax + 0xc]
    stateKernel_00446398_0044679a:
        ADD esp, 0x58
    stateKernel_00446398_0044679d:
        POP ebx
    stateKernel_00446398_0044679e:
        POP ebp
    stateKernel_00446398_0044679f:
        POP esi
    stateKernel_00446398_004467a0:
        POP edi
    stateKernel_00446398_004467a1:
        RET 4
    stateKernel_00446398_004467a4:
        MOV ecx, OFFSET strategyString_009c4abc
    stateKernel_00446398_004467a9:
        JMP stateKernel_00446398_004466f7
    stateKernel_00446398_004467ae:
        FLD dword ptr [strategyLiteral_008f9df8]
    stateKernel_00446398_004467b4:
        JMP stateKernel_00446398_00446728
    stateKernel_00446398_004467b9:
        TEST edx, edx
    stateKernel_00446398_004467bb:
        JE stateKernel_00446398_004468f6
    stateKernel_00446398_004467c1:
        FXCH st(4)
    stateKernel_00446398_004467c3:
        FSTP dword ptr [esp + 8]
    stateKernel_00446398_004467c7:
        FLD dword ptr [esi + 0x180]
    stateKernel_00446398_004467cd:
        FSUB dword ptr [edx + 0x24]
    stateKernel_00446398_004467d0:
        FST dword ptr [esp + 0x38]
    stateKernel_00446398_004467d4:
        FLD dword ptr [esi + 0x184]
    stateKernel_00446398_004467da:
        FSUB dword ptr [edx + 0x28]
    stateKernel_00446398_004467dd:
        FST dword ptr [esp + 0x3c]
    stateKernel_00446398_004467e1:
        FLD dword ptr [esi + 0x188]
    stateKernel_00446398_004467e7:
        FSUB dword ptr [edx + 0x2c]
    stateKernel_00446398_004467ea:
        FLD dword ptr [edx + 0x54]
    stateKernel_00446398_004467ed:
        FMULP st(3), st(0)
    stateKernel_00446398_004467ef:
        FLD dword ptr [edx + 0x58]
    stateKernel_00446398_004467f2:
        FMULP st(2), st(0)
    stateKernel_00446398_004467f4:
        FXCH st(1)
    stateKernel_00446398_004467f6:
        FADDP st(2), st(0)
    stateKernel_00446398_004467f8:
        FLD dword ptr [edx + 0x5c]
    stateKernel_00446398_004467fb:
        FMUL st(0), st(1)
    stateKernel_00446398_004467fd:
        FADDP st(2), st(0)
    stateKernel_00446398_004467ff:
        FXCH st(1)
    stateKernel_00446398_00446801:
        FST dword ptr [esp + 0x40]
    stateKernel_00446398_00446805:
        FCOMP dword ptr [strategyLiteral_008f9df8]
    stateKernel_00446398_0044680b:
        FNSTSW ax
    stateKernel_00446398_0044680d:
        SAHF
    stateKernel_00446398_0044680e:
        FLD dword ptr [esp + 8]
    stateKernel_00446398_00446812:
        JAE stateKernel_00446398_00446820
    stateKernel_00446398_00446814:
        FLD dword ptr [strategyLiteral_008f9df8]
    stateKernel_00446398_0044681a:
        FSTP dword ptr [esp + 0x40]
    stateKernel_00446398_0044681e:
        JMP stateKernel_00446398_0044683b
    stateKernel_00446398_00446820:
        FLD dword ptr [strategyLiteral_008f9dfc]
    stateKernel_00446398_00446826:
        FLD dword ptr [esp + 0x40]
    stateKernel_00446398_0044682a:
        FCOM st(1)
    stateKernel_00446398_0044682c:
        FNSTSW ax
    stateKernel_00446398_0044682e:
        SAHF
    stateKernel_00446398_0044682f:
        FXCH st(1)
    stateKernel_00446398_00446831:
        JBE stateKernel_00446398_00446835
    stateKernel_00446398_00446833:
        FST st(1)
    stateKernel_00446398_00446835:
        FSTP st(0)
    stateKernel_00446398_00446837:
        FSTP dword ptr [esp + 0x40]
    stateKernel_00446398_0044683b:
        FXCH st(3)
    stateKernel_00446398_0044683d:
        FSTP dword ptr [esp + 0x34]
    stateKernel_00446398_00446841:
        XOR esi, esi
    stateKernel_00446398_00446843:
        FXCH st(3)
    stateKernel_00446398_00446845:
        FSTP dword ptr [esp + 0x2c]
    stateKernel_00446398_00446849:
        FXCH st(1)
    stateKernel_00446398_0044684b:
        FSTP dword ptr [esp + 8]
    stateKernel_00446398_0044684f:
        FLD dword ptr [esp + 0x40]
    stateKernel_00446398_00446853:
        FLD dword ptr [edx + 0x3c]
    stateKernel_00446398_00446856:
        FMUL st(0), st(1)
    stateKernel_00446398_00446858:
        FLD dword ptr [edx + 0x40]
    stateKernel_00446398_0044685b:
        FMUL st(0), st(2)
    stateKernel_00446398_0044685d:
        FLD dword ptr [edx + 0x44]
    stateKernel_00446398_00446860:
        FMULP st(3), st(0)
    stateKernel_00446398_00446862:
        FXCH st(2)
    stateKernel_00446398_00446864:
        FSUBP st(4), st(0)
    stateKernel_00446398_00446866:
        FXCH st(3)
    stateKernel_00446398_00446868:
        FMUL st(0), st(0)
    stateKernel_00446398_0044686a:
        FLD dword ptr [esp + 0x38]
    stateKernel_00446398_0044686e:
        FSUBRP st(4), st(0)
    stateKernel_00446398_00446870:
        FXCH st(3)
    stateKernel_00446398_00446872:
        FMUL st(0), st(0)
    stateKernel_00446398_00446874:
        FLD dword ptr [esp + 0x3c]
    stateKernel_00446398_00446878:
        FSUBRP st(2), st(0)
    stateKernel_00446398_0044687a:
        FXCH st(1)
    stateKernel_00446398_0044687c:
        FMUL st(0), st(0)
    stateKernel_00446398_0044687e:
        FADDP st(1), st(0)
    stateKernel_00446398_00446880:
        FADDP st(2), st(0)
    stateKernel_00446398_00446882:
        FXCH st(1)
    stateKernel_00446398_00446884:
        FCOMP dword ptr [edx + 0x64]
    stateKernel_00446398_00446887:
        FNSTSW ax
    stateKernel_00446398_00446889:
        SAHF
    stateKernel_00446398_0044688a:
        MOV eax, 1
    stateKernel_00446398_0044688f:
        JBE stateKernel_00446398_00446893
    stateKernel_00446398_00446891:
        MOV eax, esi
    stateKernel_00446398_00446893:
        MOVZX eax, al
    stateKernel_00446398_00446896:
        TEST eax, eax
    stateKernel_00446398_00446898:
        FLD dword ptr [esp + 8]
    stateKernel_00446398_0044689c:
        FLD dword ptr [esp + 0x2c]
    stateKernel_00446398_004468a0:
        FLD dword ptr [esp + 0x34]
    stateKernel_00446398_004468a4:
        JNE stateKernel_00446398_004468b5
    stateKernel_00446398_004468a6:
        FSTP st(3)
    stateKernel_00446398_004468a8:
        FSTP st(3)
    stateKernel_00446398_004468aa:
        FSTP st(0)
    stateKernel_00446398_004468ac:
        FSTP st(1)
    stateKernel_00446398_004468ae:
        FSTP st(0)
    stateKernel_00446398_004468b0:
        JMP stateKernel_00446398_004466c3
    stateKernel_00446398_004468b5:
        FXCH st(2)
    stateKernel_00446398_004468b7:
        FCOMP st(4)
    stateKernel_00446398_004468b9:
        FXCH st(3)
    stateKernel_00446398_004468bb:
        FSTP st(0)
    stateKernel_00446398_004468bd:
        FNSTSW ax
    stateKernel_00446398_004468bf:
        SAHF
    stateKernel_00446398_004468c0:
        JA stateKernel_00446398_004468cd
    stateKernel_00446398_004468c2:
        FSTP st(1)
    stateKernel_00446398_004468c4:
        FSTP st(1)
    stateKernel_00446398_004468c6:
        FSTP st(0)
    stateKernel_00446398_004468c8:
        JMP stateKernel_00446398_004466c3
    stateKernel_00446398_004468cd:
        FLD dword ptr [edx + 0x48]
    stateKernel_00446398_004468d0:
        FMULP st(2), st(0)
    stateKernel_00446398_004468d2:
        FLD dword ptr [edx + 0x4c]
    stateKernel_00446398_004468d5:
        FMULP st(1), st(0)
    stateKernel_00446398_004468d7:
        FADDP st(1), st(0)
    stateKernel_00446398_004468d9:
        FLD dword ptr [edx + 0x50]
    stateKernel_00446398_004468dc:
        FMULP st(2), st(0)
    stateKernel_00446398_004468de:
        FADDP st(1), st(0)
    stateKernel_00446398_004468e0:
        FCOMP dword ptr [strategyLiteral_008f9df8]
    stateKernel_00446398_004468e6:
        FNSTSW ax
    stateKernel_00446398_004468e8:
        SAHF
    stateKernel_00446398_004468e9:
        JBE stateKernel_00446398_004466c3
    stateKernel_00446398_004468ef:
        MOV ebp, edx
    stateKernel_00446398_004468f1:
        JMP stateKernel_00446398_004466c3
    stateKernel_00446398_004468f6:
        FSTP st(1)
    stateKernel_00446398_004468f8:
        FSTP st(0)
    stateKernel_00446398_004468fa:
        FSTP st(2)
    stateKernel_00446398_004468fc:
        FSTP st(0)
    stateKernel_00446398_004468fe:
        FSTP st(0)
    stateKernel_00446398_00446900:
        JMP stateKernel_00446398_004466c3
    }
}
__declspec(naked) float __fastcall stateKernel_00446908(NativeAIStateStack*, void*) { //00446908
    __asm {
    stateKernel_00446908_00446908:
        FLD dword ptr [strategyLiteral_008f9e00]
    stateKernel_00446908_0044690e:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00446910(NativeAIStateStack*, void*, float) { //00446910
    __asm {
    stateKernel_00446910_00446910:
        PUSH edi
    stateKernel_00446910_00446911:
        PUSH esi
    stateKernel_00446910_00446912:
        PUSH ebp
    stateKernel_00446910_00446913:
        PUSH ebx
    stateKernel_00446910_00446914:
        SUB esp, 0x24
    stateKernel_00446910_00446917:
        MOV ebp, ecx
    stateKernel_00446910_00446919:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00446910_0044691c:
        CALL AIPlayerPathClearance
    stateKernel_00446910_00446921:
        FSTP dword ptr [esp + 0x20]
    stateKernel_00446910_00446925:
        MOV ebx, dword ptr [ebp + 4]
    stateKernel_00446910_00446928:
        MOV esi, dword ptr [ebx + 8]
    stateKernel_00446910_0044692b:
        FLD dword ptr [esi + 0x7c]
    stateKernel_00446910_0044692e:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_00446910_00446932:
        FLD dword ptr [strategyLiteral_008f9e04]
    stateKernel_00446910_00446938:
        FSTP dword ptr [esp]
    stateKernel_00446910_0044693b:
        CALL strategyCosFloat
    stateKernel_00446910_00446940:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00446910_00446944:
        FCOMP st(1)
    stateKernel_00446910_00446946:
        FNSTSW ax
    stateKernel_00446910_00446948:
        SAHF
    stateKernel_00446910_00446949:
        JBE stateKernel_00446910_00446a41
    stateKernel_00446910_0044694f:
        FLD dword ptr [esi + 0x78]
    stateKernel_00446910_00446952:
        FLD dword ptr [esi + 0x7c]
    stateKernel_00446910_00446955:
        FLD dword ptr [esi + 0x80]
    stateKernel_00446910_0044695b:
        FLD dword ptr [esi + 0x168]
    stateKernel_00446910_00446961:
        FST dword ptr [esp + 0x1c]
    stateKernel_00446910_00446965:
        FMUL st(0), st(0)
    stateKernel_00446910_00446967:
        FLD dword ptr [esi + 0x16c]
    stateKernel_00446910_0044696d:
        FLD st(0)
    stateKernel_00446910_0044696f:
        FMUL st(0), st(0)
    stateKernel_00446910_00446971:
        FLD dword ptr [esi + 0x170]
    stateKernel_00446910_00446977:
        FXCH st(1)
    stateKernel_00446910_00446979:
        FADDP st(3), st(0)
    stateKernel_00446910_0044697b:
        FLD st(0)
    stateKernel_00446910_0044697d:
        FMUL st(0), st(0)
    stateKernel_00446910_0044697f:
        FADDP st(3), st(0)
    stateKernel_00446910_00446981:
        FXCH st(2)
    stateKernel_00446910_00446983:
        FSQRT
    stateKernel_00446910_00446985:
        FLD dword ptr [strategyLiteral_008f9e08]
    stateKernel_00446910_0044698b:
        FCOM st(1)
    stateKernel_00446910_0044698d:
        FNSTSW ax
    stateKernel_00446910_0044698f:
        SAHF
    stateKernel_00446910_00446990:
        JE stateKernel_00446910_00446c8d
    stateKernel_00446910_00446996:
        FSTP st(0)
    stateKernel_00446910_00446998:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00446910_0044699c:
        FDIV st(0), st(1)
    stateKernel_00446910_0044699e:
        FXCH st(1)
    stateKernel_00446910_004469a0:
        FDIV st(2), st(0)
    stateKernel_00446910_004469a2:
        FDIVP st(3), st(0)
    stateKernel_00446910_004469a4:
        FMUL st(0), st(5)
    stateKernel_00446910_004469a6:
        FXCH st(1)
    stateKernel_00446910_004469a8:
        FMUL st(0), st(4)
    stateKernel_00446910_004469aa:
        FADDP st(1), st(0)
    stateKernel_00446910_004469ac:
        FXCH st(1)
    stateKernel_00446910_004469ae:
        FMUL st(0), st(2)
    stateKernel_00446910_004469b0:
        FADDP st(1), st(0)
    stateKernel_00446910_004469b2:
        FCOMP st(4)
    stateKernel_00446910_004469b4:
        FNSTSW ax
    stateKernel_00446910_004469b6:
        SAHF
    stateKernel_00446910_004469b7:
        JBE stateKernel_00446910_00446cad
    stateKernel_00446910_004469bd:
        FSTP st(3)
    stateKernel_00446910_004469bf:
        FLD dword ptr [strategyLiteral_008f9e0c]
    stateKernel_00446910_004469c5:
        FMUL st(2), st(0)
    stateKernel_00446910_004469c7:
        FMUL st(1), st(0)
    stateKernel_00446910_004469c9:
        FMULP st(3), st(0)
    stateKernel_00446910_004469cb:
        LEA eax, [esp + 4]
    stateKernel_00446910_004469cf:
        FXCH st(1)
    stateKernel_00446910_004469d1:
        FADD dword ptr [esi + 0x84]
    stateKernel_00446910_004469d7:
        FXCH st(1)
    stateKernel_00446910_004469d9:
        FADD dword ptr [esi + 0x88]
    stateKernel_00446910_004469df:
        FXCH st(2)
    stateKernel_00446910_004469e1:
        FADD dword ptr [esi + 0x8c]
    stateKernel_00446910_004469e7:
        FXCH st(1)
    stateKernel_00446910_004469e9:
        FSTP dword ptr [esp + 4]
    stateKernel_00446910_004469ed:
        FXCH st(1)
    stateKernel_00446910_004469ef:
        FSTP dword ptr [esp + 8]
    stateKernel_00446910_004469f3:
        FSTP dword ptr [esp + 0xc]
    stateKernel_00446910_004469f7:
        PUSH eax
    stateKernel_00446910_004469f8:
        MOV ecx, dword ptr [ebx + 0x134]
    stateKernel_00446910_004469fe:
        CALL strategyTrackingPoint
    stateKernel_00446910_00446a03:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00446910_00446a06:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_00446910_00446a0c:
        MOV byte ptr [edx + 8], 1
    stateKernel_00446910_00446a10:
        MOV ebx, dword ptr [ebp + 4]
    stateKernel_00446910_00446a13:
        MOV ecx, dword ptr [ebx + 0xd0]
    stateKernel_00446910_00446a19:
        PUSH 5
    stateKernel_00446910_00446a1b:
        CALL strategyZeroArgument
    stateKernel_00446910_00446a20:
        MOVZX eax, al
    stateKernel_00446910_00446a23:
        TEST eax, eax
    stateKernel_00446910_00446a25:
        JE stateKernel_00446910_00446a37
    stateKernel_00446910_00446a27:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00446910_00446a2a:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_00446910_00446a30:
        MOV dword ptr [edx + 0x2c], 5
    stateKernel_00446910_00446a37:
        ADD esp, 0x24
    stateKernel_00446910_00446a3a:
        POP ebx
    stateKernel_00446910_00446a3b:
        POP ebp
    stateKernel_00446910_00446a3c:
        POP esi
    stateKernel_00446910_00446a3d:
        POP edi
    stateKernel_00446910_00446a3e:
        RET 4
    stateKernel_00446910_00446a41:
        FSTP st(0)
    stateKernel_00446910_00446a43:
        CALL aiRoadRegistry
    stateKernel_00446910_00446a48:
        MOV ebx, eax
    stateKernel_00446910_00446a4a:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00446910_00446a4d:
        MOV edx, dword ptr [ecx]
    stateKernel_00446910_00446a4f:
        CALL dword ptr [edx + 0x34]
    stateKernel_00446910_00446a52:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_00446910_00446a56:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00446910_00446a59:
        MOV edx, dword ptr [ecx]
    stateKernel_00446910_00446a5b:
        CALL dword ptr [edx + 0x30]
    stateKernel_00446910_00446a5e:
        ADD esp, -0xc
    stateKernel_00446910_00446a61:
        LEA edx, [esp + 0x1c]
    stateKernel_00446910_00446a65:
        MOV ecx, ebx
    stateKernel_00446910_00446a67:
        MOV dword ptr [esp], edx
    stateKernel_00446910_00446a6a:
        FLD dword ptr [esp + 0x28]
    stateKernel_00446910_00446a6e:
        FSTP dword ptr [esp + 4]
    stateKernel_00446910_00446a72:
        MOV dword ptr [esp + 8], eax
    stateKernel_00446910_00446a76:
        CALL aiRoadTangent
    stateKernel_00446910_00446a7b:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00446910_00446a7e:
        CALL IsAIPlayerFeaturedRace
    stateKernel_00446910_00446a83:
        MOVZX eax, al
    stateKernel_00446910_00446a86:
        TEST eax, eax
    stateKernel_00446910_00446a88:
        JNE stateKernel_00446910_00446a8e
    stateKernel_00446910_00446a8a:
        XOR eax, eax
    stateKernel_00446910_00446a8c:
        JMP stateKernel_00446910_00446abe
    stateKernel_00446910_00446a8e:
        FLD dword ptr [esp + 0x10]
    stateKernel_00446910_00446a92:
        FMUL dword ptr [esi + 0x78]
    stateKernel_00446910_00446a95:
        FLD dword ptr [esp + 0x14]
    stateKernel_00446910_00446a99:
        FMUL dword ptr [esi + 0x7c]
    stateKernel_00446910_00446a9c:
        FADDP st(1), st(0)
    stateKernel_00446910_00446a9e:
        FLD dword ptr [esp + 0x18]
    stateKernel_00446910_00446aa2:
        FMUL dword ptr [esi + 0x80]
    stateKernel_00446910_00446aa8:
        FADDP st(1), st(0)
    stateKernel_00446910_00446aaa:
        FCOMP dword ptr [strategyLiteral_008f9e10]
    stateKernel_00446910_00446ab0:
        FNSTSW ax
    stateKernel_00446910_00446ab2:
        SAHF
    stateKernel_00446910_00446ab3:
        JAE stateKernel_00446910_00446abc
    stateKernel_00446910_00446ab5:
        MOV eax, 1
    stateKernel_00446910_00446aba:
        JMP stateKernel_00446910_00446abe
    stateKernel_00446910_00446abc:
        XOR eax, eax
    stateKernel_00446910_00446abe:
        ADD esp, -8
    stateKernel_00446910_00446ac1:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_00446910_00446ac4:
        MOV ecx, dword ptr [edx + 0x134]
    stateKernel_00446910_00446aca:
        FLD dword ptr [esp + 0x28]
    stateKernel_00446910_00446ace:
        FSTP dword ptr [esp]
    stateKernel_00446910_00446ad1:
        MOV byte ptr [esp + 4], al
    stateKernel_00446910_00446ad5:
        CALL strategyTrackingRoad
    stateKernel_00446910_00446ada:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_00446910_00446add:
        MOV eax, dword ptr [edx + 0x140]
    stateKernel_00446910_00446ae3:
        MOVZX ebx, byte ptr [eax]
    stateKernel_00446910_00446ae6:
        TEST ebx, ebx
    stateKernel_00446910_00446ae8:
        JE stateKernel_00446910_00446af5
    stateKernel_00446910_00446aea:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_00446910_00446af0:
        JMP stateKernel_00446910_00446c69
    stateKernel_00446910_00446af5:
        MOV ebx, dword ptr [edx + 8]
    stateKernel_00446910_00446af8:
        FLD dword ptr [ebx + 0x168]
    stateKernel_00446910_00446afe:
        FLD dword ptr [ebx + 0x16c]
    stateKernel_00446910_00446b04:
        FXCH st(1)
    stateKernel_00446910_00446b06:
        FMUL st(0), st(0)
    stateKernel_00446910_00446b08:
        FXCH st(1)
    stateKernel_00446910_00446b0a:
        FMUL st(0), st(0)
    stateKernel_00446910_00446b0c:
        FLD dword ptr [ebx + 0x170]
    stateKernel_00446910_00446b12:
        FXCH st(1)
    stateKernel_00446910_00446b14:
        FADDP st(2), st(0)
    stateKernel_00446910_00446b16:
        FMUL st(0), st(0)
    stateKernel_00446910_00446b18:
        FADDP st(1), st(0)
    stateKernel_00446910_00446b1a:
        FSQRT
    stateKernel_00446910_00446b1c:
        FCOMP dword ptr [strategyLiteral_008f9e14]
    stateKernel_00446910_00446b22:
        FNSTSW ax
    stateKernel_00446910_00446b24:
        SAHF
    stateKernel_00446910_00446b25:
        JBE stateKernel_00446910_00446bea
    stateKernel_00446910_00446b2b:
        MOV eax, dword ptr [edx]
    stateKernel_00446910_00446b2d:
        MOV ecx, edx
    stateKernel_00446910_00446b2f:
        CALL dword ptr [eax + 0x30]
    stateKernel_00446910_00446b32:
        MOV ebx, eax
    stateKernel_00446910_00446b34:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00446910_00446b37:
        MOV edx, dword ptr [ecx]
    stateKernel_00446910_00446b39:
        CALL dword ptr [edx + 0x34]
    stateKernel_00446910_00446b3c:
        XOR edi, edi
    stateKernel_00446910_00446b3e:
        PUSH edx
        MOV edx, dword ptr [strategyHandbrakeCount]
        MOV esi, dword ptr [edx]
        POP edx
    stateKernel_00446910_00446b44:
        TEST esi, esi
    stateKernel_00446910_00446b46:
        JLE stateKernel_00446910_00446cb8
    stateKernel_00446910_00446b4c:
        PUSH edx
        MOV edx, dword ptr [strategyHandbrakeEntries]
        MOV ecx, dword ptr [edx]
        POP edx
    stateKernel_00446910_00446b52:
        LEA eax, [edi + edi]
    stateKernel_00446910_00446b55:
        ADD eax, eax
    stateKernel_00446910_00446b57:
        LEA edx, [eax + eax]
    stateKernel_00446910_00446b5a:
        ADD edx, eax
    stateKernel_00446910_00446b5c:
        CMP ebx, dword ptr [edx + ecx]
    stateKernel_00446910_00446b5f:
        JNE stateKernel_00446910_00446b7a
    stateKernel_00446910_00446b61:
        FCOM dword ptr [edx + ecx + 4]
    stateKernel_00446910_00446b65:
        FNSTSW ax
    stateKernel_00446910_00446b67:
        SAHF
    stateKernel_00446910_00446b68:
        JBE stateKernel_00446910_00446b7a
    stateKernel_00446910_00446b6a:
        FCOM dword ptr [edx + ecx + 8]
    stateKernel_00446910_00446b6e:
        FNSTSW ax
    stateKernel_00446910_00446b70:
        SAHF
    stateKernel_00446910_00446b71:
        JAE stateKernel_00446910_00446b7a
    stateKernel_00446910_00446b73:
        MOV eax, 1
    stateKernel_00446910_00446b78:
        JMP stateKernel_00446910_00446b7c
    stateKernel_00446910_00446b7a:
        XOR eax, eax
    stateKernel_00446910_00446b7c:
        TEST eax, eax
    stateKernel_00446910_00446b7e:
        JNE stateKernel_00446910_00446ca6
    stateKernel_00446910_00446b84:
        ADD edx, 0xc
    stateKernel_00446910_00446b87:
        INC edi
    stateKernel_00446910_00446b88:
        CMP edi, esi
    stateKernel_00446910_00446b8a:
        JL stateKernel_00446910_00446b5c
    stateKernel_00446910_00446b8c:
        FSTP st(0)
    stateKernel_00446910_00446b8e:
        MOV edi, 0xffffffff
    stateKernel_00446910_00446b93:
        TEST edi, edi
    stateKernel_00446910_00446b95:
        JGE stateKernel_00446910_00446b9c
    stateKernel_00446910_00446b97:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_00446910_00446b9a:
        JMP stateKernel_00446910_00446bea
    stateKernel_00446910_00446b9c:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00446910_00446b9f:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_00446910_00446ba5:
        PUSH 3
    stateKernel_00446910_00446ba7:
        CALL strategyZeroArgument
    stateKernel_00446910_00446bac:
        MOVZX eax, al
    stateKernel_00446910_00446baf:
        TEST eax, eax
    stateKernel_00446910_00446bb1:
        JE stateKernel_00446910_00446be7
    stateKernel_00446910_00446bb3:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00446910_00446bb6:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_00446910_00446bbc:
        MOV dword ptr [edx + 0x2c], 3
    stateKernel_00446910_00446bc3:
        MOV ebx, dword ptr [ebp + 4]
    stateKernel_00446910_00446bc6:
        MOV dword ptr [ebx + 0x178], 0x3f800000
    stateKernel_00446910_00446bd0:
        MOV esi, dword ptr [ebp + 4]
    stateKernel_00446910_00446bd3:
        MOV edi, dword ptr [esi + 0x140]
    stateKernel_00446910_00446bd9:
        MOV ecx, dword ptr [esi + 0xd0]
    stateKernel_00446910_00446bdf:
        MOVZX ebx, byte ptr [edi]
    stateKernel_00446910_00446be2:
        JMP stateKernel_00446910_00446c69
    stateKernel_00446910_00446be7:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_00446910_00446bea:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_00446910_00446bf0:
        PUSH edx
        MOV edx, dword ptr [strategyCell9315e0]
        FLD dword ptr [edx]
        POP edx
    stateKernel_00446910_00446bf6:
        FMUL dword ptr [strategyLiteral_008f9e0c]
    stateKernel_00446910_00446bfc:
        FCOMP dword ptr [ecx + 0x610]
    stateKernel_00446910_00446c02:
        FNSTSW ax
    stateKernel_00446910_00446c04:
        SAHF
    stateKernel_00446910_00446c05:
        JB stateKernel_00446910_00446c12
    stateKernel_00446910_00446c07:
        MOV eax, dword ptr [edx + 0x140]
    stateKernel_00446910_00446c0d:
        MOVZX ebx, byte ptr [eax]
    stateKernel_00446910_00446c10:
        JMP stateKernel_00446910_00446c69
    stateKernel_00446910_00446c12:
        MOV eax, dword ptr [edx + 0x134]
    stateKernel_00446910_00446c18:
        MOV byte ptr [eax + 8], 1
    stateKernel_00446910_00446c1c:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_00446910_00446c1f:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_00446910_00446c25:
        PUSH 5
    stateKernel_00446910_00446c27:
        CALL strategyZeroArgument
    stateKernel_00446910_00446c2c:
        MOVZX eax, al
    stateKernel_00446910_00446c2f:
        TEST eax, eax
    stateKernel_00446910_00446c31:
        JE stateKernel_00446910_00446c57
    stateKernel_00446910_00446c33:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00446910_00446c36:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_00446910_00446c3c:
        MOV dword ptr [edx + 0x2c], 5
    stateKernel_00446910_00446c43:
        MOV ebx, dword ptr [ebp + 4]
    stateKernel_00446910_00446c46:
        MOV esi, dword ptr [ebx + 0x140]
    stateKernel_00446910_00446c4c:
        MOV ecx, dword ptr [ebx + 0xd0]
    stateKernel_00446910_00446c52:
        MOVZX ebx, byte ptr [esi]
    stateKernel_00446910_00446c55:
        JMP stateKernel_00446910_00446c69
    stateKernel_00446910_00446c57:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00446910_00446c5a:
        MOV edx, dword ptr [eax + 0x140]
    stateKernel_00446910_00446c60:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_00446910_00446c66:
        MOVZX ebx, byte ptr [edx]
    stateKernel_00446910_00446c69:
        CALL PhysicalVehicleDirectionNegative
    stateKernel_00446910_00446c6e:
        MOVZX eax, al
    stateKernel_00446910_00446c71:
        CMP ebx, eax
    stateKernel_00446910_00446c73:
        JE stateKernel_00446910_00446c83
    stateKernel_00446910_00446c75:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00446910_00446c78:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_00446910_00446c7e:
        CALL ReversePhysicalVehicleDirection
    stateKernel_00446910_00446c83:
        ADD esp, 0x24
    stateKernel_00446910_00446c86:
        POP ebx
    stateKernel_00446910_00446c87:
        POP ebp
    stateKernel_00446910_00446c88:
        POP esi
    stateKernel_00446910_00446c89:
        POP edi
    stateKernel_00446910_00446c8a:
        RET 4
    stateKernel_00446910_00446c8d:
        FSTP st(1)
    stateKernel_00446910_00446c8f:
        FSTP st(2)
    stateKernel_00446910_00446c91:
        FSTP st(0)
    stateKernel_00446910_00446c93:
        FLD dword ptr [strategyLiteral_008f9e08]
    stateKernel_00446910_00446c99:
        FLD dword ptr [strategyLiteral_008f9e08]
    stateKernel_00446910_00446c9f:
        FXCH st(2)
    stateKernel_00446910_00446ca1:
        JMP stateKernel_00446910_004469a4
    stateKernel_00446910_00446ca6:
        FSTP st(0)
    stateKernel_00446910_00446ca8:
        JMP stateKernel_00446910_00446b93
    stateKernel_00446910_00446cad:
        FSTP st(0)
    stateKernel_00446910_00446caf:
        FSTP st(0)
    stateKernel_00446910_00446cb1:
        FSTP st(0)
    stateKernel_00446910_00446cb3:
        JMP stateKernel_00446910_00446a41
    stateKernel_00446910_00446cb8:
        FSTP st(0)
    stateKernel_00446910_00446cba:
        JMP stateKernel_00446910_00446b8e
    }
}
__declspec(naked) float __fastcall stateKernel_00446cc0(NativeAIStateStack*, void*) { //00446cc0
    __asm {
    stateKernel_00446cc0_00446cc0:
        MOV ecx, dword ptr [ecx + 4]
    stateKernel_00446cc0_00446cc3:
        MOV eax, dword ptr [ecx + 0x140]
    stateKernel_00446cc0_00446cc9:
        MOVZX edx, byte ptr [eax]
    stateKernel_00446cc0_00446ccc:
        TEST edx, edx
    stateKernel_00446cc0_00446cce:
        JE stateKernel_00446cc0_00446ce5
    stateKernel_00446cc0_00446cd0:
        MOV eax, dword ptr [ecx + 8]
    stateKernel_00446cc0_00446cd3:
        MOVZX edx, byte ptr [eax + 0x5ac]
    stateKernel_00446cc0_00446cda:
        TEST edx, edx
    stateKernel_00446cc0_00446cdc:
        JNE stateKernel_00446cc0_00446ce5
    stateKernel_00446cc0_00446cde:
        FLD dword ptr [strategyLiteral_008f9e1c]
    stateKernel_00446cc0_00446ce4:
        RET
    stateKernel_00446cc0_00446ce5:
        FLD dword ptr [strategyLiteral_008f9e20]
    stateKernel_00446cc0_00446ceb:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00446cec(NativeAIStateStack*, void*, float) { //00446cec
    __asm {
    stateKernel_00446cec_00446cec:
        PUSH ebp
    stateKernel_00446cec_00446ced:
        MOV ebp, ecx
    stateKernel_00446cec_00446cef:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_00446cec_00446cf2:
        MOV eax, dword ptr [edx + 0x170]
    stateKernel_00446cec_00446cf8:
        TEST eax, eax
    stateKernel_00446cec_00446cfa:
        JE stateKernel_00446cec_00446d2c
    stateKernel_00446cec_00446cfc:
        ADD eax, 0x30
    stateKernel_00446cec_00446cff:
        MOV ecx, dword ptr [edx + 0x134]
    stateKernel_00446cec_00446d05:
        PUSH eax
    stateKernel_00446cec_00446d06:
        CALL strategyTrackingPoint
    stateKernel_00446cec_00446d0b:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00446cec_00446d0e:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_00446cec_00446d14:
        MOV byte ptr [edx + 8], 1
    stateKernel_00446cec_00446d18:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00446cec_00446d1b:
        MOV ebp, dword ptr [ecx + 0x134]
    stateKernel_00446cec_00446d21:
        MOV dword ptr [ebp + 0x2c], 5
    stateKernel_00446cec_00446d28:
        POP ebp
    stateKernel_00446cec_00446d29:
        RET 4
    stateKernel_00446cec_00446d2c:
        MOV ecx, dword ptr [edx + 0x134]
    stateKernel_00446cec_00446d32:
        CALL ResetAIPathTracking
    stateKernel_00446cec_00446d37:
        POP ebp
    stateKernel_00446cec_00446d38:
        RET 4
    }
}
__declspec(naked) float __fastcall stateKernel_00446d3c(NativeAIStateStack*, void*) { //00446d3c
    __asm {
    stateKernel_00446d3c_00446d3c:
        MOV eax, dword ptr [ecx + 4]
    stateKernel_00446d3c_00446d3f:
        CMP dword ptr [eax + 0x170], 0
    stateKernel_00446d3c_00446d46:
        JE stateKernel_00446d3c_00446d4f
    stateKernel_00446d3c_00446d48:
        FLD dword ptr [strategyLiteral_008f9e24]
    stateKernel_00446d3c_00446d4e:
        RET
    stateKernel_00446d3c_00446d4f:
        FLD dword ptr [strategyLiteral_008f9e28]
    stateKernel_00446d3c_00446d55:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00446d58(NativeAIStateStack*, void*, float) { //00446d58
    __asm {
    stateKernel_00446d58_00446d58:
        PUSH edi
    stateKernel_00446d58_00446d59:
        SUB esp, 0x2c
    stateKernel_00446d58_00446d5c:
        MOV edi, ecx
    stateKernel_00446d58_00446d5e:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00446d58_00446d61:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_00446d58_00446d67:
        CALL ResetAIPathTracking
    stateKernel_00446d58_00446d6c:
        MOV edx, dword ptr [edi + 4]
    stateKernel_00446d58_00446d6f:
        MOV eax, dword ptr [edx + 0x134]
    stateKernel_00446d58_00446d75:
        MOV dword ptr [eax], 0x3f800000
    stateKernel_00446d58_00446d7b:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00446d58_00446d7e:
        MOV eax, dword ptr [eax + 0x134]
    stateKernel_00446d58_00446d84:
        MOV dword ptr [eax + 0x2c], 4
    stateKernel_00446d58_00446d8b:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00446d58_00446d8e:
        MOV eax, dword ptr [eax + 8]
    stateKernel_00446d58_00446d91:
        FLD dword ptr [eax + 0x70]
    stateKernel_00446d58_00446d94:
        FLD dword ptr [eax + 0x60]
    stateKernel_00446d58_00446d97:
        FMUL st(0), st(1)
    stateKernel_00446d58_00446d99:
        FST dword ptr [esp + 8]
    stateKernel_00446d58_00446d9d:
        FLD dword ptr [eax + 0x64]
    stateKernel_00446d58_00446da0:
        FLD st(0)
    stateKernel_00446d58_00446da2:
        FMUL dword ptr [eax + 0x74]
    stateKernel_00446d58_00446da5:
        FST dword ptr [esp + 0xc]
    stateKernel_00446d58_00446da9:
        FLD dword ptr [eax + 0x6c]
    stateKernel_00446d58_00446dac:
        FLD st(0)
    stateKernel_00446d58_00446dae:
        FMUL dword ptr [eax + 0x7c]
    stateKernel_00446d58_00446db1:
        FST dword ptr [esp + 0x10]
    stateKernel_00446d58_00446db5:
        FLD dword ptr [eax + 0x80]
    stateKernel_00446d58_00446dbb:
        FMULP st(5), st(0)
    stateKernel_00446d58_00446dbd:
        FLD dword ptr [eax + 0x78]
    stateKernel_00446d58_00446dc0:
        FLD st(0)
    stateKernel_00446d58_00446dc2:
        FMULP st(4), st(0)
    stateKernel_00446d58_00446dc4:
        FXCH st(3)
    stateKernel_00446d58_00446dc6:
        FADDP st(5), st(0)
    stateKernel_00446d58_00446dc8:
        FLD dword ptr [eax + 0x68]
    stateKernel_00446d58_00446dcb:
        FLD st(0)
    stateKernel_00446d58_00446dcd:
        FMULP st(2), st(0)
    stateKernel_00446d58_00446dcf:
        FXCH st(1)
    stateKernel_00446d58_00446dd1:
        FADDP st(5), st(0)
    stateKernel_00446d58_00446dd3:
        FMUL st(0), st(5)
    stateKernel_00446d58_00446dd5:
        FMULP st(2), st(0)
    stateKernel_00446d58_00446dd7:
        FXCH st(1)
    stateKernel_00446d58_00446dd9:
        FSUBP st(3), st(0)
    stateKernel_00446d58_00446ddb:
        FLD st(1)
    stateKernel_00446d58_00446ddd:
        FMULP st(1), st(0)
    stateKernel_00446d58_00446ddf:
        FLD dword ptr [eax + 0x80]
    stateKernel_00446d58_00446de5:
        FMUL st(1), st(0)
    stateKernel_00446d58_00446de7:
        FXCH st(1)
    stateKernel_00446d58_00446de9:
        FSUBP st(3), st(0)
    stateKernel_00446d58_00446deb:
        FLD dword ptr [eax + 0x74]
    stateKernel_00446d58_00446dee:
        FLD st(0)
    stateKernel_00446d58_00446df0:
        FLD st(5)
    stateKernel_00446d58_00446df2:
        FLD dword ptr [eax + 0x7c]
    stateKernel_00446d58_00446df5:
        FMUL st(2), st(0)
    stateKernel_00446d58_00446df7:
        FXCH st(1)
    stateKernel_00446d58_00446df9:
        FMUL st(0), st(4)
    stateKernel_00446d58_00446dfb:
        FXCH st(2)
    stateKernel_00446d58_00446dfd:
        FMUL dword ptr [eax + 0x60]
    stateKernel_00446d58_00446e00:
        FSUBP st(6), st(0)
    stateKernel_00446d58_00446e02:
        FLD st(0)
    stateKernel_00446d58_00446e04:
        FMUL st(0), st(3)
    stateKernel_00446d58_00446e06:
        FSUBP st(2), st(0)
    stateKernel_00446d58_00446e08:
        FXCH st(1)
    stateKernel_00446d58_00446e0a:
        FDIV st(0), st(5)
    stateKernel_00446d58_00446e0c:
        FSTP dword ptr [esp + 0x14]
    stateKernel_00446d58_00446e10:
        FXCH st(3)
    stateKernel_00446d58_00446e12:
        FCHS
    stateKernel_00446d58_00446e14:
        FMUL st(0), st(2)
    stateKernel_00446d58_00446e16:
        FLD dword ptr [eax + 0x68]
    stateKernel_00446d58_00446e19:
        FMUL st(4), st(0)
    stateKernel_00446d58_00446e1b:
        FXCH st(4)
    stateKernel_00446d58_00446e1d:
        FADDP st(1), st(0)
    stateKernel_00446d58_00446e1f:
        FDIV st(0), st(4)
    stateKernel_00446d58_00446e21:
        FXCH st(3)
    stateKernel_00446d58_00446e23:
        FMUL st(5), st(0)
    stateKernel_00446d58_00446e25:
        FXCH st(3)
    stateKernel_00446d58_00446e27:
        FSTP dword ptr [esp + 0x18]
    stateKernel_00446d58_00446e2b:
        FLD dword ptr [esp + 0xc]
    stateKernel_00446d58_00446e2f:
        FSUBRP st(5), st(0)
    stateKernel_00446d58_00446e31:
        FXCH st(3)
    stateKernel_00446d58_00446e33:
        FDIV st(4), st(0)
    stateKernel_00446d58_00446e35:
        FXCH st(4)
    stateKernel_00446d58_00446e37:
        FSTP dword ptr [esp + 0xc]
    stateKernel_00446d58_00446e3b:
        FLD dword ptr [eax + 0x6c]
    stateKernel_00446d58_00446e3e:
        FLD st(0)
    stateKernel_00446d58_00446e40:
        FCHS
    stateKernel_00446d58_00446e42:
        FMUL st(0), st(2)
    stateKernel_00446d58_00446e44:
        FLD dword ptr [eax + 0x78]
    stateKernel_00446d58_00446e47:
        FLD st(0)
    stateKernel_00446d58_00446e49:
        FMUL st(0), st(6)
    stateKernel_00446d58_00446e4b:
        FADDP st(2), st(0)
    stateKernel_00446d58_00446e4d:
        FXCH st(1)
    stateKernel_00446d58_00446e4f:
        FDIV st(0), st(6)
    stateKernel_00446d58_00446e51:
        FLD st(1)
    stateKernel_00446d58_00446e53:
        FXCH st(1)
    stateKernel_00446d58_00446e55:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_00446d58_00446e59:
        FMUL st(0), st(4)
    stateKernel_00446d58_00446e5b:
        FXCH st(2)
    stateKernel_00446d58_00446e5d:
        FMUL st(4), st(0)
    stateKernel_00446d58_00446e5f:
        FLD dword ptr [eax + 0x60]
    stateKernel_00446d58_00446e62:
        FMUL st(4), st(0)
    stateKernel_00446d58_00446e64:
        FXCH st(3)
    stateKernel_00446d58_00446e66:
        FSUBP st(4), st(0)
    stateKernel_00446d58_00446e68:
        FXCH st(3)
    stateKernel_00446d58_00446e6a:
        FDIV st(0), st(6)
    stateKernel_00446d58_00446e6c:
        FXCH st(2)
    stateKernel_00446d58_00446e6e:
        FCHS
    stateKernel_00446d58_00446e70:
        FMUL st(5), st(0)
    stateKernel_00446d58_00446e72:
        FXCH st(4)
    stateKernel_00446d58_00446e74:
        FADDP st(5), st(0)
    stateKernel_00446d58_00446e76:
        FXCH st(4)
    stateKernel_00446d58_00446e78:
        FDIV st(0), st(5)
    stateKernel_00446d58_00446e7a:
        FLD dword ptr [eax + 0x70]
    stateKernel_00446d58_00446e7d:
        FMUL st(0), st(5)
    stateKernel_00446d58_00446e7f:
        FLD dword ptr [esp + 0x10]
    stateKernel_00446d58_00446e83:
        FSUBRP st(1), st(0)
    stateKernel_00446d58_00446e85:
        FDIV st(0), st(6)
    stateKernel_00446d58_00446e87:
        FXCH st(4)
    stateKernel_00446d58_00446e89:
        FMUL dword ptr [eax + 0x7c]
    stateKernel_00446d58_00446e8c:
        FLD dword ptr [eax + 0x64]
    stateKernel_00446d58_00446e8f:
        FMUL st(6), st(0)
    stateKernel_00446d58_00446e91:
        FXCH st(6)
    stateKernel_00446d58_00446e93:
        FADDP st(1), st(0)
    stateKernel_00446d58_00446e95:
        FDIV st(0), st(6)
    stateKernel_00446d58_00446e97:
        FXCH st(5)
    stateKernel_00446d58_00446e99:
        FMULP st(3), st(0)
    stateKernel_00446d58_00446e9b:
        FLD dword ptr [esp + 8]
    stateKernel_00446d58_00446e9f:
        FSUBRP st(3), st(0)
    stateKernel_00446d58_00446ea1:
        FXCH st(5)
    stateKernel_00446d58_00446ea3:
        FDIVP st(2), st(0)
    stateKernel_00446d58_00446ea5:
        FXCH st(2)
    stateKernel_00446d58_00446ea7:
        FMUL dword ptr [eax + 0x17c]
    stateKernel_00446d58_00446ead:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00446d58_00446eb1:
        FMUL dword ptr [eax + 0x178]
    stateKernel_00446d58_00446eb7:
        FADDP st(1), st(0)
    stateKernel_00446d58_00446eb9:
        FLD dword ptr [esp + 0x14]
    stateKernel_00446d58_00446ebd:
        FMUL dword ptr [eax + 0x174]
    stateKernel_00446d58_00446ec3:
        FADDP st(1), st(0)
    stateKernel_00446d58_00446ec5:
        FSTP dword ptr [esp + 0x20]
    stateKernel_00446d58_00446ec9:
        FXCH st(2)
    stateKernel_00446d58_00446ecb:
        FMUL dword ptr [eax + 0x17c]
    stateKernel_00446d58_00446ed1:
        FXCH st(1)
    stateKernel_00446d58_00446ed3:
        FMUL dword ptr [eax + 0x178]
    stateKernel_00446d58_00446ed9:
        FADDP st(1), st(0)
    stateKernel_00446d58_00446edb:
        FLD dword ptr [esp + 0x18]
    stateKernel_00446d58_00446edf:
        FMUL dword ptr [eax + 0x174]
    stateKernel_00446d58_00446ee5:
        FADDP st(1), st(0)
    stateKernel_00446d58_00446ee7:
        FSTP dword ptr [esp + 0x24]
    stateKernel_00446d58_00446eeb:
        FMUL dword ptr [eax + 0x17c]
    stateKernel_00446d58_00446ef1:
        FXCH st(1)
    stateKernel_00446d58_00446ef3:
        FMUL dword ptr [eax + 0x178]
    stateKernel_00446d58_00446ef9:
        FADDP st(1), st(0)
    stateKernel_00446d58_00446efb:
        FLD dword ptr [esp + 0xc]
    stateKernel_00446d58_00446eff:
        FMUL dword ptr [eax + 0x174]
    stateKernel_00446d58_00446f05:
        FADDP st(1), st(0)
    stateKernel_00446d58_00446f07:
        FST dword ptr [esp + 0x28]
    stateKernel_00446d58_00446f0b:
        FCOMP dword ptr [strategyLiteral_008f9e30]
    stateKernel_00446d58_00446f11:
        FNSTSW ax
    stateKernel_00446d58_00446f13:
        SAHF
    stateKernel_00446d58_00446f14:
        JAE stateKernel_00446d58_00446f1d
    stateKernel_00446d58_00446f16:
        MOV eax, 1
    stateKernel_00446d58_00446f1b:
        JMP stateKernel_00446d58_00446f22
    stateKernel_00446d58_00446f1d:
        MOV eax, 0xffffffff
    stateKernel_00446d58_00446f22:
        MOV dword ptr [esp], eax
    stateKernel_00446d58_00446f25:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00446d58_00446f28:
        MOV edx, dword ptr [eax + 0xd0]
    stateKernel_00446d58_00446f2e:
        FILD dword ptr [esp]
    stateKernel_00446d58_00446f31:
        FSTP dword ptr [edx + 0x608]
    stateKernel_00446d58_00446f37:
        ADD esp, 0x2c
    stateKernel_00446d58_00446f3a:
        POP edi
    stateKernel_00446d58_00446f3b:
        RET 4
    }
}
__declspec(naked) float __fastcall stateKernel_00446f40(NativeAIStateStack*, void*) { //00446f40
    __asm {
    stateKernel_00446f40_00446f40:
        MOV edx, dword ptr [ecx + 4]
    stateKernel_00446f40_00446f43:
        FLD dword ptr [edx + 0x17c]
    stateKernel_00446f40_00446f49:
        FCOMP dword ptr [strategyLiteral_008f9e34]
    stateKernel_00446f40_00446f4f:
        FNSTSW ax
    stateKernel_00446f40_00446f51:
        SAHF
    stateKernel_00446f40_00446f52:
        JAE stateKernel_00446f40_00446f5b
    stateKernel_00446f40_00446f54:
        FLD dword ptr [strategyLiteral_008f9e40]
    stateKernel_00446f40_00446f5a:
        RET
    stateKernel_00446f40_00446f5b:
        MOV edx, dword ptr [edx + 0xd0]
    stateKernel_00446f40_00446f61:
        MOVZX eax, byte ptr [edx + 0x5ac]
    stateKernel_00446f40_00446f68:
        TEST eax, eax
    stateKernel_00446f40_00446f6a:
        JE stateKernel_00446f40_00446f8a
    stateKernel_00446f40_00446f6c:
        PUSH edx
        MOV edx, dword ptr [strategyCell9315e4]
        FLD dword ptr [edx]
        POP edx
    stateKernel_00446f40_00446f72:
        FMUL dword ptr [strategyLiteral_008f9e38]
    stateKernel_00446f40_00446f78:
        FCOMP dword ptr [edx + 0x610]
    stateKernel_00446f40_00446f7e:
        FNSTSW ax
    stateKernel_00446f40_00446f80:
        SAHF
    stateKernel_00446f40_00446f81:
        JA stateKernel_00446f40_00446f8a
    stateKernel_00446f40_00446f83:
        FLD dword ptr [strategyLiteral_008f9e3c]
    stateKernel_00446f40_00446f89:
        RET
    stateKernel_00446f40_00446f8a:
        FLD dword ptr [strategyLiteral_008f9e40]
    stateKernel_00446f40_00446f90:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00447778(NativeAIStateStack*, void*, float) { //00447778
    __asm {
    stateKernel_00447778_00447778:
        PUSH edi
    stateKernel_00447778_00447779:
        MOV edi, ecx
    stateKernel_00447778_0044777b:
        MOVZX eax, byte ptr [edi + 0x24]
    stateKernel_00447778_0044777f:
        TEST eax, eax
    stateKernel_00447778_00447781:
        JNE stateKernel_00447778_004477a8
    stateKernel_00447778_00447783:
        MOV ecx, dword ptr [edi + 4]
    stateKernel_00447778_00447786:
        CALL AIPlayerPathClearance
    stateKernel_00447778_0044778b:
        ADD esp, -8
    stateKernel_00447778_0044778e:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00447778_00447791:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_00447778_00447797:
        FSTP dword ptr [esp]
    stateKernel_00447778_0044779a:
        MOV byte ptr [esp + 4], 0
    stateKernel_00447778_0044779f:
        CALL strategyTrackingRoad
    stateKernel_00447778_004477a4:
        POP edi
    stateKernel_00447778_004477a5:
        RET 4
    stateKernel_00447778_004477a8:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00447778_004477ab:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_00447778_004477b1:
        PUSH 0
    stateKernel_00447778_004477b3:
        PUSH dword ptr [eax + 0xc]
    stateKernel_00447778_004477b6:
        CALL strategyTrackingRoad
    stateKernel_00447778_004477bb:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00447778_004477be:
        MOV eax, dword ptr [eax + 0x134]
    stateKernel_00447778_004477c4:
        MOV edx, dword ptr [edi + 0x20]
    stateKernel_00447778_004477c7:
        MOV dword ptr [eax + 0x2c], edx
    stateKernel_00447778_004477ca:
        POP edi
    stateKernel_00447778_004477cb:
        RET 4
    }
}
__declspec(naked) void __fastcall stateKernel_004477d0(NativeAIStateStack*, void*) { //004477d0
    __asm {
    stateKernel_004477d0_004477d0:
        PUSH esi
    stateKernel_004477d0_004477d1:
        PUSH ebx
    stateKernel_004477d0_004477d2:
        SUB esp, 0x10
    stateKernel_004477d0_004477d5:
        MOV edx, ecx
    stateKernel_004477d0_004477d7:
        MOV eax, 1
    stateKernel_004477d0_004477dc:
        XOR ecx, ecx
    stateKernel_004477d0_004477de:
        MOV esi, edx
    stateKernel_004477d0_004477e0:
        MOV dword ptr [esp], eax
    stateKernel_004477d0_004477e3:
        MOV dword ptr [esp + 4], 2
    stateKernel_004477d0_004477eb:
        MOV dword ptr [esp + 8], ecx
    stateKernel_004477d0_004477ef:
        MOV dword ptr [esp + 0xc], ecx
    stateKernel_004477d0_004477f3:
        PUSH edx
        MOV edx, dword ptr [aiRandomWord]
        IMUL ecx, dword ptr [edx], 0x41c64e6d
        POP edx
    stateKernel_004477d0_004477fd:
        ADD ecx, 0x3039
    stateKernel_004477d0_00447803:
        PUSH edx
        MOV edx, dword ptr [aiRandomWord]
        MOV dword ptr [edx], ecx
        POP edx
    stateKernel_004477d0_00447809:
        SHR ecx, 0x10
    stateKernel_004477d0_0044780c:
        AND ecx, 1
    stateKernel_004477d0_0044780f:
        MOV dword ptr [esp + ecx*4 + 8], eax
    stateKernel_004477d0_00447813:
        XOR eax, eax
    stateKernel_004477d0_00447815:
        MOV ebx, eax
    stateKernel_004477d0_00447817:
        MOV edx, dword ptr [esi + 4]
    stateKernel_004477d0_0044781a:
        MOV eax, dword ptr [esp + ebx*4 + 8]
    stateKernel_004477d0_0044781e:
        MOV ecx, dword ptr [edx + 0x138]
    stateKernel_004477d0_00447824:
        PUSH dword ptr [esp + eax*4]
    stateKernel_004477d0_00447827:
        CALL strategyClaimSharedFlag
    stateKernel_004477d0_0044782c:
        MOV byte ptr [esi + 0x24], al
    stateKernel_004477d0_0044782f:
        MOVZX eax, al
    stateKernel_004477d0_00447832:
        TEST eax, eax
    stateKernel_004477d0_00447834:
        JNE stateKernel_004477d0_00447842
    stateKernel_004477d0_00447836:
        INC ebx
    stateKernel_004477d0_00447837:
        CMP ebx, 2
    stateKernel_004477d0_0044783a:
        JL stateKernel_004477d0_00447817
    stateKernel_004477d0_0044783c:
        ADD esp, 0x10
    stateKernel_004477d0_0044783f:
        POP ebx
    stateKernel_004477d0_00447840:
        POP esi
    stateKernel_004477d0_00447841:
        RET
    stateKernel_004477d0_00447842:
        MOV eax, ebx
    stateKernel_004477d0_00447844:
        MOV edx, esi
    stateKernel_004477d0_00447846:
        MOV eax, dword ptr [esp + eax*4 + 8]
    stateKernel_004477d0_0044784a:
        MOV eax, dword ptr [esp + eax*4]
    stateKernel_004477d0_0044784d:
        MOV dword ptr [edx + 0x20], eax
    stateKernel_004477d0_00447850:
        ADD esp, 0x10
    stateKernel_004477d0_00447853:
        POP ebx
    stateKernel_004477d0_00447854:
        POP esi
    stateKernel_004477d0_00447855:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00447858(NativeAIStateStack*, void*) { //00447858
    __asm {
    stateKernel_00447858_00447858:
        PUSH ebx
    stateKernel_00447858_00447859:
        MOV ebx, ecx
    stateKernel_00447858_0044785b:
        MOVZX eax, byte ptr [ebx + 0x24]
    stateKernel_00447858_0044785f:
        TEST eax, eax
    stateKernel_00447858_00447861:
        JE stateKernel_00447858_00447878
    stateKernel_00447858_00447863:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_00447858_00447866:
        MOV ecx, dword ptr [eax + 0x138]
    stateKernel_00447858_0044786c:
        PUSH dword ptr [ebx + 0x20]
    stateKernel_00447858_0044786f:
        CALL strategyReleaseSharedFlag
    stateKernel_00447858_00447874:
        MOV byte ptr [ebx + 0x24], 0
    stateKernel_00447858_00447878:
        POP ebx
    stateKernel_00447858_00447879:
        RET
    }
}
__declspec(naked) float __fastcall stateKernel_0044787c(NativeAIStateStack*, void*) { //0044787c
    __asm {
    stateKernel_0044787c_0044787c:
        PUSH edi
    stateKernel_0044787c_0044787d:
        PUSH esi
    stateKernel_0044787c_0044787e:
        PUSH ebp
    stateKernel_0044787c_0044787f:
        PUSH ebx
    stateKernel_0044787c_00447880:
        SUB esp, 0x20
    stateKernel_0044787c_00447883:
        MOV ebp, ecx
    stateKernel_0044787c_00447885:
        PUSH edx
        MOV edx, dword ptr [strategyCell931600]
        FLD dword ptr [edx]
        POP edx
    stateKernel_0044787c_0044788b:
        FMUL st(0), st(0)
    stateKernel_0044787c_0044788d:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044787c_00447890:
        MOV edx, dword ptr [ecx + 8]
    stateKernel_0044787c_00447893:
        FLD dword ptr [edx + 0x168]
    stateKernel_0044787c_00447899:
        FLD dword ptr [edx + 0x16c]
    stateKernel_0044787c_0044789f:
        FXCH st(1)
    stateKernel_0044787c_004478a1:
        FMUL st(0), st(0)
    stateKernel_0044787c_004478a3:
        FXCH st(1)
    stateKernel_0044787c_004478a5:
        FMUL st(0), st(0)
    stateKernel_0044787c_004478a7:
        FLD dword ptr [edx + 0x170]
    stateKernel_0044787c_004478ad:
        FXCH st(1)
    stateKernel_0044787c_004478af:
        FADDP st(2), st(0)
    stateKernel_0044787c_004478b1:
        FMUL st(0), st(0)
    stateKernel_0044787c_004478b3:
        FADDP st(1), st(0)
    stateKernel_0044787c_004478b5:
        FCOMPP
    stateKernel_0044787c_004478b7:
        FNSTSW ax
    stateKernel_0044787c_004478b9:
        SAHF
    stateKernel_0044787c_004478ba:
        JB stateKernel_0044787c_00447acd
    stateKernel_0044787c_004478c0:
        MOVZX eax, byte ptr [ebp + 0x24]
    stateKernel_0044787c_004478c4:
        TEST eax, eax
    stateKernel_0044787c_004478c6:
        JNE stateKernel_0044787c_00447909
    stateKernel_0044787c_004478c8:
        PUSH 1
    stateKernel_0044787c_004478ca:
        MOV ecx, dword ptr [ecx + 0x138]
    stateKernel_0044787c_004478d0:
        CALL strategySharedFlagFree
    stateKernel_0044787c_004478d5:
        MOVZX eax, al
    stateKernel_0044787c_004478d8:
        TEST eax, eax
    stateKernel_0044787c_004478da:
        JNE stateKernel_0044787c_00447906
    stateKernel_0044787c_004478dc:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044787c_004478df:
        MOV ecx, dword ptr [eax + 0x138]
    stateKernel_0044787c_004478e5:
        PUSH 2
    stateKernel_0044787c_004478e7:
        CALL strategySharedFlagFree
    stateKernel_0044787c_004478ec:
        MOVZX eax, al
    stateKernel_0044787c_004478ef:
        TEST eax, eax
    stateKernel_0044787c_004478f1:
        JNE stateKernel_0044787c_00447901
    stateKernel_0044787c_004478f3:
        FLD dword ptr [strategyLiteral_008f9e48]
    stateKernel_0044787c_004478f9:
        ADD esp, 0x20
    stateKernel_0044787c_004478fc:
        POP ebx
    stateKernel_0044787c_004478fd:
        POP ebp
    stateKernel_0044787c_004478fe:
        POP esi
    stateKernel_0044787c_004478ff:
        POP edi
    stateKernel_0044787c_00447900:
        RET
    stateKernel_0044787c_00447901:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044787c_00447904:
        JMP stateKernel_0044787c_00447909
    stateKernel_0044787c_00447906:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044787c_00447909:
        MOV eax, dword ptr [ecx]
    stateKernel_0044787c_0044790b:
        CALL dword ptr [eax + 0x30]
    stateKernel_0044787c_0044790e:
        MOV ebx, eax
    stateKernel_0044787c_00447910:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044787c_00447913:
        MOV edx, dword ptr [ecx]
    stateKernel_0044787c_00447915:
        CALL dword ptr [edx + 0x34]
    stateKernel_0044787c_00447918:
        XOR edi, edi
    stateKernel_0044787c_0044791a:
        PUSH edx
        MOV edx, dword ptr [strategyHandbrakeCount]
        MOV esi, dword ptr [edx]
        POP edx
    stateKernel_0044787c_00447920:
        TEST esi, esi
    stateKernel_0044787c_00447922:
        JLE stateKernel_0044787c_00447b13
    stateKernel_0044787c_00447928:
        PUSH edx
        MOV edx, dword ptr [strategyHandbrakeEntries]
        MOV ecx, dword ptr [edx]
        POP edx
    stateKernel_0044787c_0044792e:
        LEA eax, [edi + edi]
    stateKernel_0044787c_00447931:
        ADD eax, eax
    stateKernel_0044787c_00447933:
        LEA edx, [eax + eax]
    stateKernel_0044787c_00447936:
        ADD edx, eax
    stateKernel_0044787c_00447938:
        CMP ebx, dword ptr [edx + ecx]
    stateKernel_0044787c_0044793b:
        JNE stateKernel_0044787c_00447956
    stateKernel_0044787c_0044793d:
        FCOM dword ptr [edx + ecx + 4]
    stateKernel_0044787c_00447941:
        FNSTSW ax
    stateKernel_0044787c_00447943:
        SAHF
    stateKernel_0044787c_00447944:
        JBE stateKernel_0044787c_00447956
    stateKernel_0044787c_00447946:
        FCOM dword ptr [edx + ecx + 8]
    stateKernel_0044787c_0044794a:
        FNSTSW ax
    stateKernel_0044787c_0044794c:
        SAHF
    stateKernel_0044787c_0044794d:
        JAE stateKernel_0044787c_00447956
    stateKernel_0044787c_0044794f:
        MOV eax, 1
    stateKernel_0044787c_00447954:
        JMP stateKernel_0044787c_00447958
    stateKernel_0044787c_00447956:
        XOR eax, eax
    stateKernel_0044787c_00447958:
        TEST eax, eax
    stateKernel_0044787c_0044795a:
        JNE stateKernel_0044787c_00447afe
    stateKernel_0044787c_00447960:
        ADD edx, 0xc
    stateKernel_0044787c_00447963:
        INC edi
    stateKernel_0044787c_00447964:
        CMP edi, esi
    stateKernel_0044787c_00447966:
        JL stateKernel_0044787c_00447938
    stateKernel_0044787c_00447968:
        FSTP st(0)
    stateKernel_0044787c_0044796a:
        MOV edi, 0xffffffff
    stateKernel_0044787c_0044796f:
        TEST edi, edi
    stateKernel_0044787c_00447971:
        JL stateKernel_0044787c_00447b05
    stateKernel_0044787c_00447977:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044787c_0044797a:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_0044787c_00447980:
        PUSH 1
    stateKernel_0044787c_00447982:
        CALL strategyZeroArgument
    stateKernel_0044787c_00447987:
        MOVZX eax, al
    stateKernel_0044787c_0044798a:
        TEST eax, eax
    stateKernel_0044787c_0044798c:
        JNE stateKernel_0044787c_0044799c
    stateKernel_0044787c_0044798e:
        FLD dword ptr [strategyLiteral_008f9e48]
    stateKernel_0044787c_00447994:
        ADD esp, 0x20
    stateKernel_0044787c_00447997:
        POP ebx
    stateKernel_0044787c_00447998:
        POP ebp
    stateKernel_0044787c_00447999:
        POP esi
    stateKernel_0044787c_0044799a:
        POP edi
    stateKernel_0044787c_0044799b:
        RET
    stateKernel_0044787c_0044799c:
        CALL aiRoadRegistry
    stateKernel_0044787c_004479a1:
        MOV ebx, eax
    stateKernel_0044787c_004479a3:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044787c_004479a6:
        MOV edx, dword ptr [ecx]
    stateKernel_0044787c_004479a8:
        CALL dword ptr [edx + 0x34]
    stateKernel_0044787c_004479ab:
        FSTP dword ptr [esp + 0x18]
    stateKernel_0044787c_004479af:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044787c_004479b2:
        MOV edx, dword ptr [ecx]
    stateKernel_0044787c_004479b4:
        CALL dword ptr [edx + 0x30]
    stateKernel_0044787c_004479b7:
        ADD esp, -0xc
    stateKernel_0044787c_004479ba:
        LEA edx, [esp + 0x10]
    stateKernel_0044787c_004479be:
        MOV ecx, ebx
    stateKernel_0044787c_004479c0:
        MOV dword ptr [esp], edx
    stateKernel_0044787c_004479c3:
        FLD dword ptr [esp + 0x24]
    stateKernel_0044787c_004479c7:
        FSTP dword ptr [esp + 4]
    stateKernel_0044787c_004479cb:
        MOV dword ptr [esp + 8], eax
    stateKernel_0044787c_004479cf:
        CALL aiRoadTangent
    stateKernel_0044787c_004479d4:
        FLD dword ptr [esp + 4]
    stateKernel_0044787c_004479d8:
        FST dword ptr [esp + 0x1c]
    stateKernel_0044787c_004479dc:
        FLD dword ptr [esp + 8]
    stateKernel_0044787c_004479e0:
        FXCH st(1)
    stateKernel_0044787c_004479e2:
        FMUL st(0), st(0)
    stateKernel_0044787c_004479e4:
        FLD dword ptr [esp + 0xc]
    stateKernel_0044787c_004479e8:
        FLD st(2)
    stateKernel_0044787c_004479ea:
        FMUL st(0), st(0)
    stateKernel_0044787c_004479ec:
        FADDP st(2), st(0)
    stateKernel_0044787c_004479ee:
        FLD st(0)
    stateKernel_0044787c_004479f0:
        FMUL st(0), st(0)
    stateKernel_0044787c_004479f2:
        FADDP st(2), st(0)
    stateKernel_0044787c_004479f4:
        FXCH st(1)
    stateKernel_0044787c_004479f6:
        FSTP dword ptr [esp + 0x14]
    stateKernel_0044787c_004479fa:
        MOV ebx, dword ptr [esp + 0x14]
    stateKernel_0044787c_004479fe:
        TEST ebx, ebx
    stateKernel_0044787c_00447a00:
        JNE stateKernel_0044787c_00447a14
    stateKernel_0044787c_00447a02:
        FLD dword ptr [strategyLiteral_008f9e48]
    stateKernel_0044787c_00447a08:
        FSTP dword ptr [esp + 0x18]
    stateKernel_0044787c_00447a0c:
        FLD dword ptr [strategyLiteral_008f9e48]
    stateKernel_0044787c_00447a12:
        JMP stateKernel_0044787c_00447a49
    stateKernel_0044787c_00447a14:
        MOV eax, ebx
    stateKernel_0044787c_00447a16:
        SHR eax, 8
    stateKernel_0044787c_00447a19:
        MOVZX edx, ax
    stateKernel_0044787c_00447a1c:
        ADD ebx, 0xc0800000
    stateKernel_0044787c_00447a22:
        SHR ebx, 1
    stateKernel_0044787c_00447a24:
        ADD ebx, 0x3f800000
    stateKernel_0044787c_00447a2a:
        AND ebx, 0x7f800000
    stateKernel_0044787c_00447a30:
        OR ebx, dword ptr [edx*4 + 0x9385e0]
    stateKernel_0044787c_00447a37:
        MOV dword ptr [esp + 0x14], ebx
    stateKernel_0044787c_00447a3b:
        FLD dword ptr [esp + 0x14]
    stateKernel_0044787c_00447a3f:
        FLD dword ptr [strategyLiteral_008f9e48]
    stateKernel_0044787c_00447a45:
        FSTP dword ptr [esp + 0x18]
    stateKernel_0044787c_00447a49:
        FCOM dword ptr [esp + 0x18]
    stateKernel_0044787c_00447a4d:
        FNSTSW ax
    stateKernel_0044787c_00447a4f:
        SAHF
    stateKernel_0044787c_00447a50:
        JE stateKernel_0044787c_00447adb
    stateKernel_0044787c_00447a56:
        FLD dword ptr [esp + 0x1c]
    stateKernel_0044787c_00447a5a:
        FDIV st(0), st(1)
    stateKernel_0044787c_00447a5c:
        FXCH st(1)
    stateKernel_0044787c_00447a5e:
        FDIV st(3), st(0)
    stateKernel_0044787c_00447a60:
        FXCH st(1)
    stateKernel_0044787c_00447a62:
        FST dword ptr [esp + 0x1c]
    stateKernel_0044787c_00447a66:
        FXCH st(1)
    stateKernel_0044787c_00447a68:
        FDIVP st(2), st(0)
    stateKernel_0044787c_00447a6a:
        FSTP dword ptr [esp + 4]
    stateKernel_0044787c_00447a6e:
        FXCH st(1)
    stateKernel_0044787c_00447a70:
        FST dword ptr [esp + 8]
    stateKernel_0044787c_00447a74:
        FXCH st(1)
    stateKernel_0044787c_00447a76:
        FST dword ptr [esp + 0xc]
    stateKernel_0044787c_00447a7a:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044787c_00447a7d:
        MOV edx, dword ptr [eax + 8]
    stateKernel_0044787c_00447a80:
        FLD dword ptr [esp + 0x1c]
    stateKernel_0044787c_00447a84:
        FMUL dword ptr [edx + 0x78]
    stateKernel_0044787c_00447a87:
        FXCH st(2)
    stateKernel_0044787c_00447a89:
        FMUL dword ptr [edx + 0x7c]
    stateKernel_0044787c_00447a8c:
        FADDP st(2), st(0)
    stateKernel_0044787c_00447a8e:
        FMUL dword ptr [edx + 0x80]
    stateKernel_0044787c_00447a94:
        FADDP st(1), st(0)
    stateKernel_0044787c_00447a96:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_0044787c_00447a9a:
        FLD dword ptr [strategyLiteral_008f9e4c]
    stateKernel_0044787c_00447aa0:
        FSTP dword ptr [esp]
    stateKernel_0044787c_00447aa3:
        CALL strategyCosFloat
    stateKernel_0044787c_00447aa8:
        FLD dword ptr [esp + 0x1c]
    stateKernel_0044787c_00447aac:
        FCOMPP
    stateKernel_0044787c_00447aae:
        FNSTSW ax
    stateKernel_0044787c_00447ab0:
        SAHF
    stateKernel_0044787c_00447ab1:
        JAE stateKernel_0044787c_00447abf
    stateKernel_0044787c_00447ab3:
        FLD dword ptr [esp + 0x18]
    stateKernel_0044787c_00447ab7:
        ADD esp, 0x20
    stateKernel_0044787c_00447aba:
        POP ebx
    stateKernel_0044787c_00447abb:
        POP ebp
    stateKernel_0044787c_00447abc:
        POP esi
    stateKernel_0044787c_00447abd:
        POP edi
    stateKernel_0044787c_00447abe:
        RET
    stateKernel_0044787c_00447abf:
        FLD dword ptr [strategyLiteral_008f9e50]
    stateKernel_0044787c_00447ac5:
        ADD esp, 0x20
    stateKernel_0044787c_00447ac8:
        POP ebx
    stateKernel_0044787c_00447ac9:
        POP ebp
    stateKernel_0044787c_00447aca:
        POP esi
    stateKernel_0044787c_00447acb:
        POP edi
    stateKernel_0044787c_00447acc:
        RET
    stateKernel_0044787c_00447acd:
        FLD dword ptr [strategyLiteral_008f9e48]
    stateKernel_0044787c_00447ad3:
        ADD esp, 0x20
    stateKernel_0044787c_00447ad6:
        POP ebx
    stateKernel_0044787c_00447ad7:
        POP ebp
    stateKernel_0044787c_00447ad8:
        POP esi
    stateKernel_0044787c_00447ad9:
        POP edi
    stateKernel_0044787c_00447ada:
        RET
    stateKernel_0044787c_00447adb:
        FSTP st(2)
    stateKernel_0044787c_00447add:
        FSTP st(0)
    stateKernel_0044787c_00447adf:
        FSTP st(0)
    stateKernel_0044787c_00447ae1:
        FLD dword ptr [esp + 0x18]
    stateKernel_0044787c_00447ae5:
        FLD st(0)
    stateKernel_0044787c_00447ae7:
        FXCH st(1)
    stateKernel_0044787c_00447ae9:
        FST dword ptr [esp + 0xc]
    stateKernel_0044787c_00447aed:
        FST dword ptr [esp + 8]
    stateKernel_0044787c_00447af1:
        FST dword ptr [esp + 0x1c]
    stateKernel_0044787c_00447af5:
        FST dword ptr [esp + 4]
    stateKernel_0044787c_00447af9:
        JMP stateKernel_0044787c_00447a7a
    stateKernel_0044787c_00447afe:
        FSTP st(0)
    stateKernel_0044787c_00447b00:
        JMP stateKernel_0044787c_0044796f
    stateKernel_0044787c_00447b05:
        FLD dword ptr [strategyLiteral_008f9e48]
    stateKernel_0044787c_00447b0b:
        ADD esp, 0x20
    stateKernel_0044787c_00447b0e:
        POP ebx
    stateKernel_0044787c_00447b0f:
        POP ebp
    stateKernel_0044787c_00447b10:
        POP esi
    stateKernel_0044787c_00447b11:
        POP edi
    stateKernel_0044787c_00447b12:
        RET
    stateKernel_0044787c_00447b13:
        FSTP st(0)
    stateKernel_0044787c_00447b15:
        JMP stateKernel_0044787c_0044796a
    }
}
__declspec(naked) void __fastcall stateKernel_004485b8(NativeAIStateStack*, void*, float) { //004485b8
    __asm {
    stateKernel_004485b8_004485b8:
        PUSH esi
    stateKernel_004485b8_004485b9:
        MOV esi, ecx
    stateKernel_004485b8_004485bb:
        CALL aiLocalPlayer
    stateKernel_004485b8_004485c0:
        MOV ecx, eax
    stateKernel_004485b8_004485c2:
        CALL aiPlayerVehicle
    stateKernel_004485b8_004485c7:
        MOV ecx, dword ptr [esi + 4]
    stateKernel_004485b8_004485ca:
        MOV edx, dword ptr [ecx + 8]
    stateKernel_004485b8_004485cd:
        FLD dword ptr [edx + 0x180]
    stateKernel_004485b8_004485d3:
        FSUB dword ptr [eax + 0x180]
    stateKernel_004485b8_004485d9:
        FLD dword ptr [edx + 0x184]
    stateKernel_004485b8_004485df:
        FXCH st(1)
    stateKernel_004485b8_004485e1:
        FMUL st(0), st(0)
    stateKernel_004485b8_004485e3:
        FXCH st(1)
    stateKernel_004485b8_004485e5:
        FSUB dword ptr [eax + 0x184]
    stateKernel_004485b8_004485eb:
        FMUL st(0), st(0)
    stateKernel_004485b8_004485ed:
        FADDP st(1), st(0)
    stateKernel_004485b8_004485ef:
        FLD dword ptr [edx + 0x188]
    stateKernel_004485b8_004485f5:
        FSUB dword ptr [eax + 0x188]
    stateKernel_004485b8_004485fb:
        FMUL st(0), st(0)
    stateKernel_004485b8_004485fd:
        FADDP st(1), st(0)
    stateKernel_004485b8_004485ff:
        FCOMP dword ptr [strategyLiteral_008f9e54]
    stateKernel_004485b8_00448605:
        FNSTSW ax
    stateKernel_004485b8_00448607:
        SAHF
    stateKernel_004485b8_00448608:
        JAE stateKernel_004485b8_00448621
    stateKernel_004485b8_0044860a:
        FLD dword ptr [strategyLiteral_008f9e58]
    stateKernel_004485b8_00448610:
        FLD dword ptr [strategyLiteral_008f9e58]
    stateKernel_004485b8_00448616:
        MOV dword ptr [esi + 0x20], 0
    stateKernel_004485b8_0044861d:
        FXCH st(1)
    stateKernel_004485b8_0044861f:
        JMP stateKernel_004485b8_00448631
    stateKernel_004485b8_00448621:
        FLD dword ptr [esi + 0x20]
    stateKernel_004485b8_00448624:
        FADD dword ptr [esp + 8]
    stateKernel_004485b8_00448628:
        FST dword ptr [esi + 0x20]
    stateKernel_004485b8_0044862b:
        FLD dword ptr [strategyLiteral_008f9e58]
    stateKernel_004485b8_00448631:
        FXCH st(1)
    stateKernel_004485b8_00448633:
        FCOMP dword ptr [esi + 0x24]
    stateKernel_004485b8_00448636:
        FNSTSW ax
    stateKernel_004485b8_00448638:
        SAHF
    stateKernel_004485b8_00448639:
        MOV edx, 1
    stateKernel_004485b8_0044863e:
        MOV eax, 0
    stateKernel_004485b8_00448643:
        JA stateKernel_004485b8_00448647
    stateKernel_004485b8_00448645:
        MOV edx, eax
    stateKernel_004485b8_00448647:
        MOV byte ptr [ecx + 0x158], dl
    stateKernel_004485b8_0044864d:
        MOV edx, dword ptr [esi + 4]
    stateKernel_004485b8_00448650:
        FLD dword ptr [edx + 0x15c]
    stateKernel_004485b8_00448656:
        FCOM st(1)
    stateKernel_004485b8_00448658:
        FNSTSW ax
    stateKernel_004485b8_0044865a:
        SAHF
    stateKernel_004485b8_0044865b:
        JBE stateKernel_004485b8_0044868f
    stateKernel_004485b8_0044865d:
        FSUB dword ptr [esp + 8]
    stateKernel_004485b8_00448661:
        FSTP dword ptr [edx + 0x15c]
    stateKernel_004485b8_00448667:
        MOV edx, dword ptr [esi + 4]
    stateKernel_004485b8_0044866a:
        FCOM dword ptr [edx + 0x15c]
    stateKernel_004485b8_00448670:
        FNSTSW ax
    stateKernel_004485b8_00448672:
        SAHF
    stateKernel_004485b8_00448673:
        JB stateKernel_004485b8_00448691
    stateKernel_004485b8_00448675:
        FSTP st(0)
    stateKernel_004485b8_00448677:
        PUSH 0xa
    stateKernel_004485b8_00448679:
        MOV ecx, dword ptr [edx + 0x138]
    stateKernel_004485b8_0044867f:
        CALL strategyReleaseSharedFlag
    stateKernel_004485b8_00448684:
        MOV edx, dword ptr [esi + 4]
    stateKernel_004485b8_00448687:
        FLD dword ptr [strategyLiteral_008f9e58]
    stateKernel_004485b8_0044868d:
        JMP stateKernel_004485b8_00448691
    stateKernel_004485b8_0044868f:
        FSTP st(0)
    stateKernel_004485b8_00448691:
        FLD dword ptr [edx + 0x160]
    stateKernel_004485b8_00448697:
        FCOM st(1)
    stateKernel_004485b8_00448699:
        FXCH st(1)
    stateKernel_004485b8_0044869b:
        FSTP st(0)
    stateKernel_004485b8_0044869d:
        FNSTSW ax
    stateKernel_004485b8_0044869f:
        SAHF
    stateKernel_004485b8_004486a0:
        JBE stateKernel_004485b8_004486ac
    stateKernel_004485b8_004486a2:
        FSUB dword ptr [esp + 8]
    stateKernel_004485b8_004486a6:
        FST dword ptr [edx + 0x160]
    stateKernel_004485b8_004486ac:
        FSTP st(0)
    stateKernel_004485b8_004486ae:
        MOV ecx, esi
    stateKernel_004485b8_004486b0:
        CALL strategySelectChild
    stateKernel_004485b8_004486b5:
        MOV ecx, dword ptr [esi + 0x1c]
    stateKernel_004485b8_004486b8:
        TEST ecx, ecx
    stateKernel_004485b8_004486ba:
        JE stateKernel_004485b8_004486c5
    stateKernel_004485b8_004486bc:
        MOV eax, dword ptr [ecx]
    stateKernel_004485b8_004486be:
        PUSH dword ptr [esp + 8]
    stateKernel_004485b8_004486c2:
        CALL dword ptr [eax + 0xc]
    stateKernel_004485b8_004486c5:
        POP esi
    stateKernel_004485b8_004486c6:
        RET 4
    }
}
__declspec(naked) float __fastcall stateKernel_004486cc(NativeAIStateStack*, void*) { //004486cc
    __asm {
    stateKernel_004486cc_004486cc:
        FLD dword ptr [strategyLiteral_008f9e5c]
    stateKernel_004486cc_004486d2:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_004486d4(NativeAIStateStack*, void*, float) { //004486d4
    __asm {
    stateKernel_004486d4_004486d4:
        PUSH edi
    stateKernel_004486d4_004486d5:
        PUSH ebp
    stateKernel_004486d4_004486d6:
        PUSH ebx
    stateKernel_004486d4_004486d7:
        SUB esp, 0x48
    stateKernel_004486d4_004486da:
        MOV ebx, ecx
    stateKernel_004486d4_004486dc:
        FLD dword ptr [ebx + 0x20]
    stateKernel_004486d4_004486df:
        FSUB dword ptr [esp + 0x58]
    stateKernel_004486d4_004486e3:
        FST dword ptr [ebx + 0x20]
    stateKernel_004486d4_004486e6:
        FLD dword ptr [strategyLiteral_008f9e60]
    stateKernel_004486d4_004486ec:
        FST dword ptr [esp + 0x44]
    stateKernel_004486d4_004486f0:
        FCOMPP
    stateKernel_004486d4_004486f2:
        FNSTSW ax
    stateKernel_004486d4_004486f4:
        SAHF
    stateKernel_004486d4_004486f5:
        JAE stateKernel_004486d4_004486ff
    stateKernel_004486d4_004486f7:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_004486d4_004486fa:
        JMP stateKernel_004486d4_004488f7
    stateKernel_004486d4_004486ff:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448702:
        MOVZX eax, byte ptr [edx + 0x158]
    stateKernel_004486d4_00448709:
        TEST eax, eax
    stateKernel_004486d4_0044870b:
        JE stateKernel_004486d4_00448731
    stateKernel_004486d4_0044870d:
        CALL aiLocalPlayer
    stateKernel_004486d4_00448712:
        MOV eax, dword ptr [eax + 0x94]
    stateKernel_004486d4_00448718:
        MOVZX edx, byte ptr [eax + 0x43]
    stateKernel_004486d4_0044871c:
        TEST edx, edx
    stateKernel_004486d4_0044871e:
        JE stateKernel_004486d4_004488d6
    stateKernel_004486d4_00448724:
        FLD dword ptr [strategyLiteral_008f9e60]
    stateKernel_004486d4_0044872a:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_004486d4_0044872d:
        FSTP dword ptr [esp + 0x44]
    stateKernel_004486d4_00448731:
        MOV edi, dword ptr [edx + 0x154]
    stateKernel_004486d4_00448737:
        XOR ebp, ebp
    stateKernel_004486d4_00448739:
        MOV dword ptr [edx + 0x154], 0
    stateKernel_004486d4_00448743:
        CALL aiActivePlayerCount
    stateKernel_004486d4_00448748:
        TEST eax, eax
    stateKernel_004486d4_0044874a:
        JLE stateKernel_004486d4_004488c4
    stateKernel_004486d4_00448750:
        MOV dword ptr [esp + 0x3c], esi
    stateKernel_004486d4_00448754:
        MOV ecx, ebp
    stateKernel_004486d4_00448756:
        CALL aiActivePlayer
    stateKernel_004486d4_0044875b:
        MOV esi, eax
    stateKernel_004486d4_0044875d:
        TEST esi, esi
    stateKernel_004486d4_0044875f:
        JE stateKernel_004486d4_004488b2
    stateKernel_004486d4_00448765:
        MOV edx, dword ptr [esi + 0x94]
    stateKernel_004486d4_0044876b:
        TEST edx, edx
    stateKernel_004486d4_0044876d:
        JE stateKernel_004486d4_004488b2
    stateKernel_004486d4_00448773:
        CMP edx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448776:
        JE stateKernel_004486d4_004488b2
    stateKernel_004486d4_0044877c:
        MOVZX edx, byte ptr [edx + 0x43]
    stateKernel_004486d4_00448780:
        TEST edx, edx
    stateKernel_004486d4_00448782:
        JNE stateKernel_004486d4_004488b2
    stateKernel_004486d4_00448788:
        MOV ecx, esi
    stateKernel_004486d4_0044878a:
        CALL aiPlayerVehicle
    stateKernel_004486d4_0044878f:
        TEST eax, eax
    stateKernel_004486d4_00448791:
        JE stateKernel_004486d4_004488b2
    stateKernel_004486d4_00448797:
        MOVZX edx, byte ptr [eax + 0x800]
    stateKernel_004486d4_0044879e:
        TEST edx, edx
    stateKernel_004486d4_004487a0:
        JNE stateKernel_004486d4_004488b2
    stateKernel_004486d4_004487a6:
        LEA edx, [esp + 0x18]
    stateKernel_004486d4_004487aa:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_004486d4_004487ad:
        PUSH edx
    stateKernel_004486d4_004487ae:
        PUSH 0x447a0000
    stateKernel_004486d4_004487b3:
        PUSH dword ptr [esi + 0x94]
    stateKernel_004486d4_004487b9:
        CALL AIPlayerFollowingDistance
    stateKernel_004486d4_004487be:
        MOVZX eax, al
    stateKernel_004486d4_004487c1:
        TEST eax, eax
    stateKernel_004486d4_004487c3:
        JE stateKernel_004486d4_004488b2
    stateKernel_004486d4_004487c9:
        MOV edx, dword ptr [esi + 0x94]
    stateKernel_004486d4_004487cf:
        FLD dword ptr [strategyLiteral_008f9e68]
    stateKernel_004486d4_004487d5:
        FLD dword ptr [strategyLiteral_008f9e6c]
    stateKernel_004486d4_004487db:
        FLD dword ptr [edx + 0x1c]
    stateKernel_004486d4_004487de:
        FSUBR st(0), st(1)
    stateKernel_004486d4_004487e0:
        FDIVRP st(1), st(0)
    stateKernel_004486d4_004487e2:
        FADD st(0), st(1)
    stateKernel_004486d4_004487e4:
        FLD dword ptr [esp + 0x18]
    stateKernel_004486d4_004487e8:
        FCOM dword ptr [strategyLiteral_008f9e70]
    stateKernel_004486d4_004487ee:
        FNSTSW ax
    stateKernel_004486d4_004487f0:
        SAHF
    stateKernel_004486d4_004487f1:
        JBE stateKernel_004486d4_0044880b
    stateKernel_004486d4_004487f3:
        FCOM st(2)
    stateKernel_004486d4_004487f5:
        FNSTSW ax
    stateKernel_004486d4_004487f7:
        SAHF
    stateKernel_004486d4_004487f8:
        JAE stateKernel_004486d4_0044880b
    stateKernel_004486d4_004487fa:
        FSTP st(0)
    stateKernel_004486d4_004487fc:
        FSTP st(1)
    stateKernel_004486d4_004487fe:
        FLD dword ptr [strategyLiteral_008f9e74]
    stateKernel_004486d4_00448804:
        FMULP st(1), st(0)
    stateKernel_004486d4_00448806:
        JMP stateKernel_004486d4_00448898
    stateKernel_004486d4_0044880b:
        FSTP st(2)
    stateKernel_004486d4_0044880d:
        FXCH st(1)
    stateKernel_004486d4_0044880f:
        FCOM dword ptr [strategyLiteral_008f9e60]
    stateKernel_004486d4_00448815:
        FNSTSW ax
    stateKernel_004486d4_00448817:
        SAHF
    stateKernel_004486d4_00448818:
        JBE stateKernel_004486d4_00448821
    stateKernel_004486d4_0044881a:
        MOV edx, 1
    stateKernel_004486d4_0044881f:
        JMP stateKernel_004486d4_00448826
    stateKernel_004486d4_00448821:
        MOV edx, 0xffffffff
    stateKernel_004486d4_00448826:
        FDIVP st(1), st(0)
    stateKernel_004486d4_00448828:
        CMP esi, edi
    stateKernel_004486d4_0044882a:
        MOV dword ptr [esp + 0x2c], edx
    stateKernel_004486d4_0044882e:
        FILD dword ptr [esp + 0x2c]
    stateKernel_004486d4_00448832:
        FMULP st(1), st(0)
    stateKernel_004486d4_00448834:
        FSTP dword ptr [esp + 0x40]
    stateKernel_004486d4_00448838:
        JNE stateKernel_004486d4_00448846
    stateKernel_004486d4_0044883a:
        FLD dword ptr [strategyLiteral_008f9e80]
    stateKernel_004486d4_00448840:
        FMUL dword ptr [esp + 0x40]
    stateKernel_004486d4_00448844:
        JMP stateKernel_004486d4_00448898
    stateKernel_004486d4_00448846:
        CALL aiLocalPlayer
    stateKernel_004486d4_0044884b:
        CMP esi, eax
    stateKernel_004486d4_0044884d:
        JNE stateKernel_004486d4_0044885b
    stateKernel_004486d4_0044884f:
        FLD dword ptr [strategyLiteral_008f9e74]
    stateKernel_004486d4_00448855:
        FMUL dword ptr [esp + 0x40]
    stateKernel_004486d4_00448859:
        JMP stateKernel_004486d4_00448898
    stateKernel_004486d4_0044885b:
        PUSH eax
        MOV eax, dword ptr [aiRandomWord]
        IMUL edx, dword ptr [eax], 0x41c64e6d
        POP eax
    stateKernel_004486d4_00448865:
        ADD edx, 0x3039
    stateKernel_004486d4_0044886b:
        PUSH eax
        MOV eax, dword ptr [aiRandomWord]
        MOV dword ptr [eax], edx
        POP eax
    stateKernel_004486d4_00448871:
        SHR edx, 0x10
    stateKernel_004486d4_00448874:
        AND edx, 0x7fff
    stateKernel_004486d4_0044887a:
        MOV dword ptr [esp + 0x34], edx
    stateKernel_004486d4_0044887e:
        FILD dword ptr [esp + 0x34]
    stateKernel_004486d4_00448882:
        FMUL dword ptr [strategyLiteral_008f9e78]
    stateKernel_004486d4_00448888:
        FMUL dword ptr [strategyLiteral_008f9e7c]
    stateKernel_004486d4_0044888e:
        FADD dword ptr [strategyLiteral_008f9e68]
    stateKernel_004486d4_00448894:
        FMUL dword ptr [esp + 0x40]
    stateKernel_004486d4_00448898:
        FCOM dword ptr [esp + 0x44]
    stateKernel_004486d4_0044889c:
        FNSTSW ax
    stateKernel_004486d4_0044889e:
        SAHF
    stateKernel_004486d4_0044889f:
        JBE stateKernel_004486d4_00448d72
    stateKernel_004486d4_004488a5:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_004486d4_004488a8:
        MOV dword ptr [edx + 0x154], esi
    stateKernel_004486d4_004488ae:
        FSTP dword ptr [esp + 0x44]
    stateKernel_004486d4_004488b2:
        INC ebp
    stateKernel_004486d4_004488b3:
        CALL aiActivePlayerCount
    stateKernel_004486d4_004488b8:
        CMP ebp, eax
    stateKernel_004486d4_004488ba:
        JL stateKernel_004486d4_00448754
    stateKernel_004486d4_004488c0:
        MOV esi, dword ptr [esp + 0x3c]
    stateKernel_004486d4_004488c4:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_004486d4_004488c7:
        CMP dword ptr [ecx + 0x154], 0
    stateKernel_004486d4_004488ce:
        JE stateKernel_004486d4_00448cd4
    stateKernel_004486d4_004488d4:
        JMP stateKernel_004486d4_004488e7
    stateKernel_004486d4_004488d6:
        CALL aiLocalPlayer
    stateKernel_004486d4_004488db:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_004486d4_004488de:
        MOV dword ptr [edx + 0x154], eax
    stateKernel_004486d4_004488e4:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_004486d4_004488e7:
        MOV eax, dword ptr [ebx + 0x28]
    stateKernel_004486d4_004488ea:
        MOV dword ptr [ebx + 0x20], eax
    stateKernel_004486d4_004488ed:
        FLD dword ptr [strategyLiteral_008f9e60]
    stateKernel_004486d4_004488f3:
        FSTP dword ptr [esp + 0x44]
    stateKernel_004486d4_004488f7:
        FLD dword ptr [ebx + 0x24]
    stateKernel_004486d4_004488fa:
        FCOM dword ptr [esp + 0x44]
    stateKernel_004486d4_004488fe:
        FNSTSW ax
    stateKernel_004486d4_00448900:
        SAHF
    stateKernel_004486d4_00448901:
        JBE stateKernel_004486d4_00448925
    stateKernel_004486d4_00448903:
        FSUB dword ptr [esp + 0x58]
    stateKernel_004486d4_00448907:
        FST dword ptr [ebx + 0x24]
    stateKernel_004486d4_0044890a:
        FCOMP dword ptr [esp + 0x44]
    stateKernel_004486d4_0044890e:
        FNSTSW ax
    stateKernel_004486d4_00448910:
        SAHF
    stateKernel_004486d4_00448911:
        JA stateKernel_004486d4_00448927
    stateKernel_004486d4_00448913:
        PUSH 0xc
    stateKernel_004486d4_00448915:
        MOV ecx, dword ptr [ecx + 0x138]
    stateKernel_004486d4_0044891b:
        CALL strategyReleaseSharedFlag
    stateKernel_004486d4_00448920:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448923:
        JMP stateKernel_004486d4_00448927
    stateKernel_004486d4_00448925:
        FSTP st(0)
    stateKernel_004486d4_00448927:
        MOV ebp, dword ptr [ecx + 0x154]
    stateKernel_004486d4_0044892d:
        TEST ebp, ebp
    stateKernel_004486d4_0044892f:
        JE stateKernel_004486d4_00448d62
    stateKernel_004486d4_00448935:
        LEA eax, [esp + 0x28]
    stateKernel_004486d4_00448939:
        PUSH eax
    stateKernel_004486d4_0044893a:
        PUSH 0x447a0000
    stateKernel_004486d4_0044893f:
        PUSH dword ptr [ebp + 0x94]
    stateKernel_004486d4_00448945:
        CALL AIPlayerFollowingDistance
    stateKernel_004486d4_0044894a:
        MOVZX eax, al
    stateKernel_004486d4_0044894d:
        TEST eax, eax
    stateKernel_004486d4_0044894f:
        JE stateKernel_004486d4_00448b0d
    stateKernel_004486d4_00448955:
        FLD dword ptr [esp + 0x28]
    stateKernel_004486d4_00448959:
        FLD st(0)
    stateKernel_004486d4_0044895b:
        FABS
    stateKernel_004486d4_0044895d:
        FCOMP dword ptr [strategyLiteral_008f9e8c]
    stateKernel_004486d4_00448963:
        FNSTSW ax
    stateKernel_004486d4_00448965:
        SAHF
    stateKernel_004486d4_00448966:
        JAE stateKernel_004486d4_00448ae1
    stateKernel_004486d4_0044896c:
        FSTP st(0)
    stateKernel_004486d4_0044896e:
        MOV eax, dword ptr [ebp + 0x94]
    stateKernel_004486d4_00448974:
        FLD dword ptr [eax + 0xc]
    stateKernel_004486d4_00448977:
        FSTP dword ptr [esp + 0x44]
    stateKernel_004486d4_0044897b:
        CALL aiRoadRegistry
    stateKernel_004486d4_00448980:
        MOV edi, eax
    stateKernel_004486d4_00448982:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448985:
        MOV edx, dword ptr [ecx]
    stateKernel_004486d4_00448987:
        CALL dword ptr [edx + 0x34]
    stateKernel_004486d4_0044898a:
        FSTP dword ptr [esp + 0x40]
    stateKernel_004486d4_0044898e:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448991:
        MOV edx, dword ptr [ecx]
    stateKernel_004486d4_00448993:
        CALL dword ptr [edx + 0x30]
    stateKernel_004486d4_00448996:
        ADD esp, -8
    stateKernel_004486d4_00448999:
        MOV ecx, edi
    stateKernel_004486d4_0044899b:
        FLD dword ptr [esp + 0x48]
    stateKernel_004486d4_0044899f:
        FSTP dword ptr [esp]
    stateKernel_004486d4_004489a2:
        MOV dword ptr [esp + 4], eax
    stateKernel_004486d4_004489a6:
        CALL aiRoadCurve
    stateKernel_004486d4_004489ab:
        MOV edx, eax
    stateKernel_004486d4_004489ad:
        XOR edi, edi
    stateKernel_004486d4_004489af:
        FLD dword ptr [edx]
    stateKernel_004486d4_004489b1:
        FLD dword ptr [esp + 0x44]
    stateKernel_004486d4_004489b5:
        FCOMP st(1)
    stateKernel_004486d4_004489b7:
        FNSTSW ax
    stateKernel_004486d4_004489b9:
        SAHF
    stateKernel_004486d4_004489ba:
        JAE stateKernel_004486d4_004489c7
    stateKernel_004486d4_004489bc:
        FST dword ptr [esp + 0x44]
    stateKernel_004486d4_004489c0:
        MOV edi, 1
    stateKernel_004486d4_004489c5:
        JMP stateKernel_004486d4_004489e0
    stateKernel_004486d4_004489c7:
        FSTP st(0)
    stateKernel_004486d4_004489c9:
        FLD dword ptr [edx + 4]
    stateKernel_004486d4_004489cc:
        FLD dword ptr [esp + 0x44]
    stateKernel_004486d4_004489d0:
        FCOMP st(1)
    stateKernel_004486d4_004489d2:
        FNSTSW ax
    stateKernel_004486d4_004489d4:
        SAHF
    stateKernel_004486d4_004489d5:
        JBE stateKernel_004486d4_004489e0
    stateKernel_004486d4_004489d7:
        FST dword ptr [esp + 0x44]
    stateKernel_004486d4_004489db:
        MOV edi, 1
    stateKernel_004486d4_004489e0:
        FSTP st(0)
    stateKernel_004486d4_004489e2:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_004486d4_004489e5:
        MOV ecx, dword ptr [eax + 8]
    stateKernel_004486d4_004489e8:
        MOV edx, dword ptr [ecx + 0x180]
    stateKernel_004486d4_004489ee:
        MOV dword ptr [esp + 0x1c], edx
    stateKernel_004486d4_004489f2:
        MOV eax, dword ptr [ecx + 0x184]
    stateKernel_004486d4_004489f8:
        MOV dword ptr [esp + 0x20], eax
    stateKernel_004486d4_004489fc:
        MOV eax, dword ptr [ecx + 0x188]
    stateKernel_004486d4_00448a02:
        MOV ecx, ebp
    stateKernel_004486d4_00448a04:
        MOV dword ptr [esp + 0x24], eax
    stateKernel_004486d4_00448a08:
        CALL aiPlayerVehicle
    stateKernel_004486d4_00448a0d:
        FLD dword ptr [eax + 0x180]
    stateKernel_004486d4_00448a13:
        MOV edx, dword ptr [eax + 0x180]
    stateKernel_004486d4_00448a19:
        TEST edi, edi
    stateKernel_004486d4_00448a1b:
        MOV dword ptr [esp + 0xc], edx
    stateKernel_004486d4_00448a1f:
        MOV ebp, dword ptr [eax + 0x184]
    stateKernel_004486d4_00448a25:
        FLD dword ptr [eax + 0x184]
    stateKernel_004486d4_00448a2b:
        MOV dword ptr [esp + 0x10], ebp
    stateKernel_004486d4_00448a2f:
        FLD dword ptr [eax + 0x188]
    stateKernel_004486d4_00448a35:
        MOV eax, dword ptr [eax + 0x188]
    stateKernel_004486d4_00448a3b:
        MOV dword ptr [esp + 0x14], eax
    stateKernel_004486d4_00448a3f:
        JNE stateKernel_004486d4_00448a49
    stateKernel_004486d4_00448a41:
        FSTP st(1)
    stateKernel_004486d4_00448a43:
        FSTP st(0)
    stateKernel_004486d4_00448a45:
        FSTP st(0)
    stateKernel_004486d4_00448a47:
        JMP stateKernel_004486d4_00448aa8
    stateKernel_004486d4_00448a49:
        FLD dword ptr [esp + 0x1c]
    stateKernel_004486d4_00448a4d:
        FSUBP st(3), st(0)
    stateKernel_004486d4_00448a4f:
        FLD dword ptr [esp + 0x20]
    stateKernel_004486d4_00448a53:
        FSUBP st(2), st(0)
    stateKernel_004486d4_00448a55:
        FLD dword ptr [esp + 0x24]
    stateKernel_004486d4_00448a59:
        FSUBP st(1), st(0)
    stateKernel_004486d4_00448a5b:
        FXCH st(2)
    stateKernel_004486d4_00448a5d:
        FST dword ptr [esp]
    stateKernel_004486d4_00448a60:
        FMUL st(0), st(0)
    stateKernel_004486d4_00448a62:
        FXCH st(1)
    stateKernel_004486d4_00448a64:
        FST dword ptr [esp + 4]
    stateKernel_004486d4_00448a68:
        FMUL st(0), st(0)
    stateKernel_004486d4_00448a6a:
        FADDP st(1), st(0)
    stateKernel_004486d4_00448a6c:
        FXCH st(1)
    stateKernel_004486d4_00448a6e:
        FST dword ptr [esp + 8]
    stateKernel_004486d4_00448a72:
        FMUL st(0), st(0)
    stateKernel_004486d4_00448a74:
        FADDP st(1), st(0)
    stateKernel_004486d4_00448a76:
        FSQRT
    stateKernel_004486d4_00448a78:
        PUSH edi
    stateKernel_004486d4_00448a79:
        LEA ecx, [esp + 0x20]
    stateKernel_004486d4_00448a7d:
        FSTP dword ptr [esp]
    stateKernel_004486d4_00448a80:
        LEA edx, [esp + 4]
    stateKernel_004486d4_00448a84:
        CALL TracePhysicalGroundDistance
    stateKernel_004486d4_00448a89:
        MOVZX eax, al
    stateKernel_004486d4_00448a8c:
        TEST eax, eax
    stateKernel_004486d4_00448a8e:
        JNE stateKernel_004486d4_00448aa8
    stateKernel_004486d4_00448a90:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448a93:
        LEA eax, [esp + 0xc]
    stateKernel_004486d4_00448a97:
        MOV ecx, dword ptr [edx + 0x134]
    stateKernel_004486d4_00448a9d:
        PUSH eax
    stateKernel_004486d4_00448a9e:
        CALL strategyTrackingPoint
    stateKernel_004486d4_00448aa3:
        JMP stateKernel_004486d4_00448bef
    stateKernel_004486d4_00448aa8:
        ADD esp, -8
    stateKernel_004486d4_00448aab:
        MOV edi, dword ptr [ebx + 4]
    stateKernel_004486d4_00448aae:
        XOR ebp, ebp
    stateKernel_004486d4_00448ab0:
        FLD dword ptr [esp + 0x4c]
    stateKernel_004486d4_00448ab4:
        MOV edx, 1
    stateKernel_004486d4_00448ab9:
        MOV ecx, dword ptr [edi + 0x134]
    stateKernel_004486d4_00448abf:
        FSTP dword ptr [esp]
    stateKernel_004486d4_00448ac2:
        FLD dword ptr [esp + 0x30]
    stateKernel_004486d4_00448ac6:
        FCOMP dword ptr [strategyLiteral_008f9e60]
    stateKernel_004486d4_00448acc:
        FNSTSW ax
    stateKernel_004486d4_00448ace:
        SAHF
    stateKernel_004486d4_00448acf:
        JB stateKernel_004486d4_00448ad3
    stateKernel_004486d4_00448ad1:
        MOV edx, ebp
    stateKernel_004486d4_00448ad3:
        MOV byte ptr [esp + 4], dl
    stateKernel_004486d4_00448ad7:
        CALL strategyTrackingRoad
    stateKernel_004486d4_00448adc:
        JMP stateKernel_004486d4_00448bef
    stateKernel_004486d4_00448ae1:
        XOR ebp, ebp
    stateKernel_004486d4_00448ae3:
        MOV edi, dword ptr [ebx + 4]
    stateKernel_004486d4_00448ae6:
        MOV edx, 1
    stateKernel_004486d4_00448aeb:
        FCOMP dword ptr [strategyLiteral_008f9e60]
    stateKernel_004486d4_00448af1:
        FNSTSW ax
    stateKernel_004486d4_00448af3:
        SAHF
    stateKernel_004486d4_00448af4:
        MOV ecx, dword ptr [edi + 0x134]
    stateKernel_004486d4_00448afa:
        JB stateKernel_004486d4_00448afe
    stateKernel_004486d4_00448afc:
        MOV edx, ebp
    stateKernel_004486d4_00448afe:
        MOVZX edx, dl
    stateKernel_004486d4_00448b01:
        PUSH edx
    stateKernel_004486d4_00448b02:
        PUSH ebp
    stateKernel_004486d4_00448b03:
        CALL strategyTrackingRoad
    stateKernel_004486d4_00448b08:
        JMP stateKernel_004486d4_00448bef
    stateKernel_004486d4_00448b0d:
        CALL aiRaceRegistry
    stateKernel_004486d4_00448b12:
        PUSH dword ptr [eax + 0x18]
    stateKernel_004486d4_00448b15:
        MOV ecx, eax
    stateKernel_004486d4_00448b17:
        CALL aiRaceGroup
    stateKernel_004486d4_00448b1c:
        MOV edi, eax
    stateKernel_004486d4_00448b1e:
        MOV edx, dword ptr [ebp + 0x94]
    stateKernel_004486d4_00448b24:
        FLD dword ptr [edx + 0x90]
    stateKernel_004486d4_00448b2a:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448b2d:
        FSUB dword ptr [edx + 0x90]
    stateKernel_004486d4_00448b33:
        FST dword ptr [esp + 0x40]
    stateKernel_004486d4_00448b37:
        FCOMP dword ptr [strategyLiteral_008f9e74]
    stateKernel_004486d4_00448b3d:
        FNSTSW ax
    stateKernel_004486d4_00448b3f:
        SAHF
    stateKernel_004486d4_00448b40:
        JB stateKernel_004486d4_00448b4a
    stateKernel_004486d4_00448b42:
        FLD dword ptr [strategyLiteral_008f9e60]
    stateKernel_004486d4_00448b48:
        JMP stateKernel_004486d4_00448bac
    stateKernel_004486d4_00448b4a:
        MOV ecx, ebp
    stateKernel_004486d4_00448b4c:
        CALL aiPlayerVehicle
    stateKernel_004486d4_00448b51:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448b54:
        MOV ebp, dword ptr [edx + 8]
    stateKernel_004486d4_00448b57:
        FLD dword ptr [eax + 0x180]
    stateKernel_004486d4_00448b5d:
        FSUB dword ptr [ebp + 0x180]
    stateKernel_004486d4_00448b63:
        FLD dword ptr [eax + 0x184]
    stateKernel_004486d4_00448b69:
        FXCH st(1)
    stateKernel_004486d4_00448b6b:
        FMUL st(0), st(0)
    stateKernel_004486d4_00448b6d:
        FXCH st(1)
    stateKernel_004486d4_00448b6f:
        FSUB dword ptr [ebp + 0x184]
    stateKernel_004486d4_00448b75:
        FMUL st(0), st(0)
    stateKernel_004486d4_00448b77:
        FADDP st(1), st(0)
    stateKernel_004486d4_00448b79:
        FLD dword ptr [eax + 0x188]
    stateKernel_004486d4_00448b7f:
        FSUB dword ptr [ebp + 0x188]
    stateKernel_004486d4_00448b85:
        FMUL st(0), st(0)
    stateKernel_004486d4_00448b87:
        FADDP st(1), st(0)
    stateKernel_004486d4_00448b89:
        FCOMP dword ptr [strategyLiteral_008f9e84]
    stateKernel_004486d4_00448b8f:
        FNSTSW ax
    stateKernel_004486d4_00448b91:
        SAHF
    stateKernel_004486d4_00448b92:
        JA stateKernel_004486d4_00448be0
    stateKernel_004486d4_00448b94:
        FLD dword ptr [strategyLiteral_008f9e60]
    stateKernel_004486d4_00448b9a:
        FLD dword ptr [esp + 0x40]
    stateKernel_004486d4_00448b9e:
        FCOMP st(1)
    stateKernel_004486d4_00448ba0:
        FNSTSW ax
    stateKernel_004486d4_00448ba2:
        SAHF
    stateKernel_004486d4_00448ba3:
        JAE stateKernel_004486d4_00448bac
    stateKernel_004486d4_00448ba5:
        MOV eax, 1
    stateKernel_004486d4_00448baa:
        JMP stateKernel_004486d4_00448bc9
    stateKernel_004486d4_00448bac:
        FLD dword ptr [edi + 0x7c]
    stateKernel_004486d4_00448baf:
        FMUL dword ptr [strategyLiteral_008f9e88]
    stateKernel_004486d4_00448bb5:
        FLD dword ptr [esp + 0x40]
    stateKernel_004486d4_00448bb9:
        FCOMPP
    stateKernel_004486d4_00448bbb:
        FNSTSW ax
    stateKernel_004486d4_00448bbd:
        SAHF
    stateKernel_004486d4_00448bbe:
        JBE stateKernel_004486d4_00448bc7
    stateKernel_004486d4_00448bc0:
        MOV eax, 1
    stateKernel_004486d4_00448bc5:
        JMP stateKernel_004486d4_00448bc9
    stateKernel_004486d4_00448bc7:
        XOR eax, eax
    stateKernel_004486d4_00448bc9:
        ADD esp, -8
    stateKernel_004486d4_00448bcc:
        MOV ecx, dword ptr [edx + 0x134]
    stateKernel_004486d4_00448bd2:
        FSTP dword ptr [esp]
    stateKernel_004486d4_00448bd5:
        MOV byte ptr [esp + 4], al
    stateKernel_004486d4_00448bd9:
        CALL strategyTrackingRoad
    stateKernel_004486d4_00448bde:
        JMP stateKernel_004486d4_00448bef
    stateKernel_004486d4_00448be0:
        XOR eax, eax
    stateKernel_004486d4_00448be2:
        MOV ecx, dword ptr [edx + 0x134]
    stateKernel_004486d4_00448be8:
        PUSH eax
    stateKernel_004486d4_00448be9:
        PUSH eax
    stateKernel_004486d4_00448bea:
        CALL strategyTrackingRoad
    stateKernel_004486d4_00448bef:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_004486d4_00448bf2:
        MOV ebp, dword ptr [eax + 0x140]
    stateKernel_004486d4_00448bf8:
        MOVZX ebp, byte ptr [ebp]
    stateKernel_004486d4_00448bfc:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_004486d4_00448c02:
        CALL PhysicalVehicleDirectionNegative
    stateKernel_004486d4_00448c07:
        MOVZX eax, al
    stateKernel_004486d4_00448c0a:
        CMP ebp, eax
    stateKernel_004486d4_00448c0c:
        JE stateKernel_004486d4_00448c52
    stateKernel_004486d4_00448c0e:
        TEST ebp, ebp
    stateKernel_004486d4_00448c10:
        JE stateKernel_004486d4_00448c29
    stateKernel_004486d4_00448c12:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_004486d4_00448c15:
        MOV ecx, dword ptr [eax + 0x138]
    stateKernel_004486d4_00448c1b:
        PUSH 0xc
    stateKernel_004486d4_00448c1d:
        CALL strategySharedFlagFree
    stateKernel_004486d4_00448c22:
        MOVZX eax, al
    stateKernel_004486d4_00448c25:
        TEST eax, eax
    stateKernel_004486d4_00448c27:
        JE stateKernel_004486d4_00448c52
    stateKernel_004486d4_00448c29:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_004486d4_00448c2c:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_004486d4_00448c32:
        CALL ReversePhysicalVehicleDirection
    stateKernel_004486d4_00448c37:
        TEST ebp, ebp
    stateKernel_004486d4_00448c39:
        JE stateKernel_004486d4_00448c52
    stateKernel_004486d4_00448c3b:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_004486d4_00448c3e:
        MOV ecx, dword ptr [eax + 0x138]
    stateKernel_004486d4_00448c44:
        PUSH 0xc
    stateKernel_004486d4_00448c46:
        CALL strategyClaimSharedFlag
    stateKernel_004486d4_00448c4b:
        MOV dword ptr [ebx + 0x24], 0x3f000000
    stateKernel_004486d4_00448c52:
        TEST ebp, ebp
    stateKernel_004486d4_00448c54:
        JE stateKernel_004486d4_00448cea
    stateKernel_004486d4_00448c5a:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448c5d:
        MOV ebp, dword ptr [edx + 0x134]
    stateKernel_004486d4_00448c63:
        MOVZX eax, byte ptr [ebp + 8]
    stateKernel_004486d4_00448c67:
        TEST eax, eax
    stateKernel_004486d4_00448c69:
        JNE stateKernel_004486d4_00448ccb
    stateKernel_004486d4_00448c6b:
        CMP dword ptr [ebp + 0x2c], 0
    stateKernel_004486d4_00448c6f:
        JNE stateKernel_004486d4_00448ccb
    stateKernel_004486d4_00448c71:
        FLD dword ptr [edx + 0x1c]
    stateKernel_004486d4_00448c74:
        FCOM dword ptr [strategyLiteral_008f9e94]
    stateKernel_004486d4_00448c7a:
        FNSTSW ax
    stateKernel_004486d4_00448c7c:
        SAHF
    stateKernel_004486d4_00448c7d:
        JAE stateKernel_004486d4_00448c9c
    stateKernel_004486d4_00448c7f:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_004486d4_00448c85:
        PUSH edx
        MOV edx, dword ptr [strategyCell9316c8]
        FLD dword ptr [edx]
        POP edx
    stateKernel_004486d4_00448c8b:
        FADD st(0), st(0)
    stateKernel_004486d4_00448c8d:
        FCOMP dword ptr [ecx + 0x610]
    stateKernel_004486d4_00448c93:
        FNSTSW ax
    stateKernel_004486d4_00448c95:
        SAHF
    stateKernel_004486d4_00448c96:
        JAE stateKernel_004486d4_00448c9c
    stateKernel_004486d4_00448c98:
        FSTP st(0)
    stateKernel_004486d4_00448c9a:
        JMP stateKernel_004486d4_00448cad
    stateKernel_004486d4_00448c9c:
        FCOMP dword ptr [strategyLiteral_008f9e98]
    stateKernel_004486d4_00448ca2:
        FNSTSW ax
    stateKernel_004486d4_00448ca4:
        SAHF
    stateKernel_004486d4_00448ca5:
        JAE stateKernel_004486d4_00448ccb
    stateKernel_004486d4_00448ca7:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_004486d4_00448cad:
        PUSH 0xb
    stateKernel_004486d4_00448caf:
        CALL strategyZeroArgument
    stateKernel_004486d4_00448cb4:
        MOVZX eax, al
    stateKernel_004486d4_00448cb7:
        TEST eax, eax
    stateKernel_004486d4_00448cb9:
        JE stateKernel_004486d4_00448ccb
    stateKernel_004486d4_00448cbb:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_004486d4_00448cbe:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_004486d4_00448cc4:
        MOV dword ptr [edx + 0x2c], 0xb
    stateKernel_004486d4_00448ccb:
        ADD esp, 0x48
    stateKernel_004486d4_00448cce:
        POP ebx
    stateKernel_004486d4_00448ccf:
        POP ebp
    stateKernel_004486d4_00448cd0:
        POP edi
    stateKernel_004486d4_00448cd1:
        RET 4
    stateKernel_004486d4_00448cd4:
        CALL aiLocalPlayer
    stateKernel_004486d4_00448cd9:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448cdc:
        MOV dword ptr [edx + 0x154], eax
    stateKernel_004486d4_00448ce2:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448ce5:
        JMP stateKernel_004486d4_004488e7
    stateKernel_004486d4_00448cea:
        CALL aiActivePlayerCount
    stateKernel_004486d4_00448cef:
        CMP eax, 2
    stateKernel_004486d4_00448cf2:
        JE stateKernel_004486d4_00448cfc
    stateKernel_004486d4_00448cf4:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448cf7:
        JMP stateKernel_004486d4_00448c5d
    stateKernel_004486d4_00448cfc:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448cff:
        MOV ebp, dword ptr [edx + 0xd0]
    stateKernel_004486d4_00448d05:
        PUSH edx
        MOV edx, dword ptr [strategyCell9316c8]
        FLD dword ptr [edx]
        POP edx
    stateKernel_004486d4_00448d0b:
        FADD st(0), st(0)
    stateKernel_004486d4_00448d0d:
        FCOMP dword ptr [ebp + 0x610]
    stateKernel_004486d4_00448d13:
        FNSTSW ax
    stateKernel_004486d4_00448d15:
        SAHF
    stateKernel_004486d4_00448d16:
        JAE stateKernel_004486d4_00448c5d
    stateKernel_004486d4_00448d1c:
        MOV ebp, dword ptr [edx + 8]
    stateKernel_004486d4_00448d1f:
        FLD dword ptr [ebp + 0x168]
    stateKernel_004486d4_00448d25:
        FLD dword ptr [ebp + 0x16c]
    stateKernel_004486d4_00448d2b:
        FXCH st(1)
    stateKernel_004486d4_00448d2d:
        FMUL st(0), st(0)
    stateKernel_004486d4_00448d2f:
        FXCH st(1)
    stateKernel_004486d4_00448d31:
        FMUL st(0), st(0)
    stateKernel_004486d4_00448d33:
        FLD dword ptr [ebp + 0x170]
    stateKernel_004486d4_00448d39:
        FXCH st(1)
    stateKernel_004486d4_00448d3b:
        FADDP st(2), st(0)
    stateKernel_004486d4_00448d3d:
        FMUL st(0), st(0)
    stateKernel_004486d4_00448d3f:
        FADDP st(1), st(0)
    stateKernel_004486d4_00448d41:
        FCOMP dword ptr [strategyLiteral_008f9e90]
    stateKernel_004486d4_00448d47:
        FNSTSW ax
    stateKernel_004486d4_00448d49:
        SAHF
    stateKernel_004486d4_00448d4a:
        JBE stateKernel_004486d4_00448c5d
    stateKernel_004486d4_00448d50:
        MOV eax, dword ptr [edx + 0x134]
    stateKernel_004486d4_00448d56:
        MOV byte ptr [eax + 8], 1
    stateKernel_004486d4_00448d5a:
        MOV edx, dword ptr [ebx + 4]
    stateKernel_004486d4_00448d5d:
        JMP stateKernel_004486d4_00448c5d
    stateKernel_004486d4_00448d62:
        MOV ecx, dword ptr [ecx + 0x134]
    stateKernel_004486d4_00448d68:
        CALL ResetAIPathTracking
    stateKernel_004486d4_00448d6d:
        JMP stateKernel_004486d4_00448bef
    stateKernel_004486d4_00448d72:
        FSTP st(0)
    stateKernel_004486d4_00448d74:
        JMP stateKernel_004486d4_004488b2
    }
}
__declspec(naked) void __fastcall stateKernel_00448d7c(NativeAIStateStack*, void*) { //00448d7c
    __asm {
    stateKernel_00448d7c_00448d7c:
        XOR eax, eax
    stateKernel_00448d7c_00448d7e:
        MOV dword ptr [ecx + 0x20], eax
    stateKernel_00448d7c_00448d81:
        MOV dword ptr [ecx + 0x24], eax
    stateKernel_00448d7c_00448d84:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00448d88(NativeAIStateStack*, void*) { //00448d88
    __asm {
    stateKernel_00448d88_00448d88:
        PUSH esi
    stateKernel_00448d88_00448d89:
        MOV esi, ecx
    stateKernel_00448d88_00448d8b:
        MOV eax, dword ptr [esi + 4]
    stateKernel_00448d88_00448d8e:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_00448d88_00448d94:
        CALL PhysicalVehicleDirectionNegative
    stateKernel_00448d88_00448d99:
        MOVZX eax, al
    stateKernel_00448d88_00448d9c:
        TEST eax, eax
    stateKernel_00448d88_00448d9e:
        JE stateKernel_00448d88_00448dae
    stateKernel_00448d88_00448da0:
        MOV eax, dword ptr [esi + 4]
    stateKernel_00448d88_00448da3:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_00448d88_00448da9:
        CALL ReversePhysicalVehicleDirection
    stateKernel_00448d88_00448dae:
        FLD dword ptr [esi + 0x24]
    stateKernel_00448d88_00448db1:
        FCOMP dword ptr [strategyLiteral_008f9ea0]
    stateKernel_00448d88_00448db7:
        FNSTSW ax
    stateKernel_00448d88_00448db9:
        SAHF
    stateKernel_00448d88_00448dba:
        JBE stateKernel_00448d88_00448dcc
    stateKernel_00448d88_00448dbc:
        MOV eax, dword ptr [esi + 4]
    stateKernel_00448d88_00448dbf:
        MOV ecx, dword ptr [eax + 0x138]
    stateKernel_00448d88_00448dc5:
        PUSH 0xc
    stateKernel_00448d88_00448dc7:
        CALL strategyReleaseSharedFlag
    stateKernel_00448d88_00448dcc:
        POP esi
    stateKernel_00448d88_00448dcd:
        RET
    }
}
__declspec(naked) float __fastcall stateKernel_00448dd0(NativeAIStateStack*, void*) { //00448dd0
    __asm {
    stateKernel_00448dd0_00448dd0:
        MOV ecx, dword ptr [ecx + 4]
    stateKernel_00448dd0_00448dd3:
        MOV eax, dword ptr [ecx + 0x140]
    stateKernel_00448dd0_00448dd9:
        MOVZX edx, byte ptr [eax]
    stateKernel_00448dd0_00448ddc:
        TEST edx, edx
    stateKernel_00448dd0_00448dde:
        JNE stateKernel_00448dd0_00448df9
    stateKernel_00448dd0_00448de0:
        MOVZX eax, byte ptr [ecx + 0x158]
    stateKernel_00448dd0_00448de7:
        TEST eax, eax
    stateKernel_00448dd0_00448de9:
        JE stateKernel_00448dd0_00448df2
    stateKernel_00448dd0_00448deb:
        FLD dword ptr [strategyLiteral_008f9ea8]
    stateKernel_00448dd0_00448df1:
        RET
    stateKernel_00448dd0_00448df2:
        FLD dword ptr [strategyLiteral_008f9ea4]
    stateKernel_00448dd0_00448df8:
        RET
    stateKernel_00448dd0_00448df9:
        FLD dword ptr [strategyLiteral_008f9eac]
    stateKernel_00448dd0_00448dff:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00448e00(NativeAIStateStack*, void*, float) { //00448e00
    __asm {
    stateKernel_00448e00_00448e00:
        PUSH ebp
    stateKernel_00448e00_00448e01:
        SUB esp, 0x10
    stateKernel_00448e00_00448e04:
        MOV ebp, ecx
    stateKernel_00448e00_00448e06:
        FLD dword ptr [ebp + 0x24]
    stateKernel_00448e00_00448e09:
        FCOM dword ptr [strategyLiteral_008f9ed4]
    stateKernel_00448e00_00448e0f:
        FNSTSW ax
    stateKernel_00448e00_00448e11:
        SAHF
    stateKernel_00448e00_00448e12:
        JBE stateKernel_00448e00_00448e1d
    stateKernel_00448e00_00448e14:
        FLD dword ptr [esp + 0x18]
    stateKernel_00448e00_00448e18:
        FSUBP st(1), st(0)
    stateKernel_00448e00_00448e1a:
        FST dword ptr [ebp + 0x24]
    stateKernel_00448e00_00448e1d:
        FSTP st(0)
    stateKernel_00448e00_00448e1f:
        MOVZX eax, byte ptr [ebp + 0x28]
    stateKernel_00448e00_00448e23:
        TEST eax, eax
    stateKernel_00448e00_00448e25:
        JNE stateKernel_00448e00_00448ee6
    stateKernel_00448e00_00448e2b:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00448e00_00448e2e:
        MOV eax, dword ptr [ecx + 8]
    stateKernel_00448e00_00448e31:
        LEA edx, [esp]
    stateKernel_00448e00_00448e34:
        FLD dword ptr [eax + 0x78]
    stateKernel_00448e00_00448e37:
        FLD dword ptr [eax + 0x7c]
    stateKernel_00448e00_00448e3a:
        FLD dword ptr [eax + 0x80]
    stateKernel_00448e00_00448e40:
        FLD dword ptr [strategyLiteral_008f9ed8]
    stateKernel_00448e00_00448e46:
        FMUL st(3), st(0)
    stateKernel_00448e00_00448e48:
        FMUL st(2), st(0)
    stateKernel_00448e00_00448e4a:
        FMULP st(1), st(0)
    stateKernel_00448e00_00448e4c:
        FXCH st(2)
    stateKernel_00448e00_00448e4e:
        FADD dword ptr [eax + 0x84]
    stateKernel_00448e00_00448e54:
        FXCH st(1)
    stateKernel_00448e00_00448e56:
        FADD dword ptr [eax + 0x88]
    stateKernel_00448e00_00448e5c:
        FXCH st(2)
    stateKernel_00448e00_00448e5e:
        FADD dword ptr [eax + 0x8c]
    stateKernel_00448e00_00448e64:
        FXCH st(1)
    stateKernel_00448e00_00448e66:
        FSTP dword ptr [esp]
    stateKernel_00448e00_00448e69:
        FXCH st(1)
    stateKernel_00448e00_00448e6b:
        FSTP dword ptr [esp + 4]
    stateKernel_00448e00_00448e6f:
        FSTP dword ptr [esp + 8]
    stateKernel_00448e00_00448e73:
        PUSH edx
    stateKernel_00448e00_00448e74:
        MOV ecx, dword ptr [ecx + 0x134]
    stateKernel_00448e00_00448e7a:
        CALL strategyTrackingPoint
    stateKernel_00448e00_00448e7f:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00448e00_00448e82:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_00448e00_00448e88:
        MOV byte ptr [edx + 8], 1
    stateKernel_00448e00_00448e8c:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00448e00_00448e8f:
        MOV ecx, dword ptr [eax + 0x138]
    stateKernel_00448e00_00448e95:
        PUSH 3
    stateKernel_00448e00_00448e97:
        CALL strategyClaimSharedFlag
    stateKernel_00448e00_00448e9c:
        MOVZX eax, al
    stateKernel_00448e00_00448e9f:
        TEST eax, eax
    stateKernel_00448e00_00448ea1:
        JNE stateKernel_00448e00_00448eaa
    stateKernel_00448e00_00448ea3:
        ADD esp, 0x10
    stateKernel_00448e00_00448ea6:
        POP ebp
    stateKernel_00448e00_00448ea7:
        RET 4
    stateKernel_00448e00_00448eaa:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00448e00_00448ead:
        MOV eax, dword ptr [eax + 0x134]
    stateKernel_00448e00_00448eb3:
        XOR edx, edx
    stateKernel_00448e00_00448eb5:
        MOV dword ptr [eax + 0x2c], 3
    stateKernel_00448e00_00448ebc:
        MOV eax, 0xff
    stateKernel_00448e00_00448ec1:
        MOV ecx, OFFSET strategyString_009c50a4
    stateKernel_00448e00_00448ec6:
        MOV byte ptr [esp + 0xc], dl
    stateKernel_00448e00_00448eca:
        MOV byte ptr [esp + 0xd], dl
    stateKernel_00448e00_00448ece:
        MOV byte ptr [esp + 0xe], al
    stateKernel_00448e00_00448ed2:
        MOV byte ptr [esp + 0xf], al
    stateKernel_00448e00_00448ed6:
        PUSH dword ptr [esp + 0xc]
    stateKernel_00448e00_00448eda:
        PUSH edx
    stateKernel_00448e00_00448edb:
        XOR edx, edx
    stateKernel_00448e00_00448edd:
        CALL aiAddDebugText
    stateKernel_00448e00_00448ee2:
        MOV byte ptr [ebp + 0x28], 1
    stateKernel_00448e00_00448ee6:
        ADD esp, 0x10
    stateKernel_00448e00_00448ee9:
        POP ebp
    stateKernel_00448e00_00448eea:
        RET 4
    }
}
__declspec(naked) void __fastcall stateKernel_00448ef0(NativeAIStateStack*, void*) { //00448ef0
    __asm {
    stateKernel_00448ef0_00448ef0:
        MOV eax, dword ptr [ecx + 0x20]
    stateKernel_00448ef0_00448ef3:
        MOV dword ptr [ecx + 0x24], eax
    stateKernel_00448ef0_00448ef6:
        MOV byte ptr [ecx + 0x28], 0
    stateKernel_00448ef0_00448efa:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00448efc(NativeAIStateStack*, void*) { //00448efc
    __asm {
    stateKernel_00448efc_00448efc:
        MOVZX eax, byte ptr [ecx + 0x28]
    stateKernel_00448efc_00448f00:
        TEST eax, eax
    stateKernel_00448efc_00448f02:
        JE stateKernel_00448efc_00448f14
    stateKernel_00448efc_00448f04:
        MOV eax, dword ptr [ecx + 4]
    stateKernel_00448efc_00448f07:
        MOV ecx, dword ptr [eax + 0x138]
    stateKernel_00448efc_00448f0d:
        PUSH 3
    stateKernel_00448efc_00448f0f:
        CALL strategyReleaseSharedFlag
    stateKernel_00448efc_00448f14:
        RET
    }
}
__declspec(naked) float __fastcall stateKernel_00448f18(NativeAIStateStack*, void*) { //00448f18
    __asm {
    stateKernel_00448f18_00448f18:
        PUSH esi
    stateKernel_00448f18_00448f19:
        PUSH ebx
    stateKernel_00448f18_00448f1a:
        SUB esp, 0x28
    stateKernel_00448f18_00448f1d:
        MOV esi, ecx
    stateKernel_00448f18_00448f1f:
        FLD dword ptr [strategyLiteral_008f9edc]
    stateKernel_00448f18_00448f25:
        FCOM dword ptr [esi + 0x24]
    stateKernel_00448f18_00448f28:
        FNSTSW ax
    stateKernel_00448f18_00448f2a:
        SAHF
    stateKernel_00448f18_00448f2b:
        JAE stateKernel_00448f18_00448f3b
    stateKernel_00448f18_00448f2d:
        FSTP st(0)
    stateKernel_00448f18_00448f2f:
        FLD dword ptr [strategyLiteral_008f9ef4]
    stateKernel_00448f18_00448f35:
        ADD esp, 0x28
    stateKernel_00448f18_00448f38:
        POP ebx
    stateKernel_00448f18_00448f39:
        POP esi
    stateKernel_00448f18_00448f3a:
        RET
    stateKernel_00448f18_00448f3b:
        MOV ebx, dword ptr [esi + 4]
    stateKernel_00448f18_00448f3e:
        MOV edx, dword ptr [ebx + 8]
    stateKernel_00448f18_00448f41:
        FLD dword ptr [edx + 0x168]
    stateKernel_00448f18_00448f47:
        FMUL st(0), st(0)
    stateKernel_00448f18_00448f49:
        FLD dword ptr [edx + 0x16c]
    stateKernel_00448f18_00448f4f:
        FMUL st(0), st(0)
    stateKernel_00448f18_00448f51:
        FADDP st(1), st(0)
    stateKernel_00448f18_00448f53:
        FLD dword ptr [edx + 0x170]
    stateKernel_00448f18_00448f59:
        FMUL st(0), st(0)
    stateKernel_00448f18_00448f5b:
        FADDP st(1), st(0)
    stateKernel_00448f18_00448f5d:
        FSQRT
    stateKernel_00448f18_00448f5f:
        FCOMP dword ptr [strategyLiteral_008f9ee0]
    stateKernel_00448f18_00448f65:
        FNSTSW ax
    stateKernel_00448f18_00448f67:
        SAHF
    stateKernel_00448f18_00448f68:
        JAE stateKernel_00448f18_00448f70
    stateKernel_00448f18_00448f6a:
        ADD esp, 0x28
    stateKernel_00448f18_00448f6d:
        POP ebx
    stateKernel_00448f18_00448f6e:
        POP esi
    stateKernel_00448f18_00448f6f:
        RET
    stateKernel_00448f18_00448f70:
        FSTP st(0)
    stateKernel_00448f18_00448f72:
        PUSH 3
    stateKernel_00448f18_00448f74:
        MOV ecx, dword ptr [ebx + 0x138]
    stateKernel_00448f18_00448f7a:
        CALL strategySharedFlagFree
    stateKernel_00448f18_00448f7f:
        MOVZX eax, al
    stateKernel_00448f18_00448f82:
        TEST eax, eax
    stateKernel_00448f18_00448f84:
        JNE stateKernel_00448f18_00448f92
    stateKernel_00448f18_00448f86:
        FLD dword ptr [strategyLiteral_008f9edc]
    stateKernel_00448f18_00448f8c:
        ADD esp, 0x28
    stateKernel_00448f18_00448f8f:
        POP ebx
    stateKernel_00448f18_00448f90:
        POP esi
    stateKernel_00448f18_00448f91:
        RET
    stateKernel_00448f18_00448f92:
        MOV eax, dword ptr [esi + 4]
    stateKernel_00448f18_00448f95:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_00448f18_00448f9b:
        PUSH 3
    stateKernel_00448f18_00448f9d:
        CALL strategyZeroArgument
    stateKernel_00448f18_00448fa2:
        MOVZX eax, al
    stateKernel_00448f18_00448fa5:
        TEST eax, eax
    stateKernel_00448f18_00448fa7:
        JNE stateKernel_00448f18_00448fb5
    stateKernel_00448f18_00448fa9:
        FLD dword ptr [strategyLiteral_008f9edc]
    stateKernel_00448f18_00448faf:
        ADD esp, 0x28
    stateKernel_00448f18_00448fb2:
        POP ebx
    stateKernel_00448f18_00448fb3:
        POP esi
    stateKernel_00448f18_00448fb4:
        RET
    stateKernel_00448f18_00448fb5:
        XOR ebx, ebx
    stateKernel_00448f18_00448fb7:
        CALL aiActivePlayerCount
    stateKernel_00448f18_00448fbc:
        TEST eax, eax
    stateKernel_00448f18_00448fbe:
        JLE stateKernel_00448f18_0044902f
    stateKernel_00448f18_00448fc0:
        MOV dword ptr [esp + 0xc], edi
    stateKernel_00448f18_00448fc4:
        MOV dword ptr [esp + 0x10], ebp
    stateKernel_00448f18_00448fc8:
        MOV ecx, ebx
    stateKernel_00448f18_00448fca:
        CALL aiActivePlayer
    stateKernel_00448f18_00448fcf:
        MOV ebp, eax
    stateKernel_00448f18_00448fd1:
        TEST ebp, ebp
    stateKernel_00448f18_00448fd3:
        JE stateKernel_00448f18_0044901d
    stateKernel_00448f18_00448fd5:
        MOV edx, dword ptr [esi + 4]
    stateKernel_00448f18_00448fd8:
        CMP ebp, dword ptr [edx + 0x80]
    stateKernel_00448f18_00448fde:
        JE stateKernel_00448f18_0044901d
    stateKernel_00448f18_00448fe0:
        MOV ecx, ebp
    stateKernel_00448f18_00448fe2:
        CALL aiPlayerVehicle
    stateKernel_00448f18_00448fe7:
        TEST eax, eax
    stateKernel_00448f18_00448fe9:
        JE stateKernel_00448f18_0044901d
    stateKernel_00448f18_00448feb:
        MOV ecx, ebp
    stateKernel_00448f18_00448fed:
        CALL aiPlayerVehicle
    stateKernel_00448f18_00448ff2:
        MOV edi, eax
    stateKernel_00448f18_00448ff4:
        MOV dword ptr [esp + 4], 8
    stateKernel_00448f18_00448ffc:
        XOR ebp, ebp
    stateKernel_00448f18_00448ffe:
        MOV dword ptr [esp + 8], 9
    stateKernel_00448f18_00449006:
        MOV edx, dword ptr [esp + ebp*4 + 4]
    stateKernel_00448f18_0044900a:
        MOVZX edx, byte ptr [edx + edi + 0x5ec]
    stateKernel_00448f18_00449012:
        INC ebp
    stateKernel_00448f18_00449013:
        TEST dl, 1
    stateKernel_00448f18_00449016:
        JNE stateKernel_00448f18_0044903b
    stateKernel_00448f18_00449018:
        CMP ebp, 2
    stateKernel_00448f18_0044901b:
        JL stateKernel_00448f18_00449006
    stateKernel_00448f18_0044901d:
        INC ebx
    stateKernel_00448f18_0044901e:
        CALL aiActivePlayerCount
    stateKernel_00448f18_00449023:
        CMP ebx, eax
    stateKernel_00448f18_00449025:
        JL stateKernel_00448f18_00448fc8
    stateKernel_00448f18_00449027:
        MOV edi, dword ptr [esp + 0xc]
    stateKernel_00448f18_0044902b:
        MOV ebp, dword ptr [esp + 0x10]
    stateKernel_00448f18_0044902f:
        FLD dword ptr [strategyLiteral_008f9edc]
    stateKernel_00448f18_00449035:
        ADD esp, 0x28
    stateKernel_00448f18_00449038:
        POP ebx
    stateKernel_00448f18_00449039:
        POP esi
    stateKernel_00448f18_0044903a:
        RET
    stateKernel_00448f18_0044903b:
        MOV edx, dword ptr [esi + 4]
    stateKernel_00448f18_0044903e:
        MOV edx, dword ptr [edx + 8]
    stateKernel_00448f18_00449041:
        FLD dword ptr [edi + 0x180]
    stateKernel_00448f18_00449047:
        FST dword ptr [esp + 0x24]
    stateKernel_00448f18_0044904b:
        FLD dword ptr [edx + 0x180]
    stateKernel_00448f18_00449051:
        FSUB st(1), st(0)
    stateKernel_00448f18_00449053:
        FLD dword ptr [edi + 0x184]
    stateKernel_00448f18_00449059:
        FLD st(0)
    stateKernel_00448f18_0044905b:
        FXCH st(3)
    stateKernel_00448f18_0044905d:
        FMUL st(0), st(0)
    stateKernel_00448f18_0044905f:
        FLD dword ptr [edx + 0x184]
    stateKernel_00448f18_00449065:
        FSUB st(4), st(0)
    stateKernel_00448f18_00449067:
        FXCH st(4)
    stateKernel_00448f18_00449069:
        FMUL st(0), st(0)
    stateKernel_00448f18_0044906b:
        FLD dword ptr [edi + 0x188]
    stateKernel_00448f18_00449071:
        FLD st(0)
    stateKernel_00448f18_00449073:
        FXCH st(2)
    stateKernel_00448f18_00449075:
        FADDP st(3), st(0)
    stateKernel_00448f18_00449077:
        FLD dword ptr [edx + 0x188]
    stateKernel_00448f18_0044907d:
        FSUB st(2), st(0)
    stateKernel_00448f18_0044907f:
        FXCH st(2)
    stateKernel_00448f18_00449081:
        FMUL st(0), st(0)
    stateKernel_00448f18_00449083:
        FADDP st(3), st(0)
    stateKernel_00448f18_00449085:
        FXCH st(2)
    stateKernel_00448f18_00449087:
        FCOM dword ptr [strategyLiteral_008f9ee4]
    stateKernel_00448f18_0044908d:
        FNSTSW ax
    stateKernel_00448f18_0044908f:
        SAHF
    stateKernel_00448f18_00449090:
        JAE stateKernel_00448f18_004491ce
    stateKernel_00448f18_00449096:
        FCOMP dword ptr [strategyLiteral_008f9ee8]
    stateKernel_00448f18_0044909c:
        FNSTSW ax
    stateKernel_00448f18_0044909e:
        SAHF
    stateKernel_00448f18_0044909f:
        JA stateKernel_00448f18_004490b0
    stateKernel_00448f18_004490a1:
        FSTP st(0)
    stateKernel_00448f18_004490a3:
        FSTP st(3)
    stateKernel_00448f18_004490a5:
        FSTP st(1)
    stateKernel_00448f18_004490a7:
        FSTP st(1)
    stateKernel_00448f18_004490a9:
        FSTP st(0)
    stateKernel_00448f18_004490ab:
        JMP stateKernel_00448f18_00449018
    stateKernel_00448f18_004490b0:
        FLD dword ptr [edi + 0x168]
    stateKernel_00448f18_004490b6:
        FST dword ptr [esp + 0x20]
    stateKernel_00448f18_004490ba:
        FLD dword ptr [edi + 0x16c]
    stateKernel_00448f18_004490c0:
        FXCH st(1)
    stateKernel_00448f18_004490c2:
        FMUL st(0), st(0)
    stateKernel_00448f18_004490c4:
        FXCH st(1)
    stateKernel_00448f18_004490c6:
        FST dword ptr [esp + 0x1c]
    stateKernel_00448f18_004490ca:
        FMUL st(0), st(0)
    stateKernel_00448f18_004490cc:
        FLD dword ptr [edi + 0x170]
    stateKernel_00448f18_004490d2:
        FXCH st(1)
    stateKernel_00448f18_004490d4:
        FADDP st(2), st(0)
    stateKernel_00448f18_004490d6:
        FLD st(0)
    stateKernel_00448f18_004490d8:
        FMUL st(0), st(0)
    stateKernel_00448f18_004490da:
        FADDP st(2), st(0)
    stateKernel_00448f18_004490dc:
        FXCH st(1)
    stateKernel_00448f18_004490de:
        FSQRT
    stateKernel_00448f18_004490e0:
        FST dword ptr [esp + 0x14]
    stateKernel_00448f18_004490e4:
        FLD dword ptr [strategyLiteral_008f9edc]
    stateKernel_00448f18_004490ea:
        FST dword ptr [esp + 0x18]
    stateKernel_00448f18_004490ee:
        FCOMPP
    stateKernel_00448f18_004490f0:
        FNSTSW ax
    stateKernel_00448f18_004490f2:
        SAHF
    stateKernel_00448f18_004490f3:
        JE stateKernel_00448f18_004491ad
    stateKernel_00448f18_004490f9:
        FLD dword ptr [esp + 0x14]
    stateKernel_00448f18_004490fd:
        FDIV st(1), st(0)
    stateKernel_00448f18_004490ff:
        FLD dword ptr [esp + 0x20]
    stateKernel_00448f18_00449103:
        FDIV st(0), st(1)
    stateKernel_00448f18_00449105:
        FSTP dword ptr [esp + 0x20]
    stateKernel_00448f18_00449109:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00448f18_0044910d:
        FDIVRP st(1), st(0)
    stateKernel_00448f18_0044910f:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_00448f18_00449113:
        FXCH st(4)
    stateKernel_00448f18_00449115:
        FSUB dword ptr [esp + 0x24]
    stateKernel_00448f18_00449119:
        FXCH st(3)
    stateKernel_00448f18_0044911b:
        FSUBP st(5), st(0)
    stateKernel_00448f18_0044911d:
        FSUBRP st(1), st(0)
    stateKernel_00448f18_0044911f:
        FLD st(1)
    stateKernel_00448f18_00449121:
        FMUL st(0), st(0)
    stateKernel_00448f18_00449123:
        FLD st(4)
    stateKernel_00448f18_00449125:
        FMUL st(0), st(0)
    stateKernel_00448f18_00449127:
        FADDP st(1), st(0)
    stateKernel_00448f18_00449129:
        FLD st(1)
    stateKernel_00448f18_0044912b:
        FMUL st(0), st(0)
    stateKernel_00448f18_0044912d:
        FADDP st(1), st(0)
    stateKernel_00448f18_0044912f:
        FSQRT
    stateKernel_00448f18_00449131:
        FCOM dword ptr [esp + 0x18]
    stateKernel_00448f18_00449135:
        FNSTSW ax
    stateKernel_00448f18_00449137:
        SAHF
    stateKernel_00448f18_00449138:
        JE stateKernel_00448f18_00449191
    stateKernel_00448f18_0044913a:
        FDIV st(2), st(0)
    stateKernel_00448f18_0044913c:
        FDIV st(4), st(0)
    stateKernel_00448f18_0044913e:
        FXCH st(2)
    stateKernel_00448f18_00449140:
        FSTP dword ptr [esp + 0x18]
    stateKernel_00448f18_00449144:
        FDIVRP st(1), st(0)
    stateKernel_00448f18_00449146:
        FLD dword ptr [esp + 0x20]
    stateKernel_00448f18_0044914a:
        FXCH st(1)
    stateKernel_00448f18_0044914c:
        FMULP st(2), st(0)
    stateKernel_00448f18_0044914e:
        FMUL dword ptr [esp + 0x18]
    stateKernel_00448f18_00449152:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00448f18_00449156:
        FMULP st(3), st(0)
    stateKernel_00448f18_00449158:
        FADDP st(2), st(0)
    stateKernel_00448f18_0044915a:
        FADDP st(1), st(0)
    stateKernel_00448f18_0044915c:
        FSTP dword ptr [esp + 0x20]
    stateKernel_00448f18_00449160:
        FLD dword ptr [strategyLiteral_008f9eec]
    stateKernel_00448f18_00449166:
        FSTP dword ptr [esp]
    stateKernel_00448f18_00449169:
        CALL strategyCosFloat
    stateKernel_00448f18_0044916e:
        FLD dword ptr [esp + 0x20]
    stateKernel_00448f18_00449172:
        FCOMPP
    stateKernel_00448f18_00449174:
        FNSTSW ax
    stateKernel_00448f18_00449176:
        SAHF
    stateKernel_00448f18_00449177:
        JBE stateKernel_00448f18_00449018
    stateKernel_00448f18_0044917d:
        MOV edi, dword ptr [esp + 0xc]
    stateKernel_00448f18_00449181:
        MOV ebp, dword ptr [esp + 0x10]
    stateKernel_00448f18_00449185:
        FLD dword ptr [strategyLiteral_008f9ef0]
    stateKernel_00448f18_0044918b:
        ADD esp, 0x28
    stateKernel_00448f18_0044918e:
        POP ebx
    stateKernel_00448f18_0044918f:
        POP esi
    stateKernel_00448f18_00449190:
        RET
    stateKernel_00448f18_00449191:
        FSTP st(1)
    stateKernel_00448f18_00449193:
        FSTP st(3)
    stateKernel_00448f18_00449195:
        FSTP st(0)
    stateKernel_00448f18_00449197:
        FSTP st(1)
    stateKernel_00448f18_00449199:
        FLD dword ptr [strategyLiteral_008f9edc]
    stateKernel_00448f18_0044919f:
        FLD dword ptr [strategyLiteral_008f9edc]
    stateKernel_00448f18_004491a5:
        FXCH st(1)
    stateKernel_00448f18_004491a7:
        FXCH st(2)
    stateKernel_00448f18_004491a9:
        FXCH st(1)
    stateKernel_00448f18_004491ab:
        JMP stateKernel_00448f18_00449146
    stateKernel_00448f18_004491ad:
        FSTP st(0)
    stateKernel_00448f18_004491af:
        FLD dword ptr [strategyLiteral_008f9edc]
    stateKernel_00448f18_004491b5:
        FSTP dword ptr [esp + 0x20]
    stateKernel_00448f18_004491b9:
        FLD dword ptr [strategyLiteral_008f9edc]
    stateKernel_00448f18_004491bf:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_00448f18_004491c3:
        FLD dword ptr [strategyLiteral_008f9edc]
    stateKernel_00448f18_004491c9:
        JMP stateKernel_00448f18_00449113
    stateKernel_00448f18_004491ce:
        FSTP st(1)
    stateKernel_00448f18_004491d0:
        FSTP st(4)
    stateKernel_00448f18_004491d2:
        FSTP st(2)
    stateKernel_00448f18_004491d4:
        FSTP st(1)
    stateKernel_00448f18_004491d6:
        FSTP st(0)
    stateKernel_00448f18_004491d8:
        FSTP st(0)
    stateKernel_00448f18_004491da:
        JMP stateKernel_00448f18_00449018
    }
}
__declspec(naked) void __fastcall stateKernel_004491e0(NativeAIStateStack*, void*, float) { //004491e0
    __asm {
    stateKernel_004491e0_004491e0:
        MOV edx, dword ptr [ecx + 4]
    stateKernel_004491e0_004491e3:
        MOV eax, dword ptr [edx + 0x154]
    stateKernel_004491e0_004491e9:
        MOV eax, dword ptr [eax + 0x94]
    stateKernel_004491e0_004491ef:
        MOVZX ecx, byte ptr [ecx + 0x21]
    stateKernel_004491e0_004491f3:
        PUSH ecx
    stateKernel_004491e0_004491f4:
        PUSH dword ptr [eax + 0xc]
    stateKernel_004491e0_004491f7:
        MOV ecx, dword ptr [edx + 0x134]
    stateKernel_004491e0_004491fd:
        CALL strategyTrackingRoad
    stateKernel_004491e0_00449202:
        RET 4
    }
}
__declspec(naked) void __fastcall stateKernel_00449208(NativeAIStateStack*, void*) { //00449208
    __asm {
    stateKernel_00449208_00449208:
        PUSH ebp
    stateKernel_00449208_00449209:
        PUSH esi
    stateKernel_00449208_0044920a:
        MOV ebp, ecx
    stateKernel_00449208_0044920c:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_00449208_0044920f:
        MOV byte ptr [ebp + 0x20], 1
    stateKernel_00449208_00449213:
        MOV byte ptr [ebp + 0x21], 0
    stateKernel_00449208_00449217:
        MOV eax, dword ptr [edx + 0x154]
    stateKernel_00449208_0044921d:
        TEST eax, eax
    stateKernel_00449208_0044921f:
        JE stateKernel_00449208_0044929a
    stateKernel_00449208_00449221:
        MOV eax, dword ptr [eax + 0x94]
    stateKernel_00449208_00449227:
        TEST eax, eax
    stateKernel_00449208_00449229:
        JE stateKernel_00449208_0044929a
    stateKernel_00449208_0044922b:
        FLD dword ptr [eax + 0x90]
    stateKernel_00449208_00449231:
        FSUB dword ptr [edx + 0x90]
    stateKernel_00449208_00449237:
        FSTP dword ptr [esp]
    stateKernel_00449208_0044923a:
        CALL aiRoadRegistry
    stateKernel_00449208_0044923f:
        PUSH -1
    stateKernel_00449208_00449241:
        MOV ecx, eax
    stateKernel_00449208_00449243:
        CALL aiTrackLength
    stateKernel_00449208_00449248:
        FLD dword ptr [strategyLiteral_008f9ef8]
    stateKernel_00449208_0044924e:
        FLD st(1)
    stateKernel_00449208_00449250:
        FCHS
    stateKernel_00449208_00449252:
        FMUL st(0), st(1)
    stateKernel_00449208_00449254:
        FLD dword ptr [esp]
    stateKernel_00449208_00449257:
        FCOMPP
    stateKernel_00449208_00449259:
        FNSTSW ax
    stateKernel_00449208_0044925b:
        SAHF
    stateKernel_00449208_0044925c:
        JAE stateKernel_00449208_0044926a
    stateKernel_00449208_0044925e:
        FSTP st(0)
    stateKernel_00449208_00449260:
        FLD dword ptr [esp]
    stateKernel_00449208_00449263:
        FADD st(0), st(1)
    stateKernel_00449208_00449265:
        FSTP dword ptr [esp]
    stateKernel_00449208_00449268:
        JMP stateKernel_00449208_0044927e
    stateKernel_00449208_0044926a:
        FMUL st(0), st(1)
    stateKernel_00449208_0044926c:
        FLD dword ptr [esp]
    stateKernel_00449208_0044926f:
        FCOMPP
    stateKernel_00449208_00449271:
        FNSTSW ax
    stateKernel_00449208_00449273:
        SAHF
    stateKernel_00449208_00449274:
        JBE stateKernel_00449208_0044927e
    stateKernel_00449208_00449276:
        FLD dword ptr [esp]
    stateKernel_00449208_00449279:
        FSUB st(0), st(1)
    stateKernel_00449208_0044927b:
        FSTP dword ptr [esp]
    stateKernel_00449208_0044927e:
        FSTP st(0)
    stateKernel_00449208_00449280:
        XOR edx, edx
    stateKernel_00449208_00449282:
        FLD dword ptr [esp]
    stateKernel_00449208_00449285:
        FCOMP dword ptr [strategyLiteral_008f9efc]
    stateKernel_00449208_0044928b:
        FNSTSW ax
    stateKernel_00449208_0044928d:
        SAHF
    stateKernel_00449208_0044928e:
        MOV eax, 1
    stateKernel_00449208_00449293:
        JB stateKernel_00449208_00449297
    stateKernel_00449208_00449295:
        MOV eax, edx
    stateKernel_00449208_00449297:
        MOV byte ptr [ebp + 0x21], al
    stateKernel_00449208_0044929a:
        POP ecx
    stateKernel_00449208_0044929b:
        POP ebp
    stateKernel_00449208_0044929c:
        RET
    }
}
__declspec(naked) float __fastcall stateKernel_004492a8(NativeAIStateStack*, void*) { //004492a8
    __asm {
    stateKernel_004492a8_004492a8:
        PUSH edi
    stateKernel_004492a8_004492a9:
        PUSH esi
    stateKernel_004492a8_004492aa:
        SUB esp, 0x54
    stateKernel_004492a8_004492ad:
        MOV esi, ecx
    stateKernel_004492a8_004492af:
        MOV eax, dword ptr [esi + 4]
    stateKernel_004492a8_004492b2:
        MOV ecx, dword ptr [eax + 0x154]
    stateKernel_004492a8_004492b8:
        TEST ecx, ecx
    stateKernel_004492a8_004492ba:
        JE stateKernel_004492a8_00449834
    stateKernel_004492a8_004492c0:
        CALL aiPlayerVehicle
    stateKernel_004492a8_004492c5:
        MOV edx, eax
    stateKernel_004492a8_004492c7:
        MOVZX edi, byte ptr [esi + 0x20]
    stateKernel_004492a8_004492cb:
        TEST edi, edi
    stateKernel_004492a8_004492cd:
        JE stateKernel_004492a8_00449374
    stateKernel_004492a8_004492d3:
        MOV edi, dword ptr [esi + 4]
    stateKernel_004492a8_004492d6:
        MOV edi, dword ptr [edi + 0xd0]
    stateKernel_004492a8_004492dc:
        FLD dword ptr [edx + 0x180]
    stateKernel_004492a8_004492e2:
        FSUB dword ptr [edi + 0x180]
    stateKernel_004492a8_004492e8:
        FLD dword ptr [edx + 0x184]
    stateKernel_004492a8_004492ee:
        FXCH st(1)
    stateKernel_004492a8_004492f0:
        FMUL st(0), st(0)
    stateKernel_004492a8_004492f2:
        FXCH st(1)
    stateKernel_004492a8_004492f4:
        FSUB dword ptr [edi + 0x184]
    stateKernel_004492a8_004492fa:
        FMUL st(0), st(0)
    stateKernel_004492a8_004492fc:
        FADDP st(1), st(0)
    stateKernel_004492a8_004492fe:
        FLD dword ptr [edx + 0x188]
    stateKernel_004492a8_00449304:
        FSUB dword ptr [edi + 0x188]
    stateKernel_004492a8_0044930a:
        FMUL st(0), st(0)
    stateKernel_004492a8_0044930c:
        FADDP st(1), st(0)
    stateKernel_004492a8_0044930e:
        FLD dword ptr [esi + 0x24]
    stateKernel_004492a8_00449311:
        FMUL st(0), st(0)
    stateKernel_004492a8_00449313:
        FCOMPP
    stateKernel_004492a8_00449315:
        FNSTSW ax
    stateKernel_004492a8_00449317:
        SAHF
    stateKernel_004492a8_00449318:
        JBE stateKernel_004492a8_00449365
    stateKernel_004492a8_0044931a:
        FLD dword ptr [edx + 0x168]
    stateKernel_004492a8_00449320:
        FMUL dword ptr [edi + 0x168]
    stateKernel_004492a8_00449326:
        FLD dword ptr [edx + 0x16c]
    stateKernel_004492a8_0044932c:
        FMUL dword ptr [edi + 0x16c]
    stateKernel_004492a8_00449332:
        FADDP st(1), st(0)
    stateKernel_004492a8_00449334:
        FLD dword ptr [edx + 0x170]
    stateKernel_004492a8_0044933a:
        FMUL dword ptr [edi + 0x170]
    stateKernel_004492a8_00449340:
        FADDP st(1), st(0)
    stateKernel_004492a8_00449342:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_00449348:
        FXCH st(1)
    stateKernel_004492a8_0044934a:
        FCOMP st(1)
    stateKernel_004492a8_0044934c:
        FNSTSW ax
    stateKernel_004492a8_0044934e:
        SAHF
    stateKernel_004492a8_0044934f:
        FSTP dword ptr [esp + 0x48]
    stateKernel_004492a8_00449353:
        JAE stateKernel_004492a8_00449775
    stateKernel_004492a8_00449359:
        FLD dword ptr [strategyLiteral_008f9f10]
    stateKernel_004492a8_0044935f:
        ADD esp, 0x54
    stateKernel_004492a8_00449362:
        POP esi
    stateKernel_004492a8_00449363:
        POP edi
    stateKernel_004492a8_00449364:
        RET
    stateKernel_004492a8_00449365:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_0044936b:
        FSTP dword ptr [esp + 0x48]
    stateKernel_004492a8_0044936f:
        JMP stateKernel_004492a8_00449775
    stateKernel_004492a8_00449374:
        MOV edi, dword ptr [esi + 4]
    stateKernel_004492a8_00449377:
        MOV edx, dword ptr [edi + 0x154]
    stateKernel_004492a8_0044937d:
        MOV ecx, dword ptr [edx + 0x94]
    stateKernel_004492a8_00449383:
        MOV esi, dword ptr [ecx + 8]
    stateKernel_004492a8_00449386:
        MOV edx, dword ptr [edi + 0xd0]
    stateKernel_004492a8_0044938c:
        FLD dword ptr [esi + 0x180]
    stateKernel_004492a8_00449392:
        FSUB dword ptr [edx + 0x180]
    stateKernel_004492a8_00449398:
        FLD dword ptr [esi + 0x184]
    stateKernel_004492a8_0044939e:
        FXCH st(1)
    stateKernel_004492a8_004493a0:
        FMUL st(0), st(0)
    stateKernel_004492a8_004493a2:
        FXCH st(1)
    stateKernel_004492a8_004493a4:
        FSUB dword ptr [edx + 0x184]
    stateKernel_004492a8_004493aa:
        FMUL st(0), st(0)
    stateKernel_004492a8_004493ac:
        FADDP st(1), st(0)
    stateKernel_004492a8_004493ae:
        FLD dword ptr [esi + 0x188]
    stateKernel_004492a8_004493b4:
        FSUB dword ptr [edx + 0x188]
    stateKernel_004492a8_004493ba:
        FMUL st(0), st(0)
    stateKernel_004492a8_004493bc:
        FADDP st(1), st(0)
    stateKernel_004492a8_004493be:
        FCOMP dword ptr [strategyLiteral_008f9f00]
    stateKernel_004492a8_004493c4:
        FNSTSW ax
    stateKernel_004492a8_004493c6:
        SAHF
    stateKernel_004492a8_004493c7:
        JAE stateKernel_004492a8_0044976b
    stateKernel_004492a8_004493cd:
        FLD dword ptr [esi + 0x168]
    stateKernel_004492a8_004493d3:
        FST dword ptr [esp + 0x34]
    stateKernel_004492a8_004493d7:
        FLD dword ptr [esi + 0x16c]
    stateKernel_004492a8_004493dd:
        FXCH st(1)
    stateKernel_004492a8_004493df:
        FMUL st(0), st(0)
    stateKernel_004492a8_004493e1:
        FLD dword ptr [esi + 0x170]
    stateKernel_004492a8_004493e7:
        FLD st(2)
    stateKernel_004492a8_004493e9:
        FMUL st(0), st(0)
    stateKernel_004492a8_004493eb:
        FADDP st(2), st(0)
    stateKernel_004492a8_004493ed:
        FLD st(0)
    stateKernel_004492a8_004493ef:
        FMUL st(0), st(0)
    stateKernel_004492a8_004493f1:
        FADDP st(2), st(0)
    stateKernel_004492a8_004493f3:
        FXCH st(1)
    stateKernel_004492a8_004493f5:
        FSQRT
    stateKernel_004492a8_004493f7:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_004493fd:
        FCOM st(1)
    stateKernel_004492a8_004493ff:
        FNSTSW ax
    stateKernel_004492a8_00449401:
        SAHF
    stateKernel_004492a8_00449402:
        FSTP dword ptr [esp + 0x48]
    stateKernel_004492a8_00449406:
        JE stateKernel_004492a8_00449813
    stateKernel_004492a8_0044940c:
        FLD dword ptr [esp + 0x34]
    stateKernel_004492a8_00449410:
        FDIV st(0), st(1)
    stateKernel_004492a8_00449412:
        FXCH st(1)
    stateKernel_004492a8_00449414:
        FDIV st(3), st(0)
    stateKernel_004492a8_00449416:
        FXCH st(1)
    stateKernel_004492a8_00449418:
        FSTP dword ptr [esp + 0x34]
    stateKernel_004492a8_0044941c:
        FDIVP st(1), st(0)
    stateKernel_004492a8_0044941e:
        FLD dword ptr [edx + 0x168]
    stateKernel_004492a8_00449424:
        FST dword ptr [esp + 0x40]
    stateKernel_004492a8_00449428:
        FMUL st(0), st(0)
    stateKernel_004492a8_0044942a:
        FLD dword ptr [edx + 0x16c]
    stateKernel_004492a8_00449430:
        FST dword ptr [esp + 0x44]
    stateKernel_004492a8_00449434:
        FMUL st(0), st(0)
    stateKernel_004492a8_00449436:
        FADDP st(1), st(0)
    stateKernel_004492a8_00449438:
        FLD dword ptr [edx + 0x170]
    stateKernel_004492a8_0044943e:
        FST dword ptr [esp + 0x3c]
    stateKernel_004492a8_00449442:
        FMUL st(0), st(0)
    stateKernel_004492a8_00449444:
        FADDP st(1), st(0)
    stateKernel_004492a8_00449446:
        FSQRT
    stateKernel_004492a8_00449448:
        FST dword ptr [esp + 0x38]
    stateKernel_004492a8_0044944c:
        FCOMP dword ptr [esp + 0x48]
    stateKernel_004492a8_00449450:
        FNSTSW ax
    stateKernel_004492a8_00449452:
        SAHF
    stateKernel_004492a8_00449453:
        JE stateKernel_004492a8_004497fa
    stateKernel_004492a8_00449459:
        FLD dword ptr [esp + 0x40]
    stateKernel_004492a8_0044945d:
        FLD dword ptr [esp + 0x38]
    stateKernel_004492a8_00449461:
        FDIV st(1), st(0)
    stateKernel_004492a8_00449463:
        FLD dword ptr [esp + 0x44]
    stateKernel_004492a8_00449467:
        FDIV st(0), st(1)
    stateKernel_004492a8_00449469:
        FLD dword ptr [esp + 0x3c]
    stateKernel_004492a8_0044946d:
        FDIVRP st(2), st(0)
    stateKernel_004492a8_0044946f:
        FLD dword ptr [esp + 0x34]
    stateKernel_004492a8_00449473:
        FMULP st(3), st(0)
    stateKernel_004492a8_00449475:
        FMULP st(4), st(0)
    stateKernel_004492a8_00449477:
        FXCH st(3)
    stateKernel_004492a8_00449479:
        FADDP st(1), st(0)
    stateKernel_004492a8_0044947b:
        FXCH st(2)
    stateKernel_004492a8_0044947d:
        FMULP st(1), st(0)
    stateKernel_004492a8_0044947f:
        FADDP st(1), st(0)
    stateKernel_004492a8_00449481:
        FSTP dword ptr [esp + 0x34]
    stateKernel_004492a8_00449485:
        FLD dword ptr [strategyLiteral_008f9f08]
    stateKernel_004492a8_0044948b:
        FSTP dword ptr [esp]
    stateKernel_004492a8_0044948e:
        CALL strategyCosFloat
    stateKernel_004492a8_00449493:
        FCHS
    stateKernel_004492a8_00449495:
        FLD dword ptr [esp + 0x34]
    stateKernel_004492a8_00449499:
        FCOMPP
    stateKernel_004492a8_0044949b:
        FNSTSW ax
    stateKernel_004492a8_0044949d:
        SAHF
    stateKernel_004492a8_0044949e:
        JAE stateKernel_004492a8_00449775
    stateKernel_004492a8_004494a4:
        FLD dword ptr [esp + 0x38]
    stateKernel_004492a8_004494a8:
        FCOMP dword ptr [esp + 0x48]
    stateKernel_004492a8_004494ac:
        FNSTSW ax
    stateKernel_004492a8_004494ae:
        SAHF
    stateKernel_004492a8_004494af:
        JE stateKernel_004492a8_004497bd
    stateKernel_004492a8_004494b5:
        FLD dword ptr [esp + 0x38]
    stateKernel_004492a8_004494b9:
        FLD dword ptr [esp + 0x40]
    stateKernel_004492a8_004494bd:
        FDIV st(0), st(1)
    stateKernel_004492a8_004494bf:
        FST dword ptr [esp + 0x40]
    stateKernel_004492a8_004494c3:
        FLD dword ptr [esp + 0x44]
    stateKernel_004492a8_004494c7:
        FDIV st(0), st(2)
    stateKernel_004492a8_004494c9:
        FST dword ptr [esp + 0x44]
    stateKernel_004492a8_004494cd:
        FLD dword ptr [esp + 0x3c]
    stateKernel_004492a8_004494d1:
        FDIVRP st(3), st(0)
    stateKernel_004492a8_004494d3:
        FXCH st(2)
    stateKernel_004492a8_004494d5:
        FST dword ptr [esp + 0x3c]
    stateKernel_004492a8_004494d9:
        FXCH st(1)
    stateKernel_004492a8_004494db:
        FSTP dword ptr [esp + 0x34]
    stateKernel_004492a8_004494df:
        FXCH st(1)
    stateKernel_004492a8_004494e1:
        FSTP dword ptr [esp + 0x38]
    stateKernel_004492a8_004494e5:
        FLD dword ptr [esp + 0x44]
    stateKernel_004492a8_004494e9:
        FLD dword ptr [esp + 0x48]
    stateKernel_004492a8_004494ed:
        FMUL st(1), st(0)
    stateKernel_004492a8_004494ef:
        FLD dword ptr [esp + 0x3c]
    stateKernel_004492a8_004494f3:
        FLD st(0)
    stateKernel_004492a8_004494f5:
        FSUBR st(0), st(3)
    stateKernel_004492a8_004494f7:
        FXCH st(1)
    stateKernel_004492a8_004494f9:
        FMUL st(0), st(2)
    stateKernel_004492a8_004494fb:
        FLD dword ptr [esp + 0x40]
    stateKernel_004492a8_004494ff:
        FLD st(0)
    stateKernel_004492a8_00449501:
        FMULP st(4), st(0)
    stateKernel_004492a8_00449503:
        FXCH st(3)
    stateKernel_004492a8_00449505:
        FSUBP st(1), st(0)
    stateKernel_004492a8_00449507:
        FXCH st(2)
    stateKernel_004492a8_00449509:
        FSUBRP st(3), st(0)
    stateKernel_004492a8_0044950b:
        FLD st(0)
    stateKernel_004492a8_0044950d:
        FMUL st(0), st(0)
    stateKernel_004492a8_0044950f:
        FLD st(2)
    stateKernel_004492a8_00449511:
        FMUL st(0), st(0)
    stateKernel_004492a8_00449513:
        FADDP st(1), st(0)
    stateKernel_004492a8_00449515:
        FLD st(3)
    stateKernel_004492a8_00449517:
        FMUL st(0), st(0)
    stateKernel_004492a8_00449519:
        FADDP st(1), st(0)
    stateKernel_004492a8_0044951b:
        FCOM dword ptr [strategyLiteral_008f9f0c]
    stateKernel_004492a8_00449521:
        FNSTSW ax
    stateKernel_004492a8_00449523:
        SAHF
    stateKernel_004492a8_00449524:
        JA stateKernel_004492a8_00449535
    stateKernel_004492a8_00449526:
        FSTP st(3)
    stateKernel_004492a8_00449528:
        FSTP st(2)
    stateKernel_004492a8_0044952a:
        FSTP st(2)
    stateKernel_004492a8_0044952c:
        FSTP st(1)
    stateKernel_004492a8_0044952e:
        FSTP st(0)
    stateKernel_004492a8_00449530:
        JMP stateKernel_004492a8_00449775
    stateKernel_004492a8_00449535:
        FXCH st(4)
    stateKernel_004492a8_00449537:
        FSTP dword ptr [esp + 0x24]
    stateKernel_004492a8_0044953b:
        FXCH st(3)
    stateKernel_004492a8_0044953d:
        FSQRT
    stateKernel_004492a8_0044953f:
        FLD dword ptr [esp + 0x38]
    stateKernel_004492a8_00449543:
        FSTP dword ptr [esp + 0x20]
    stateKernel_004492a8_00449547:
        FLD dword ptr [esp + 0x34]
    stateKernel_004492a8_0044954b:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_004492a8_0044954f:
        FCOM dword ptr [esp + 0x48]
    stateKernel_004492a8_00449553:
        FNSTSW ax
    stateKernel_004492a8_00449555:
        SAHF
    stateKernel_004492a8_00449556:
        JE stateKernel_004492a8_0044979c
    stateKernel_004492a8_0044955c:
        FDIV st(3), st(0)
    stateKernel_004492a8_0044955e:
        FDIV st(1), st(0)
    stateKernel_004492a8_00449560:
        FDIVP st(2), st(0)
    stateKernel_004492a8_00449562:
        FXCH st(2)
    stateKernel_004492a8_00449564:
        FST dword ptr [esp + 0x28]
    stateKernel_004492a8_00449568:
        FLD st(2)
    stateKernel_004492a8_0044956a:
        FLD st(2)
    stateKernel_004492a8_0044956c:
        FXCH st(4)
    stateKernel_004492a8_0044956e:
        FST dword ptr [esp + 0x2c]
    stateKernel_004492a8_00449572:
        FXCH st(3)
    stateKernel_004492a8_00449574:
        FST dword ptr [esp + 0x30]
    stateKernel_004492a8_00449578:
        FLD dword ptr [esp + 0x3c]
    stateKernel_004492a8_0044957c:
        FMUL st(2), st(0)
    stateKernel_004492a8_0044957e:
        FMUL st(0), st(3)
    stateKernel_004492a8_00449580:
        FLD dword ptr [esp + 0x44]
    stateKernel_004492a8_00449584:
        FMUL st(6), st(0)
    stateKernel_004492a8_00449586:
        FXCH st(6)
    stateKernel_004492a8_00449588:
        FSUBP st(3), st(0)
    stateKernel_004492a8_0044958a:
        FLD st(1)
    stateKernel_004492a8_0044958c:
        FXCH st(4)
    stateKernel_004492a8_0044958e:
        FMUL st(6), st(0)
    stateKernel_004492a8_00449590:
        FLD dword ptr [esp + 0x40]
    stateKernel_004492a8_00449594:
        FMUL st(5), st(0)
    stateKernel_004492a8_00449596:
        FXCH st(2)
    stateKernel_004492a8_00449598:
        FSUBP st(5), st(0)
    stateKernel_004492a8_0044959a:
        FXCH st(1)
    stateKernel_004492a8_0044959c:
        FMUL st(0), st(5)
    stateKernel_004492a8_0044959e:
        FSUBP st(6), st(0)
    stateKernel_004492a8_004495a0:
        FLD st(2)
    stateKernel_004492a8_004495a2:
        FXCH st(6)
    stateKernel_004492a8_004495a4:
        FST dword ptr [esp + 0x44]
    stateKernel_004492a8_004495a8:
        FXCH st(6)
    stateKernel_004492a8_004495aa:
        FMUL st(0), st(0)
    stateKernel_004492a8_004495ac:
        FLD st(4)
    stateKernel_004492a8_004495ae:
        FMUL st(0), st(0)
    stateKernel_004492a8_004495b0:
        FADDP st(1), st(0)
    stateKernel_004492a8_004495b2:
        FXCH st(6)
    stateKernel_004492a8_004495b4:
        FMUL st(0), st(0)
    stateKernel_004492a8_004495b6:
        FADDP st(6), st(0)
    stateKernel_004492a8_004495b8:
        FXCH st(5)
    stateKernel_004492a8_004495ba:
        FSQRT
    stateKernel_004492a8_004495bc:
        FCOM dword ptr [esp + 0x48]
    stateKernel_004492a8_004495c0:
        FNSTSW ax
    stateKernel_004492a8_004495c2:
        SAHF
    stateKernel_004492a8_004495c3:
        JE stateKernel_004492a8_0044977f
    stateKernel_004492a8_004495c9:
        FDIV st(2), st(0)
    stateKernel_004492a8_004495cb:
        FDIV st(3), st(0)
    stateKernel_004492a8_004495cd:
        FLD dword ptr [esp + 0x44]
    stateKernel_004492a8_004495d1:
        FDIVRP st(1), st(0)
    stateKernel_004492a8_004495d3:
        FXCH st(2)
    stateKernel_004492a8_004495d5:
        FSTP dword ptr [esp + 0x10]
    stateKernel_004492a8_004495d9:
        FXCH st(2)
    stateKernel_004492a8_004495db:
        FSTP dword ptr [esp + 0x14]
    stateKernel_004492a8_004495df:
        FSTP dword ptr [esp + 0x18]
    stateKernel_004492a8_004495e3:
        FXCH st(1)
    stateKernel_004492a8_004495e5:
        FST dword ptr [esp + 0x4c]
    stateKernel_004492a8_004495e9:
        MOV eax, dword ptr [edi + 0xd0]
    stateKernel_004492a8_004495ef:
        FXCH st(2)
    stateKernel_004492a8_004495f1:
        FST dword ptr [esp + 0x50]
    stateKernel_004492a8_004495f5:
        FLD st(0)
    stateKernel_004492a8_004495f7:
        FCHS
    stateKernel_004492a8_004495f9:
        FLD dword ptr [esp + 0x14]
    stateKernel_004492a8_004495fd:
        FMUL st(2), st(0)
    stateKernel_004492a8_004495ff:
        FLD dword ptr [esp + 0x18]
    stateKernel_004492a8_00449603:
        FMUL st(5), st(0)
    stateKernel_004492a8_00449605:
        FXCH st(2)
    stateKernel_004492a8_00449607:
        FST dword ptr [esp + 0x48]
    stateKernel_004492a8_0044960b:
        FLD dword ptr [esp + 0x10]
    stateKernel_004492a8_0044960f:
        FLD dword ptr [esp + 0x20]
    stateKernel_004492a8_00449613:
        FMUL st(1), st(0)
    stateKernel_004492a8_00449615:
        FMUL st(4), st(0)
    stateKernel_004492a8_00449617:
        FXCH st(1)
    stateKernel_004492a8_00449619:
        FSTP dword ptr [esp + 0x44]
    stateKernel_004492a8_0044961d:
        FXCH st(1)
    stateKernel_004492a8_0044961f:
        FMULP st(3), st(0)
    stateKernel_004492a8_00449621:
        FLD dword ptr [esp + 0x1c]
    stateKernel_004492a8_00449625:
        FMUL st(6), st(0)
    stateKernel_004492a8_00449627:
        FXCH st(3)
    stateKernel_004492a8_00449629:
        FADDP st(6), st(0)
    stateKernel_004492a8_0044962b:
        FLD dword ptr [esp + 0x24]
    stateKernel_004492a8_0044962f:
        FMUL st(4), st(0)
    stateKernel_004492a8_00449631:
        FXCH st(4)
    stateKernel_004492a8_00449633:
        FADDP st(6), st(0)
    stateKernel_004492a8_00449635:
        FLD st(4)
    stateKernel_004492a8_00449637:
        FMUL st(0), st(2)
    stateKernel_004492a8_00449639:
        FMULP st(3), st(0)
    stateKernel_004492a8_0044963b:
        FXCH st(2)
    stateKernel_004492a8_0044963d:
        FSUBP st(5), st(0)
    stateKernel_004492a8_0044963f:
        FLD st(3)
    stateKernel_004492a8_00449641:
        FLD st(2)
    stateKernel_004492a8_00449643:
        FXCH st(1)
    stateKernel_004492a8_00449645:
        FMUL dword ptr [esp + 0x44]
    stateKernel_004492a8_00449649:
        FADDP st(6), st(0)
    stateKernel_004492a8_0044964b:
        FLD dword ptr [esp + 0x4c]
    stateKernel_004492a8_0044964f:
        FLD st(0)
    stateKernel_004492a8_00449651:
        FXCH st(3)
    stateKernel_004492a8_00449653:
        FMUL st(0), st(5)
    stateKernel_004492a8_00449655:
        FXCH st(3)
    stateKernel_004492a8_00449657:
        FMUL dword ptr [esp + 0x10]
    stateKernel_004492a8_0044965b:
        FMUL st(0), st(5)
    stateKernel_004492a8_0044965d:
        FSUBP st(7), st(0)
    stateKernel_004492a8_0044965f:
        FLD dword ptr [esp + 0x18]
    stateKernel_004492a8_00449663:
        FMUL st(2), st(0)
    stateKernel_004492a8_00449665:
        FXCH st(2)
    stateKernel_004492a8_00449667:
        FSUBP st(3), st(0)
    stateKernel_004492a8_00449669:
        FXCH st(2)
    stateKernel_004492a8_0044966b:
        FDIV st(0), st(6)
    stateKernel_004492a8_0044966d:
        FLD st(2)
    stateKernel_004492a8_0044966f:
        FCHS
    stateKernel_004492a8_00449671:
        FXCH st(1)
    stateKernel_004492a8_00449673:
        FSTP dword ptr [esp + 0x40]
    stateKernel_004492a8_00449677:
        FMUL st(0), st(4)
    stateKernel_004492a8_00449679:
        FLD st(5)
    stateKernel_004492a8_0044967b:
        FMUL st(0), st(4)
    stateKernel_004492a8_0044967d:
        FADDP st(1), st(0)
    stateKernel_004492a8_0044967f:
        FDIV st(0), st(6)
    stateKernel_004492a8_00449681:
        FSTP dword ptr [esp + 0x3c]
    stateKernel_004492a8_00449685:
        FXCH st(4)
    stateKernel_004492a8_00449687:
        FCHS
    stateKernel_004492a8_00449689:
        FLD dword ptr [esp + 0x1c]
    stateKernel_004492a8_0044968d:
        FMUL st(5), st(0)
    stateKernel_004492a8_0044968f:
        FMUL st(1), st(0)
    stateKernel_004492a8_00449691:
        FLD dword ptr [esp + 0x10]
    stateKernel_004492a8_00449695:
        FCHS
    stateKernel_004492a8_00449697:
        FMUL st(0), st(5)
    stateKernel_004492a8_00449699:
        FADDP st(6), st(0)
    stateKernel_004492a8_0044969b:
        FXCH st(5)
    stateKernel_004492a8_0044969d:
        FDIV st(0), st(6)
    stateKernel_004492a8_0044969f:
        FLD dword ptr [esp + 0x50]
    stateKernel_004492a8_004496a3:
        FMULP st(5), st(0)
    stateKernel_004492a8_004496a5:
        FXCH st(1)
    stateKernel_004492a8_004496a7:
        FADDP st(4), st(0)
    stateKernel_004492a8_004496a9:
        FXCH st(3)
    stateKernel_004492a8_004496ab:
        FDIV st(0), st(5)
    stateKernel_004492a8_004496ad:
        FLD dword ptr [esp + 0x14]
    stateKernel_004492a8_004496b1:
        FMUL st(0), st(5)
    stateKernel_004492a8_004496b3:
        FXCH st(2)
    stateKernel_004492a8_004496b5:
        FMULP st(5), st(0)
    stateKernel_004492a8_004496b7:
        FLD dword ptr [esp + 0x44]
    stateKernel_004492a8_004496bb:
        FSUBRP st(2), st(0)
    stateKernel_004492a8_004496bd:
        FXCH st(1)
    stateKernel_004492a8_004496bf:
        FDIV st(0), st(5)
    stateKernel_004492a8_004496c1:
        FLD dword ptr [esp + 0x48]
    stateKernel_004492a8_004496c5:
        FMULP st(3), st(0)
    stateKernel_004492a8_004496c7:
        FXCH st(4)
    stateKernel_004492a8_004496c9:
        FADDP st(2), st(0)
    stateKernel_004492a8_004496cb:
        FXCH st(4)
    stateKernel_004492a8_004496cd:
        FDIVP st(1), st(0)
    stateKernel_004492a8_004496cf:
        FLD dword ptr [eax + 0x188]
    stateKernel_004492a8_004496d5:
        FLD st(0)
    stateKernel_004492a8_004496d7:
        FMUL st(0), st(4)
    stateKernel_004492a8_004496d9:
        FXCH st(1)
    stateKernel_004492a8_004496db:
        FMUL st(0), st(2)
    stateKernel_004492a8_004496dd:
        FLD dword ptr [eax + 0x184]
    stateKernel_004492a8_004496e3:
        FLD st(0)
    stateKernel_004492a8_004496e5:
        FMUL st(0), st(5)
    stateKernel_004492a8_004496e7:
        FADDP st(3), st(0)
    stateKernel_004492a8_004496e9:
        FXCH st(2)
    stateKernel_004492a8_004496eb:
        FCHS
    stateKernel_004492a8_004496ed:
        FXCH st(2)
    stateKernel_004492a8_004496ef:
        FMUL st(0), st(6)
    stateKernel_004492a8_004496f1:
        FLD dword ptr [esp + 0x40]
    stateKernel_004492a8_004496f5:
        FCHS
    stateKernel_004492a8_004496f7:
        FXCH st(1)
    stateKernel_004492a8_004496f9:
        FADDP st(2), st(0)
    stateKernel_004492a8_004496fb:
        FMUL dword ptr [eax + 0x180]
    stateKernel_004492a8_00449701:
        FADDP st(2), st(0)
    stateKernel_004492a8_00449703:
        FCHS
    stateKernel_004492a8_00449705:
        FLD dword ptr [esp + 0x3c]
    stateKernel_004492a8_00449709:
        FLD st(0)
    stateKernel_004492a8_0044970b:
        FCHS
    stateKernel_004492a8_0044970d:
        FMUL dword ptr [eax + 0x180]
    stateKernel_004492a8_00449713:
        FADDP st(2), st(0)
    stateKernel_004492a8_00449715:
        FLD dword ptr [esi + 0x188]
    stateKernel_004492a8_0044971b:
        FMULP st(6), st(0)
    stateKernel_004492a8_0044971d:
        FXCH st(5)
    stateKernel_004492a8_0044971f:
        FADDP st(2), st(0)
    stateKernel_004492a8_00449721:
        FLD dword ptr [esi + 0x184]
    stateKernel_004492a8_00449727:
        FMULP st(4), st(0)
    stateKernel_004492a8_00449729:
        FXCH st(3)
    stateKernel_004492a8_0044972b:
        FADDP st(1), st(0)
    stateKernel_004492a8_0044972d:
        FLD dword ptr [esi + 0x180]
    stateKernel_004492a8_00449733:
        FMUL dword ptr [esp + 0x40]
    stateKernel_004492a8_00449737:
        FADDP st(1), st(0)
    stateKernel_004492a8_00449739:
        FSTP dword ptr [esp + 4]
    stateKernel_004492a8_0044973d:
        FLD dword ptr [esi + 0x188]
    stateKernel_004492a8_00449743:
        FMULP st(1), st(0)
    stateKernel_004492a8_00449745:
        FADDP st(1), st(0)
    stateKernel_004492a8_00449747:
        FLD dword ptr [esi + 0x184]
    stateKernel_004492a8_0044974d:
        FMULP st(3), st(0)
    stateKernel_004492a8_0044974f:
        FADDP st(2), st(0)
    stateKernel_004492a8_00449751:
        FLD dword ptr [esi + 0x180]
    stateKernel_004492a8_00449757:
        FMULP st(1), st(0)
    stateKernel_004492a8_00449759:
        FADDP st(1), st(0)
    stateKernel_004492a8_0044975b:
        FSTP dword ptr [esp + 8]
    stateKernel_004492a8_0044975f:
        FLD dword ptr [strategyLiteral_008f9f10]
    stateKernel_004492a8_00449765:
        ADD esp, 0x54
    stateKernel_004492a8_00449768:
        POP esi
    stateKernel_004492a8_00449769:
        POP edi
    stateKernel_004492a8_0044976a:
        RET
    stateKernel_004492a8_0044976b:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_00449771:
        FSTP dword ptr [esp + 0x48]
    stateKernel_004492a8_00449775:
        FLD dword ptr [esp + 0x48]
    stateKernel_004492a8_00449779:
        ADD esp, 0x54
    stateKernel_004492a8_0044977c:
        POP esi
    stateKernel_004492a8_0044977d:
        POP edi
    stateKernel_004492a8_0044977e:
        RET
    stateKernel_004492a8_0044977f:
        FSTP st(0)
    stateKernel_004492a8_00449781:
        FSTP st(2)
    stateKernel_004492a8_00449783:
        FSTP st(0)
    stateKernel_004492a8_00449785:
        XOR eax, eax
    stateKernel_004492a8_00449787:
        XOR edx, edx
    stateKernel_004492a8_00449789:
        XOR ecx, ecx
    stateKernel_004492a8_0044978b:
        MOV dword ptr [esp + 0x10], eax
    stateKernel_004492a8_0044978f:
        MOV dword ptr [esp + 0x14], edx
    stateKernel_004492a8_00449793:
        MOV dword ptr [esp + 0x18], ecx
    stateKernel_004492a8_00449797:
        JMP stateKernel_004492a8_004495e3
    stateKernel_004492a8_0044979c:
        FSTP st(2)
    stateKernel_004492a8_0044979e:
        FSTP st(1)
    stateKernel_004492a8_004497a0:
        FSTP st(0)
    stateKernel_004492a8_004497a2:
        FSTP st(0)
    stateKernel_004492a8_004497a4:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_004497aa:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_004497b0:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_004497b6:
        FXCH st(1)
    stateKernel_004492a8_004497b8:
        JMP stateKernel_004492a8_00449562
    stateKernel_004492a8_004497bd:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_004497c3:
        FSTP dword ptr [esp + 0x40]
    stateKernel_004492a8_004497c7:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_004497cd:
        FSTP dword ptr [esp + 0x34]
    stateKernel_004492a8_004497d1:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_004497d7:
        FSTP dword ptr [esp + 0x44]
    stateKernel_004492a8_004497db:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_004497e1:
        FSTP dword ptr [esp + 0x38]
    stateKernel_004492a8_004497e5:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_004497eb:
        FSTP dword ptr [esp + 0x3c]
    stateKernel_004492a8_004497ef:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_004497f5:
        JMP stateKernel_004492a8_004494e5
    stateKernel_004492a8_004497fa:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_00449800:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_00449806:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_0044980c:
        FXCH st(1)
    stateKernel_004492a8_0044980e:
        JMP stateKernel_004492a8_0044946f
    stateKernel_004492a8_00449813:
        FSTP st(1)
    stateKernel_004492a8_00449815:
        FSTP st(1)
    stateKernel_004492a8_00449817:
        FSTP st(0)
    stateKernel_004492a8_00449819:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_0044981f:
        FSTP dword ptr [esp + 0x34]
    stateKernel_004492a8_00449823:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_00449829:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_0044982f:
        JMP stateKernel_004492a8_0044941e
    stateKernel_004492a8_00449834:
        FLD dword ptr [strategyLiteral_008f9f04]
    stateKernel_004492a8_0044983a:
        ADD esp, 0x54
    stateKernel_004492a8_0044983d:
        POP esi
    stateKernel_004492a8_0044983e:
        POP edi
    stateKernel_004492a8_0044983f:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00449840(NativeAIStateStack*, void*, float) { //00449840
    __asm {
    stateKernel_00449840_00449840:
        PUSH ebx
    stateKernel_00449840_00449841:
        MOV ebx, ecx
    stateKernel_00449840_00449843:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_00449840_00449846:
        MOV ecx, dword ptr [eax + 0x154]
    stateKernel_00449840_0044984c:
        TEST ecx, ecx
    stateKernel_00449840_0044984e:
        JE stateKernel_00449840_0044986d
    stateKernel_00449840_00449850:
        CALL aiPlayerVehicle
    stateKernel_00449840_00449855:
        MOVZX eax, byte ptr [eax + 0x800]
    stateKernel_00449840_0044985c:
        TEST eax, eax
    stateKernel_00449840_0044985e:
        JE stateKernel_00449840_0044986d
    stateKernel_00449840_00449860:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_00449840_00449863:
        MOV dword ptr [eax + 0x154], 0
    stateKernel_00449840_0044986d:
        MOV ecx, ebx
    stateKernel_00449840_0044986f:
        CALL strategySelectChild
    stateKernel_00449840_00449874:
        MOV ecx, dword ptr [ebx + 0x1c]
    stateKernel_00449840_00449877:
        TEST ecx, ecx
    stateKernel_00449840_00449879:
        JE stateKernel_00449840_00449884
    stateKernel_00449840_0044987b:
        MOV eax, dword ptr [ecx]
    stateKernel_00449840_0044987d:
        PUSH dword ptr [esp + 8]
    stateKernel_00449840_00449881:
        CALL dword ptr [eax + 0xc]
    stateKernel_00449840_00449884:
        POP ebx
    stateKernel_00449840_00449885:
        RET 4
    }
}
__declspec(naked) float __fastcall stateKernel_00449888(NativeAIStateStack*, void*) { //00449888
    __asm {
    stateKernel_00449888_00449888:
        PUSH edi
    stateKernel_00449888_00449889:
        PUSH esi
    stateKernel_00449888_0044988a:
        PUSH ebp
    stateKernel_00449888_0044988b:
        SUB esp, 0x10
    stateKernel_00449888_0044988e:
        MOV ebp, ecx
    stateKernel_00449888_00449890:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00449888_00449893:
        MOV edi, dword ptr [eax + 0x154]
    stateKernel_00449888_00449899:
        TEST edi, edi
    stateKernel_00449888_0044989b:
        JE stateKernel_00449888_004499a1
    stateKernel_00449888_004498a1:
        MOV ecx, edi
    stateKernel_00449888_004498a3:
        CALL aiPlayerVehicle
    stateKernel_00449888_004498a8:
        MOV esi, eax
    stateKernel_00449888_004498aa:
        TEST esi, esi
    stateKernel_00449888_004498ac:
        JE stateKernel_00449888_004499ae
    stateKernel_00449888_004498b2:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_00449888_004498b5:
        MOV edx, dword ptr [edx + 8]
    stateKernel_00449888_004498b8:
        FLD dword ptr [esi + 0x180]
    stateKernel_00449888_004498be:
        FSUB dword ptr [edx + 0x180]
    stateKernel_00449888_004498c4:
        FLD dword ptr [esi + 0x184]
    stateKernel_00449888_004498ca:
        FXCH st(1)
    stateKernel_00449888_004498cc:
        FMUL st(0), st(0)
    stateKernel_00449888_004498ce:
        FXCH st(1)
    stateKernel_00449888_004498d0:
        FSUB dword ptr [edx + 0x184]
    stateKernel_00449888_004498d6:
        FMUL st(0), st(0)
    stateKernel_00449888_004498d8:
        FADDP st(1), st(0)
    stateKernel_00449888_004498da:
        FLD dword ptr [esi + 0x188]
    stateKernel_00449888_004498e0:
        FSUB dword ptr [edx + 0x188]
    stateKernel_00449888_004498e6:
        FMUL st(0), st(0)
    stateKernel_00449888_004498e8:
        FADDP st(1), st(0)
    stateKernel_00449888_004498ea:
        FST dword ptr [esp]
    stateKernel_00449888_004498ed:
        FLD dword ptr [ebp + 0x20]
    stateKernel_00449888_004498f0:
        FMUL st(0), st(0)
    stateKernel_00449888_004498f2:
        FCOMPP
    stateKernel_00449888_004498f4:
        FNSTSW ax
    stateKernel_00449888_004498f6:
        SAHF
    stateKernel_00449888_004498f7:
        JAE stateKernel_00449888_00449906
    stateKernel_00449888_004498f9:
        FLD dword ptr [strategyLiteral_008f9f18]
    stateKernel_00449888_004498ff:
        ADD esp, 0x10
    stateKernel_00449888_00449902:
        POP ebp
    stateKernel_00449888_00449903:
        POP esi
    stateKernel_00449888_00449904:
        POP edi
    stateKernel_00449888_00449905:
        RET
    stateKernel_00449888_00449906:
        MOV ecx, dword ptr [edi + 0x94]
    stateKernel_00449888_0044990c:
        MOV edx, dword ptr [ecx]
    stateKernel_00449888_0044990e:
        CALL dword ptr [edx + 0x30]
    stateKernel_00449888_00449911:
        MOV edi, eax
    stateKernel_00449888_00449913:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00449888_00449916:
        MOV edx, dword ptr [ecx]
    stateKernel_00449888_00449918:
        CALL dword ptr [edx + 0x30]
    stateKernel_00449888_0044991b:
        CMP edi, eax
    stateKernel_00449888_0044991d:
        JE stateKernel_00449888_00449994
    stateKernel_00449888_0044991f:
        FLD dword ptr [esp]
    stateKernel_00449888_00449922:
        FCOMP dword ptr [strategyLiteral_008f9f14]
    stateKernel_00449888_00449928:
        FNSTSW ax
    stateKernel_00449888_0044992a:
        SAHF
    stateKernel_00449888_0044992b:
        JBE stateKernel_00449888_00449994
    stateKernel_00449888_0044992d:
        MOV edi, dword ptr [ebp + 4]
    stateKernel_00449888_00449930:
        MOV ebp, dword ptr [edi + 8]
    stateKernel_00449888_00449933:
        FLD dword ptr [esi + 0x180]
    stateKernel_00449888_00449939:
        FSUB dword ptr [ebp + 0x180]
    stateKernel_00449888_0044993f:
        FLD dword ptr [esi + 0x184]
    stateKernel_00449888_00449945:
        FSUB dword ptr [ebp + 0x184]
    stateKernel_00449888_0044994b:
        FLD dword ptr [esi + 0x188]
    stateKernel_00449888_00449951:
        FSUB dword ptr [ebp + 0x188]
    stateKernel_00449888_00449957:
        FXCH st(2)
    stateKernel_00449888_00449959:
        FSTP dword ptr [esp + 4]
    stateKernel_00449888_0044995d:
        FSTP dword ptr [esp + 8]
    stateKernel_00449888_00449961:
        FSTP dword ptr [esp + 0xc]
    stateKernel_00449888_00449965:
        MOV ecx, dword ptr [edi + 8]
    stateKernel_00449888_00449968:
        ADD ecx, 0x180
    stateKernel_00449888_0044996e:
        FLD dword ptr [esp]
    stateKernel_00449888_00449971:
        FSQRT
    stateKernel_00449888_00449973:
        PUSH edi
    stateKernel_00449888_00449974:
        FSTP dword ptr [esp]
    stateKernel_00449888_00449977:
        LEA edx, [esp + 8]
    stateKernel_00449888_0044997b:
        CALL TracePhysicalGroundDistance
    stateKernel_00449888_00449980:
        MOVZX eax, al
    stateKernel_00449888_00449983:
        TEST eax, eax
    stateKernel_00449888_00449985:
        JE stateKernel_00449888_00449994
    stateKernel_00449888_00449987:
        FLD dword ptr [strategyLiteral_008f9f18]
    stateKernel_00449888_0044998d:
        ADD esp, 0x10
    stateKernel_00449888_00449990:
        POP ebp
    stateKernel_00449888_00449991:
        POP esi
    stateKernel_00449888_00449992:
        POP edi
    stateKernel_00449888_00449993:
        RET
    stateKernel_00449888_00449994:
        FLD dword ptr [strategyLiteral_008f9f1c]
    stateKernel_00449888_0044999a:
        ADD esp, 0x10
    stateKernel_00449888_0044999d:
        POP ebp
    stateKernel_00449888_0044999e:
        POP esi
    stateKernel_00449888_0044999f:
        POP edi
    stateKernel_00449888_004499a0:
        RET
    stateKernel_00449888_004499a1:
        FLD dword ptr [strategyLiteral_008f9f18]
    stateKernel_00449888_004499a7:
        ADD esp, 0x10
    stateKernel_00449888_004499aa:
        POP ebp
    stateKernel_00449888_004499ab:
        POP esi
    stateKernel_00449888_004499ac:
        POP edi
    stateKernel_00449888_004499ad:
        RET
    stateKernel_00449888_004499ae:
        FLD dword ptr [strategyLiteral_008f9f18]
    stateKernel_00449888_004499b4:
        ADD esp, 0x10
    stateKernel_00449888_004499b7:
        POP ebp
    stateKernel_00449888_004499b8:
        POP esi
    stateKernel_00449888_004499b9:
        POP edi
    stateKernel_00449888_004499ba:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_004499bc(NativeAIStateStack*, void*, float) { //004499bc
    __asm {
    stateKernel_004499bc_004499bc:
        PUSH ebp
    stateKernel_004499bc_004499bd:
        SUB esp, 0xc
    stateKernel_004499bc_004499c0:
        MOV ebp, ecx
    stateKernel_004499bc_004499c2:
        FLD dword ptr [ebp + 0x2c]
    stateKernel_004499bc_004499c5:
        FLD dword ptr [strategyLiteral_008f9f20]
    stateKernel_004499bc_004499cb:
        FCOM st(1)
    stateKernel_004499bc_004499cd:
        FNSTSW ax
    stateKernel_004499bc_004499cf:
        SAHF
    stateKernel_004499bc_004499d0:
        JAE stateKernel_004499bc_004499e4
    stateKernel_004499bc_004499d2:
        FLD dword ptr [esp + 0x14]
    stateKernel_004499bc_004499d6:
        FCHS
    stateKernel_004499bc_004499d8:
        FMUL dword ptr [ebp + 0x28]
    stateKernel_004499bc_004499db:
        FADDP st(2), st(0)
    stateKernel_004499bc_004499dd:
        FXCH st(1)
    stateKernel_004499bc_004499df:
        FST dword ptr [ebp + 0x2c]
    stateKernel_004499bc_004499e2:
        FXCH st(1)
    stateKernel_004499bc_004499e4:
        FCOMPP
    stateKernel_004499bc_004499e6:
        FNSTSW ax
    stateKernel_004499bc_004499e8:
        SAHF
    stateKernel_004499bc_004499e9:
        JBE stateKernel_004499bc_004499f0
    stateKernel_004499bc_004499eb:
        XOR eax, eax
    stateKernel_004499bc_004499ed:
        MOV dword ptr [ebp + 0x30], eax
    stateKernel_004499bc_004499f0:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_004499bc_004499f3:
        MOV ecx, dword ptr [edx + 0x154]
    stateKernel_004499bc_004499f9:
        TEST ecx, ecx
    stateKernel_004499bc_004499fb:
        JE stateKernel_004499bc_00449a85
    stateKernel_004499bc_00449a01:
        CALL aiPlayerVehicle
    stateKernel_004499bc_00449a06:
        LEA edx, [esp]
    stateKernel_004499bc_00449a09:
        MOV ecx, eax
    stateKernel_004499bc_00449a0b:
        PUSH edx
    stateKernel_004499bc_00449a0c:
        CALL aiVehiclePosition
    stateKernel_004499bc_00449a11:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_004499bc_00449a14:
        LEA eax, [esp]
    stateKernel_004499bc_00449a17:
        MOV ecx, dword ptr [edx + 0x134]
    stateKernel_004499bc_00449a1d:
        PUSH eax
    stateKernel_004499bc_00449a1e:
        CALL strategyTrackingPoint
    stateKernel_004499bc_00449a23:
        FLD dword ptr [ebp + 0x30]
    stateKernel_004499bc_00449a26:
        FLD dword ptr [esp + 0x14]
    stateKernel_004499bc_00449a2a:
        FADDP st(1), st(0)
    stateKernel_004499bc_00449a2c:
        FST dword ptr [ebp + 0x30]
    stateKernel_004499bc_00449a2f:
        FLD dword ptr [ebp + 0x2c]
    stateKernel_004499bc_00449a32:
        FCOMP dword ptr [strategyLiteral_008f9f20]
    stateKernel_004499bc_00449a38:
        FNSTSW ax
    stateKernel_004499bc_00449a3a:
        SAHF
    stateKernel_004499bc_00449a3b:
        JBE stateKernel_004499bc_00449a7c
    stateKernel_004499bc_00449a3d:
        FCOMP dword ptr [ebp + 0x20]
    stateKernel_004499bc_00449a40:
        FNSTSW ax
    stateKernel_004499bc_00449a42:
        SAHF
    stateKernel_004499bc_00449a43:
        JBE stateKernel_004499bc_00449a7e
    stateKernel_004499bc_00449a45:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_004499bc_00449a48:
        MOV edx, dword ptr [edx + 0x134]
    stateKernel_004499bc_00449a4e:
        XOR eax, eax
    stateKernel_004499bc_00449a50:
        MOV dword ptr [edx], eax
    stateKernel_004499bc_00449a52:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_004499bc_00449a55:
        MOV eax, dword ptr [eax + 0x134]
    stateKernel_004499bc_00449a5b:
        MOV dword ptr [eax + 4], 0x3f800000
    stateKernel_004499bc_00449a62:
        FLD dword ptr [ebp + 0x20]
    stateKernel_004499bc_00449a65:
        FADD dword ptr [ebp + 0x24]
    stateKernel_004499bc_00449a68:
        FCOMP dword ptr [ebp + 0x30]
    stateKernel_004499bc_00449a6b:
        FNSTSW ax
    stateKernel_004499bc_00449a6d:
        SAHF
    stateKernel_004499bc_00449a6e:
        JAE stateKernel_004499bc_00449a7e
    stateKernel_004499bc_00449a70:
        XOR eax, eax
    stateKernel_004499bc_00449a72:
        MOV dword ptr [ebp + 0x30], eax
    stateKernel_004499bc_00449a75:
        ADD esp, 0xc
    stateKernel_004499bc_00449a78:
        POP ebp
    stateKernel_004499bc_00449a79:
        RET 4
    stateKernel_004499bc_00449a7c:
        FSTP st(0)
    stateKernel_004499bc_00449a7e:
        ADD esp, 0xc
    stateKernel_004499bc_00449a81:
        POP ebp
    stateKernel_004499bc_00449a82:
        RET 4
    stateKernel_004499bc_00449a85:
        XOR eax, eax
    stateKernel_004499bc_00449a87:
        MOV dword ptr [ebp + 0x30], eax
    stateKernel_004499bc_00449a8a:
        MOV ecx, dword ptr [edx + 0x134]
    stateKernel_004499bc_00449a90:
        CALL ResetAIPathTracking
    stateKernel_004499bc_00449a95:
        ADD esp, 0xc
    stateKernel_004499bc_00449a98:
        POP ebp
    stateKernel_004499bc_00449a99:
        RET 4
    }
}
__declspec(naked) void __fastcall stateKernel_00449a9c(NativeAIStateStack*, void*) { //00449a9c
    __asm {
    stateKernel_00449a9c_00449a9c:
        XOR eax, eax
    stateKernel_00449a9c_00449a9e:
        MOV dword ptr [ecx + 0x2c], eax
    stateKernel_00449a9c_00449aa1:
        MOV dword ptr [ecx + 0x30], eax
    stateKernel_00449a9c_00449aa4:
        RET
    }
}
__declspec(naked) float __fastcall stateKernel_00449aa8(NativeAIStateStack*, void*) { //00449aa8
    __asm {
    stateKernel_00449aa8_00449aa8:
        FLD dword ptr [strategyLiteral_008f9f2c]
    stateKernel_00449aa8_00449aae:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00449abc(NativeAIStateStack*, void*, float) { //00449abc
    __asm {
    stateKernel_00449abc_00449abc:
        PUSH edi
    stateKernel_00449abc_00449abd:
        PUSH ebp
    stateKernel_00449abc_00449abe:
        SUB esp, 0xc
    stateKernel_00449abc_00449ac1:
        MOV ebp, ecx
    stateKernel_00449abc_00449ac3:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00449abc_00449ac6:
        MOV edi, dword ptr [eax + 0x154]
    stateKernel_00449abc_00449acc:
        TEST edi, edi
    stateKernel_00449abc_00449ace:
        JE stateKernel_00449abc_00449b70
    stateKernel_00449abc_00449ad4:
        MOV ecx, edi
    stateKernel_00449abc_00449ad6:
        CALL aiPlayerVehicle
    stateKernel_00449abc_00449adb:
        TEST eax, eax
    stateKernel_00449abc_00449add:
        JE stateKernel_00449abc_00449b83
    stateKernel_00449abc_00449ae3:
        MOV ecx, edi
    stateKernel_00449abc_00449ae5:
        CALL aiPlayerVehicle
    stateKernel_00449abc_00449aea:
        LEA edx, [esp]
    stateKernel_00449abc_00449aed:
        MOV ecx, eax
    stateKernel_00449abc_00449aef:
        PUSH edx
    stateKernel_00449abc_00449af0:
        CALL aiVehiclePosition
    stateKernel_00449abc_00449af5:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_00449abc_00449af8:
        LEA eax, [esp]
    stateKernel_00449abc_00449afb:
        MOV ecx, dword ptr [edx + 0x134]
    stateKernel_00449abc_00449b01:
        PUSH eax
    stateKernel_00449abc_00449b02:
        CALL strategyTrackingPoint
    stateKernel_00449abc_00449b07:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00449abc_00449b0a:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_00449abc_00449b10:
        PUSH 8
    stateKernel_00449abc_00449b12:
        CALL strategyZeroArgument
    stateKernel_00449abc_00449b17:
        MOV edi, eax
    stateKernel_00449abc_00449b19:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_00449abc_00449b1c:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_00449abc_00449b22:
        PUSH 9
    stateKernel_00449abc_00449b24:
        CALL strategyZeroArgument
    stateKernel_00449abc_00449b29:
        AND edi, 0xff
    stateKernel_00449abc_00449b2f:
        TEST edi, edi
    stateKernel_00449abc_00449b31:
        JE stateKernel_00449abc_00449b45
    stateKernel_00449abc_00449b33:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00449abc_00449b36:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_00449abc_00449b3c:
        MOV dword ptr [edx + 0x2c], 8
    stateKernel_00449abc_00449b43:
        JMP stateKernel_00449abc_00449b5c
    stateKernel_00449abc_00449b45:
        MOVZX eax, al
    stateKernel_00449abc_00449b48:
        TEST eax, eax
    stateKernel_00449abc_00449b4a:
        JE stateKernel_00449abc_00449b5c
    stateKernel_00449abc_00449b4c:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00449abc_00449b4f:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_00449abc_00449b55:
        MOV dword ptr [edx + 0x2c], 9
    stateKernel_00449abc_00449b5c:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00449abc_00449b5f:
        MOV ebp, dword ptr [ebp + 0x24]
    stateKernel_00449abc_00449b62:
        MOV dword ptr [eax + 0x160], ebp
    stateKernel_00449abc_00449b68:
        ADD esp, 0xc
    stateKernel_00449abc_00449b6b:
        POP ebp
    stateKernel_00449abc_00449b6c:
        POP edi
    stateKernel_00449abc_00449b6d:
        RET 4
    stateKernel_00449abc_00449b70:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_00449abc_00449b76:
        CALL ResetAIPathTracking
    stateKernel_00449abc_00449b7b:
        ADD esp, 0xc
    stateKernel_00449abc_00449b7e:
        POP ebp
    stateKernel_00449abc_00449b7f:
        POP edi
    stateKernel_00449abc_00449b80:
        RET 4
    stateKernel_00449abc_00449b83:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00449abc_00449b86:
        JMP stateKernel_00449abc_00449b70
    }
}
__declspec(naked) float __fastcall stateKernel_00449b88(NativeAIStateStack*, void*) { //00449b88
    __asm {
    stateKernel_00449b88_00449b88:
        PUSH edi
    stateKernel_00449b88_00449b89:
        PUSH ebp
    stateKernel_00449b88_00449b8a:
        PUSH ebx
    stateKernel_00449b88_00449b8b:
        SUB esp, 0x38
    stateKernel_00449b88_00449b8e:
        MOV edi, ecx
    stateKernel_00449b88_00449b90:
        MOV edx, dword ptr [edi + 4]
    stateKernel_00449b88_00449b93:
        FLD dword ptr [strategyLiteral_008f9f34]
    stateKernel_00449b88_00449b99:
        FCOM dword ptr [edx + 0x160]
    stateKernel_00449b88_00449b9f:
        FNSTSW ax
    stateKernel_00449b88_00449ba1:
        SAHF
    stateKernel_00449b88_00449ba2:
        JB stateKernel_00449b88_00449d5d
    stateKernel_00449b88_00449ba8:
        MOV ecx, dword ptr [edx + 0x154]
    stateKernel_00449b88_00449bae:
        TEST ecx, ecx
    stateKernel_00449b88_00449bb0:
        JE stateKernel_00449b88_00449d84
    stateKernel_00449b88_00449bb6:
        FSTP st(0)
    stateKernel_00449b88_00449bb8:
        CALL aiPlayerVehicle
    stateKernel_00449b88_00449bbd:
        MOV ebp, eax
    stateKernel_00449b88_00449bbf:
        TEST ebp, ebp
    stateKernel_00449b88_00449bc1:
        JE stateKernel_00449b88_00449d8b
    stateKernel_00449b88_00449bc7:
        LEA edx, [esp + 0x28]
    stateKernel_00449b88_00449bcb:
        MOV ecx, ebp
    stateKernel_00449b88_00449bcd:
        PUSH edx
    stateKernel_00449b88_00449bce:
        CALL aiVehiclePosition
    stateKernel_00449b88_00449bd3:
        MOV ebx, dword ptr [edi + 4]
    stateKernel_00449b88_00449bd6:
        LEA edx, [esp + 0x1c]
    stateKernel_00449b88_00449bda:
        MOV ecx, dword ptr [ebx + 0xd0]
    stateKernel_00449b88_00449be0:
        PUSH edx
    stateKernel_00449b88_00449be1:
        CALL aiVehiclePosition
    stateKernel_00449b88_00449be6:
        FLD dword ptr [esp + 0x28]
    stateKernel_00449b88_00449bea:
        FSUB dword ptr [esp + 0x1c]
    stateKernel_00449b88_00449bee:
        FLD dword ptr [esp + 0x2c]
    stateKernel_00449b88_00449bf2:
        FXCH st(1)
    stateKernel_00449b88_00449bf4:
        FMUL st(0), st(0)
    stateKernel_00449b88_00449bf6:
        FXCH st(1)
    stateKernel_00449b88_00449bf8:
        FSUB dword ptr [esp + 0x20]
    stateKernel_00449b88_00449bfc:
        FMUL st(0), st(0)
    stateKernel_00449b88_00449bfe:
        FADDP st(1), st(0)
    stateKernel_00449b88_00449c00:
        FLD dword ptr [esp + 0x30]
    stateKernel_00449b88_00449c04:
        FSUB dword ptr [esp + 0x24]
    stateKernel_00449b88_00449c08:
        FMUL st(0), st(0)
    stateKernel_00449b88_00449c0a:
        FADDP st(1), st(0)
    stateKernel_00449b88_00449c0c:
        FLD dword ptr [edi + 0x20]
    stateKernel_00449b88_00449c0f:
        FMUL st(0), st(0)
    stateKernel_00449b88_00449c11:
        FCOMPP
    stateKernel_00449b88_00449c13:
        FNSTSW ax
    stateKernel_00449b88_00449c15:
        SAHF
    stateKernel_00449b88_00449c16:
        JAE stateKernel_00449b88_00449c25
    stateKernel_00449b88_00449c18:
        FLD dword ptr [strategyLiteral_008f9f34]
    stateKernel_00449b88_00449c1e:
        ADD esp, 0x38
    stateKernel_00449b88_00449c21:
        POP ebx
    stateKernel_00449b88_00449c22:
        POP ebp
    stateKernel_00449b88_00449c23:
        POP edi
    stateKernel_00449b88_00449c24:
        RET
    stateKernel_00449b88_00449c25:
        MOV edx, dword ptr [edi + 4]
    stateKernel_00449b88_00449c28:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_00449b88_00449c2e:
        FLD dword ptr [ecx + 0x168]
    stateKernel_00449b88_00449c34:
        FMUL st(0), st(0)
    stateKernel_00449b88_00449c36:
        FLD dword ptr [ecx + 0x16c]
    stateKernel_00449b88_00449c3c:
        FMUL st(0), st(0)
    stateKernel_00449b88_00449c3e:
        FADDP st(1), st(0)
    stateKernel_00449b88_00449c40:
        FLD dword ptr [ecx + 0x170]
    stateKernel_00449b88_00449c46:
        FMUL st(0), st(0)
    stateKernel_00449b88_00449c48:
        FADDP st(1), st(0)
    stateKernel_00449b88_00449c4a:
        PUSH edx
        MOV edx, dword ptr [strategyCell9316bc]
        FLD dword ptr [edx]
        POP edx
    stateKernel_00449b88_00449c50:
        FMUL st(0), st(0)
    stateKernel_00449b88_00449c52:
        FCOMPP
    stateKernel_00449b88_00449c54:
        FNSTSW ax
    stateKernel_00449b88_00449c56:
        SAHF
    stateKernel_00449b88_00449c57:
        JBE stateKernel_00449b88_00449c66
    stateKernel_00449b88_00449c59:
        FLD dword ptr [strategyLiteral_008f9f34]
    stateKernel_00449b88_00449c5f:
        ADD esp, 0x38
    stateKernel_00449b88_00449c62:
        POP ebx
    stateKernel_00449b88_00449c63:
        POP ebp
    stateKernel_00449b88_00449c64:
        POP edi
    stateKernel_00449b88_00449c65:
        RET
    stateKernel_00449b88_00449c66:
        PUSH 8
    stateKernel_00449b88_00449c68:
        CALL strategyZeroArgument
    stateKernel_00449b88_00449c6d:
        MOV ebx, eax
    stateKernel_00449b88_00449c6f:
        MOV edx, dword ptr [edi + 4]
    stateKernel_00449b88_00449c72:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_00449b88_00449c78:
        PUSH 9
    stateKernel_00449b88_00449c7a:
        CALL strategyZeroArgument
    stateKernel_00449b88_00449c7f:
        MOVZX ebx, bl
    stateKernel_00449b88_00449c82:
        TEST ebx, ebx
    stateKernel_00449b88_00449c84:
        JNE stateKernel_00449b88_00449c9a
    stateKernel_00449b88_00449c86:
        MOVZX eax, al
    stateKernel_00449b88_00449c89:
        TEST eax, eax
    stateKernel_00449b88_00449c8b:
        JNE stateKernel_00449b88_00449c9a
    stateKernel_00449b88_00449c8d:
        FLD dword ptr [strategyLiteral_008f9f34]
    stateKernel_00449b88_00449c93:
        ADD esp, 0x38
    stateKernel_00449b88_00449c96:
        POP ebx
    stateKernel_00449b88_00449c97:
        POP ebp
    stateKernel_00449b88_00449c98:
        POP edi
    stateKernel_00449b88_00449c99:
        RET
    stateKernel_00449b88_00449c9a:
        LEA edx, [esp + 0x10]
    stateKernel_00449b88_00449c9e:
        MOV ecx, ebp
    stateKernel_00449b88_00449ca0:
        PUSH edx
    stateKernel_00449b88_00449ca1:
        CALL aiVehiclePosition
    stateKernel_00449b88_00449ca6:
        MOV edx, dword ptr [edi + 4]
    stateKernel_00449b88_00449ca9:
        LEA eax, [esp + 4]
    stateKernel_00449b88_00449cad:
        MOV ecx, dword ptr [edx + 0xd0]
    stateKernel_00449b88_00449cb3:
        PUSH eax
    stateKernel_00449b88_00449cb4:
        CALL aiVehiclePosition
    stateKernel_00449b88_00449cb9:
        FLD dword ptr [esp + 0x10]
    stateKernel_00449b88_00449cbd:
        FSUB dword ptr [esp + 4]
    stateKernel_00449b88_00449cc1:
        FST dword ptr [esp + 0x34]
    stateKernel_00449b88_00449cc5:
        FMUL st(0), st(0)
    stateKernel_00449b88_00449cc7:
        FLD dword ptr [esp + 0x14]
    stateKernel_00449b88_00449ccb:
        FSUB dword ptr [esp + 8]
    stateKernel_00449b88_00449ccf:
        FLD dword ptr [esp + 0x18]
    stateKernel_00449b88_00449cd3:
        FLD st(1)
    stateKernel_00449b88_00449cd5:
        FMUL st(0), st(0)
    stateKernel_00449b88_00449cd7:
        FXCH st(1)
    stateKernel_00449b88_00449cd9:
        FSUB dword ptr [esp + 0xc]
    stateKernel_00449b88_00449cdd:
        FXCH st(1)
    stateKernel_00449b88_00449cdf:
        FADDP st(3), st(0)
    stateKernel_00449b88_00449ce1:
        FLD st(0)
    stateKernel_00449b88_00449ce3:
        FMUL st(0), st(0)
    stateKernel_00449b88_00449ce5:
        FADDP st(3), st(0)
    stateKernel_00449b88_00449ce7:
        FXCH st(2)
    stateKernel_00449b88_00449ce9:
        FSQRT
    stateKernel_00449b88_00449ceb:
        FCOM dword ptr [strategyLiteral_008f9f34]
    stateKernel_00449b88_00449cf1:
        FNSTSW ax
    stateKernel_00449b88_00449cf3:
        SAHF
    stateKernel_00449b88_00449cf4:
        JE stateKernel_00449b88_00449d64
    stateKernel_00449b88_00449cf6:
        FLD dword ptr [esp + 0x34]
    stateKernel_00449b88_00449cfa:
        FDIV st(0), st(1)
    stateKernel_00449b88_00449cfc:
        FXCH st(1)
    stateKernel_00449b88_00449cfe:
        FDIV st(2), st(0)
    stateKernel_00449b88_00449d00:
        FXCH st(1)
    stateKernel_00449b88_00449d02:
        FSTP dword ptr [esp + 0x34]
    stateKernel_00449b88_00449d06:
        FDIVP st(2), st(0)
    stateKernel_00449b88_00449d08:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00449b88_00449d0b:
        MOV edx, dword ptr [eax + 8]
    stateKernel_00449b88_00449d0e:
        FLD dword ptr [esp + 0x34]
    stateKernel_00449b88_00449d12:
        FMUL dword ptr [edx + 0x78]
    stateKernel_00449b88_00449d15:
        FXCH st(1)
    stateKernel_00449b88_00449d17:
        FMUL dword ptr [edx + 0x7c]
    stateKernel_00449b88_00449d1a:
        FADDP st(1), st(0)
    stateKernel_00449b88_00449d1c:
        FXCH st(1)
    stateKernel_00449b88_00449d1e:
        FMUL dword ptr [edx + 0x80]
    stateKernel_00449b88_00449d24:
        FADDP st(1), st(0)
    stateKernel_00449b88_00449d26:
        FSTP dword ptr [esp + 0x34]
    stateKernel_00449b88_00449d2a:
        FLD dword ptr [strategyLiteral_008f9f38]
    stateKernel_00449b88_00449d30:
        FSTP dword ptr [esp]
    stateKernel_00449b88_00449d33:
        CALL strategyCosFloat
    stateKernel_00449b88_00449d38:
        FLD dword ptr [esp + 0x34]
    stateKernel_00449b88_00449d3c:
        FCOMPP
    stateKernel_00449b88_00449d3e:
        FNSTSW ax
    stateKernel_00449b88_00449d40:
        SAHF
    stateKernel_00449b88_00449d41:
        JAE stateKernel_00449b88_00449d50
    stateKernel_00449b88_00449d43:
        FLD dword ptr [strategyLiteral_008f9f34]
    stateKernel_00449b88_00449d49:
        ADD esp, 0x38
    stateKernel_00449b88_00449d4c:
        POP ebx
    stateKernel_00449b88_00449d4d:
        POP ebp
    stateKernel_00449b88_00449d4e:
        POP edi
    stateKernel_00449b88_00449d4f:
        RET
    stateKernel_00449b88_00449d50:
        FLD dword ptr [strategyLiteral_008f9f3c]
    stateKernel_00449b88_00449d56:
        ADD esp, 0x38
    stateKernel_00449b88_00449d59:
        POP ebx
    stateKernel_00449b88_00449d5a:
        POP ebp
    stateKernel_00449b88_00449d5b:
        POP edi
    stateKernel_00449b88_00449d5c:
        RET
    stateKernel_00449b88_00449d5d:
        ADD esp, 0x38
    stateKernel_00449b88_00449d60:
        POP ebx
    stateKernel_00449b88_00449d61:
        POP ebp
    stateKernel_00449b88_00449d62:
        POP edi
    stateKernel_00449b88_00449d63:
        RET
    stateKernel_00449b88_00449d64:
        FSTP st(0)
    stateKernel_00449b88_00449d66:
        FSTP st(0)
    stateKernel_00449b88_00449d68:
        FSTP st(0)
    stateKernel_00449b88_00449d6a:
        FLD dword ptr [strategyLiteral_008f9f34]
    stateKernel_00449b88_00449d70:
        FSTP dword ptr [esp + 0x34]
    stateKernel_00449b88_00449d74:
        FLD dword ptr [strategyLiteral_008f9f34]
    stateKernel_00449b88_00449d7a:
        FLD dword ptr [strategyLiteral_008f9f34]
    stateKernel_00449b88_00449d80:
        FXCH st(1)
    stateKernel_00449b88_00449d82:
        JMP stateKernel_00449b88_00449d08
    stateKernel_00449b88_00449d84:
        ADD esp, 0x38
    stateKernel_00449b88_00449d87:
        POP ebx
    stateKernel_00449b88_00449d88:
        POP ebp
    stateKernel_00449b88_00449d89:
        POP edi
    stateKernel_00449b88_00449d8a:
        RET
    stateKernel_00449b88_00449d8b:
        FLD dword ptr [strategyLiteral_008f9f34]
    stateKernel_00449b88_00449d91:
        ADD esp, 0x38
    stateKernel_00449b88_00449d94:
        POP ebx
    stateKernel_00449b88_00449d95:
        POP ebp
    stateKernel_00449b88_00449d96:
        POP edi
    stateKernel_00449b88_00449d97:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_00449d98(NativeAIStateStack*, void*, float) { //00449d98
    __asm {
    stateKernel_00449d98_00449d98:
        PUSH ebp
    stateKernel_00449d98_00449d99:
        SUB esp, 0xc
    stateKernel_00449d98_00449d9c:
        MOV ebp, ecx
    stateKernel_00449d98_00449d9e:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00449d98_00449da1:
        MOV eax, dword ptr [ecx + 8]
    stateKernel_00449d98_00449da4:
        LEA edx, [esp]
    stateKernel_00449d98_00449da7:
        FLD dword ptr [eax + 0x78]
    stateKernel_00449d98_00449daa:
        FLD dword ptr [eax + 0x7c]
    stateKernel_00449d98_00449dad:
        FLD dword ptr [eax + 0x80]
    stateKernel_00449d98_00449db3:
        FLD dword ptr [strategyLiteral_008f9f40]
    stateKernel_00449d98_00449db9:
        FMUL st(3), st(0)
    stateKernel_00449d98_00449dbb:
        FMUL st(2), st(0)
    stateKernel_00449d98_00449dbd:
        FMULP st(1), st(0)
    stateKernel_00449d98_00449dbf:
        FXCH st(2)
    stateKernel_00449d98_00449dc1:
        FADD dword ptr [eax + 0x84]
    stateKernel_00449d98_00449dc7:
        FXCH st(1)
    stateKernel_00449d98_00449dc9:
        FADD dword ptr [eax + 0x88]
    stateKernel_00449d98_00449dcf:
        FXCH st(2)
    stateKernel_00449d98_00449dd1:
        FADD dword ptr [eax + 0x8c]
    stateKernel_00449d98_00449dd7:
        FXCH st(1)
    stateKernel_00449d98_00449dd9:
        FSTP dword ptr [esp]
    stateKernel_00449d98_00449ddc:
        FXCH st(1)
    stateKernel_00449d98_00449dde:
        FSTP dword ptr [esp + 4]
    stateKernel_00449d98_00449de2:
        FSTP dword ptr [esp + 8]
    stateKernel_00449d98_00449de6:
        PUSH edx
    stateKernel_00449d98_00449de7:
        MOV ecx, dword ptr [ecx + 0x134]
    stateKernel_00449d98_00449ded:
        CALL strategyTrackingPoint
    stateKernel_00449d98_00449df2:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_00449d98_00449df5:
        MOV ecx, dword ptr [eax + 0x138]
    stateKernel_00449d98_00449dfb:
        PUSH 0xa
    stateKernel_00449d98_00449dfd:
        CALL strategyClaimSharedFlag
    stateKernel_00449d98_00449e02:
        MOVZX eax, al
    stateKernel_00449d98_00449e05:
        TEST eax, eax
    stateKernel_00449d98_00449e07:
        JE stateKernel_00449d98_00449e25
    stateKernel_00449d98_00449e09:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_00449d98_00449e0c:
        MOV eax, dword ptr [ebp + 0x20]
    stateKernel_00449d98_00449e0f:
        MOV dword ptr [edx + 0x15c], eax
    stateKernel_00449d98_00449e15:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_00449d98_00449e18:
        MOV ebp, dword ptr [ecx + 0x134]
    stateKernel_00449d98_00449e1e:
        MOV dword ptr [ebp + 0x2c], 0xa
    stateKernel_00449d98_00449e25:
        ADD esp, 0xc
    stateKernel_00449d98_00449e28:
        POP ebp
    stateKernel_00449d98_00449e29:
        RET 4
    }
}
__declspec(naked) float __fastcall stateKernel_00449e2c(NativeAIStateStack*, void*) { //00449e2c
    __asm {
    stateKernel_00449e2c_00449e2c:
        PUSH edi
    stateKernel_00449e2c_00449e2d:
        PUSH esi
    stateKernel_00449e2c_00449e2e:
        PUSH ebp
    stateKernel_00449e2c_00449e2f:
        SUB esp, 0x198
    stateKernel_00449e2c_00449e35:
        MOV edi, ecx
    stateKernel_00449e2c_00449e37:
        MOV edx, dword ptr [edi + 4]
    stateKernel_00449e2c_00449e3a:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_00449e40:
        FCOM dword ptr [edx + 0x160]
    stateKernel_00449e2c_00449e46:
        FNSTSW ax
    stateKernel_00449e2c_00449e48:
        SAHF
    stateKernel_00449e2c_00449e49:
        JAE stateKernel_00449e2c_00449e55
    stateKernel_00449e2c_00449e4b:
        ADD esp, 0x198
    stateKernel_00449e2c_00449e51:
        POP ebp
    stateKernel_00449e2c_00449e52:
        POP esi
    stateKernel_00449e2c_00449e53:
        POP edi
    stateKernel_00449e2c_00449e54:
        RET
    stateKernel_00449e2c_00449e55:
        FSTP st(0)
    stateKernel_00449e2c_00449e57:
        PUSH 0xa
    stateKernel_00449e2c_00449e59:
        MOV ecx, dword ptr [edx + 0x138]
    stateKernel_00449e2c_00449e5f:
        CALL strategySharedFlagFree
    stateKernel_00449e2c_00449e64:
        MOVZX eax, al
    stateKernel_00449e2c_00449e67:
        TEST eax, eax
    stateKernel_00449e2c_00449e69:
        JNE stateKernel_00449e2c_00449e7b
    stateKernel_00449e2c_00449e6b:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_00449e71:
        ADD esp, 0x198
    stateKernel_00449e2c_00449e77:
        POP ebp
    stateKernel_00449e2c_00449e78:
        POP esi
    stateKernel_00449e2c_00449e79:
        POP edi
    stateKernel_00449e2c_00449e7a:
        RET
    stateKernel_00449e2c_00449e7b:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00449e2c_00449e7e:
        MOV ebp, dword ptr [eax + 0xd0]
    stateKernel_00449e2c_00449e84:
        MOV ecx, ebp
    stateKernel_00449e2c_00449e86:
        PUSH 0xa
    stateKernel_00449e2c_00449e88:
        CALL strategyZeroArgument
    stateKernel_00449e2c_00449e8d:
        MOVZX eax, al
    stateKernel_00449e2c_00449e90:
        TEST eax, eax
    stateKernel_00449e2c_00449e92:
        JNE stateKernel_00449e2c_00449ea4
    stateKernel_00449e2c_00449e94:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_00449e9a:
        ADD esp, 0x198
    stateKernel_00449e2c_00449ea0:
        POP ebp
    stateKernel_00449e2c_00449ea1:
        POP esi
    stateKernel_00449e2c_00449ea2:
        POP edi
    stateKernel_00449e2c_00449ea3:
        RET
    stateKernel_00449e2c_00449ea4:
        FLD dword ptr [ebp + 0x168]
    stateKernel_00449e2c_00449eaa:
        FMUL st(0), st(0)
    stateKernel_00449e2c_00449eac:
        FLD dword ptr [ebp + 0x16c]
    stateKernel_00449e2c_00449eb2:
        FMUL st(0), st(0)
    stateKernel_00449e2c_00449eb4:
        FADDP st(1), st(0)
    stateKernel_00449e2c_00449eb6:
        FLD dword ptr [ebp + 0x170]
    stateKernel_00449e2c_00449ebc:
        FMUL st(0), st(0)
    stateKernel_00449e2c_00449ebe:
        FADDP st(1), st(0)
    stateKernel_00449e2c_00449ec0:
        FCOMP dword ptr [strategyLiteral_008f9f48]
    stateKernel_00449e2c_00449ec6:
        FNSTSW ax
    stateKernel_00449e2c_00449ec8:
        SAHF
    stateKernel_00449e2c_00449ec9:
        JAE stateKernel_00449e2c_00449edb
    stateKernel_00449e2c_00449ecb:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_00449ed1:
        ADD esp, 0x198
    stateKernel_00449e2c_00449ed7:
        POP ebp
    stateKernel_00449e2c_00449ed8:
        POP esi
    stateKernel_00449e2c_00449ed9:
        POP edi
    stateKernel_00449e2c_00449eda:
        RET
    stateKernel_00449e2c_00449edb:
        XOR esi, esi
    stateKernel_00449e2c_00449edd:
        MOV edx, 0x7f7fffff
    stateKernel_00449e2c_00449ee2:
        MOV ebp, 0xff7fffff
    stateKernel_00449e2c_00449ee7:
        MOV dword ptr [esp + 0x5c], edx
    stateKernel_00449e2c_00449eeb:
        MOV dword ptr [esp + 0x60], edx
    stateKernel_00449e2c_00449eef:
        MOV dword ptr [esp + 0x64], edx
    stateKernel_00449e2c_00449ef3:
        MOV dword ptr [esp + 0xe8], 0x7f7fffff
    stateKernel_00449e2c_00449efe:
        MOV dword ptr [esp + 0xec], 0x7f7fffff
    stateKernel_00449e2c_00449f09:
        MOV dword ptr [esp + 0xf0], 0x7f7fffff
    stateKernel_00449e2c_00449f14:
        MOV dword ptr [esp + 0x50], ebp
    stateKernel_00449e2c_00449f18:
        MOV dword ptr [esp + 0x54], ebp
    stateKernel_00449e2c_00449f1c:
        MOV dword ptr [esp + 0x58], ebp
    stateKernel_00449e2c_00449f20:
        MOV dword ptr [esp + 0xf4], 0xff7fffff
    stateKernel_00449e2c_00449f2b:
        MOV dword ptr [esp + 0xf8], 0xff7fffff
    stateKernel_00449e2c_00449f36:
        MOV dword ptr [esp + 0xfc], 0xff7fffff
    stateKernel_00449e2c_00449f41:
        MOV dword ptr [esp + 0x44], edx
    stateKernel_00449e2c_00449f45:
        MOV dword ptr [esp + 0x48], edx
    stateKernel_00449e2c_00449f49:
        MOV dword ptr [esp + 0x4c], edx
    stateKernel_00449e2c_00449f4d:
        MOV dword ptr [esp + 0x180], 0x7f7fffff
    stateKernel_00449e2c_00449f58:
        MOV dword ptr [esp + 0x184], 0x7f7fffff
    stateKernel_00449e2c_00449f63:
        MOV dword ptr [esp + 0x188], 0x7f7fffff
    stateKernel_00449e2c_00449f6e:
        MOV dword ptr [esp + 0x38], ebp
    stateKernel_00449e2c_00449f72:
        MOV dword ptr [esp + 0x3c], ebp
    stateKernel_00449e2c_00449f76:
        MOV dword ptr [esp + 0x40], ebp
    stateKernel_00449e2c_00449f7a:
        MOV dword ptr [esp + 0x18c], 0xff7fffff
    stateKernel_00449e2c_00449f85:
        MOV dword ptr [esp + 0x190], 0xff7fffff
    stateKernel_00449e2c_00449f90:
        MOV dword ptr [esp + 0x194], 0xff7fffff
    stateKernel_00449e2c_00449f9b:
        MOV eax, dword ptr [edi + 4]
    stateKernel_00449e2c_00449f9e:
        MOV edx, dword ptr [eax + 8]
    stateKernel_00449e2c_00449fa1:
        FLD dword ptr [edx + 0x168]
    stateKernel_00449e2c_00449fa7:
        FLD st(0)
    stateKernel_00449e2c_00449fa9:
        FMUL st(0), st(0)
    stateKernel_00449e2c_00449fab:
        FLD dword ptr [edx + 0x16c]
    stateKernel_00449e2c_00449fb1:
        FLD st(0)
    stateKernel_00449e2c_00449fb3:
        FMUL st(0), st(0)
    stateKernel_00449e2c_00449fb5:
        FLD dword ptr [edx + 0x170]
    stateKernel_00449e2c_00449fbb:
        FXCH st(1)
    stateKernel_00449e2c_00449fbd:
        FADDP st(3), st(0)
    stateKernel_00449e2c_00449fbf:
        FLD st(0)
    stateKernel_00449e2c_00449fc1:
        FMUL st(0), st(0)
    stateKernel_00449e2c_00449fc3:
        FADDP st(3), st(0)
    stateKernel_00449e2c_00449fc5:
        FXCH st(2)
    stateKernel_00449e2c_00449fc7:
        FSQRT
    stateKernel_00449e2c_00449fc9:
        FCOM dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_00449fcf:
        FNSTSW ax
    stateKernel_00449e2c_00449fd1:
        SAHF
    stateKernel_00449e2c_00449fd2:
        JE stateKernel_00449e2c_0044ad18
    stateKernel_00449e2c_00449fd8:
        FLD st(3)
    stateKernel_00449e2c_00449fda:
        FDIV st(0), st(1)
    stateKernel_00449e2c_00449fdc:
        FLD st(2)
    stateKernel_00449e2c_00449fde:
        FDIV st(0), st(2)
    stateKernel_00449e2c_00449fe0:
        FXCH st(2)
    stateKernel_00449e2c_00449fe2:
        FDIVR st(0), st(4)
    stateKernel_00449e2c_00449fe4:
        FLD dword ptr [strategyLiteral_008f9f54]
    stateKernel_00449e2c_00449fea:
        FMUL st(2), st(0)
    stateKernel_00449e2c_00449fec:
        FMUL st(3), st(0)
    stateKernel_00449e2c_00449fee:
        FMULP st(1), st(0)
    stateKernel_00449e2c_00449ff0:
        FXCH st(1)
    stateKernel_00449e2c_00449ff2:
        FADD dword ptr [edx + 0x180]
    stateKernel_00449e2c_00449ff8:
        FXCH st(2)
    stateKernel_00449e2c_00449ffa:
        FADD dword ptr [edx + 0x184]
    stateKernel_00449e2c_0044a000:
        FXCH st(1)
    stateKernel_00449e2c_0044a002:
        FADD dword ptr [edx + 0x188]
    stateKernel_00449e2c_0044a008:
        FLD dword ptr [strategyLiteral_008f9f58]
    stateKernel_00449e2c_0044a00e:
        FMUL st(6), st(0)
    stateKernel_00449e2c_0044a010:
        FMUL st(4), st(0)
    stateKernel_00449e2c_0044a012:
        FMULP st(5), st(0)
    stateKernel_00449e2c_0044a014:
        FXCH st(2)
    stateKernel_00449e2c_0044a016:
        FADD st(5), st(0)
    stateKernel_00449e2c_0044a018:
        FXCH st(1)
    stateKernel_00449e2c_0044a01a:
        FADD st(3), st(0)
    stateKernel_00449e2c_0044a01c:
        FXCH st(2)
    stateKernel_00449e2c_0044a01e:
        FADD st(4), st(0)
    stateKernel_00449e2c_0044a020:
        MOV edx, 0x41200000
    stateKernel_00449e2c_0044a025:
        FLD st(5)
    stateKernel_00449e2c_0044a027:
        FXCH st(5)
    stateKernel_00449e2c_0044a029:
        FST dword ptr [esp + 0x10]
    stateKernel_00449e2c_0044a02d:
        FXCH st(2)
    stateKernel_00449e2c_0044a02f:
        FSUB st(5), st(0)
    stateKernel_00449e2c_0044a031:
        FLD st(4)
    stateKernel_00449e2c_0044a033:
        FXCH st(1)
    stateKernel_00449e2c_0044a035:
        FST dword ptr [esp + 0x68]
    stateKernel_00449e2c_0044a039:
        FXCH st(1)
    stateKernel_00449e2c_0044a03b:
        FSUB st(0), st(4)
    stateKernel_00449e2c_0044a03d:
        FXCH st(4)
    stateKernel_00449e2c_0044a03f:
        FST dword ptr [esp + 0x6c]
    stateKernel_00449e2c_0044a043:
        FXCH st(2)
    stateKernel_00449e2c_0044a045:
        FST dword ptr [esp + 0x70]
    stateKernel_00449e2c_0044a049:
        FXCH st(7)
    stateKernel_00449e2c_0044a04b:
        FST dword ptr [esp + 0x74]
    stateKernel_00449e2c_0044a04f:
        FXCH st(5)
    stateKernel_00449e2c_0044a051:
        FST dword ptr [esp + 0x78]
    stateKernel_00449e2c_0044a055:
        FXCH st(3)
    stateKernel_00449e2c_0044a057:
        FST dword ptr [esp + 0x7c]
    stateKernel_00449e2c_0044a05b:
        FSUB st(0), st(7)
    stateKernel_00449e2c_0044a05d:
        FXCH st(6)
    stateKernel_00449e2c_0044a05f:
        FST dword ptr [esp + 0x18]
    stateKernel_00449e2c_0044a063:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a065:
        FXCH st(4)
    stateKernel_00449e2c_0044a067:
        FST dword ptr [esp + 0x1c]
    stateKernel_00449e2c_0044a06b:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a06d:
        FXCH st(6)
    stateKernel_00449e2c_0044a06f:
        FST dword ptr [esp + 0x14]
    stateKernel_00449e2c_0044a073:
        FXCH st(6)
    stateKernel_00449e2c_0044a075:
        FADDP st(4), st(0)
    stateKernel_00449e2c_0044a077:
        FXCH st(5)
    stateKernel_00449e2c_0044a079:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a07b:
        FADDP st(3), st(0)
    stateKernel_00449e2c_0044a07d:
        FLD dword ptr [strategyLiteral_008f9f60]
    stateKernel_00449e2c_0044a083:
        FCOM st(3)
    stateKernel_00449e2c_0044a085:
        FNSTSW ax
    stateKernel_00449e2c_0044a087:
        SAHF
    stateKernel_00449e2c_0044a088:
        JBE stateKernel_00449e2c_0044a08c
    stateKernel_00449e2c_0044a08a:
        FST st(3)
    stateKernel_00449e2c_0044a08c:
        FSTP st(0)
    stateKernel_00449e2c_0044a08e:
        FXCH st(2)
    stateKernel_00449e2c_0044a090:
        FST dword ptr [esp + 0xd4]
    stateKernel_00449e2c_0044a097:
        FSQRT
    stateKernel_00449e2c_0044a099:
        FST dword ptr [esp + 0x20]
    stateKernel_00449e2c_0044a09d:
        FST dword ptr [esp + 0xd0]
    stateKernel_00449e2c_0044a0a4:
        FCOMP dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044a0aa:
        FNSTSW ax
    stateKernel_00449e2c_0044a0ac:
        SAHF
    stateKernel_00449e2c_0044a0ad:
        FLD dword ptr [esp + 0x10]
    stateKernel_00449e2c_0044a0b1:
        JE stateKernel_00449e2c_0044acd8
    stateKernel_00449e2c_0044a0b7:
        FLD dword ptr [esp + 0x20]
    stateKernel_00449e2c_0044a0bb:
        FLD dword ptr [esp + 0x18]
    stateKernel_00449e2c_0044a0bf:
        FDIV st(0), st(1)
    stateKernel_00449e2c_0044a0c1:
        FST dword ptr [esp + 0x18]
    stateKernel_00449e2c_0044a0c5:
        FSTP dword ptr [esp + 0x80]
    stateKernel_00449e2c_0044a0cc:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00449e2c_0044a0d0:
        FDIV st(0), st(1)
    stateKernel_00449e2c_0044a0d2:
        FST dword ptr [esp + 0x1c]
    stateKernel_00449e2c_0044a0d6:
        FSTP dword ptr [esp + 0x84]
    stateKernel_00449e2c_0044a0dd:
        FLD dword ptr [esp + 0x14]
    stateKernel_00449e2c_0044a0e1:
        FDIVRP st(1), st(0)
    stateKernel_00449e2c_0044a0e3:
        FST dword ptr [esp + 0x14]
    stateKernel_00449e2c_0044a0e7:
        FSTP dword ptr [esp + 0x88]
    stateKernel_00449e2c_0044a0ee:
        FXCH st(1)
    stateKernel_00449e2c_0044a0f0:
        FSTP dword ptr [esp + 0xc]
    stateKernel_00449e2c_0044a0f4:
        FSTP dword ptr [esp + 0x10]
    stateKernel_00449e2c_0044a0f8:
        FLD dword ptr [esp + 0x18]
    stateKernel_00449e2c_0044a0fc:
        FLD st(0)
    stateKernel_00449e2c_0044a0fe:
        FCHS
    stateKernel_00449e2c_0044a100:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00449e2c_0044a104:
        FCHS
    stateKernel_00449e2c_0044a106:
        FXCH st(1)
    stateKernel_00449e2c_0044a108:
        FMUL st(0), st(5)
    stateKernel_00449e2c_0044a10a:
        FLD dword ptr [esp + 0x14]
    stateKernel_00449e2c_0044a10e:
        FCHS
    stateKernel_00449e2c_0044a110:
        FXCH st(2)
    stateKernel_00449e2c_0044a112:
        FMUL st(0), st(4)
    stateKernel_00449e2c_0044a114:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044a116:
        FXCH st(1)
    stateKernel_00449e2c_0044a118:
        FMUL st(0), st(6)
    stateKernel_00449e2c_0044a11a:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044a11c:
        FSTP dword ptr [esp + 0xd8]
    stateKernel_00449e2c_0044a123:
        FMUL st(0), st(2)
    stateKernel_00449e2c_0044a125:
        FLD dword ptr [esp + 0xc]
    stateKernel_00449e2c_0044a129:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00449e2c_0044a12d:
        FMUL st(0), st(1)
    stateKernel_00449e2c_0044a12f:
        FADDP st(2), st(0)
    stateKernel_00449e2c_0044a131:
        FLD dword ptr [esp + 0x14]
    stateKernel_00449e2c_0044a135:
        FLD dword ptr [esp + 0x10]
    stateKernel_00449e2c_0044a139:
        FMUL st(1), st(0)
    stateKernel_00449e2c_0044a13b:
        FXCH st(1)
    stateKernel_00449e2c_0044a13d:
        FADDP st(3), st(0)
    stateKernel_00449e2c_0044a13f:
        FXCH st(2)
    stateKernel_00449e2c_0044a141:
        FSTP dword ptr [esp + 0xdc]
    stateKernel_00449e2c_0044a148:
        MOV dword ptr [esp + 0xc8], edx
    stateKernel_00449e2c_0044a14f:
        MOV dword ptr [esp + 0xcc], 0x42c80000
    stateKernel_00449e2c_0044a15a:
        FXCH st(4)
    stateKernel_00449e2c_0044a15c:
        FSTP dword ptr [esp + 0x8c]
    stateKernel_00449e2c_0044a163:
        FXCH st(1)
    stateKernel_00449e2c_0044a165:
        FSTP dword ptr [esp + 0x90]
    stateKernel_00449e2c_0044a16c:
        MOV edx, dword ptr [esp + 0x8c]
    stateKernel_00449e2c_0044a173:
        FXCH st(3)
    stateKernel_00449e2c_0044a175:
        FSTP dword ptr [esp + 0x94]
    stateKernel_00449e2c_0044a17c:
        MOV dword ptr [esp + 0xf4], edx
    stateKernel_00449e2c_0044a183:
        MOV ebp, dword ptr [esp + 0x90]
    stateKernel_00449e2c_0044a18a:
        MOV dword ptr [esp + 0xf8], ebp
    stateKernel_00449e2c_0044a191:
        MOV eax, dword ptr [esp + 0x94]
    stateKernel_00449e2c_0044a198:
        MOV dword ptr [esp + 0xfc], eax
    stateKernel_00449e2c_0044a19f:
        MOV dword ptr [esp + 0xe8], edx
    stateKernel_00449e2c_0044a1a6:
        MOV dword ptr [esp + 0xec], ebp
    stateKernel_00449e2c_0044a1ad:
        MOV dword ptr [esp + 0xf0], eax
    stateKernel_00449e2c_0044a1b4:
        FST dword ptr [esp + 0x98]
    stateKernel_00449e2c_0044a1bb:
        FXCH st(1)
    stateKernel_00449e2c_0044a1bd:
        FST dword ptr [esp + 0x9c]
    stateKernel_00449e2c_0044a1c4:
        FXCH st(2)
    stateKernel_00449e2c_0044a1c6:
        FST dword ptr [esp + 0xa0]
    stateKernel_00449e2c_0044a1cd:
        FLD dword ptr [esp + 0x8c]
    stateKernel_00449e2c_0044a1d4:
        FSUBR st(0), st(2)
    stateKernel_00449e2c_0044a1d6:
        FLD st(0)
    stateKernel_00449e2c_0044a1d8:
        FXCH st(4)
    stateKernel_00449e2c_0044a1da:
        FSUB dword ptr [esp + 0x90]
    stateKernel_00449e2c_0044a1e1:
        FXCH st(4)
    stateKernel_00449e2c_0044a1e3:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a1e5:
        FLD st(4)
    stateKernel_00449e2c_0044a1e7:
        FXCH st(3)
    stateKernel_00449e2c_0044a1e9:
        FSUB dword ptr [esp + 0x94]
    stateKernel_00449e2c_0044a1f0:
        FXCH st(3)
    stateKernel_00449e2c_0044a1f2:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a1f4:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044a1f6:
        FXCH st(1)
    stateKernel_00449e2c_0044a1f8:
        FST dword ptr [esp + 0xa4]
    stateKernel_00449e2c_0044a1ff:
        FLD st(2)
    stateKernel_00449e2c_0044a201:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a203:
        FXCH st(5)
    stateKernel_00449e2c_0044a205:
        FST dword ptr [esp + 0xa8]
    stateKernel_00449e2c_0044a20c:
        FXCH st(5)
    stateKernel_00449e2c_0044a20e:
        FADDP st(2), st(0)
    stateKernel_00449e2c_0044a210:
        FXCH st(2)
    stateKernel_00449e2c_0044a212:
        FST dword ptr [esp + 0xac]
    stateKernel_00449e2c_0044a219:
        FLD dword ptr [strategyLiteral_008f9f60]
    stateKernel_00449e2c_0044a21f:
        FCOM st(2)
    stateKernel_00449e2c_0044a221:
        FNSTSW ax
    stateKernel_00449e2c_0044a223:
        SAHF
    stateKernel_00449e2c_0044a224:
        JBE stateKernel_00449e2c_0044a228
    stateKernel_00449e2c_0044a226:
        FST st(2)
    stateKernel_00449e2c_0044a228:
        FSTP st(0)
    stateKernel_00449e2c_0044a22a:
        FLD st(1)
    stateKernel_00449e2c_0044a22c:
        FSQRT
    stateKernel_00449e2c_0044a22e:
        FXCH st(2)
    stateKernel_00449e2c_0044a230:
        FST dword ptr [esp + 0xd4]
    stateKernel_00449e2c_0044a237:
        FXCH st(2)
    stateKernel_00449e2c_0044a239:
        FST dword ptr [esp + 0xd0]
    stateKernel_00449e2c_0044a240:
        FCOM dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044a246:
        FNSTSW ax
    stateKernel_00449e2c_0044a248:
        SAHF
    stateKernel_00449e2c_0044a249:
        JE stateKernel_00449e2c_0044acb4
    stateKernel_00449e2c_0044a24f:
        FLD st(3)
    stateKernel_00449e2c_0044a251:
        FDIV st(0), st(1)
    stateKernel_00449e2c_0044a253:
        FLD st(6)
    stateKernel_00449e2c_0044a255:
        FXCH st(1)
    stateKernel_00449e2c_0044a257:
        FSTP dword ptr [esp + 0xb0]
    stateKernel_00449e2c_0044a25e:
        FDIV st(0), st(1)
    stateKernel_00449e2c_0044a260:
        FXCH st(1)
    stateKernel_00449e2c_0044a262:
        FDIVR st(0), st(2)
    stateKernel_00449e2c_0044a264:
        FXCH st(1)
    stateKernel_00449e2c_0044a266:
        FSTP dword ptr [esp + 0xb4]
    stateKernel_00449e2c_0044a26d:
        FSTP dword ptr [esp + 0xb8]
    stateKernel_00449e2c_0044a274:
        FXCH st(1)
    stateKernel_00449e2c_0044a276:
        FDIV st(2), st(0)
    stateKernel_00449e2c_0044a278:
        FDIV st(4), st(0)
    stateKernel_00449e2c_0044a27a:
        FDIVP st(1), st(0)
    stateKernel_00449e2c_0044a27c:
        FXCH st(1)
    stateKernel_00449e2c_0044a27e:
        FSTP dword ptr [esp + 0xbc]
    stateKernel_00449e2c_0044a285:
        XOR ebp, ebp
    stateKernel_00449e2c_0044a287:
        FXCH st(2)
    stateKernel_00449e2c_0044a289:
        FSTP dword ptr [esp + 0xc0]
    stateKernel_00449e2c_0044a290:
        FXCH st(1)
    stateKernel_00449e2c_0044a292:
        FSTP dword ptr [esp + 0xc4]
    stateKernel_00449e2c_0044a299:
        FLD dword ptr [esp + 0xe8]
    stateKernel_00449e2c_0044a2a0:
        FCOM st(1)
    stateKernel_00449e2c_0044a2a2:
        FNSTSW ax
    stateKernel_00449e2c_0044a2a4:
        SAHF
    stateKernel_00449e2c_0044a2a5:
        FXCH st(1)
    stateKernel_00449e2c_0044a2a7:
        JBE stateKernel_00449e2c_0044a2ab
    stateKernel_00449e2c_0044a2a9:
        FST st(1)
    stateKernel_00449e2c_0044a2ab:
        FLD dword ptr [esp + 0xf4]
    stateKernel_00449e2c_0044a2b2:
        FCOM st(1)
    stateKernel_00449e2c_0044a2b4:
        FNSTSW ax
    stateKernel_00449e2c_0044a2b6:
        SAHF
    stateKernel_00449e2c_0044a2b7:
        JB stateKernel_00449e2c_0044a2bb
    stateKernel_00449e2c_0044a2b9:
        FST st(1)
    stateKernel_00449e2c_0044a2bb:
        FSTP st(0)
    stateKernel_00449e2c_0044a2bd:
        FST dword ptr [esp + 0xf4]
    stateKernel_00449e2c_0044a2c4:
        FLD dword ptr [esp + 0x9c]
    stateKernel_00449e2c_0044a2cb:
        FLD dword ptr [esp + 0xec]
    stateKernel_00449e2c_0044a2d2:
        FCOM st(1)
    stateKernel_00449e2c_0044a2d4:
        FNSTSW ax
    stateKernel_00449e2c_0044a2d6:
        SAHF
    stateKernel_00449e2c_0044a2d7:
        FXCH st(1)
    stateKernel_00449e2c_0044a2d9:
        JBE stateKernel_00449e2c_0044a2dd
    stateKernel_00449e2c_0044a2db:
        FST st(1)
    stateKernel_00449e2c_0044a2dd:
        FLD dword ptr [esp + 0xf8]
    stateKernel_00449e2c_0044a2e4:
        FCOM st(1)
    stateKernel_00449e2c_0044a2e6:
        FNSTSW ax
    stateKernel_00449e2c_0044a2e8:
        SAHF
    stateKernel_00449e2c_0044a2e9:
        JB stateKernel_00449e2c_0044a2ed
    stateKernel_00449e2c_0044a2eb:
        FST st(1)
    stateKernel_00449e2c_0044a2ed:
        FSTP st(0)
    stateKernel_00449e2c_0044a2ef:
        FST dword ptr [esp + 0xf8]
    stateKernel_00449e2c_0044a2f6:
        FLD dword ptr [esp + 0xa0]
    stateKernel_00449e2c_0044a2fd:
        FLD dword ptr [esp + 0xf0]
    stateKernel_00449e2c_0044a304:
        FCOM st(1)
    stateKernel_00449e2c_0044a306:
        FNSTSW ax
    stateKernel_00449e2c_0044a308:
        SAHF
    stateKernel_00449e2c_0044a309:
        FXCH st(1)
    stateKernel_00449e2c_0044a30b:
        JBE stateKernel_00449e2c_0044a30f
    stateKernel_00449e2c_0044a30d:
        FST st(1)
    stateKernel_00449e2c_0044a30f:
        FLD dword ptr [esp + 0xfc]
    stateKernel_00449e2c_0044a316:
        FCOM st(1)
    stateKernel_00449e2c_0044a318:
        FNSTSW ax
    stateKernel_00449e2c_0044a31a:
        SAHF
    stateKernel_00449e2c_0044a31b:
        JB stateKernel_00449e2c_0044a31f
    stateKernel_00449e2c_0044a31d:
        FST st(1)
    stateKernel_00449e2c_0044a31f:
        FSTP st(0)
    stateKernel_00449e2c_0044a321:
        FST dword ptr [esp + 0xfc]
    stateKernel_00449e2c_0044a328:
        FLD dword ptr [esp + 0xc8]
    stateKernel_00449e2c_0044a32f:
        FSUB st(6), st(0)
    stateKernel_00449e2c_0044a331:
        FSUB st(4), st(0)
    stateKernel_00449e2c_0044a333:
        FXCH st(6)
    stateKernel_00449e2c_0044a335:
        FSTP dword ptr [esp + 0xe8]
    stateKernel_00449e2c_0044a33c:
        FXCH st(5)
    stateKernel_00449e2c_0044a33e:
        FSUBP st(1), st(0)
    stateKernel_00449e2c_0044a340:
        FXCH st(2)
    stateKernel_00449e2c_0044a342:
        FSTP dword ptr [esp + 0xec]
    stateKernel_00449e2c_0044a349:
        FXCH st(1)
    stateKernel_00449e2c_0044a34b:
        FSTP dword ptr [esp + 0xf0]
    stateKernel_00449e2c_0044a352:
        FLD dword ptr [esp + 0xc8]
    stateKernel_00449e2c_0044a359:
        FADD st(2), st(0)
    stateKernel_00449e2c_0044a35b:
        FADD st(1), st(0)
    stateKernel_00449e2c_0044a35d:
        FXCH st(2)
    stateKernel_00449e2c_0044a35f:
        FSTP dword ptr [esp + 0xf4]
    stateKernel_00449e2c_0044a366:
        FXCH st(1)
    stateKernel_00449e2c_0044a368:
        FADDP st(2), st(0)
    stateKernel_00449e2c_0044a36a:
        FSTP dword ptr [esp + 0xf8]
    stateKernel_00449e2c_0044a371:
        FSTP dword ptr [esp + 0xfc]
    stateKernel_00449e2c_0044a378:
        FLD dword ptr [esp + 0xb0]
    stateKernel_00449e2c_0044a37f:
        FLD st(0)
    stateKernel_00449e2c_0044a381:
        FCHS
    stateKernel_00449e2c_0044a383:
        FLD dword ptr [esp + 0xb4]
    stateKernel_00449e2c_0044a38a:
        FLD st(0)
    stateKernel_00449e2c_0044a38c:
        FCHS
    stateKernel_00449e2c_0044a38e:
        FLD dword ptr [esp + 0xb8]
    stateKernel_00449e2c_0044a395:
        FLD st(0)
    stateKernel_00449e2c_0044a397:
        FCHS
    stateKernel_00449e2c_0044a399:
        FXCH st(4)
    stateKernel_00449e2c_0044a39b:
        FMUL dword ptr [esp + 0x8c]
    stateKernel_00449e2c_0044a3a2:
        FXCH st(2)
    stateKernel_00449e2c_0044a3a4:
        FMUL dword ptr [esp + 0x90]
    stateKernel_00449e2c_0044a3ab:
        FADDP st(2), st(0)
    stateKernel_00449e2c_0044a3ad:
        FXCH st(3)
    stateKernel_00449e2c_0044a3af:
        FMUL dword ptr [esp + 0x94]
    stateKernel_00449e2c_0044a3b6:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044a3b8:
        FSTP dword ptr [esp + 0xe0]
    stateKernel_00449e2c_0044a3bf:
        FLD dword ptr [esp + 0x98]
    stateKernel_00449e2c_0044a3c6:
        FMULP st(3), st(0)
    stateKernel_00449e2c_0044a3c8:
        FLD dword ptr [esp + 0x9c]
    stateKernel_00449e2c_0044a3cf:
        FMULP st(1), st(0)
    stateKernel_00449e2c_0044a3d1:
        FADDP st(2), st(0)
    stateKernel_00449e2c_0044a3d3:
        FLD dword ptr [esp + 0xa0]
    stateKernel_00449e2c_0044a3da:
        FMULP st(1), st(0)
    stateKernel_00449e2c_0044a3dc:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044a3de:
        FSTP dword ptr [esp + 0xe4]
    stateKernel_00449e2c_0044a3e5:
        CALL aiActivePlayerCount
    stateKernel_00449e2c_0044a3ea:
        TEST eax, eax
    stateKernel_00449e2c_0044a3ec:
        JLE stateKernel_00449e2c_0044ac14
    stateKernel_00449e2c_0044a3f2:
        MOV dword ptr [esp], ebx
    stateKernel_00449e2c_0044a3f5:
        MOV ecx, ebp
    stateKernel_00449e2c_0044a3f7:
        CALL aiActivePlayer
    stateKernel_00449e2c_0044a3fc:
        MOV ebx, eax
    stateKernel_00449e2c_0044a3fe:
        TEST ebx, ebx
    stateKernel_00449e2c_0044a400:
        JE stateKernel_00449e2c_0044ac03
    stateKernel_00449e2c_0044a406:
        MOV ecx, ebx
    stateKernel_00449e2c_0044a408:
        CALL aiPlayerVehicle
    stateKernel_00449e2c_0044a40d:
        TEST eax, eax
    stateKernel_00449e2c_0044a40f:
        JE stateKernel_00449e2c_0044ac03
    stateKernel_00449e2c_0044a415:
        MOV ecx, ebx
    stateKernel_00449e2c_0044a417:
        CALL aiPlayerVehicle
    stateKernel_00449e2c_0044a41c:
        MOV edx, dword ptr [edi + 4]
    stateKernel_00449e2c_0044a41f:
        CMP eax, dword ptr [edx + 0xd0]
    stateKernel_00449e2c_0044a425:
        JE stateKernel_00449e2c_0044ac03
    stateKernel_00449e2c_0044a42b:
        MOV ecx, ebx
    stateKernel_00449e2c_0044a42d:
        CALL aiPlayerVehicle
    stateKernel_00449e2c_0044a432:
        MOV ecx, eax
    stateKernel_00449e2c_0044a434:
        FLD dword ptr [strategyLiteral_008f9f64]
    stateKernel_00449e2c_0044a43a:
        MOV edx, dword ptr [ecx + 0x180]
    stateKernel_00449e2c_0044a440:
        FLD dword ptr [ecx + 0x168]
    stateKernel_00449e2c_0044a446:
        FMUL st(0), st(1)
    stateKernel_00449e2c_0044a448:
        FLD dword ptr [ecx + 0x16c]
    stateKernel_00449e2c_0044a44e:
        FMUL st(0), st(2)
    stateKernel_00449e2c_0044a450:
        FLD dword ptr [ecx + 0x170]
    stateKernel_00449e2c_0044a456:
        FMULP st(3), st(0)
    stateKernel_00449e2c_0044a458:
        FLD dword ptr [ecx + 0x180]
    stateKernel_00449e2c_0044a45e:
        FADD st(2), st(0)
    stateKernel_00449e2c_0044a460:
        FST dword ptr [esp + 0x10]
    stateKernel_00449e2c_0044a464:
        FSUBR st(0), st(2)
    stateKernel_00449e2c_0044a466:
        FXCH st(1)
    stateKernel_00449e2c_0044a468:
        FADD dword ptr [ecx + 0x184]
    stateKernel_00449e2c_0044a46e:
        FST dword ptr [esp + 0x1c]
    stateKernel_00449e2c_0044a472:
        FXCH st(3)
    stateKernel_00449e2c_0044a474:
        FADD dword ptr [ecx + 0x188]
    stateKernel_00449e2c_0044a47a:
        MOV dword ptr [esp + 0x100], edx
    stateKernel_00449e2c_0044a481:
        FLD dword ptr [ecx + 0x184]
    stateKernel_00449e2c_0044a487:
        MOV ebx, dword ptr [ecx + 0x184]
    stateKernel_00449e2c_0044a48d:
        FST dword ptr [esp + 8]
    stateKernel_00449e2c_0044a491:
        FSUBR st(0), st(4)
    stateKernel_00449e2c_0044a493:
        MOV dword ptr [esp + 0x104], ebx
    stateKernel_00449e2c_0044a49a:
        MOV edx, dword ptr [ecx + 0x188]
    stateKernel_00449e2c_0044a4a0:
        FLD st(0)
    stateKernel_00449e2c_0044a4a2:
        FLD dword ptr [ecx + 0x188]
    stateKernel_00449e2c_0044a4a8:
        FXCH st(1)
    stateKernel_00449e2c_0044a4aa:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a4ac:
        FXCH st(1)
    stateKernel_00449e2c_0044a4ae:
        FST dword ptr [esp + 0xc]
    stateKernel_00449e2c_0044a4b2:
        FSUBR st(0), st(3)
    stateKernel_00449e2c_0044a4b4:
        MOV dword ptr [esp + 0x108], edx
    stateKernel_00449e2c_0044a4bb:
        MOV edx, 0x41200000
    stateKernel_00449e2c_0044a4c0:
        FLD st(0)
    stateKernel_00449e2c_0044a4c2:
        FXCH st(6)
    stateKernel_00449e2c_0044a4c4:
        FST dword ptr [esp + 0x10c]
    stateKernel_00449e2c_0044a4cb:
        FXCH st(6)
    stateKernel_00449e2c_0044a4cd:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a4cf:
        FXCH st(7)
    stateKernel_00449e2c_0044a4d1:
        FSTP dword ptr [esp + 0x110]
    stateKernel_00449e2c_0044a4d8:
        FLD st(4)
    stateKernel_00449e2c_0044a4da:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a4dc:
        FXCH st(4)
    stateKernel_00449e2c_0044a4de:
        FST dword ptr [esp + 0x114]
    stateKernel_00449e2c_0044a4e5:
        FXCH st(2)
    stateKernel_00449e2c_0044a4e7:
        FADDP st(4), st(0)
    stateKernel_00449e2c_0044a4e9:
        FXCH st(6)
    stateKernel_00449e2c_0044a4eb:
        FADDP st(3), st(0)
    stateKernel_00449e2c_0044a4ed:
        MOV dword ptr [esp + 0x160], edx
    stateKernel_00449e2c_0044a4f4:
        MOV dword ptr [esp + 0x164], 0x42c80000
    stateKernel_00449e2c_0044a4ff:
        FLD dword ptr [strategyLiteral_008f9f60]
    stateKernel_00449e2c_0044a505:
        FCOM st(3)
    stateKernel_00449e2c_0044a507:
        FNSTSW ax
    stateKernel_00449e2c_0044a509:
        SAHF
    stateKernel_00449e2c_0044a50a:
        JBE stateKernel_00449e2c_0044a50e
    stateKernel_00449e2c_0044a50c:
        FST st(3)
    stateKernel_00449e2c_0044a50e:
        FSTP st(0)
    stateKernel_00449e2c_0044a510:
        FXCH st(2)
    stateKernel_00449e2c_0044a512:
        FST dword ptr [esp + 0x16c]
    stateKernel_00449e2c_0044a519:
        FSQRT
    stateKernel_00449e2c_0044a51b:
        FST dword ptr [esp + 0x168]
    stateKernel_00449e2c_0044a522:
        FCOM dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044a528:
        FNSTSW ax
    stateKernel_00449e2c_0044a52a:
        SAHF
    stateKernel_00449e2c_0044a52b:
        JE stateKernel_00449e2c_0044ac77
    stateKernel_00449e2c_0044a531:
        FDIV st(3), st(0)
    stateKernel_00449e2c_0044a533:
        FDIV st(1), st(0)
    stateKernel_00449e2c_0044a535:
        FDIVP st(5), st(0)
    stateKernel_00449e2c_0044a537:
        FXCH st(2)
    stateKernel_00449e2c_0044a539:
        FST dword ptr [esp + 0x118]
    stateKernel_00449e2c_0044a540:
        FXCH st(2)
    stateKernel_00449e2c_0044a542:
        FST dword ptr [esp + 0x11c]
    stateKernel_00449e2c_0044a549:
        FXCH st(4)
    stateKernel_00449e2c_0044a54b:
        FST dword ptr [esp + 0x120]
    stateKernel_00449e2c_0044a552:
        FXCH st(4)
    stateKernel_00449e2c_0044a554:
        FXCH st(1)
    stateKernel_00449e2c_0044a556:
        FXCH st(4)
    stateKernel_00449e2c_0044a558:
        FLD st(2)
    stateKernel_00449e2c_0044a55a:
        FCHS
    stateKernel_00449e2c_0044a55c:
        FLD st(2)
    stateKernel_00449e2c_0044a55e:
        FCHS
    stateKernel_00449e2c_0044a560:
        FLD st(2)
    stateKernel_00449e2c_0044a562:
        FCHS
    stateKernel_00449e2c_0044a564:
        FXCH st(2)
    stateKernel_00449e2c_0044a566:
        FMUL dword ptr [esp + 0x10]
    stateKernel_00449e2c_0044a56a:
        FXCH st(6)
    stateKernel_00449e2c_0044a56c:
        FMULP st(5), st(0)
    stateKernel_00449e2c_0044a56e:
        FXCH st(6)
    stateKernel_00449e2c_0044a570:
        FMULP st(2), st(0)
    stateKernel_00449e2c_0044a572:
        FXCH st(5)
    stateKernel_00449e2c_0044a574:
        FMUL dword ptr [esp + 8]
    stateKernel_00449e2c_0044a578:
        FADDP st(4), st(0)
    stateKernel_00449e2c_0044a57a:
        FXCH st(4)
    stateKernel_00449e2c_0044a57c:
        FMUL dword ptr [esp + 0xc]
    stateKernel_00449e2c_0044a580:
        FADDP st(3), st(0)
    stateKernel_00449e2c_0044a582:
        FXCH st(2)
    stateKernel_00449e2c_0044a584:
        FSTP dword ptr [esp + 0x170]
    stateKernel_00449e2c_0044a58b:
        FXCH st(1)
    stateKernel_00449e2c_0044a58d:
        FMUL dword ptr [esp + 0x1c]
    stateKernel_00449e2c_0044a591:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044a593:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044a595:
        FSTP dword ptr [esp + 0x174]
    stateKernel_00449e2c_0044a59c:
        FLD dword ptr [ecx + 0x168]
    stateKernel_00449e2c_0044a5a2:
        FLD dword ptr [strategyLiteral_008f9f64]
    stateKernel_00449e2c_0044a5a8:
        FMUL st(1), st(0)
    stateKernel_00449e2c_0044a5aa:
        FLD dword ptr [ecx + 0x16c]
    stateKernel_00449e2c_0044a5b0:
        FMUL st(0), st(1)
    stateKernel_00449e2c_0044a5b2:
        FLD dword ptr [ecx + 0x170]
    stateKernel_00449e2c_0044a5b8:
        FMULP st(2), st(0)
    stateKernel_00449e2c_0044a5ba:
        FXCH st(2)
    stateKernel_00449e2c_0044a5bc:
        FADD dword ptr [ecx + 0x180]
    stateKernel_00449e2c_0044a5c2:
        FXCH st(2)
    stateKernel_00449e2c_0044a5c4:
        FADD dword ptr [ecx + 0x184]
    stateKernel_00449e2c_0044a5ca:
        FXCH st(1)
    stateKernel_00449e2c_0044a5cc:
        FADD dword ptr [ecx + 0x188]
    stateKernel_00449e2c_0044a5d2:
        MOV dword ptr [esp + 0x160], edx
    stateKernel_00449e2c_0044a5d9:
        MOV dword ptr [esp + 0x164], 0x42c80000
    stateKernel_00449e2c_0044a5e4:
        MOV edx, dword ptr [ecx + 0x180]
    stateKernel_00449e2c_0044a5ea:
        MOV dword ptr [esp + 0x124], edx
    stateKernel_00449e2c_0044a5f1:
        MOV ebx, dword ptr [ecx + 0x184]
    stateKernel_00449e2c_0044a5f7:
        MOV dword ptr [esp + 0x128], ebx
    stateKernel_00449e2c_0044a5fe:
        MOV eax, dword ptr [ecx + 0x188]
    stateKernel_00449e2c_0044a604:
        MOV dword ptr [esp + 0x12c], eax
    stateKernel_00449e2c_0044a60b:
        MOV dword ptr [esp + 0x18c], edx
    stateKernel_00449e2c_0044a612:
        MOV eax, dword ptr [esp + 0x128]
    stateKernel_00449e2c_0044a619:
        MOV dword ptr [esp + 0x190], eax
    stateKernel_00449e2c_0044a620:
        MOV ebx, dword ptr [esp + 0x12c]
    stateKernel_00449e2c_0044a627:
        MOV dword ptr [esp + 0x194], ebx
    stateKernel_00449e2c_0044a62e:
        MOV dword ptr [esp + 0x180], edx
    stateKernel_00449e2c_0044a635:
        MOV dword ptr [esp + 0x184], eax
    stateKernel_00449e2c_0044a63c:
        MOV dword ptr [esp + 0x188], ebx
    stateKernel_00449e2c_0044a643:
        FXCH st(2)
    stateKernel_00449e2c_0044a645:
        FST dword ptr [esp + 0x130]
    stateKernel_00449e2c_0044a64c:
        FXCH st(1)
    stateKernel_00449e2c_0044a64e:
        FST dword ptr [esp + 0x134]
    stateKernel_00449e2c_0044a655:
        FXCH st(2)
    stateKernel_00449e2c_0044a657:
        FST dword ptr [esp + 0x138]
    stateKernel_00449e2c_0044a65e:
        FLD dword ptr [esp + 0x124]
    stateKernel_00449e2c_0044a665:
        FSUBR st(0), st(2)
    stateKernel_00449e2c_0044a667:
        FLD st(0)
    stateKernel_00449e2c_0044a669:
        FXCH st(4)
    stateKernel_00449e2c_0044a66b:
        FSUB dword ptr [esp + 0x128]
    stateKernel_00449e2c_0044a672:
        FXCH st(4)
    stateKernel_00449e2c_0044a674:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a676:
        FLD st(4)
    stateKernel_00449e2c_0044a678:
        FXCH st(3)
    stateKernel_00449e2c_0044a67a:
        FSUB dword ptr [esp + 0x12c]
    stateKernel_00449e2c_0044a681:
        FXCH st(3)
    stateKernel_00449e2c_0044a683:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a685:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044a687:
        FXCH st(1)
    stateKernel_00449e2c_0044a689:
        FST dword ptr [esp + 0x13c]
    stateKernel_00449e2c_0044a690:
        FLD st(2)
    stateKernel_00449e2c_0044a692:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a694:
        FXCH st(5)
    stateKernel_00449e2c_0044a696:
        FST dword ptr [esp + 0x140]
    stateKernel_00449e2c_0044a69d:
        FXCH st(5)
    stateKernel_00449e2c_0044a69f:
        FADDP st(2), st(0)
    stateKernel_00449e2c_0044a6a1:
        FXCH st(2)
    stateKernel_00449e2c_0044a6a3:
        FST dword ptr [esp + 0x144]
    stateKernel_00449e2c_0044a6aa:
        FLD dword ptr [strategyLiteral_008f9f60]
    stateKernel_00449e2c_0044a6b0:
        FCOM st(2)
    stateKernel_00449e2c_0044a6b2:
        FNSTSW ax
    stateKernel_00449e2c_0044a6b4:
        SAHF
    stateKernel_00449e2c_0044a6b5:
        JBE stateKernel_00449e2c_0044a6b9
    stateKernel_00449e2c_0044a6b7:
        FST st(2)
    stateKernel_00449e2c_0044a6b9:
        FSTP st(0)
    stateKernel_00449e2c_0044a6bb:
        FLD st(1)
    stateKernel_00449e2c_0044a6bd:
        FSQRT
    stateKernel_00449e2c_0044a6bf:
        FXCH st(2)
    stateKernel_00449e2c_0044a6c1:
        FST dword ptr [esp + 0x16c]
    stateKernel_00449e2c_0044a6c8:
        FXCH st(2)
    stateKernel_00449e2c_0044a6ca:
        FST dword ptr [esp + 0x168]
    stateKernel_00449e2c_0044a6d1:
        FCOM dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044a6d7:
        FNSTSW ax
    stateKernel_00449e2c_0044a6d9:
        SAHF
    stateKernel_00449e2c_0044a6da:
        JE stateKernel_00449e2c_0044ac52
    stateKernel_00449e2c_0044a6e0:
        FLD st(3)
    stateKernel_00449e2c_0044a6e2:
        FDIV st(0), st(1)
    stateKernel_00449e2c_0044a6e4:
        FLD st(6)
    stateKernel_00449e2c_0044a6e6:
        FXCH st(1)
    stateKernel_00449e2c_0044a6e8:
        FSTP dword ptr [esp + 0x148]
    stateKernel_00449e2c_0044a6ef:
        FDIV st(0), st(1)
    stateKernel_00449e2c_0044a6f1:
        FXCH st(1)
    stateKernel_00449e2c_0044a6f3:
        FDIVR st(0), st(2)
    stateKernel_00449e2c_0044a6f5:
        FXCH st(1)
    stateKernel_00449e2c_0044a6f7:
        FSTP dword ptr [esp + 0x14c]
    stateKernel_00449e2c_0044a6fe:
        FSTP dword ptr [esp + 0x150]
    stateKernel_00449e2c_0044a705:
        FXCH st(1)
    stateKernel_00449e2c_0044a707:
        FDIV st(2), st(0)
    stateKernel_00449e2c_0044a709:
        FDIV st(4), st(0)
    stateKernel_00449e2c_0044a70b:
        FDIVP st(1), st(0)
    stateKernel_00449e2c_0044a70d:
        FXCH st(1)
    stateKernel_00449e2c_0044a70f:
        FSTP dword ptr [esp + 0x154]
    stateKernel_00449e2c_0044a716:
        FXCH st(2)
    stateKernel_00449e2c_0044a718:
        FSTP dword ptr [esp + 0x158]
    stateKernel_00449e2c_0044a71f:
        FXCH st(1)
    stateKernel_00449e2c_0044a721:
        FSTP dword ptr [esp + 0x15c]
    stateKernel_00449e2c_0044a728:
        FLD dword ptr [esp + 0x180]
    stateKernel_00449e2c_0044a72f:
        FCOM st(1)
    stateKernel_00449e2c_0044a731:
        FNSTSW ax
    stateKernel_00449e2c_0044a733:
        SAHF
    stateKernel_00449e2c_0044a734:
        FXCH st(1)
    stateKernel_00449e2c_0044a736:
        JBE stateKernel_00449e2c_0044a73a
    stateKernel_00449e2c_0044a738:
        FST st(1)
    stateKernel_00449e2c_0044a73a:
        FLD dword ptr [esp + 0x18c]
    stateKernel_00449e2c_0044a741:
        FCOM st(1)
    stateKernel_00449e2c_0044a743:
        FNSTSW ax
    stateKernel_00449e2c_0044a745:
        SAHF
    stateKernel_00449e2c_0044a746:
        JB stateKernel_00449e2c_0044a74a
    stateKernel_00449e2c_0044a748:
        FST st(1)
    stateKernel_00449e2c_0044a74a:
        FSTP st(0)
    stateKernel_00449e2c_0044a74c:
        FST dword ptr [esp + 0x18c]
    stateKernel_00449e2c_0044a753:
        FLD dword ptr [esp + 0x134]
    stateKernel_00449e2c_0044a75a:
        FLD dword ptr [esp + 0x184]
    stateKernel_00449e2c_0044a761:
        FCOM st(1)
    stateKernel_00449e2c_0044a763:
        FNSTSW ax
    stateKernel_00449e2c_0044a765:
        SAHF
    stateKernel_00449e2c_0044a766:
        FXCH st(1)
    stateKernel_00449e2c_0044a768:
        JBE stateKernel_00449e2c_0044a76c
    stateKernel_00449e2c_0044a76a:
        FST st(1)
    stateKernel_00449e2c_0044a76c:
        FLD dword ptr [esp + 0x190]
    stateKernel_00449e2c_0044a773:
        FCOM st(1)
    stateKernel_00449e2c_0044a775:
        FNSTSW ax
    stateKernel_00449e2c_0044a777:
        SAHF
    stateKernel_00449e2c_0044a778:
        JB stateKernel_00449e2c_0044a77c
    stateKernel_00449e2c_0044a77a:
        FST st(1)
    stateKernel_00449e2c_0044a77c:
        FSTP st(0)
    stateKernel_00449e2c_0044a77e:
        FST dword ptr [esp + 0x190]
    stateKernel_00449e2c_0044a785:
        FLD dword ptr [esp + 0x138]
    stateKernel_00449e2c_0044a78c:
        FLD dword ptr [esp + 0x188]
    stateKernel_00449e2c_0044a793:
        FCOM st(1)
    stateKernel_00449e2c_0044a795:
        FNSTSW ax
    stateKernel_00449e2c_0044a797:
        SAHF
    stateKernel_00449e2c_0044a798:
        FXCH st(1)
    stateKernel_00449e2c_0044a79a:
        JBE stateKernel_00449e2c_0044a79e
    stateKernel_00449e2c_0044a79c:
        FST st(1)
    stateKernel_00449e2c_0044a79e:
        FLD dword ptr [esp + 0x194]
    stateKernel_00449e2c_0044a7a5:
        FCOM st(1)
    stateKernel_00449e2c_0044a7a7:
        FNSTSW ax
    stateKernel_00449e2c_0044a7a9:
        SAHF
    stateKernel_00449e2c_0044a7aa:
        JB stateKernel_00449e2c_0044a7ae
    stateKernel_00449e2c_0044a7ac:
        FST st(1)
    stateKernel_00449e2c_0044a7ae:
        FSTP st(0)
    stateKernel_00449e2c_0044a7b0:
        FST dword ptr [esp + 0x194]
    stateKernel_00449e2c_0044a7b7:
        FXCH st(5)
    stateKernel_00449e2c_0044a7b9:
        FSUB dword ptr [esp + 0x160]
    stateKernel_00449e2c_0044a7c0:
        FST dword ptr [esp + 0x20]
    stateKernel_00449e2c_0044a7c4:
        FSTP dword ptr [esp + 0x180]
    stateKernel_00449e2c_0044a7cb:
        FXCH st(2)
    stateKernel_00449e2c_0044a7cd:
        FSUB dword ptr [esp + 0x160]
    stateKernel_00449e2c_0044a7d4:
        FSTP dword ptr [esp + 0x184]
    stateKernel_00449e2c_0044a7db:
        FXCH st(1)
    stateKernel_00449e2c_0044a7dd:
        FSUB dword ptr [esp + 0x160]
    stateKernel_00449e2c_0044a7e4:
        FSTP dword ptr [esp + 0x188]
    stateKernel_00449e2c_0044a7eb:
        FLD dword ptr [esp + 0x160]
    stateKernel_00449e2c_0044a7f2:
        FADD st(2), st(0)
    stateKernel_00449e2c_0044a7f4:
        FADD st(1), st(0)
    stateKernel_00449e2c_0044a7f6:
        FADDP st(3), st(0)
    stateKernel_00449e2c_0044a7f8:
        FXCH st(1)
    stateKernel_00449e2c_0044a7fa:
        FSTP dword ptr [esp + 0x18c]
    stateKernel_00449e2c_0044a801:
        FSTP dword ptr [esp + 0x190]
    stateKernel_00449e2c_0044a808:
        FSTP dword ptr [esp + 0x194]
    stateKernel_00449e2c_0044a80f:
        FLD dword ptr [esp + 0x148]
    stateKernel_00449e2c_0044a816:
        FLD st(0)
    stateKernel_00449e2c_0044a818:
        FCHS
    stateKernel_00449e2c_0044a81a:
        FLD dword ptr [esp + 0x14c]
    stateKernel_00449e2c_0044a821:
        FLD st(0)
    stateKernel_00449e2c_0044a823:
        FCHS
    stateKernel_00449e2c_0044a825:
        FLD dword ptr [esp + 0x150]
    stateKernel_00449e2c_0044a82c:
        FCHS
    stateKernel_00449e2c_0044a82e:
        FLD dword ptr [esp + 0x124]
    stateKernel_00449e2c_0044a835:
        FMUL st(4), st(0)
    stateKernel_00449e2c_0044a837:
        FSTP dword ptr [esp + 8]
    stateKernel_00449e2c_0044a83b:
        FLD dword ptr [esp + 0x128]
    stateKernel_00449e2c_0044a842:
        FST dword ptr [esp + 0x18]
    stateKernel_00449e2c_0044a846:
        FMULP st(2), st(0)
    stateKernel_00449e2c_0044a848:
        FXCH st(1)
    stateKernel_00449e2c_0044a84a:
        FADDP st(3), st(0)
    stateKernel_00449e2c_0044a84c:
        FLD dword ptr [esp + 0x12c]
    stateKernel_00449e2c_0044a853:
        FMUL st(1), st(0)
    stateKernel_00449e2c_0044a855:
        FXCH st(1)
    stateKernel_00449e2c_0044a857:
        FADDP st(3), st(0)
    stateKernel_00449e2c_0044a859:
        FXCH st(2)
    stateKernel_00449e2c_0044a85b:
        FSTP dword ptr [esp + 0x178]
    stateKernel_00449e2c_0044a862:
        FLD dword ptr [esp + 0x130]
    stateKernel_00449e2c_0044a869:
        FMUL st(0), st(3)
    stateKernel_00449e2c_0044a86b:
        FLD dword ptr [esp + 0x134]
    stateKernel_00449e2c_0044a872:
        FMUL st(0), st(2)
    stateKernel_00449e2c_0044a874:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044a876:
        FLD dword ptr [esp + 0x138]
    stateKernel_00449e2c_0044a87d:
        FLD dword ptr [esp + 0x150]
    stateKernel_00449e2c_0044a884:
        FMUL st(1), st(0)
    stateKernel_00449e2c_0044a886:
        FXCH st(1)
    stateKernel_00449e2c_0044a888:
        FADDP st(2), st(0)
    stateKernel_00449e2c_0044a88a:
        FXCH st(1)
    stateKernel_00449e2c_0044a88c:
        FSTP dword ptr [esp + 0x17c]
    stateKernel_00449e2c_0044a893:
        FLD dword ptr [esp + 0x18c]
    stateKernel_00449e2c_0044a89a:
        FLD dword ptr [esp + 0x20]
    stateKernel_00449e2c_0044a89e:
        FCOM st(1)
    stateKernel_00449e2c_0044a8a0:
        FNSTSW ax
    stateKernel_00449e2c_0044a8a2:
        SAHF
    stateKernel_00449e2c_0044a8a3:
        JA stateKernel_00449e2c_0044a8cb
    stateKernel_00449e2c_0044a8a5:
        FLD dword ptr [esp + 0x184]
    stateKernel_00449e2c_0044a8ac:
        FCOMP dword ptr [esp + 0x190]
    stateKernel_00449e2c_0044a8b3:
        FNSTSW ax
    stateKernel_00449e2c_0044a8b5:
        SAHF
    stateKernel_00449e2c_0044a8b6:
        JA stateKernel_00449e2c_0044a8cb
    stateKernel_00449e2c_0044a8b8:
        FLD dword ptr [esp + 0x188]
    stateKernel_00449e2c_0044a8bf:
        FCOMP dword ptr [esp + 0x194]
    stateKernel_00449e2c_0044a8c6:
        FNSTSW ax
    stateKernel_00449e2c_0044a8c8:
        SAHF
    stateKernel_00449e2c_0044a8c9:
        JBE stateKernel_00449e2c_0044a8d2
    stateKernel_00449e2c_0044a8cb:
        MOV eax, 1
    stateKernel_00449e2c_0044a8d0:
        JMP stateKernel_00449e2c_0044a8d4
    stateKernel_00449e2c_0044a8d2:
        XOR eax, eax
    stateKernel_00449e2c_0044a8d4:
        TEST eax, eax
    stateKernel_00449e2c_0044a8d6:
        JNE stateKernel_00449e2c_0044a961
    stateKernel_00449e2c_0044a8dc:
        FCOMP dword ptr [esp + 0xf4]
    stateKernel_00449e2c_0044a8e3:
        FNSTSW ax
    stateKernel_00449e2c_0044a8e5:
        SAHF
    stateKernel_00449e2c_0044a8e6:
        JA stateKernel_00449e2c_0044a95b
    stateKernel_00449e2c_0044a8e8:
        FCOMP dword ptr [esp + 0xe8]
    stateKernel_00449e2c_0044a8ef:
        FNSTSW ax
    stateKernel_00449e2c_0044a8f1:
        SAHF
    stateKernel_00449e2c_0044a8f2:
        JB stateKernel_00449e2c_0044a957
    stateKernel_00449e2c_0044a8f4:
        FLD dword ptr [esp + 0x184]
    stateKernel_00449e2c_0044a8fb:
        FCOMP dword ptr [esp + 0xf8]
    stateKernel_00449e2c_0044a902:
        FNSTSW ax
    stateKernel_00449e2c_0044a904:
        SAHF
    stateKernel_00449e2c_0044a905:
        JA stateKernel_00449e2c_0044a953
    stateKernel_00449e2c_0044a907:
        FLD dword ptr [esp + 0x190]
    stateKernel_00449e2c_0044a90e:
        FCOMP dword ptr [esp + 0xec]
    stateKernel_00449e2c_0044a915:
        FNSTSW ax
    stateKernel_00449e2c_0044a917:
        SAHF
    stateKernel_00449e2c_0044a918:
        JB stateKernel_00449e2c_0044a94f
    stateKernel_00449e2c_0044a91a:
        FLD dword ptr [esp + 0x188]
    stateKernel_00449e2c_0044a921:
        FCOMP dword ptr [esp + 0xfc]
    stateKernel_00449e2c_0044a928:
        FNSTSW ax
    stateKernel_00449e2c_0044a92a:
        SAHF
    stateKernel_00449e2c_0044a92b:
        JA stateKernel_00449e2c_0044a94b
    stateKernel_00449e2c_0044a92d:
        FLD dword ptr [esp + 0x194]
    stateKernel_00449e2c_0044a934:
        FCOMP dword ptr [esp + 0xf0]
    stateKernel_00449e2c_0044a93b:
        FNSTSW ax
    stateKernel_00449e2c_0044a93d:
        SAHF
    stateKernel_00449e2c_0044a93e:
        JAE stateKernel_00449e2c_0044a944
    stateKernel_00449e2c_0044a940:
        XOR eax, eax
    stateKernel_00449e2c_0044a942:
        JMP stateKernel_00449e2c_0044a967
    stateKernel_00449e2c_0044a944:
        MOV eax, 1
    stateKernel_00449e2c_0044a949:
        JMP stateKernel_00449e2c_0044a967
    stateKernel_00449e2c_0044a94b:
        XOR eax, eax
    stateKernel_00449e2c_0044a94d:
        JMP stateKernel_00449e2c_0044a967
    stateKernel_00449e2c_0044a94f:
        XOR eax, eax
    stateKernel_00449e2c_0044a951:
        JMP stateKernel_00449e2c_0044a967
    stateKernel_00449e2c_0044a953:
        XOR eax, eax
    stateKernel_00449e2c_0044a955:
        JMP stateKernel_00449e2c_0044a967
    stateKernel_00449e2c_0044a957:
        XOR eax, eax
    stateKernel_00449e2c_0044a959:
        JMP stateKernel_00449e2c_0044a967
    stateKernel_00449e2c_0044a95b:
        FSTP st(0)
    stateKernel_00449e2c_0044a95d:
        XOR eax, eax
    stateKernel_00449e2c_0044a95f:
        JMP stateKernel_00449e2c_0044a967
    stateKernel_00449e2c_0044a961:
        FSTP st(0)
    stateKernel_00449e2c_0044a963:
        FSTP st(0)
    stateKernel_00449e2c_0044a965:
        XOR eax, eax
    stateKernel_00449e2c_0044a967:
        TEST eax, eax
    stateKernel_00449e2c_0044a969:
        JNE stateKernel_00449e2c_0044a97a
    stateKernel_00449e2c_0044a96b:
        FSTP st(2)
    stateKernel_00449e2c_0044a96d:
        FSTP st(0)
    stateKernel_00449e2c_0044a96f:
        FSTP st(0)
    stateKernel_00449e2c_0044a971:
        FSTP st(0)
    stateKernel_00449e2c_0044a973:
        XOR eax, eax
    stateKernel_00449e2c_0044a975:
        JMP stateKernel_00449e2c_0044abfe
    stateKernel_00449e2c_0044a97a:
        FST dword ptr [esp + 0x24]
    stateKernel_00449e2c_0044a97e:
        FLD st(3)
    stateKernel_00449e2c_0044a980:
        FXCH st(2)
    stateKernel_00449e2c_0044a982:
        FST dword ptr [esp + 0x28]
    stateKernel_00449e2c_0044a986:
        FXCH st(3)
    stateKernel_00449e2c_0044a988:
        FST dword ptr [esp + 0x2c]
    stateKernel_00449e2c_0044a98c:
        FLD dword ptr [esp + 0xb0]
    stateKernel_00449e2c_0044a993:
        FMUL st(3), st(0)
    stateKernel_00449e2c_0044a995:
        FSTP dword ptr [esp + 0xc]
    stateKernel_00449e2c_0044a999:
        FLD st(3)
    stateKernel_00449e2c_0044a99b:
        FLD dword ptr [esp + 0xb4]
    stateKernel_00449e2c_0044a9a2:
        FMUL st(1), st(0)
    stateKernel_00449e2c_0044a9a4:
        FXCH st(1)
    stateKernel_00449e2c_0044a9a6:
        FADDP st(4), st(0)
    stateKernel_00449e2c_0044a9a8:
        FST dword ptr [esp + 0x10]
    stateKernel_00449e2c_0044a9ac:
        FLD st(2)
    stateKernel_00449e2c_0044a9ae:
        FLD dword ptr [esp + 0xb8]
    stateKernel_00449e2c_0044a9b5:
        FMUL st(1), st(0)
    stateKernel_00449e2c_0044a9b7:
        FXCH st(1)
    stateKernel_00449e2c_0044a9b9:
        FADDP st(5), st(0)
    stateKernel_00449e2c_0044a9bb:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_00449e2c_0044a9bf:
        FXCH st(3)
    stateKernel_00449e2c_0044a9c1:
        FMUL st(4), st(0)
    stateKernel_00449e2c_0044a9c3:
        FMUL st(2), st(0)
    stateKernel_00449e2c_0044a9c5:
        FLD dword ptr [esp + 8]
    stateKernel_00449e2c_0044a9c9:
        FXCH st(4)
    stateKernel_00449e2c_0044a9cb:
        FSUBRP st(5), st(0)
    stateKernel_00449e2c_0044a9cd:
        FXCH st(3)
    stateKernel_00449e2c_0044a9cf:
        FSUB dword ptr [esp + 0x8c]
    stateKernel_00449e2c_0044a9d6:
        FSTP dword ptr [esp + 0x30]
    stateKernel_00449e2c_0044a9da:
        FLD dword ptr [esp + 0x90]
    stateKernel_00449e2c_0044a9e1:
        FST dword ptr [esp + 0x20]
    stateKernel_00449e2c_0044a9e5:
        FLD dword ptr [esp + 0x18]
    stateKernel_00449e2c_0044a9e9:
        FSUBRP st(1), st(0)
    stateKernel_00449e2c_0044a9eb:
        FLD st(5)
    stateKernel_00449e2c_0044a9ed:
        FXCH st(1)
    stateKernel_00449e2c_0044a9ef:
        FSTP dword ptr [esp + 0x14]
    stateKernel_00449e2c_0044a9f3:
        FMUL st(0), st(3)
    stateKernel_00449e2c_0044a9f5:
        FXCH st(3)
    stateKernel_00449e2c_0044a9f7:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044a9f9:
        FXCH st(1)
    stateKernel_00449e2c_0044a9fb:
        FSUB dword ptr [esp + 0x94]
    stateKernel_00449e2c_0044aa02:
        FXCH st(3)
    stateKernel_00449e2c_0044aa04:
        FSUBR dword ptr [esp + 0xb0]
    stateKernel_00449e2c_0044aa0b:
        FSTP dword ptr [esp + 0x34]
    stateKernel_00449e2c_0044aa0f:
        FXCH st(1)
    stateKernel_00449e2c_0044aa11:
        FSUBR dword ptr [esp + 0xb8]
    stateKernel_00449e2c_0044aa18:
        FLD dword ptr [esp + 0x30]
    stateKernel_00449e2c_0044aa1c:
        FXCH st(1)
    stateKernel_00449e2c_0044aa1e:
        FMULP st(3), st(0)
    stateKernel_00449e2c_0044aa20:
        FMUL dword ptr [esp + 0x34]
    stateKernel_00449e2c_0044aa24:
        FLD dword ptr [esp + 0x14]
    stateKernel_00449e2c_0044aa28:
        FMULP st(4), st(0)
    stateKernel_00449e2c_0044aa2a:
        FADDP st(3), st(0)
    stateKernel_00449e2c_0044aa2c:
        FXCH st(1)
    stateKernel_00449e2c_0044aa2e:
        FADDP st(2), st(0)
    stateKernel_00449e2c_0044aa30:
        FSUBR dword ptr [strategyLiteral_008f9f64]
    stateKernel_00449e2c_0044aa36:
        FST dword ptr [esp + 4]
    stateKernel_00449e2c_0044aa3a:
        FCOMP dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044aa40:
        FNSTSW ax
    stateKernel_00449e2c_0044aa42:
        SAHF
    stateKernel_00449e2c_0044aa43:
        FLD dword ptr [esp + 0x8c]
    stateKernel_00449e2c_0044aa4a:
        FLD dword ptr [esp + 0x2c]
    stateKernel_00449e2c_0044aa4e:
        FLD dword ptr [esp + 0x94]
    stateKernel_00449e2c_0044aa55:
        FLD dword ptr [esp + 0x28]
    stateKernel_00449e2c_0044aa59:
        FLD dword ptr [esp + 0x24]
    stateKernel_00449e2c_0044aa5d:
        JE stateKernel_00449e2c_0044ac45
    stateKernel_00449e2c_0044aa63:
        FXCH st(5)
    stateKernel_00449e2c_0044aa65:
        FDIV dword ptr [esp + 4]
    stateKernel_00449e2c_0044aa69:
        FCOM dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044aa6f:
        FNSTSW ax
    stateKernel_00449e2c_0044aa71:
        SAHF
    stateKernel_00449e2c_0044aa72:
        JAE stateKernel_00449e2c_0044aa82
    stateKernel_00449e2c_0044aa74:
        FSTP st(0)
    stateKernel_00449e2c_0044aa76:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044aa7c:
        FSTP dword ptr [esp + 0x14]
    stateKernel_00449e2c_0044aa80:
        JMP stateKernel_00449e2c_0044aa9a
    stateKernel_00449e2c_0044aa82:
        FLD dword ptr [esp + 0xd0]
    stateKernel_00449e2c_0044aa89:
        FCOM st(1)
    stateKernel_00449e2c_0044aa8b:
        FNSTSW ax
    stateKernel_00449e2c_0044aa8d:
        SAHF
    stateKernel_00449e2c_0044aa8e:
        FXCH st(1)
    stateKernel_00449e2c_0044aa90:
        JB stateKernel_00449e2c_0044aa94
    stateKernel_00449e2c_0044aa92:
        FST st(1)
    stateKernel_00449e2c_0044aa94:
        FSTP st(0)
    stateKernel_00449e2c_0044aa96:
        FSTP dword ptr [esp + 0x14]
    stateKernel_00449e2c_0044aa9a:
        FXCH st(4)
    stateKernel_00449e2c_0044aa9c:
        FSTP dword ptr [esp + 0x24]
    stateKernel_00449e2c_0044aaa0:
        FLD dword ptr [esp + 0xc]
    stateKernel_00449e2c_0044aaa4:
        FLD dword ptr [esp + 0x14]
    stateKernel_00449e2c_0044aaa8:
        FMUL st(1), st(0)
    stateKernel_00449e2c_0044aaaa:
        FXCH st(1)
    stateKernel_00449e2c_0044aaac:
        FADD st(0), st(4)
    stateKernel_00449e2c_0044aaae:
        FLD dword ptr [esp + 0x10]
    stateKernel_00449e2c_0044aab2:
        FMUL st(0), st(2)
    stateKernel_00449e2c_0044aab4:
        FXCH st(2)
    stateKernel_00449e2c_0044aab6:
        FMUL dword ptr [esp + 0x1c]
    stateKernel_00449e2c_0044aaba:
        FADD st(0), st(3)
    stateKernel_00449e2c_0044aabc:
        FSUB st(0), st(4)
    stateKernel_00449e2c_0044aabe:
        FXCH st(2)
    stateKernel_00449e2c_0044aac0:
        FADD dword ptr [esp + 0x20]
    stateKernel_00449e2c_0044aac4:
        FXCH st(1)
    stateKernel_00449e2c_0044aac6:
        FSUB dword ptr [esp + 8]
    stateKernel_00449e2c_0044aaca:
        FXCH st(1)
    stateKernel_00449e2c_0044aacc:
        FSUB dword ptr [esp + 0x18]
    stateKernel_00449e2c_0044aad0:
        FXCH st(1)
    stateKernel_00449e2c_0044aad2:
        FMUL st(0), st(7)
    stateKernel_00449e2c_0044aad4:
        FXCH st(1)
    stateKernel_00449e2c_0044aad6:
        FMUL st(0), st(6)
    stateKernel_00449e2c_0044aad8:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044aada:
        FLD dword ptr [esp + 0x24]
    stateKernel_00449e2c_0044aade:
        FMUL st(2), st(0)
    stateKernel_00449e2c_0044aae0:
        FXCH st(2)
    stateKernel_00449e2c_0044aae2:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044aae4:
        FST dword ptr [esp + 4]
    stateKernel_00449e2c_0044aae8:
        FCOMP dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044aaee:
        FNSTSW ax
    stateKernel_00449e2c_0044aaf0:
        SAHF
    stateKernel_00449e2c_0044aaf1:
        JAE stateKernel_00449e2c_0044aafb
    stateKernel_00449e2c_0044aaf3:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044aaf9:
        JMP stateKernel_00449e2c_0044ab11
    stateKernel_00449e2c_0044aafb:
        FLD dword ptr [esp + 0x168]
    stateKernel_00449e2c_0044ab02:
        FLD dword ptr [esp + 4]
    stateKernel_00449e2c_0044ab06:
        FCOM st(1)
    stateKernel_00449e2c_0044ab08:
        FNSTSW ax
    stateKernel_00449e2c_0044ab0a:
        SAHF
    stateKernel_00449e2c_0044ab0b:
        JA stateKernel_00449e2c_0044ab0f
    stateKernel_00449e2c_0044ab0d:
        FST st(1)
    stateKernel_00449e2c_0044ab0f:
        FSTP st(0)
    stateKernel_00449e2c_0044ab11:
        FMUL st(6), st(0)
    stateKernel_00449e2c_0044ab13:
        FMUL st(5), st(0)
    stateKernel_00449e2c_0044ab15:
        FMULP st(1), st(0)
    stateKernel_00449e2c_0044ab17:
        FXCH st(4)
    stateKernel_00449e2c_0044ab19:
        FST dword ptr [esp + 0x28]
    stateKernel_00449e2c_0044ab1d:
        FLD dword ptr [esp + 8]
    stateKernel_00449e2c_0044ab21:
        FADD st(0), st(6)
    stateKernel_00449e2c_0044ab23:
        FSUB st(0), st(4)
    stateKernel_00449e2c_0044ab25:
        FLD dword ptr [esp + 0x18]
    stateKernel_00449e2c_0044ab29:
        FADDP st(2), st(0)
    stateKernel_00449e2c_0044ab2b:
        FLD st(3)
    stateKernel_00449e2c_0044ab2d:
        FADD st(0), st(6)
    stateKernel_00449e2c_0044ab2f:
        FSUB st(0), st(3)
    stateKernel_00449e2c_0044ab31:
        FXCH st(2)
    stateKernel_00449e2c_0044ab33:
        FSUB dword ptr [esp + 0x20]
    stateKernel_00449e2c_0044ab37:
        FXCH st(1)
    stateKernel_00449e2c_0044ab39:
        FMUL dword ptr [esp + 0xc]
    stateKernel_00449e2c_0044ab3d:
        FXCH st(1)
    stateKernel_00449e2c_0044ab3f:
        FMUL dword ptr [esp + 0x10]
    stateKernel_00449e2c_0044ab43:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044ab45:
        FXCH st(1)
    stateKernel_00449e2c_0044ab47:
        FMUL dword ptr [esp + 0x1c]
    stateKernel_00449e2c_0044ab4b:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044ab4d:
        FST dword ptr [esp + 4]
    stateKernel_00449e2c_0044ab51:
        FCOMP dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044ab57:
        FNSTSW ax
    stateKernel_00449e2c_0044ab59:
        SAHF
    stateKernel_00449e2c_0044ab5a:
        FLD dword ptr [esp + 0x28]
    stateKernel_00449e2c_0044ab5e:
        JAE stateKernel_00449e2c_0044ab68
    stateKernel_00449e2c_0044ab60:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044ab66:
        JMP stateKernel_00449e2c_0044ab7e
    stateKernel_00449e2c_0044ab68:
        FLD dword ptr [esp + 0xd0]
    stateKernel_00449e2c_0044ab6f:
        FLD dword ptr [esp + 4]
    stateKernel_00449e2c_0044ab73:
        FCOM st(1)
    stateKernel_00449e2c_0044ab75:
        FNSTSW ax
    stateKernel_00449e2c_0044ab77:
        SAHF
    stateKernel_00449e2c_0044ab78:
        JA stateKernel_00449e2c_0044ab7c
    stateKernel_00449e2c_0044ab7a:
        FST st(1)
    stateKernel_00449e2c_0044ab7c:
        FSTP st(0)
    stateKernel_00449e2c_0044ab7e:
        FXCH st(3)
    stateKernel_00449e2c_0044ab80:
        FSTP dword ptr [esp + 0x2c]
    stateKernel_00449e2c_0044ab84:
        FXCH st(4)
    stateKernel_00449e2c_0044ab86:
        FSTP dword ptr [esp + 0x24]
    stateKernel_00449e2c_0044ab8a:
        FLD dword ptr [esp + 0xc]
    stateKernel_00449e2c_0044ab8e:
        FMUL st(0), st(2)
    stateKernel_00449e2c_0044ab90:
        FADDP st(3), st(0)
    stateKernel_00449e2c_0044ab92:
        FLD dword ptr [esp + 0x10]
    stateKernel_00449e2c_0044ab96:
        FMUL st(0), st(2)
    stateKernel_00449e2c_0044ab98:
        FLD dword ptr [esp + 0x1c]
    stateKernel_00449e2c_0044ab9c:
        FMULP st(3), st(0)
    stateKernel_00449e2c_0044ab9e:
        FXCH st(2)
    stateKernel_00449e2c_0044aba0:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044aba2:
        FLD dword ptr [esp + 0x20]
    stateKernel_00449e2c_0044aba6:
        FADDP st(2), st(0)
    stateKernel_00449e2c_0044aba8:
        FLD dword ptr [esp + 8]
    stateKernel_00449e2c_0044abac:
        FADDP st(5), st(0)
    stateKernel_00449e2c_0044abae:
        FXCH st(4)
    stateKernel_00449e2c_0044abb0:
        FSUBP st(2), st(0)
    stateKernel_00449e2c_0044abb2:
        FLD dword ptr [esp + 0x18]
    stateKernel_00449e2c_0044abb6:
        FADDP st(3), st(0)
    stateKernel_00449e2c_0044abb8:
        FSUBRP st(2), st(0)
    stateKernel_00449e2c_0044abba:
        FLD dword ptr [esp + 0x2c]
    stateKernel_00449e2c_0044abbe:
        FXCH st(1)
    stateKernel_00449e2c_0044abc0:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044abc2:
        FXCH st(2)
    stateKernel_00449e2c_0044abc4:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044abc6:
        FXCH st(1)
    stateKernel_00449e2c_0044abc8:
        FADD dword ptr [esp + 0x24]
    stateKernel_00449e2c_0044abcc:
        FSUBP st(3), st(0)
    stateKernel_00449e2c_0044abce:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044abd0:
        FXCH st(1)
    stateKernel_00449e2c_0044abd2:
        FMUL st(0), st(0)
    stateKernel_00449e2c_0044abd4:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044abd6:
        FSQRT
    stateKernel_00449e2c_0044abd8:
        FLD dword ptr [esp + 0xc8]
    stateKernel_00449e2c_0044abdf:
        FADD dword ptr [esp + 0x160]
    stateKernel_00449e2c_0044abe6:
        FCHS
    stateKernel_00449e2c_0044abe8:
        FADDP st(1), st(0)
    stateKernel_00449e2c_0044abea:
        FCOMP dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044abf0:
        FNSTSW ax
    stateKernel_00449e2c_0044abf2:
        SAHF
    stateKernel_00449e2c_0044abf3:
        JB stateKernel_00449e2c_0044abf9
    stateKernel_00449e2c_0044abf5:
        XOR eax, eax
    stateKernel_00449e2c_0044abf7:
        JMP stateKernel_00449e2c_0044abfe
    stateKernel_00449e2c_0044abf9:
        MOV eax, 1
    stateKernel_00449e2c_0044abfe:
        TEST eax, eax
    stateKernel_00449e2c_0044ac00:
        JE stateKernel_00449e2c_0044ac03
    stateKernel_00449e2c_0044ac02:
        INC esi
    stateKernel_00449e2c_0044ac03:
        INC ebp
    stateKernel_00449e2c_0044ac04:
        CALL aiActivePlayerCount
    stateKernel_00449e2c_0044ac09:
        CMP ebp, eax
    stateKernel_00449e2c_0044ac0b:
        JL stateKernel_00449e2c_0044a3f5
    stateKernel_00449e2c_0044ac11:
        MOV ebx, dword ptr [esp]
    stateKernel_00449e2c_0044ac14:
        TEST esi, esi
    stateKernel_00449e2c_0044ac16:
        JE stateKernel_00449e2c_0044ac35
    stateKernel_00449e2c_0044ac18:
        CMP esi, 2
    stateKernel_00449e2c_0044ac1b:
        JLE stateKernel_00449e2c_0044ac25
    stateKernel_00449e2c_0044ac1d:
        FLD dword ptr [strategyLiteral_008f9f70]
    stateKernel_00449e2c_0044ac23:
        JMP stateKernel_00449e2c_0044ac2b
    stateKernel_00449e2c_0044ac25:
        FLD dword ptr [strategyLiteral_008f9f6c]
    stateKernel_00449e2c_0044ac2b:
        ADD esp, 0x198
    stateKernel_00449e2c_0044ac31:
        POP ebp
    stateKernel_00449e2c_0044ac32:
        POP esi
    stateKernel_00449e2c_0044ac33:
        POP edi
    stateKernel_00449e2c_0044ac34:
        RET
    stateKernel_00449e2c_0044ac35:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044ac3b:
        ADD esp, 0x198
    stateKernel_00449e2c_0044ac41:
        POP ebp
    stateKernel_00449e2c_0044ac42:
        POP esi
    stateKernel_00449e2c_0044ac43:
        POP edi
    stateKernel_00449e2c_0044ac44:
        RET
    stateKernel_00449e2c_0044ac45:
        FSTP st(5)
    stateKernel_00449e2c_0044ac47:
        FLD dword ptr [strategyLiteral_008f9f68]
    stateKernel_00449e2c_0044ac4d:
        JMP stateKernel_00449e2c_0044aa82
    stateKernel_00449e2c_0044ac52:
        FSTP st(0)
    stateKernel_00449e2c_0044ac54:
        MOV eax, 0x3f800000
    stateKernel_00449e2c_0044ac59:
        XOR edx, edx
    stateKernel_00449e2c_0044ac5b:
        XOR ebx, ebx
    stateKernel_00449e2c_0044ac5d:
        MOV dword ptr [esp + 0x148], eax
    stateKernel_00449e2c_0044ac64:
        MOV dword ptr [esp + 0x14c], edx
    stateKernel_00449e2c_0044ac6b:
        MOV dword ptr [esp + 0x150], ebx
    stateKernel_00449e2c_0044ac72:
        JMP stateKernel_00449e2c_0044a705
    stateKernel_00449e2c_0044ac77:
        FSTP st(0)
    stateKernel_00449e2c_0044ac79:
        FSTP st(4)
    stateKernel_00449e2c_0044ac7b:
        FSTP st(3)
    stateKernel_00449e2c_0044ac7d:
        FSTP st(0)
    stateKernel_00449e2c_0044ac7f:
        FLD dword ptr [strategyLiteral_008f9f64]
    stateKernel_00449e2c_0044ac85:
        MOV ebx, 0x3f800000
    stateKernel_00449e2c_0044ac8a:
        MOV dword ptr [esp + 0x118], ebx
    stateKernel_00449e2c_0044ac91:
        XOR ebx, ebx
    stateKernel_00449e2c_0044ac93:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044ac99:
        MOV dword ptr [esp + 0x11c], ebx
    stateKernel_00449e2c_0044aca0:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044aca6:
        XOR ebx, ebx
    stateKernel_00449e2c_0044aca8:
        MOV dword ptr [esp + 0x120], ebx
    stateKernel_00449e2c_0044acaf:
        JMP stateKernel_00449e2c_0044a558
    stateKernel_00449e2c_0044acb4:
        FSTP st(0)
    stateKernel_00449e2c_0044acb6:
        MOV dword ptr [esp + 0xb0], 0x3f800000
    stateKernel_00449e2c_0044acc1:
        XOR eax, eax
    stateKernel_00449e2c_0044acc3:
        XOR edx, edx
    stateKernel_00449e2c_0044acc5:
        MOV dword ptr [esp + 0xb4], eax
    stateKernel_00449e2c_0044accc:
        MOV dword ptr [esp + 0xb8], edx
    stateKernel_00449e2c_0044acd3:
        JMP stateKernel_00449e2c_0044a274
    stateKernel_00449e2c_0044acd8:
        FLD dword ptr [strategyLiteral_008f9f64]
    stateKernel_00449e2c_0044acde:
        XOR eax, eax
    stateKernel_00449e2c_0044ace0:
        XOR ebp, ebp
    stateKernel_00449e2c_0044ace2:
        FSTP dword ptr [esp + 0x18]
    stateKernel_00449e2c_0044ace6:
        MOV dword ptr [esp + 0x80], 0x3f800000
    stateKernel_00449e2c_0044acf1:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044acf7:
        FSTP dword ptr [esp + 0x1c]
    stateKernel_00449e2c_0044acfb:
        MOV dword ptr [esp + 0x84], eax
    stateKernel_00449e2c_0044ad02:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044ad08:
        FSTP dword ptr [esp + 0x14]
    stateKernel_00449e2c_0044ad0c:
        MOV dword ptr [esp + 0x88], ebp
    stateKernel_00449e2c_0044ad13:
        JMP stateKernel_00449e2c_0044a0ee
    stateKernel_00449e2c_0044ad18:
        FSTP st(0)
    stateKernel_00449e2c_0044ad1a:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044ad20:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044ad26:
        FLD dword ptr [strategyLiteral_008f9f44]
    stateKernel_00449e2c_0044ad2c:
        FXCH st(2)
    stateKernel_00449e2c_0044ad2e:
        FXCH st(1)
    stateKernel_00449e2c_0044ad30:
        FXCH st(2)
    stateKernel_00449e2c_0044ad32:
        JMP stateKernel_00449e2c_00449fe4
    }
}
__declspec(naked) void __fastcall stateKernel_0044c924(NativeAIStateStack*, void*, float) { //0044c924
    __asm {
    stateKernel_0044c924_0044c924:
        PUSH edi
    stateKernel_0044c924_0044c925:
        PUSH esi
    stateKernel_0044c924_0044c926:
        SUB esp, 0x10
    stateKernel_0044c924_0044c929:
        MOV edi, ecx
    stateKernel_0044c924_0044c92b:
        CALL aiRoadRegistry
    stateKernel_0044c924_0044c930:
        MOV esi, eax
    stateKernel_0044c924_0044c932:
        MOV ecx, dword ptr [edi + 4]
    stateKernel_0044c924_0044c935:
        MOV edx, dword ptr [ecx]
    stateKernel_0044c924_0044c937:
        CALL dword ptr [edx + 0x34]
    stateKernel_0044c924_0044c93a:
        FSTP dword ptr [esp + 0xc]
    stateKernel_0044c924_0044c93e:
        MOV ecx, dword ptr [edi + 4]
    stateKernel_0044c924_0044c941:
        MOV edx, dword ptr [ecx]
    stateKernel_0044c924_0044c943:
        CALL dword ptr [edx + 0x30]
    stateKernel_0044c924_0044c946:
        ADD esp, -0xc
    stateKernel_0044c924_0044c949:
        LEA edx, [esp + 0xc]
    stateKernel_0044c924_0044c94d:
        MOV ecx, esi
    stateKernel_0044c924_0044c94f:
        MOV dword ptr [esp], edx
    stateKernel_0044c924_0044c952:
        FLD dword ptr [esp + 0x18]
    stateKernel_0044c924_0044c956:
        FSTP dword ptr [esp + 4]
    stateKernel_0044c924_0044c95a:
        MOV dword ptr [esp + 8], eax
    stateKernel_0044c924_0044c95e:
        CALL aiRoadTangent
    stateKernel_0044c924_0044c963:
        FLD dword ptr [esp]
    stateKernel_0044c924_0044c966:
        FLD st(0)
    stateKernel_0044c924_0044c968:
        FMUL st(0), st(0)
    stateKernel_0044c924_0044c96a:
        FLD dword ptr [esp + 4]
    stateKernel_0044c924_0044c96e:
        FLD st(0)
    stateKernel_0044c924_0044c970:
        FMUL st(0), st(0)
    stateKernel_0044c924_0044c972:
        FLD dword ptr [esp + 8]
    stateKernel_0044c924_0044c976:
        FXCH st(1)
    stateKernel_0044c924_0044c978:
        FADDP st(3), st(0)
    stateKernel_0044c924_0044c97a:
        FLD st(0)
    stateKernel_0044c924_0044c97c:
        FMUL st(0), st(0)
    stateKernel_0044c924_0044c97e:
        FADDP st(3), st(0)
    stateKernel_0044c924_0044c980:
        FXCH st(2)
    stateKernel_0044c924_0044c982:
        FSQRT
    stateKernel_0044c924_0044c984:
        FLD dword ptr [strategyLiteral_008f9fac]
    stateKernel_0044c924_0044c98a:
        FCOM st(1)
    stateKernel_0044c924_0044c98c:
        FNSTSW ax
    stateKernel_0044c924_0044c98e:
        SAHF
    stateKernel_0044c924_0044c98f:
        JE stateKernel_0044c924_0044c9d1
    stateKernel_0044c924_0044c991:
        FSTP st(0)
    stateKernel_0044c924_0044c993:
        FDIV st(3), st(0)
    stateKernel_0044c924_0044c995:
        FDIV st(1), st(0)
    stateKernel_0044c924_0044c997:
        FDIVP st(2), st(0)
    stateKernel_0044c924_0044c999:
        MOV eax, dword ptr [edi + 4]
    stateKernel_0044c924_0044c99c:
        MOV ecx, edi
    stateKernel_0044c924_0044c99e:
        FXCH st(2)
    stateKernel_0044c924_0044c9a0:
        FSTP dword ptr [eax + 0x180]
    stateKernel_0044c924_0044c9a6:
        FXCH st(1)
    stateKernel_0044c924_0044c9a8:
        FSTP dword ptr [eax + 0x184]
    stateKernel_0044c924_0044c9ae:
        FSTP dword ptr [eax + 0x188]
    stateKernel_0044c924_0044c9b4:
        CALL strategySelectChild
    stateKernel_0044c924_0044c9b9:
        MOV ecx, dword ptr [edi + 0x1c]
    stateKernel_0044c924_0044c9bc:
        TEST ecx, ecx
    stateKernel_0044c924_0044c9be:
        JE stateKernel_0044c924_0044c9c9
    stateKernel_0044c924_0044c9c0:
        MOV eax, dword ptr [ecx]
    stateKernel_0044c924_0044c9c2:
        PUSH dword ptr [esp + 0x1c]
    stateKernel_0044c924_0044c9c6:
        CALL dword ptr [eax + 0xc]
    stateKernel_0044c924_0044c9c9:
        ADD esp, 0x10
    stateKernel_0044c924_0044c9cc:
        POP esi
    stateKernel_0044c924_0044c9cd:
        POP edi
    stateKernel_0044c924_0044c9ce:
        RET 4
    stateKernel_0044c924_0044c9d1:
        FSTP st(4)
    stateKernel_0044c924_0044c9d3:
        FSTP st(0)
    stateKernel_0044c924_0044c9d5:
        FSTP st(0)
    stateKernel_0044c924_0044c9d7:
        FSTP st(0)
    stateKernel_0044c924_0044c9d9:
        FLD dword ptr [strategyLiteral_008f9fac]
    stateKernel_0044c924_0044c9df:
        FLD dword ptr [strategyLiteral_008f9fac]
    stateKernel_0044c924_0044c9e5:
        FXCH st(1)
    stateKernel_0044c924_0044c9e7:
        JMP stateKernel_0044c924_0044c999
    }
}
__declspec(naked) float __fastcall stateKernel_0044c9f4(NativeAIStateStack*, void*) { //0044c9f4
    __asm {
    stateKernel_0044c9f4_0044c9f4:
        FLD dword ptr [strategyLiteral_008f9fb0]
    stateKernel_0044c9f4_0044c9fa:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_0044c9fc(NativeAIStateStack*, void*, float) { //0044c9fc
    __asm {
    stateKernel_0044c9fc_0044c9fc:
        PUSH edi
    stateKernel_0044c9fc_0044c9fd:
        PUSH esi
    stateKernel_0044c9fc_0044c9fe:
        PUSH ebp
    stateKernel_0044c9fc_0044c9ff:
        PUSH ebx
    stateKernel_0044c9fc_0044ca00:
        SUB esp, 0xc
    stateKernel_0044c9fc_0044ca03:
        MOV ebx, ecx
    stateKernel_0044c9fc_0044ca05:
        MOV ebp, dword ptr [esp + 0x20]
    stateKernel_0044c9fc_0044ca09:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_0044c9fc_0044ca0c:
        CALL AIPlayerPathClearance
    stateKernel_0044c9fc_0044ca11:
        ADD esp, -8
    stateKernel_0044c9fc_0044ca14:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_0044c9fc_0044ca17:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_0044c9fc_0044ca1d:
        FSTP dword ptr [esp]
    stateKernel_0044c9fc_0044ca20:
        MOV byte ptr [esp + 4], 0
    stateKernel_0044c9fc_0044ca25:
        CALL strategyTrackingRoad
    stateKernel_0044c9fc_0044ca2a:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_0044c9fc_0044ca2d:
        MOV ecx, dword ptr [eax + 0x13c]
    stateKernel_0044c9fc_0044ca33:
        PUSH ebp
    stateKernel_0044c9fc_0044ca34:
        CALL AdvanceAIHandbrakeTurn
    stateKernel_0044c9fc_0044ca39:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_0044c9fc_0044ca3c:
        MOV edx, dword ptr [ecx + 0x13c]
    stateKernel_0044c9fc_0044ca42:
        XOR esi, esi
    stateKernel_0044c9fc_0044ca44:
        FLD dword ptr [edx + 8]
    stateKernel_0044c9fc_0044ca47:
        MOV edi, 1
    stateKernel_0044c9fc_0044ca4c:
        FCOMP dword ptr [strategyLiteral_008f9fb4]
    stateKernel_0044c9fc_0044ca52:
        FNSTSW ax
    stateKernel_0044c9fc_0044ca54:
        SAHF
    stateKernel_0044c9fc_0044ca55:
        JNE stateKernel_0044c9fc_0044ca59
    stateKernel_0044c9fc_0044ca57:
        MOV edi, esi
    stateKernel_0044c9fc_0044ca59:
        AND edi, 0xff
    stateKernel_0044c9fc_0044ca5f:
        TEST edi, edi
    stateKernel_0044c9fc_0044ca61:
        JE stateKernel_0044c9fc_0044ca9a
    stateKernel_0044c9fc_0044ca63:
        FLD dword ptr [edx + 0x10]
    stateKernel_0044c9fc_0044ca66:
        FLD dword ptr [edx + 0x84]
    stateKernel_0044c9fc_0044ca6c:
        FCOM st(1)
    stateKernel_0044c9fc_0044ca6e:
        FNSTSW ax
    stateKernel_0044c9fc_0044ca70:
        SAHF
    stateKernel_0044c9fc_0044ca71:
        JAE stateKernel_0044c9fc_0044ca77
    stateKernel_0044c9fc_0044ca73:
        FSTP st(1)
    stateKernel_0044c9fc_0044ca75:
        JMP stateKernel_0044c9fc_0044ca86
    stateKernel_0044c9fc_0044ca77:
        FCHS
    stateKernel_0044c9fc_0044ca79:
        FCOM st(1)
    stateKernel_0044c9fc_0044ca7b:
        FNSTSW ax
    stateKernel_0044c9fc_0044ca7d:
        SAHF
    stateKernel_0044c9fc_0044ca7e:
        FXCH st(1)
    stateKernel_0044c9fc_0044ca80:
        JA stateKernel_0044c9fc_0044ca84
    stateKernel_0044c9fc_0044ca82:
        FST st(1)
    stateKernel_0044c9fc_0044ca84:
        FSTP st(0)
    stateKernel_0044c9fc_0044ca86:
        PUSH edi
    stateKernel_0044c9fc_0044ca87:
        MOV ecx, dword ptr [ecx + 0x134]
    stateKernel_0044c9fc_0044ca8d:
        FSTP dword ptr [esp]
    stateKernel_0044c9fc_0044ca90:
        CALL strategyTrackingTurn
    stateKernel_0044c9fc_0044ca95:
        JMP stateKernel_0044c9fc_0044cc8c
    stateKernel_0044c9fc_0044ca9a:
        FLD dword ptr [ecx + 0xb0]
    stateKernel_0044c9fc_0044caa0:
        FLD dword ptr [ecx + 0xb4]
    stateKernel_0044c9fc_0044caa6:
        FSUB st(1), st(0)
    stateKernel_0044c9fc_0044caa8:
        FLD dword ptr [strategyLiteral_008f9fb8]
    stateKernel_0044c9fc_0044caae:
        FMULP st(1), st(0)
    stateKernel_0044c9fc_0044cab0:
        FCOMPP
    stateKernel_0044c9fc_0044cab2:
        FNSTSW ax
    stateKernel_0044c9fc_0044cab4:
        SAHF
    stateKernel_0044c9fc_0044cab5:
        JBE stateKernel_0044c9fc_0044cad7
    stateKernel_0044c9fc_0044cab7:
        MOV edx, dword ptr [ecx + 0x80]
    stateKernel_0044c9fc_0044cabd:
        MOV esi, dword ptr [ecx + 0xd0]
    stateKernel_0044c9fc_0044cac3:
        FLD dword ptr [edx + 0x48]
    stateKernel_0044c9fc_0044cac6:
        FMUL dword ptr [strategyLiteral_008f9fbc]
    stateKernel_0044c9fc_0044cacc:
        FCOMP dword ptr [esi + 0x610]
    stateKernel_0044c9fc_0044cad2:
        FNSTSW ax
    stateKernel_0044c9fc_0044cad4:
        SAHF
    stateKernel_0044c9fc_0044cad5:
        JB stateKernel_0044c9fc_0044cadb
    stateKernel_0044c9fc_0044cad7:
        XOR eax, eax
    stateKernel_0044c9fc_0044cad9:
        JMP stateKernel_0044c9fc_0044cb58
    stateKernel_0044c9fc_0044cadb:
        MOV eax, dword ptr [ecx]
    stateKernel_0044c9fc_0044cadd:
        CALL dword ptr [eax + 0x30]
    stateKernel_0044c9fc_0044cae0:
        MOV dword ptr [esp + 4], eax
    stateKernel_0044c9fc_0044cae4:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_0044c9fc_0044cae7:
        MOV eax, dword ptr [ecx]
    stateKernel_0044c9fc_0044cae9:
        CALL dword ptr [eax + 0x34]
    stateKernel_0044c9fc_0044caec:
        XOR edi, edi
    stateKernel_0044c9fc_0044caee:
        PUSH edx
        MOV edx, dword ptr [strategyHandbrakeCount]
        MOV esi, dword ptr [edx]
        POP edx
    stateKernel_0044c9fc_0044caf4:
        TEST esi, esi
    stateKernel_0044c9fc_0044caf6:
        JLE stateKernel_0044c9fc_0044ccb1
    stateKernel_0044c9fc_0044cafc:
        PUSH edx
        MOV edx, dword ptr [strategyHandbrakeEntries]
        MOV ecx, dword ptr [edx]
        POP edx
    stateKernel_0044c9fc_0044cb02:
        LEA eax, [edi + edi]
    stateKernel_0044c9fc_0044cb05:
        ADD eax, eax
    stateKernel_0044c9fc_0044cb07:
        LEA edx, [eax + eax]
    stateKernel_0044c9fc_0044cb0a:
        ADD edx, eax
    stateKernel_0044c9fc_0044cb0c:
        MOV ebp, dword ptr [esp + 4]
    stateKernel_0044c9fc_0044cb10:
        CMP ebp, dword ptr [edx + ecx]
    stateKernel_0044c9fc_0044cb13:
        JNE stateKernel_0044c9fc_0044cb2e
    stateKernel_0044c9fc_0044cb15:
        FCOM dword ptr [edx + ecx + 4]
    stateKernel_0044c9fc_0044cb19:
        FNSTSW ax
    stateKernel_0044c9fc_0044cb1b:
        SAHF
    stateKernel_0044c9fc_0044cb1c:
        JBE stateKernel_0044c9fc_0044cb2e
    stateKernel_0044c9fc_0044cb1e:
        FCOM dword ptr [edx + ecx + 8]
    stateKernel_0044c9fc_0044cb22:
        FNSTSW ax
    stateKernel_0044c9fc_0044cb24:
        SAHF
    stateKernel_0044c9fc_0044cb25:
        JAE stateKernel_0044c9fc_0044cb2e
    stateKernel_0044c9fc_0044cb27:
        MOV eax, 1
    stateKernel_0044c9fc_0044cb2c:
        JMP stateKernel_0044c9fc_0044cb30
    stateKernel_0044c9fc_0044cb2e:
        XOR eax, eax
    stateKernel_0044c9fc_0044cb30:
        TEST eax, eax
    stateKernel_0044c9fc_0044cb32:
        JNE stateKernel_0044c9fc_0044cca6
    stateKernel_0044c9fc_0044cb38:
        ADD edx, 0xc
    stateKernel_0044c9fc_0044cb3b:
        INC edi
    stateKernel_0044c9fc_0044cb3c:
        CMP edi, esi
    stateKernel_0044c9fc_0044cb3e:
        JL stateKernel_0044c9fc_0044cb10
    stateKernel_0044c9fc_0044cb40:
        FSTP st(0)
    stateKernel_0044c9fc_0044cb42:
        MOV ebp, dword ptr [esp + 0x20]
    stateKernel_0044c9fc_0044cb46:
        MOV edi, 0xffffffff
    stateKernel_0044c9fc_0044cb4b:
        TEST edi, edi
    stateKernel_0044c9fc_0044cb4d:
        JL stateKernel_0044c9fc_0044cb56
    stateKernel_0044c9fc_0044cb4f:
        MOV eax, 1
    stateKernel_0044c9fc_0044cb54:
        JMP stateKernel_0044c9fc_0044cb58
    stateKernel_0044c9fc_0044cb56:
        XOR eax, eax
    stateKernel_0044c9fc_0044cb58:
        TEST eax, eax
    stateKernel_0044c9fc_0044cb5a:
        JE stateKernel_0044c9fc_0044cb6e
    stateKernel_0044c9fc_0044cb5c:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_0044c9fc_0044cb5f:
        MOV edx, dword ptr [eax + 0x134]
    stateKernel_0044c9fc_0044cb65:
        MOV byte ptr [edx + 8], 1
    stateKernel_0044c9fc_0044cb69:
        JMP stateKernel_0044c9fc_0044cc8c
    stateKernel_0044c9fc_0044cb6e:
        CALL NativeUserOptions
    stateKernel_0044c9fc_0044cb73:
        CMP dword ptr [eax + 8], 0
    stateKernel_0044c9fc_0044cb77:
        JLE stateKernel_0044c9fc_0044cc8c
    stateKernel_0044c9fc_0044cb7d:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_0044c9fc_0044cb80:
        MOV esi, dword ptr [ecx + 0x80]
    stateKernel_0044c9fc_0044cb86:
        MOV edx, dword ptr [ecx + 0xd0]
    stateKernel_0044c9fc_0044cb8c:
        FLD dword ptr [esi + 0x48]
    stateKernel_0044c9fc_0044cb8f:
        XOR edi, edi
    stateKernel_0044c9fc_0044cb91:
        FMUL dword ptr [strategyLiteral_008f9fb8]
    stateKernel_0044c9fc_0044cb97:
        FCOMP dword ptr [edx + 0x610]
    stateKernel_0044c9fc_0044cb9d:
        FNSTSW ax
    stateKernel_0044c9fc_0044cb9f:
        SAHF
    stateKernel_0044c9fc_0044cba0:
        MOV eax, 1
    stateKernel_0044c9fc_0044cba5:
        MOVZX edx, byte ptr [edx + 0x5ac]
    stateKernel_0044c9fc_0044cbac:
        JA stateKernel_0044c9fc_0044cbb0
    stateKernel_0044c9fc_0044cbae:
        MOV eax, edi
    stateKernel_0044c9fc_0044cbb0:
        MOVZX eax, al
    stateKernel_0044c9fc_0044cbb3:
        TEST edx, edx
    stateKernel_0044c9fc_0044cbb5:
        JNE stateKernel_0044c9fc_0044cc8c
    stateKernel_0044c9fc_0044cbbb:
        TEST eax, eax
    stateKernel_0044c9fc_0044cbbd:
        JE stateKernel_0044c9fc_0044cc8c
    stateKernel_0044c9fc_0044cbc3:
        MOV eax, dword ptr [ecx]
    stateKernel_0044c9fc_0044cbc5:
        CALL dword ptr [eax + 0x30]
    stateKernel_0044c9fc_0044cbc8:
        MOV dword ptr [esp + 4], eax
    stateKernel_0044c9fc_0044cbcc:
        MOV ecx, dword ptr [ebx + 4]
    stateKernel_0044c9fc_0044cbcf:
        MOV eax, dword ptr [ecx]
    stateKernel_0044c9fc_0044cbd1:
        CALL dword ptr [eax + 0x34]
    stateKernel_0044c9fc_0044cbd4:
        XOR edi, edi
    stateKernel_0044c9fc_0044cbd6:
        PUSH edx
        MOV edx, dword ptr [strategyHandbrakeCount]
        MOV esi, dword ptr [edx]
        POP edx
    stateKernel_0044c9fc_0044cbdc:
        TEST esi, esi
    stateKernel_0044c9fc_0044cbde:
        JLE stateKernel_0044c9fc_0044ccb8
    stateKernel_0044c9fc_0044cbe4:
        PUSH edx
        MOV edx, dword ptr [strategyHandbrakeEntries]
        MOV ecx, dword ptr [edx]
        POP edx
    stateKernel_0044c9fc_0044cbea:
        LEA eax, [edi + edi]
    stateKernel_0044c9fc_0044cbed:
        ADD eax, eax
    stateKernel_0044c9fc_0044cbef:
        LEA edx, [eax + eax]
    stateKernel_0044c9fc_0044cbf2:
        ADD edx, eax
    stateKernel_0044c9fc_0044cbf4:
        MOV ebp, dword ptr [esp + 4]
    stateKernel_0044c9fc_0044cbf8:
        CMP ebp, dword ptr [edx + ecx]
    stateKernel_0044c9fc_0044cbfb:
        JNE stateKernel_0044c9fc_0044cc16
    stateKernel_0044c9fc_0044cbfd:
        FCOM dword ptr [edx + ecx + 4]
    stateKernel_0044c9fc_0044cc01:
        FNSTSW ax
    stateKernel_0044c9fc_0044cc03:
        SAHF
    stateKernel_0044c9fc_0044cc04:
        JBE stateKernel_0044c9fc_0044cc16
    stateKernel_0044c9fc_0044cc06:
        FCOM dword ptr [edx + ecx + 8]
    stateKernel_0044c9fc_0044cc0a:
        FNSTSW ax
    stateKernel_0044c9fc_0044cc0c:
        SAHF
    stateKernel_0044c9fc_0044cc0d:
        JAE stateKernel_0044c9fc_0044cc16
    stateKernel_0044c9fc_0044cc0f:
        MOV eax, 1
    stateKernel_0044c9fc_0044cc14:
        JMP stateKernel_0044c9fc_0044cc18
    stateKernel_0044c9fc_0044cc16:
        XOR eax, eax
    stateKernel_0044c9fc_0044cc18:
        TEST eax, eax
    stateKernel_0044c9fc_0044cc1a:
        JNE stateKernel_0044c9fc_0044cc9e
    stateKernel_0044c9fc_0044cc20:
        ADD edx, 0xc
    stateKernel_0044c9fc_0044cc23:
        INC edi
    stateKernel_0044c9fc_0044cc24:
        CMP edi, esi
    stateKernel_0044c9fc_0044cc26:
        JL stateKernel_0044c9fc_0044cbf8
    stateKernel_0044c9fc_0044cc28:
        FSTP st(0)
    stateKernel_0044c9fc_0044cc2a:
        MOV ebp, dword ptr [esp + 0x20]
    stateKernel_0044c9fc_0044cc2e:
        MOV edi, 0xffffffff
    stateKernel_0044c9fc_0044cc33:
        TEST edi, edi
    stateKernel_0044c9fc_0044cc35:
        JL stateKernel_0044c9fc_0044cc8c
    stateKernel_0044c9fc_0044cc37:
        MOV esi, dword ptr [ebx + 4]
    stateKernel_0044c9fc_0044cc3a:
        MOV eax, dword ptr [esi + 8]
    stateKernel_0044c9fc_0044cc3d:
        FLD dword ptr [eax + 0x78]
    stateKernel_0044c9fc_0044cc40:
        FLD dword ptr [eax + 0x7c]
    stateKernel_0044c9fc_0044cc43:
        FLD dword ptr [eax + 0x80]
    stateKernel_0044c9fc_0044cc49:
        FXCH st(2)
    stateKernel_0044c9fc_0044cc4b:
        FMUL dword ptr [esi + 0x180]
    stateKernel_0044c9fc_0044cc51:
        FXCH st(1)
    stateKernel_0044c9fc_0044cc53:
        FMUL dword ptr [esi + 0x184]
    stateKernel_0044c9fc_0044cc59:
        FADDP st(1), st(0)
    stateKernel_0044c9fc_0044cc5b:
        FXCH st(1)
    stateKernel_0044c9fc_0044cc5d:
        FMUL dword ptr [esi + 0x188]
    stateKernel_0044c9fc_0044cc63:
        FADDP st(1), st(0)
    stateKernel_0044c9fc_0044cc65:
        FSTP dword ptr [esp + 8]
    stateKernel_0044c9fc_0044cc69:
        FLD dword ptr [strategyLiteral_008f9fc0]
    stateKernel_0044c9fc_0044cc6f:
        FSTP dword ptr [esp]
    stateKernel_0044c9fc_0044cc72:
        CALL strategyCosFloat
    stateKernel_0044c9fc_0044cc77:
        FLD dword ptr [esp + 8]
    stateKernel_0044c9fc_0044cc7b:
        FCOMPP
    stateKernel_0044c9fc_0044cc7d:
        FNSTSW ax
    stateKernel_0044c9fc_0044cc7f:
        SAHF
    stateKernel_0044c9fc_0044cc80:
        JBE stateKernel_0044c9fc_0044cc8c
    stateKernel_0044c9fc_0044cc82:
        MOV eax, dword ptr [esi + 0x134]
    stateKernel_0044c9fc_0044cc88:
        MOV byte ptr [eax + 0x10], 1
    stateKernel_0044c9fc_0044cc8c:
        PUSH ebp
    stateKernel_0044c9fc_0044cc8d:
        MOV ecx, ebx
    stateKernel_0044c9fc_0044cc8f:
        CALL strategyResetBumpedVehicle
    stateKernel_0044c9fc_0044cc94:
        ADD esp, 0xc
    stateKernel_0044c9fc_0044cc97:
        POP ebx
    stateKernel_0044c9fc_0044cc98:
        POP ebp
    stateKernel_0044c9fc_0044cc99:
        POP esi
    stateKernel_0044c9fc_0044cc9a:
        POP edi
    stateKernel_0044c9fc_0044cc9b:
        RET 4
    stateKernel_0044c9fc_0044cc9e:
        FSTP st(0)
    stateKernel_0044c9fc_0044cca0:
        MOV ebp, dword ptr [esp + 0x20]
    stateKernel_0044c9fc_0044cca4:
        JMP stateKernel_0044c9fc_0044cc33
    stateKernel_0044c9fc_0044cca6:
        FSTP st(0)
    stateKernel_0044c9fc_0044cca8:
        MOV ebp, dword ptr [esp + 0x20]
    stateKernel_0044c9fc_0044ccac:
        JMP stateKernel_0044c9fc_0044cb4b
    stateKernel_0044c9fc_0044ccb1:
        FSTP st(0)
    stateKernel_0044c9fc_0044ccb3:
        JMP stateKernel_0044c9fc_0044cb46
    stateKernel_0044c9fc_0044ccb8:
        FSTP st(0)
    stateKernel_0044c9fc_0044ccba:
        JMP stateKernel_0044c9fc_0044cc2e
    }
}
__declspec(naked) void __fastcall stateKernel_0044cf48(NativeAIStateStack*, void*) { //0044cf48
    __asm {
    stateKernel_0044cf48_0044cf48:
        PUSH ebx
    stateKernel_0044cf48_0044cf49:
        MOV ebx, ecx
    stateKernel_0044cf48_0044cf4b:
        MOV eax, dword ptr [ebx + 4]
    stateKernel_0044cf48_0044cf4e:
        MOV ecx, dword ptr [eax + 0x13c]
    stateKernel_0044cf48_0044cf54:
        CALL ResetAIHandbrakeSamples
    stateKernel_0044cf48_0044cf59:
        MOV eax, dword ptr [ebx + 0x2c]
    stateKernel_0044cf48_0044cf5c:
        MOV dword ptr [ebx + 0x20], eax
    stateKernel_0044cf48_0044cf5f:
        POP ebx
    stateKernel_0044cf48_0044cf60:
        RET
    }
}
__declspec(naked) float __fastcall stateKernel_0044cf64(NativeAIStateStack*, void*) { //0044cf64
    __asm {
    stateKernel_0044cf64_0044cf64:
        MOV eax, dword ptr [ecx + 4]
    stateKernel_0044cf64_0044cf67:
        MOV edx, dword ptr [eax + 0x140]
    stateKernel_0044cf64_0044cf6d:
        MOVZX eax, byte ptr [edx]
    stateKernel_0044cf64_0044cf70:
        TEST eax, eax
    stateKernel_0044cf64_0044cf72:
        JE stateKernel_0044cf64_0044cf7b
    stateKernel_0044cf64_0044cf74:
        FLD dword ptr [strategyLiteral_008f9fd4]
    stateKernel_0044cf64_0044cf7a:
        RET
    stateKernel_0044cf64_0044cf7b:
        FLD dword ptr [strategyLiteral_008f9fd0]
    stateKernel_0044cf64_0044cf81:
        RET
    }
}
__declspec(naked) void __fastcall stateKernel_0044cf84(NativeAIStateStack*, void*, float) { //0044cf84
    __asm {
    stateKernel_0044cf84_0044cf84:
        PUSH edi
    stateKernel_0044cf84_0044cf85:
        PUSH esi
    stateKernel_0044cf84_0044cf86:
        PUSH ebp
    stateKernel_0044cf84_0044cf87:
        PUSH ebx
    stateKernel_0044cf84_0044cf88:
        SUB esp, 0x14
    stateKernel_0044cf84_0044cf8b:
        MOV ebp, ecx
    stateKernel_0044cf84_0044cf8d:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044cf90:
        CALL AIPlayerPathClearance
    stateKernel_0044cf84_0044cf95:
        ADD esp, -8
    stateKernel_0044cf84_0044cf98:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044cf9b:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_0044cf84_0044cfa1:
        FSTP dword ptr [esp]
    stateKernel_0044cf84_0044cfa4:
        MOV byte ptr [esp + 4], 0
    stateKernel_0044cf84_0044cfa9:
        CALL strategyTrackingRoad
    stateKernel_0044cf84_0044cfae:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044cfb1:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_0044cf84_0044cfb7:
        PUSH 5
    stateKernel_0044cf84_0044cfb9:
        CALL strategyZeroArgument
    stateKernel_0044cf84_0044cfbe:
        MOVZX eax, al
    stateKernel_0044cf84_0044cfc1:
        TEST eax, eax
    stateKernel_0044cf84_0044cfc3:
        JE stateKernel_0044cf84_0044d10b
    stateKernel_0044cf84_0044cfc9:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044cfcc:
        MOV eax, dword ptr [ecx]
    stateKernel_0044cf84_0044cfce:
        CALL dword ptr [eax + 0x30]
    stateKernel_0044cf84_0044cfd1:
        MOV ebx, eax
    stateKernel_0044cf84_0044cfd3:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044cfd6:
        MOV edx, dword ptr [ecx]
    stateKernel_0044cf84_0044cfd8:
        CALL dword ptr [edx + 0x34]
    stateKernel_0044cf84_0044cfdb:
        XOR edi, edi
    stateKernel_0044cf84_0044cfdd:
        PUSH edx
        MOV edx, dword ptr [strategyHandbrakeCount]
        MOV esi, dword ptr [edx]
        POP edx
    stateKernel_0044cf84_0044cfe3:
        TEST esi, esi
    stateKernel_0044cf84_0044cfe5:
        JLE stateKernel_0044cf84_0044d22d
    stateKernel_0044cf84_0044cfeb:
        PUSH edx
        MOV edx, dword ptr [strategyHandbrakeEntries]
        MOV ecx, dword ptr [edx]
        POP edx
    stateKernel_0044cf84_0044cff1:
        LEA eax, [edi + edi]
    stateKernel_0044cf84_0044cff4:
        ADD eax, eax
    stateKernel_0044cf84_0044cff6:
        LEA edx, [eax + eax]
    stateKernel_0044cf84_0044cff9:
        ADD edx, eax
    stateKernel_0044cf84_0044cffb:
        CMP ebx, dword ptr [edx + ecx]
    stateKernel_0044cf84_0044cffe:
        JNE stateKernel_0044cf84_0044d019
    stateKernel_0044cf84_0044d000:
        FCOM dword ptr [edx + ecx + 4]
    stateKernel_0044cf84_0044d004:
        FNSTSW ax
    stateKernel_0044cf84_0044d006:
        SAHF
    stateKernel_0044cf84_0044d007:
        JBE stateKernel_0044cf84_0044d019
    stateKernel_0044cf84_0044d009:
        FCOM dword ptr [edx + ecx + 8]
    stateKernel_0044cf84_0044d00d:
        FNSTSW ax
    stateKernel_0044cf84_0044d00f:
        SAHF
    stateKernel_0044cf84_0044d010:
        JAE stateKernel_0044cf84_0044d019
    stateKernel_0044cf84_0044d012:
        MOV eax, 1
    stateKernel_0044cf84_0044d017:
        JMP stateKernel_0044cf84_0044d01b
    stateKernel_0044cf84_0044d019:
        XOR eax, eax
    stateKernel_0044cf84_0044d01b:
        TEST eax, eax
    stateKernel_0044cf84_0044d01d:
        JNE stateKernel_0044cf84_0044d226
    stateKernel_0044cf84_0044d023:
        ADD edx, 0xc
    stateKernel_0044cf84_0044d026:
        INC edi
    stateKernel_0044cf84_0044d027:
        CMP edi, esi
    stateKernel_0044cf84_0044d029:
        JL stateKernel_0044cf84_0044cffb
    stateKernel_0044cf84_0044d02b:
        FSTP st(0)
    stateKernel_0044cf84_0044d02d:
        MOV edi, 0xffffffff
    stateKernel_0044cf84_0044d032:
        TEST edi, edi
    stateKernel_0044cf84_0044d034:
        JL stateKernel_0044cf84_0044d10b
    stateKernel_0044cf84_0044d03a:
        CALL aiRoadRegistry
    stateKernel_0044cf84_0044d03f:
        MOV ebx, eax
    stateKernel_0044cf84_0044d041:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044d044:
        MOV edx, dword ptr [ecx]
    stateKernel_0044cf84_0044d046:
        CALL dword ptr [edx + 0x34]
    stateKernel_0044cf84_0044d049:
        FSTP dword ptr [esp + 0x10]
    stateKernel_0044cf84_0044d04d:
        MOV ecx, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044d050:
        MOV edx, dword ptr [ecx]
    stateKernel_0044cf84_0044d052:
        CALL dword ptr [edx + 0x30]
    stateKernel_0044cf84_0044d055:
        ADD esp, -0xc
    stateKernel_0044cf84_0044d058:
        LEA edx, [esp + 0x10]
    stateKernel_0044cf84_0044d05c:
        MOV ecx, ebx
    stateKernel_0044cf84_0044d05e:
        MOV dword ptr [esp], edx
    stateKernel_0044cf84_0044d061:
        FLD dword ptr [esp + 0x1c]
    stateKernel_0044cf84_0044d065:
        FSTP dword ptr [esp + 4]
    stateKernel_0044cf84_0044d069:
        MOV dword ptr [esp + 8], eax
    stateKernel_0044cf84_0044d06d:
        CALL aiRoadTangent
    stateKernel_0044cf84_0044d072:
        FLD dword ptr [esp + 4]
    stateKernel_0044cf84_0044d076:
        FLD st(0)
    stateKernel_0044cf84_0044d078:
        FMUL st(0), st(0)
    stateKernel_0044cf84_0044d07a:
        FLD dword ptr [esp + 8]
    stateKernel_0044cf84_0044d07e:
        FLD st(0)
    stateKernel_0044cf84_0044d080:
        FMUL st(0), st(0)
    stateKernel_0044cf84_0044d082:
        FLD dword ptr [esp + 0xc]
    stateKernel_0044cf84_0044d086:
        FXCH st(1)
    stateKernel_0044cf84_0044d088:
        FADDP st(3), st(0)
    stateKernel_0044cf84_0044d08a:
        FLD st(0)
    stateKernel_0044cf84_0044d08c:
        FMUL st(0), st(0)
    stateKernel_0044cf84_0044d08e:
        FADDP st(3), st(0)
    stateKernel_0044cf84_0044d090:
        FXCH st(2)
    stateKernel_0044cf84_0044d092:
        FSQRT
    stateKernel_0044cf84_0044d094:
        FLD dword ptr [strategyLiteral_008f9fd8]
    stateKernel_0044cf84_0044d09a:
        FCOM st(1)
    stateKernel_0044cf84_0044d09c:
        FNSTSW ax
    stateKernel_0044cf84_0044d09e:
        SAHF
    stateKernel_0044cf84_0044d09f:
        FSTP dword ptr [esp + 0x10]
    stateKernel_0044cf84_0044d0a3:
        JE stateKernel_0044cf84_0044d20d
    stateKernel_0044cf84_0044d0a9:
        FDIV st(3), st(0)
    stateKernel_0044cf84_0044d0ab:
        FDIV st(1), st(0)
    stateKernel_0044cf84_0044d0ad:
        FXCH st(3)
    stateKernel_0044cf84_0044d0af:
        FSTP dword ptr [esp + 0x10]
    stateKernel_0044cf84_0044d0b3:
        FXCH st(2)
    stateKernel_0044cf84_0044d0b5:
        FDIVP st(1), st(0)
    stateKernel_0044cf84_0044d0b7:
        MOV ebx, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044d0ba:
        MOV eax, dword ptr [ebx + 8]
    stateKernel_0044cf84_0044d0bd:
        FLD dword ptr [esp + 0x10]
    stateKernel_0044cf84_0044d0c1:
        FMUL dword ptr [eax + 0x78]
    stateKernel_0044cf84_0044d0c4:
        FXCH st(2)
    stateKernel_0044cf84_0044d0c6:
        FMUL dword ptr [eax + 0x7c]
    stateKernel_0044cf84_0044d0c9:
        FADDP st(2), st(0)
    stateKernel_0044cf84_0044d0cb:
        FMUL dword ptr [eax + 0x80]
    stateKernel_0044cf84_0044d0d1:
        FADDP st(1), st(0)
    stateKernel_0044cf84_0044d0d3:
        FSTP dword ptr [esp + 0x10]
    stateKernel_0044cf84_0044d0d7:
        FLD dword ptr [strategyLiteral_008f9fdc]
    stateKernel_0044cf84_0044d0dd:
        FSTP dword ptr [esp]
    stateKernel_0044cf84_0044d0e0:
        CALL strategyCosFloat
    stateKernel_0044cf84_0044d0e5:
        FLD dword ptr [esp + 0x10]
    stateKernel_0044cf84_0044d0e9:
        FCOMPP
    stateKernel_0044cf84_0044d0eb:
        FNSTSW ax
    stateKernel_0044cf84_0044d0ed:
        SAHF
    stateKernel_0044cf84_0044d0ee:
        JBE stateKernel_0044cf84_0044d203
    stateKernel_0044cf84_0044d0f4:
        MOV eax, dword ptr [ebx + 0x134]
    stateKernel_0044cf84_0044d0fa:
        MOV dword ptr [eax + 0x2c], 5
    stateKernel_0044cf84_0044d101:
        ADD esp, 0x14
    stateKernel_0044cf84_0044d104:
        POP ebx
    stateKernel_0044cf84_0044d105:
        POP ebp
    stateKernel_0044cf84_0044d106:
        POP esi
    stateKernel_0044cf84_0044d107:
        POP edi
    stateKernel_0044cf84_0044d108:
        RET 4
    stateKernel_0044cf84_0044d10b:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044d10e:
        FLD dword ptr [edx + 0xb0]
    stateKernel_0044cf84_0044d114:
        FLD dword ptr [edx + 0xb4]
    stateKernel_0044cf84_0044d11a:
        FSUBR st(0), st(1)
    stateKernel_0044cf84_0044d11c:
        FLD dword ptr [strategyLiteral_008f9fe0]
    stateKernel_0044cf84_0044d122:
        FMULP st(2), st(0)
    stateKernel_0044cf84_0044d124:
        FCOMPP
    stateKernel_0044cf84_0044d126:
        FNSTSW ax
    stateKernel_0044cf84_0044d128:
        SAHF
    stateKernel_0044cf84_0044d129:
        JAE stateKernel_0044cf84_0044d18e
    stateKernel_0044cf84_0044d12b:
        CALL NativeUserOptions
    stateKernel_0044cf84_0044d130:
        CMP dword ptr [eax + 8], 0
    stateKernel_0044cf84_0044d134:
        JG stateKernel_0044cf84_0044d13b
    stateKernel_0044cf84_0044d136:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044d139:
        JMP stateKernel_0044cf84_0044d18e
    stateKernel_0044cf84_0044d13b:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044d13e:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_0044cf84_0044d144:
        PUSH 8
    stateKernel_0044cf84_0044d146:
        CALL strategyZeroArgument
    stateKernel_0044cf84_0044d14b:
        MOVZX eax, al
    stateKernel_0044cf84_0044d14e:
        TEST eax, eax
    stateKernel_0044cf84_0044d150:
        JE stateKernel_0044cf84_0044d159
    stateKernel_0044cf84_0044d152:
        MOV edx, 8
    stateKernel_0044cf84_0044d157:
        JMP stateKernel_0044cf84_0044d175
    stateKernel_0044cf84_0044d159:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044d15c:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_0044cf84_0044d162:
        PUSH 9
    stateKernel_0044cf84_0044d164:
        CALL strategyZeroArgument
    stateKernel_0044cf84_0044d169:
        MOVZX eax, al
    stateKernel_0044cf84_0044d16c:
        TEST eax, eax
    stateKernel_0044cf84_0044d16e:
        JE stateKernel_0044cf84_0044d18b
    stateKernel_0044cf84_0044d170:
        MOV edx, 9
    stateKernel_0044cf84_0044d175:
        MOV eax, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044d178:
        MOV ecx, dword ptr [eax + 0x134]
    stateKernel_0044cf84_0044d17e:
        MOV dword ptr [ecx + 0x2c], edx
    stateKernel_0044cf84_0044d181:
        ADD esp, 0x14
    stateKernel_0044cf84_0044d184:
        POP ebx
    stateKernel_0044cf84_0044d185:
        POP ebp
    stateKernel_0044cf84_0044d186:
        POP esi
    stateKernel_0044cf84_0044d187:
        POP edi
    stateKernel_0044cf84_0044d188:
        RET 4
    stateKernel_0044cf84_0044d18b:
        MOV edx, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044d18e:
        PUSH dword ptr [esp + 0x28]
    stateKernel_0044cf84_0044d192:
        MOV ecx, dword ptr [edx + 0x13c]
    stateKernel_0044cf84_0044d198:
        CALL AdvanceAIHandbrakeTurn
    stateKernel_0044cf84_0044d19d:
        MOV edi, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044d1a0:
        MOV esi, dword ptr [edi + 0x13c]
    stateKernel_0044cf84_0044d1a6:
        XOR edx, edx
    stateKernel_0044cf84_0044d1a8:
        FLD dword ptr [esi + 8]
    stateKernel_0044cf84_0044d1ab:
        MOV ebx, 1
    stateKernel_0044cf84_0044d1b0:
        FCOMP dword ptr [strategyLiteral_008f9fd8]
    stateKernel_0044cf84_0044d1b6:
        FNSTSW ax
    stateKernel_0044cf84_0044d1b8:
        SAHF
    stateKernel_0044cf84_0044d1b9:
        JNE stateKernel_0044cf84_0044d1bd
    stateKernel_0044cf84_0044d1bb:
        MOV ebx, edx
    stateKernel_0044cf84_0044d1bd:
        MOVZX ebx, bl
    stateKernel_0044cf84_0044d1c0:
        TEST ebx, ebx
    stateKernel_0044cf84_0044d1c2:
        JE stateKernel_0044cf84_0044d1f9
    stateKernel_0044cf84_0044d1c4:
        FLD dword ptr [esi + 0x10]
    stateKernel_0044cf84_0044d1c7:
        FLD dword ptr [esi + 0x84]
    stateKernel_0044cf84_0044d1cd:
        FCOM st(1)
    stateKernel_0044cf84_0044d1cf:
        FNSTSW ax
    stateKernel_0044cf84_0044d1d1:
        SAHF
    stateKernel_0044cf84_0044d1d2:
        JAE stateKernel_0044cf84_0044d1d8
    stateKernel_0044cf84_0044d1d4:
        FSTP st(1)
    stateKernel_0044cf84_0044d1d6:
        JMP stateKernel_0044cf84_0044d1e7
    stateKernel_0044cf84_0044d1d8:
        FCHS
    stateKernel_0044cf84_0044d1da:
        FCOM st(1)
    stateKernel_0044cf84_0044d1dc:
        FNSTSW ax
    stateKernel_0044cf84_0044d1de:
        SAHF
    stateKernel_0044cf84_0044d1df:
        FXCH st(1)
    stateKernel_0044cf84_0044d1e1:
        JA stateKernel_0044cf84_0044d1e5
    stateKernel_0044cf84_0044d1e3:
        FST st(1)
    stateKernel_0044cf84_0044d1e5:
        FSTP st(0)
    stateKernel_0044cf84_0044d1e7:
        PUSH edi
    stateKernel_0044cf84_0044d1e8:
        MOV ecx, dword ptr [edi + 0x134]
    stateKernel_0044cf84_0044d1ee:
        FSTP dword ptr [esp]
    stateKernel_0044cf84_0044d1f1:
        CALL strategyTrackingTurn
    stateKernel_0044cf84_0044d1f6:
        MOV edi, dword ptr [ebp + 4]
    stateKernel_0044cf84_0044d1f9:
        MOV eax, dword ptr [edi + 0x134]
    stateKernel_0044cf84_0044d1ff:
        MOV byte ptr [eax + 8], 1
    stateKernel_0044cf84_0044d203:
        ADD esp, 0x14
    stateKernel_0044cf84_0044d206:
        POP ebx
    stateKernel_0044cf84_0044d207:
        POP ebp
    stateKernel_0044cf84_0044d208:
        POP esi
    stateKernel_0044cf84_0044d209:
        POP edi
    stateKernel_0044cf84_0044d20a:
        RET 4
    stateKernel_0044cf84_0044d20d:
        FSTP st(1)
    stateKernel_0044cf84_0044d20f:
        FSTP st(1)
    stateKernel_0044cf84_0044d211:
        FSTP st(1)
    stateKernel_0044cf84_0044d213:
        FSTP st(0)
    stateKernel_0044cf84_0044d215:
        FLD dword ptr [strategyLiteral_008f9fd8]
    stateKernel_0044cf84_0044d21b:
        FLD dword ptr [strategyLiteral_008f9fd8]
    stateKernel_0044cf84_0044d221:
        JMP stateKernel_0044cf84_0044d0b7
    stateKernel_0044cf84_0044d226:
        FSTP st(0)
    stateKernel_0044cf84_0044d228:
        JMP stateKernel_0044cf84_0044d032
    stateKernel_0044cf84_0044d22d:
        FSTP st(0)
    stateKernel_0044cf84_0044d22f:
        JMP stateKernel_0044cf84_0044d02d
    }
}
__declspec(naked) float __fastcall stateKernel_0044d234(NativeAIStateStack*, void*) { //0044d234
    __asm {
    stateKernel_0044d234_0044d234:
        PUSH edi
    stateKernel_0044d234_0044d235:
        SUB esp, 8
    stateKernel_0044d234_0044d238:
        MOV edi, ecx
    stateKernel_0044d234_0044d23a:
        MOV eax, dword ptr [edi + 4]
    stateKernel_0044d234_0044d23d:
        FLD dword ptr [eax + 0xb0]
    stateKernel_0044d234_0044d243:
        MOV ecx, dword ptr [eax + 0xd0]
    stateKernel_0044d234_0044d249:
        MOV edx, dword ptr [ecx]
    stateKernel_0044d234_0044d24b:
        FST dword ptr [esp + 4]
    stateKernel_0044d234_0044d24f:
        FLD dword ptr [eax + 0xb4]
    stateKernel_0044d234_0044d255:
        FSUBP st(1), st(0)
    stateKernel_0044d234_0044d257:
        FSTP dword ptr [esp]
    stateKernel_0044d234_0044d25a:
        CALL dword ptr [edx + 0x88]
    stateKernel_0044d234_0044d260:
        MOV edx, dword ptr [edi + 4]
    stateKernel_0044d234_0044d263:
        FCOMP dword ptr [edx + 0xac]
    stateKernel_0044d234_0044d269:
        FNSTSW ax
    stateKernel_0044d234_0044d26b:
        SAHF
    stateKernel_0044d234_0044d26c:
        JAE stateKernel_0044d234_0044d2b1
    stateKernel_0044d234_0044d26e:
        FLD dword ptr [esp + 4]
    stateKernel_0044d234_0044d272:
        FMUL dword ptr [strategyLiteral_008f9fe4]
    stateKernel_0044d234_0044d278:
        FLD dword ptr [esp]
    stateKernel_0044d234_0044d27b:
        FCOMPP
    stateKernel_0044d234_0044d27d:
        FNSTSW ax
    stateKernel_0044d234_0044d27f:
        SAHF
    stateKernel_0044d234_0044d280:
        JAE stateKernel_0044d234_0044d2a6
    stateKernel_0044d234_0044d282:
        FLD dword ptr [strategyLiteral_008f9fe8]
    stateKernel_0044d234_0044d288:
        MOV edx, dword ptr [edx + 0xd0]
    stateKernel_0044d234_0044d28e:
        FCOM dword ptr [edx + 0x610]
    stateKernel_0044d234_0044d294:
        FNSTSW ax
    stateKernel_0044d234_0044d296:
        SAHF
    stateKernel_0044d234_0044d297:
        JAE stateKernel_0044d234_0044d2b7
    stateKernel_0044d234_0044d299:
        FSTP st(0)
    stateKernel_0044d234_0044d29b:
        FLD dword ptr [strategyLiteral_008f9fec]
    stateKernel_0044d234_0044d2a1:
        ADD esp, 8
    stateKernel_0044d234_0044d2a4:
        POP edi
    stateKernel_0044d234_0044d2a5:
        RET
    stateKernel_0044d234_0044d2a6:
        FLD dword ptr [strategyLiteral_008f9fe8]
    stateKernel_0044d234_0044d2ac:
        ADD esp, 8
    stateKernel_0044d234_0044d2af:
        POP edi
    stateKernel_0044d234_0044d2b0:
        RET
    stateKernel_0044d234_0044d2b1:
        FLD dword ptr [strategyLiteral_008f9fe8]
    stateKernel_0044d234_0044d2b7:
        ADD esp, 8
    stateKernel_0044d234_0044d2ba:
        POP edi
    stateKernel_0044d234_0044d2bb:
        RET
    }
}
__declspec(naked) void __fastcall strategyDispatchChildren(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t) { //004443cc
    __asm {
    strategyDispatchChildren_004443cc:
        SUB esp, 8
    strategyDispatchChildren_004443cf:
        XOR edx, edx
    strategyDispatchChildren_004443d1:
        MOV eax, dword ptr [ecx + 0x10]
    strategyDispatchChildren_004443d4:
        TEST eax, eax
    strategyDispatchChildren_004443d6:
        JLE strategyDispatchChildren_0044440d
    strategyDispatchChildren_004443d8:
        MOV dword ptr [esp + 4], ebx
    strategyDispatchChildren_004443dc:
        MOV ebx, edx
    strategyDispatchChildren_004443de:
        MOV dword ptr [esp], esi
    strategyDispatchChildren_004443e1:
        MOV esi, ecx
    strategyDispatchChildren_004443e3:
        MOV edx, dword ptr [esi + 0x14]
    strategyDispatchChildren_004443e6:
        MOV ecx, dword ptr [edx + ebx*4]
    strategyDispatchChildren_004443e9:
        MOV edx, dword ptr [ecx + 8]
    strategyDispatchChildren_004443ec:
        TEST edx, edx
    strategyDispatchChildren_004443ee:
        JE strategyDispatchChildren_00444401
    strategyDispatchChildren_004443f0:
        PUSH dword ptr [esp + 0x14]
    strategyDispatchChildren_004443f4:
        PUSH dword ptr [esp + 0x14]
    strategyDispatchChildren_004443f8:
        PUSH dword ptr [esp + 0x14]
    strategyDispatchChildren_004443fc:
        CALL edx
    strategyDispatchChildren_004443fe:
        MOV eax, dword ptr [esi + 0x10]
    strategyDispatchChildren_00444401:
        INC ebx
    strategyDispatchChildren_00444402:
        CMP ebx, eax
    strategyDispatchChildren_00444404:
        JL strategyDispatchChildren_004443e3
    strategyDispatchChildren_00444406:
        MOV ebx, dword ptr [esp + 4]
    strategyDispatchChildren_0044440a:
        MOV esi, dword ptr [esp]
    strategyDispatchChildren_0044440d:
        ADD esp, 8
    strategyDispatchChildren_00444410:
        RET 0xc
    }
}
__declspec(naked) void __fastcall strategyPushDispatch(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t) { //00449ab0
    __asm {
    strategyPushDispatch_00449ab0:
        MOV dword ptr [ecx + 0x2c], 0x3f800000
    strategyPushDispatch_00449ab7:
        RET 0xc
    }
}
__declspec(naked) void __fastcall strategySelectChild(NativeAIStateStack*, void*) { //00444414
    __asm {
    strategySelectChild_00444414:
        PUSH esi
    strategySelectChild_00444415:
        PUSH ebx
    strategySelectChild_00444416:
        SUB esp, 8
    strategySelectChild_00444419:
        MOV esi, ecx
    strategySelectChild_0044441b:
        FLD dword ptr [strategyLiteral_008f9da0]
    strategySelectChild_00444421:
        XOR ebx, ebx
    strategySelectChild_00444423:
        XOR eax, eax
    strategySelectChild_00444425:
        CMP dword ptr [esi + 0x10], 0
    strategySelectChild_00444429:
        JLE strategySelectChild_00444481
    strategySelectChild_0044442b:
        MOV dword ptr [esp], edi
    strategySelectChild_0044442e:
        MOV edi, eax
    strategySelectChild_00444430:
        FSTP dword ptr [esp + 4]
    strategySelectChild_00444434:
        MOV edx, dword ptr [esi + 0x14]
    strategySelectChild_00444437:
        MOV ecx, dword ptr [edx + edi*4]
    strategySelectChild_0044443a:
        MOV edx, dword ptr [ecx]
    strategySelectChild_0044443c:
        CALL dword ptr [edx + 0x18]
    strategySelectChild_0044443f:
        FCOM dword ptr [esp + 4]
    strategySelectChild_00444443:
        FNSTSW ax
    strategySelectChild_00444445:
        SAHF
    strategySelectChild_00444446:
        JBE strategySelectChild_00444452
    strategySelectChild_00444448:
        FST dword ptr [esp + 4]
    strategySelectChild_0044444c:
        MOV edx, dword ptr [esi + 0x14]
    strategySelectChild_0044444f:
        MOV ebx, dword ptr [edx + edi*4]
    strategySelectChild_00444452:
        FSTP st(0)
    strategySelectChild_00444454:
        INC edi
    strategySelectChild_00444455:
        CMP edi, dword ptr [esi + 0x10]
    strategySelectChild_00444458:
        JL strategySelectChild_00444434
    strategySelectChild_0044445a:
        MOV edi, dword ptr [esp]
    strategySelectChild_0044445d:
        MOV ecx, dword ptr [esi + 0x1c]
    strategySelectChild_00444460:
        CMP ebx, ecx
    strategySelectChild_00444462:
        JE strategySelectChild_0044447b
    strategySelectChild_00444464:
        TEST ecx, ecx
    strategySelectChild_00444466:
        JE strategySelectChild_0044446d
    strategySelectChild_00444468:
        MOV eax, dword ptr [ecx]
    strategySelectChild_0044446a:
        CALL dword ptr [eax + 0x14]
    strategySelectChild_0044446d:
        TEST ebx, ebx
    strategySelectChild_0044446f:
        JE strategySelectChild_00444478
    strategySelectChild_00444471:
        MOV eax, dword ptr [ebx]
    strategySelectChild_00444473:
        MOV ecx, ebx
    strategySelectChild_00444475:
        CALL dword ptr [eax + 0x10]
    strategySelectChild_00444478:
        MOV dword ptr [esi + 0x1c], ebx
    strategySelectChild_0044447b:
        ADD esp, 8
    strategySelectChild_0044447e:
        POP ebx
    strategySelectChild_0044447f:
        POP esi
    strategySelectChild_00444480:
        RET
    strategySelectChild_00444481:
        FSTP st(0)
    strategySelectChild_00444483:
        JMP strategySelectChild_0044445d
    }
}
__declspec(naked) void __fastcall strategyTrackingPoint(NativeAIPathTracking*, void*, const NativeScoreVector*) { //0044f034
    __asm {
    strategyTrackingPoint_0044f034:
        PUSH edi
    strategyTrackingPoint_0044f035:
        MOV eax, dword ptr [esp + 8]
    strategyTrackingPoint_0044f039:
        MOV dword ptr [ecx], 0x3f800000
    strategyTrackingPoint_0044f03f:
        XOR edx, edx
    strategyTrackingPoint_0044f041:
        MOV dword ptr [ecx + 4], edx
    strategyTrackingPoint_0044f044:
        MOV byte ptr [ecx + 8], dl
    strategyTrackingPoint_0044f047:
        MOV byte ptr [ecx + 9], dl
    strategyTrackingPoint_0044f04a:
        MOV dword ptr [ecx + 0x2c], edx
    strategyTrackingPoint_0044f04d:
        MOV byte ptr [ecx + 0x10], dl
    strategyTrackingPoint_0044f050:
        MOV edi, dword ptr [eax]
    strategyTrackingPoint_0044f052:
        MOV dword ptr [ecx + 0x18], edi
    strategyTrackingPoint_0044f055:
        MOV edi, dword ptr [eax + 4]
    strategyTrackingPoint_0044f058:
        MOV dword ptr [ecx + 0x1c], edi
    strategyTrackingPoint_0044f05b:
        MOV eax, dword ptr [eax + 8]
    strategyTrackingPoint_0044f05e:
        MOV dword ptr [ecx + 0x20], eax
    strategyTrackingPoint_0044f061:
        MOV dword ptr [ecx + 0x14], edx
    strategyTrackingPoint_0044f064:
        POP edi
    strategyTrackingPoint_0044f065:
        RET 4
    }
}
__declspec(naked) void __fastcall strategyTrackingRoad(NativeAIPathTracking*, void*, float, std::uint8_t) { //0044f068
    __asm {
    strategyTrackingRoad_0044f068:
        MOV edx, dword ptr [esp + 4]
    strategyTrackingRoad_0044f06c:
        XOR eax, eax
    strategyTrackingRoad_0044f06e:
        MOV dword ptr [ecx], 0x3f800000
    strategyTrackingRoad_0044f074:
        MOV dword ptr [ecx + 4], eax
    strategyTrackingRoad_0044f077:
        MOV byte ptr [ecx + 8], al
    strategyTrackingRoad_0044f07a:
        MOV byte ptr [ecx + 9], al
    strategyTrackingRoad_0044f07d:
        MOV dword ptr [ecx + 0x2c], eax
    strategyTrackingRoad_0044f080:
        MOV byte ptr [ecx + 0x10], al
    strategyTrackingRoad_0044f083:
        MOV dword ptr [ecx + 0x24], edx
    strategyTrackingRoad_0044f086:
        MOVZX eax, byte ptr [esp + 8]
    strategyTrackingRoad_0044f08b:
        MOV byte ptr [ecx + 0x28], al
    strategyTrackingRoad_0044f08e:
        MOV dword ptr [ecx + 0x14], 1
    strategyTrackingRoad_0044f095:
        RET 8
    }
}
__declspec(naked) void __fastcall strategyTrackingTurn(NativeAIPathTracking*, void*, float) { //0044f098
    __asm {
    strategyTrackingTurn_0044f098:
        MOV eax, dword ptr [esp + 4]
    strategyTrackingTurn_0044f09c:
        XOR edx, edx
    strategyTrackingTurn_0044f09e:
        MOV byte ptr [ecx + 9], 1
    strategyTrackingTurn_0044f0a2:
        MOV dword ptr [ecx + 0xc], eax
    strategyTrackingTurn_0044f0a5:
        MOV byte ptr [ecx + 8], dl
    strategyTrackingTurn_0044f0a8:
        MOV dword ptr [ecx], edx
    strategyTrackingTurn_0044f0aa:
        RET 4
    }
}
__declspec(naked) std::uint32_t __fastcall strategyClaimSharedFlag(std::uint32_t, void*, NativeAISharedState*) { //004538c0
    __asm {
    strategyClaimSharedFlag_004538c0:
        MOV edx, dword ptr [esp + 4]
    strategyClaimSharedFlag_004538c4:
        MOVZX eax, byte ptr [edx + ecx]
    strategyClaimSharedFlag_004538c8:
        TEST eax, eax
    strategyClaimSharedFlag_004538ca:
        JE strategyClaimSharedFlag_004538d1
    strategyClaimSharedFlag_004538cc:
        XOR eax, eax
    strategyClaimSharedFlag_004538ce:
        RET 4
    strategyClaimSharedFlag_004538d1:
        MOV byte ptr [edx + ecx], 1
    strategyClaimSharedFlag_004538d5:
        MOV eax, 1
    strategyClaimSharedFlag_004538da:
        RET 4
    }
}
__declspec(naked) void __fastcall strategyReleaseSharedFlag(std::uint32_t, void*, NativeAISharedState*) { //004538e0
    __asm {
    strategyReleaseSharedFlag_004538e0:
        MOV eax, dword ptr [esp + 4]
    strategyReleaseSharedFlag_004538e4:
        MOV byte ptr [eax + ecx], 0
    strategyReleaseSharedFlag_004538e8:
        RET 4
    }
}
__declspec(naked) std::uint32_t __fastcall strategySharedFlagFree(std::uint32_t, void*, NativeAISharedState*) { //004538ec
    __asm {
    strategySharedFlagFree_004538ec:
        MOV edx, dword ptr [esp + 4]
    strategySharedFlagFree_004538f0:
        MOVZX eax, byte ptr [edx + ecx]
    strategySharedFlagFree_004538f4:
        TEST eax, eax
    strategySharedFlagFree_004538f6:
        MOV eax, 0
    strategySharedFlagFree_004538fb:
        SETE al
    strategySharedFlagFree_004538fe:
        RET 4
    }
}
__declspec(naked) void __fastcall strategyResetBumpedVehicle(NativeAIStateStack*, void*, float) { //0044ccc0
    __asm {
    strategyResetBumpedVehicle_0044ccc0:
        PUSH esi
    strategyResetBumpedVehicle_0044ccc1:
        SUB esp, 0x28
    strategyResetBumpedVehicle_0044ccc4:
        MOV esi, ecx
    strategyResetBumpedVehicle_0044ccc6:
        FLD dword ptr [strategyLiteral_008f9fc4]
    strategyResetBumpedVehicle_0044cccc:
        FCOM dword ptr [esi + 0x2c]
    strategyResetBumpedVehicle_0044cccf:
        FNSTSW ax
    strategyResetBumpedVehicle_0044ccd1:
        SAHF
    strategyResetBumpedVehicle_0044ccd2:
        JA strategyResetBumpedVehicle_0044cf30
    strategyResetBumpedVehicle_0044ccd8:
        FLD dword ptr [esi + 0x20]
    strategyResetBumpedVehicle_0044ccdb:
        FCOM st(1)
    strategyResetBumpedVehicle_0044ccdd:
        FNSTSW ax
    strategyResetBumpedVehicle_0044ccdf:
        SAHF
    strategyResetBumpedVehicle_0044cce0:
        JBE strategyResetBumpedVehicle_0044cce9
    strategyResetBumpedVehicle_0044cce2:
        FSUB dword ptr [esp + 0x30]
    strategyResetBumpedVehicle_0044cce6:
        FST dword ptr [esi + 0x20]
    strategyResetBumpedVehicle_0044cce9:
        FCOMP st(1)
    strategyResetBumpedVehicle_0044cceb:
        FNSTSW ax
    strategyResetBumpedVehicle_0044cced:
        SAHF
    strategyResetBumpedVehicle_0044ccee:
        JBE strategyResetBumpedVehicle_0044ccf9
    strategyResetBumpedVehicle_0044ccf0:
        FSTP st(0)
    strategyResetBumpedVehicle_0044ccf2:
        ADD esp, 0x28
    strategyResetBumpedVehicle_0044ccf5:
        POP esi
    strategyResetBumpedVehicle_0044ccf6:
        RET 4
    strategyResetBumpedVehicle_0044ccf9:
        FLD dword ptr [esi + 0x28]
    strategyResetBumpedVehicle_0044ccfc:
        FMUL st(0), st(0)
    strategyResetBumpedVehicle_0044ccfe:
        MOV edx, dword ptr [esi + 4]
    strategyResetBumpedVehicle_0044cd01:
        FSTP dword ptr [esp + 0x20]
    strategyResetBumpedVehicle_0044cd05:
        MOV ecx, dword ptr [edx + 8]
    strategyResetBumpedVehicle_0044cd08:
        FLD dword ptr [edx + 0x188]
    strategyResetBumpedVehicle_0044cd0e:
        FLD dword ptr [edx + 0x184]
    strategyResetBumpedVehicle_0044cd14:
        FST dword ptr [esp + 0x1c]
    strategyResetBumpedVehicle_0044cd18:
        FLD dword ptr [edx + 0x180]
    strategyResetBumpedVehicle_0044cd1e:
        FST dword ptr [esp + 0x18]
    strategyResetBumpedVehicle_0044cd22:
        FLD dword ptr [ecx + 0x168]
    strategyResetBumpedVehicle_0044cd28:
        FLD dword ptr [ecx + 0x16c]
    strategyResetBumpedVehicle_0044cd2e:
        FLD st(1)
    strategyResetBumpedVehicle_0044cd30:
        FMULP st(3), st(0)
    strategyResetBumpedVehicle_0044cd32:
        FLD dword ptr [ecx + 0x170]
    strategyResetBumpedVehicle_0044cd38:
        FLD st(1)
    strategyResetBumpedVehicle_0044cd3a:
        FMULP st(5), st(0)
    strategyResetBumpedVehicle_0044cd3c:
        FXCH st(4)
    strategyResetBumpedVehicle_0044cd3e:
        FADDP st(3), st(0)
    strategyResetBumpedVehicle_0044cd40:
        FLD st(3)
    strategyResetBumpedVehicle_0044cd42:
        FMUL st(0), st(5)
    strategyResetBumpedVehicle_0044cd44:
        FADDP st(3), st(0)
    strategyResetBumpedVehicle_0044cd46:
        FXCH st(2)
    strategyResetBumpedVehicle_0044cd48:
        FCOMP dword ptr [strategyLiteral_008f9fc8]
    strategyResetBumpedVehicle_0044cd4e:
        FNSTSW ax
    strategyResetBumpedVehicle_0044cd50:
        SAHF
    strategyResetBumpedVehicle_0044cd51:
        JAE strategyResetBumpedVehicle_0044ce09
    strategyResetBumpedVehicle_0044cd57:
        FXCH st(2)
    strategyResetBumpedVehicle_0044cd59:
        FSTP dword ptr [esp + 0x24]
    strategyResetBumpedVehicle_0044cd5d:
        FLD dword ptr [ecx + 0x78]
    strategyResetBumpedVehicle_0044cd60:
        FLD dword ptr [ecx + 0x7c]
    strategyResetBumpedVehicle_0044cd63:
        FLD dword ptr [ecx + 0x80]
    strategyResetBumpedVehicle_0044cd69:
        FXCH st(2)
    strategyResetBumpedVehicle_0044cd6b:
        FMUL dword ptr [esp + 0x18]
    strategyResetBumpedVehicle_0044cd6f:
        FXCH st(5)
    strategyResetBumpedVehicle_0044cd71:
        FMULP st(2), st(0)
    strategyResetBumpedVehicle_0044cd73:
        FMUL dword ptr [esp + 0x1c]
    strategyResetBumpedVehicle_0044cd77:
        FADDP st(4), st(0)
    strategyResetBumpedVehicle_0044cd79:
        FADDP st(3), st(0)
    strategyResetBumpedVehicle_0044cd7b:
        FXCH st(2)
    strategyResetBumpedVehicle_0044cd7d:
        FCOMP st(3)
    strategyResetBumpedVehicle_0044cd7f:
        FXCH st(2)
    strategyResetBumpedVehicle_0044cd81:
        FSTP st(0)
    strategyResetBumpedVehicle_0044cd83:
        FNSTSW ax
    strategyResetBumpedVehicle_0044cd85:
        SAHF
    strategyResetBumpedVehicle_0044cd86:
        FLD dword ptr [esp + 0x24]
    strategyResetBumpedVehicle_0044cd8a:
        JB strategyResetBumpedVehicle_0044cdaf
    strategyResetBumpedVehicle_0044cd8c:
        FXCH st(2)
    strategyResetBumpedVehicle_0044cd8e:
        FMUL st(0), st(0)
    strategyResetBumpedVehicle_0044cd90:
        FXCH st(1)
    strategyResetBumpedVehicle_0044cd92:
        FMUL st(0), st(0)
    strategyResetBumpedVehicle_0044cd94:
        FADD st(1), st(0)
    strategyResetBumpedVehicle_0044cd96:
        FXCH st(2)
    strategyResetBumpedVehicle_0044cd98:
        FMUL st(0), st(0)
    strategyResetBumpedVehicle_0044cd9a:
        FADD st(1), st(0)
    strategyResetBumpedVehicle_0044cd9c:
        FXCH st(1)
    strategyResetBumpedVehicle_0044cd9e:
        FCOM dword ptr [esp + 0x20]
    strategyResetBumpedVehicle_0044cda2:
        FNSTSW ax
    strategyResetBumpedVehicle_0044cda4:
        SAHF
    strategyResetBumpedVehicle_0044cda5:
        FXCH st(2)
    strategyResetBumpedVehicle_0044cda7:
        FXCH st(1)
    strategyResetBumpedVehicle_0044cda9:
        JAE strategyResetBumpedVehicle_0044cf39
    strategyResetBumpedVehicle_0044cdaf:
        FSTP st(2)
    strategyResetBumpedVehicle_0044cdb1:
        FSTP st(0)
    strategyResetBumpedVehicle_0044cdb3:
        FSTP st(0)
    strategyResetBumpedVehicle_0044cdb5:
        MOVZX eax, byte ptr [edx + 0xe4]
    strategyResetBumpedVehicle_0044cdbc:
        TEST eax, eax
    strategyResetBumpedVehicle_0044cdbe:
        JE strategyResetBumpedVehicle_0044cdef
    strategyResetBumpedVehicle_0044cdc0:
        MOV eax, 0x64
    strategyResetBumpedVehicle_0044cdc5:
        MOV edx, 0xff
    strategyResetBumpedVehicle_0044cdca:
        MOV ecx, OFFSET strategyString_009c5324
    strategyResetBumpedVehicle_0044cdcf:
        MOV byte ptr [esp + 0x14], al
    strategyResetBumpedVehicle_0044cdd3:
        MOV byte ptr [esp + 0x15], dl
    strategyResetBumpedVehicle_0044cdd7:
        MOV byte ptr [esp + 0x16], al
    strategyResetBumpedVehicle_0044cddb:
        MOV byte ptr [esp + 0x17], dl
    strategyResetBumpedVehicle_0044cddf:
        PUSH dword ptr [esp + 0x14]
    strategyResetBumpedVehicle_0044cde3:
        XOR edx, edx
    strategyResetBumpedVehicle_0044cde5:
        PUSH 0
    strategyResetBumpedVehicle_0044cde7:
        CALL aiAddDebugText
    strategyResetBumpedVehicle_0044cdec:
        MOV edx, dword ptr [esi + 4]
    strategyResetBumpedVehicle_0044cdef:
        MOV eax, dword ptr [edx + 0xd0]
    strategyResetBumpedVehicle_0044cdf5:
        MOV byte ptr [eax + 0x390], 1
    strategyResetBumpedVehicle_0044cdfc:
        MOV edx, dword ptr [esi + 0x2c]
    strategyResetBumpedVehicle_0044cdff:
        MOV dword ptr [esi + 0x20], edx
    strategyResetBumpedVehicle_0044ce02:
        ADD esp, 0x28
    strategyResetBumpedVehicle_0044ce05:
        POP esi
    strategyResetBumpedVehicle_0044ce06:
        RET 4
    strategyResetBumpedVehicle_0044ce09:
        FSTP st(3)
    strategyResetBumpedVehicle_0044ce0b:
        FSTP st(3)
    strategyResetBumpedVehicle_0044ce0d:
        FXCH st(1)
    strategyResetBumpedVehicle_0044ce0f:
        FMUL st(0), st(0)
    strategyResetBumpedVehicle_0044ce11:
        FXCH st(2)
    strategyResetBumpedVehicle_0044ce13:
        FMUL st(0), st(0)
    strategyResetBumpedVehicle_0044ce15:
        FADDP st(2), st(0)
    strategyResetBumpedVehicle_0044ce17:
        FMUL st(0), st(0)
    strategyResetBumpedVehicle_0044ce19:
        FADDP st(1), st(0)
    strategyResetBumpedVehicle_0044ce1b:
        FCOMP dword ptr [esp + 0x20]
    strategyResetBumpedVehicle_0044ce1f:
        FNSTSW ax
    strategyResetBumpedVehicle_0044ce21:
        SAHF
    strategyResetBumpedVehicle_0044ce22:
        JAE strategyResetBumpedVehicle_0044cf29
    strategyResetBumpedVehicle_0044ce28:
        MOV eax, dword ptr [edx + 0xd0]
    strategyResetBumpedVehicle_0044ce2e:
        MOV ecx, dword ptr [eax + 0x794]
    strategyResetBumpedVehicle_0044ce34:
        MOV eax, dword ptr [ecx + 0x20]
    strategyResetBumpedVehicle_0044ce37:
        FLD dword ptr [ecx + 0x20]
    strategyResetBumpedVehicle_0044ce3a:
        FMUL st(0), st(0)
    strategyResetBumpedVehicle_0044ce3c:
        MOV dword ptr [esp + 8], eax
    strategyResetBumpedVehicle_0044ce40:
        MOV eax, dword ptr [ecx + 0x24]
    strategyResetBumpedVehicle_0044ce43:
        FLD dword ptr [ecx + 0x24]
    strategyResetBumpedVehicle_0044ce46:
        FMUL st(0), st(0)
    strategyResetBumpedVehicle_0044ce48:
        FADDP st(1), st(0)
    strategyResetBumpedVehicle_0044ce4a:
        MOV dword ptr [esp + 0xc], eax
    strategyResetBumpedVehicle_0044ce4e:
        MOV eax, dword ptr [ecx + 0x28]
    strategyResetBumpedVehicle_0044ce51:
        FLD dword ptr [ecx + 0x28]
    strategyResetBumpedVehicle_0044ce54:
        FMUL st(0), st(0)
    strategyResetBumpedVehicle_0044ce56:
        FADDP st(1), st(0)
    strategyResetBumpedVehicle_0044ce58:
        MOV dword ptr [esp + 0x10], eax
    strategyResetBumpedVehicle_0044ce5c:
        FLD dword ptr [esi + 0x24]
    strategyResetBumpedVehicle_0044ce5f:
        FMUL st(0), st(0)
    strategyResetBumpedVehicle_0044ce61:
        FCOMPP
    strategyResetBumpedVehicle_0044ce63:
        FNSTSW ax
    strategyResetBumpedVehicle_0044ce65:
        SAHF
    strategyResetBumpedVehicle_0044ce66:
        JAE strategyResetBumpedVehicle_0044cebc
    strategyResetBumpedVehicle_0044ce68:
        MOVZX eax, byte ptr [edx + 0xe4]
    strategyResetBumpedVehicle_0044ce6f:
        TEST eax, eax
    strategyResetBumpedVehicle_0044ce71:
        JE strategyResetBumpedVehicle_0044cea2
    strategyResetBumpedVehicle_0044ce73:
        MOV eax, 0x64
    strategyResetBumpedVehicle_0044ce78:
        MOV edx, 0xff
    strategyResetBumpedVehicle_0044ce7d:
        MOV ecx, OFFSET strategyString_009c5334
    strategyResetBumpedVehicle_0044ce82:
        MOV byte ptr [esp + 4], al
    strategyResetBumpedVehicle_0044ce86:
        MOV byte ptr [esp + 5], dl
    strategyResetBumpedVehicle_0044ce8a:
        MOV byte ptr [esp + 6], al
    strategyResetBumpedVehicle_0044ce8e:
        MOV byte ptr [esp + 7], dl
    strategyResetBumpedVehicle_0044ce92:
        PUSH dword ptr [esp + 4]
    strategyResetBumpedVehicle_0044ce96:
        XOR edx, edx
    strategyResetBumpedVehicle_0044ce98:
        PUSH 0
    strategyResetBumpedVehicle_0044ce9a:
        CALL aiAddDebugText
    strategyResetBumpedVehicle_0044ce9f:
        MOV edx, dword ptr [esi + 4]
    strategyResetBumpedVehicle_0044cea2:
        MOV eax, dword ptr [edx + 0xd0]
    strategyResetBumpedVehicle_0044cea8:
        MOV byte ptr [eax + 0x390], 1
    strategyResetBumpedVehicle_0044ceaf:
        MOV edx, dword ptr [esi + 0x2c]
    strategyResetBumpedVehicle_0044ceb2:
        MOV dword ptr [esi + 0x20], edx
    strategyResetBumpedVehicle_0044ceb5:
        ADD esp, 0x28
    strategyResetBumpedVehicle_0044ceb8:
        POP esi
    strategyResetBumpedVehicle_0044ceb9:
        RET 4
    strategyResetBumpedVehicle_0044cebc:
        MOV eax, dword ptr [edx + 8]
    strategyResetBumpedVehicle_0044cebf:
        FLD dword ptr [eax + 0x70]
    strategyResetBumpedVehicle_0044cec2:
        FCOMP dword ptr [strategyLiteral_008f9fcc]
    strategyResetBumpedVehicle_0044cec8:
        FNSTSW ax
    strategyResetBumpedVehicle_0044ceca:
        SAHF
    strategyResetBumpedVehicle_0044cecb:
        JAE strategyResetBumpedVehicle_0044cf29
    strategyResetBumpedVehicle_0044cecd:
        MOV eax, dword ptr [edx + 0xd0]
    strategyResetBumpedVehicle_0044ced3:
        MOVZX ecx, byte ptr [eax + 0x5ac]
    strategyResetBumpedVehicle_0044ceda:
        TEST ecx, ecx
    strategyResetBumpedVehicle_0044cedc:
        JNE strategyResetBumpedVehicle_0044cf29
    strategyResetBumpedVehicle_0044cede:
        MOVZX edx, byte ptr [edx + 0xe4]
    strategyResetBumpedVehicle_0044cee5:
        TEST edx, edx
    strategyResetBumpedVehicle_0044cee7:
        JE strategyResetBumpedVehicle_0044cf1c
    strategyResetBumpedVehicle_0044cee9:
        MOV eax, 0x64
    strategyResetBumpedVehicle_0044ceee:
        MOV edx, 0xff
    strategyResetBumpedVehicle_0044cef3:
        MOV ecx, OFFSET strategyString_009c5344
    strategyResetBumpedVehicle_0044cef8:
        MOV byte ptr [esp], al
    strategyResetBumpedVehicle_0044cefb:
        MOV byte ptr [esp + 1], dl
    strategyResetBumpedVehicle_0044ceff:
        MOV byte ptr [esp + 2], al
    strategyResetBumpedVehicle_0044cf03:
        MOV byte ptr [esp + 3], dl
    strategyResetBumpedVehicle_0044cf07:
        PUSH dword ptr [esp]
    strategyResetBumpedVehicle_0044cf0a:
        XOR edx, edx
    strategyResetBumpedVehicle_0044cf0c:
        PUSH 0
    strategyResetBumpedVehicle_0044cf0e:
        CALL aiAddDebugText
    strategyResetBumpedVehicle_0044cf13:
        MOV eax, dword ptr [esi + 4]
    strategyResetBumpedVehicle_0044cf16:
        MOV eax, dword ptr [eax + 0xd0]
    strategyResetBumpedVehicle_0044cf1c:
        MOV byte ptr [eax + 0x390], 1
    strategyResetBumpedVehicle_0044cf23:
        MOV eax, dword ptr [esi + 0x2c]
    strategyResetBumpedVehicle_0044cf26:
        MOV dword ptr [esi + 0x20], eax
    strategyResetBumpedVehicle_0044cf29:
        ADD esp, 0x28
    strategyResetBumpedVehicle_0044cf2c:
        POP esi
    strategyResetBumpedVehicle_0044cf2d:
        RET 4
    strategyResetBumpedVehicle_0044cf30:
        FSTP st(0)
    strategyResetBumpedVehicle_0044cf32:
        ADD esp, 0x28
    strategyResetBumpedVehicle_0044cf35:
        POP esi
    strategyResetBumpedVehicle_0044cf36:
        RET 4
    strategyResetBumpedVehicle_0044cf39:
        FSTP st(0)
    strategyResetBumpedVehicle_0044cf3b:
        FSTP st(0)
    strategyResetBumpedVehicle_0044cf3d:
        FSTP st(0)
    strategyResetBumpedVehicle_0044cf3f:
        ADD esp, 0x28
    strategyResetBumpedVehicle_0044cf42:
        POP esi
    strategyResetBumpedVehicle_0044cf43:
        RET 4
    }
}
const NativeAIStateStackMethods stateTableabstract{ //009c4640
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&destroyState),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&_purecall),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&_purecall),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&_purecall),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&strategyDeactivateChild),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&_purecall),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameStandardRaceRoot(NativeAIStateStack*, void*) { return "StandardRaceRoot"; } //00444814,MOV EAX literal
void __fastcall stateDestroyStandardRaceRoot(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::StandardRaceRoot); destroyState(value,nullptr,flags); } //00444488
const NativeAIStateStackMethods stateTableStandardRaceRoot{ //009c4660
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyStandardRaceRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameStandardRaceRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadStandardRace),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00444928),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_0044c9ec),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00444968),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameBlocking(NativeAIStateStack*, void*) { return "Blocking"; } //0044481c,MOV EAX literal
void __fastcall stateDestroyBlocking(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::Blocking); destroyState(value,nullptr,flags); } //0044458c
const NativeAIStateStackMethods stateTableBlocking{ //009c4680
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyBlocking),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameBlocking),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadBlocking),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00444970),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00444af8),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameRaceAttack(NativeAIStateStack*, void*) { return "RaceAttack"; } //00444824,MOV EAX literal
void __fastcall stateDestroyRaceAttack(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::RaceAttack); destroyState(value,nullptr,flags); } //00444690
const NativeAIStateStackMethods stateTableRaceAttack{ //009c46a0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyRaceAttack),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameRaceAttack),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&strategyEmptyLoad),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00444b14),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00444e18),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameNormalDrive(NativeAIStateStack*, void*) { return "NormalDrive"; } //0044482c,MOV EAX literal
void __fastcall stateDestroyNormalDrive(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::NormalDrive); destroyState(value,nullptr,flags); } //00444794
const NativeAIStateStackMethods stateTableNormalDrive{ //009c46c0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyNormalDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameNormalDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadNormalDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_0044dda8),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&stateKernel_0044e2e8),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_0044e304),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_0044e32c),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameAirAutoAdjust(NativeAIStateStack*, void*) { return "AirAutoAdjust"; } //00444834,MOV EAX literal
void __fastcall stateDestroyAirAutoAdjust(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::AirAutoAdjust); destroyState(value,nullptr,flags); } //004447b4
const NativeAIStateStackMethods stateTableAirAutoAdjust{ //009c46e0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyAirAutoAdjust),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameAirAutoAdjust),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadAirAdjust),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_0044e364),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&stateKernel_0044e684),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_0044e684),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_0044e68c),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameSpringboardJump(NativeAIStateStack*, void*) { return "SpringboardJump"; } //0044483c,MOV EAX literal
void __fastcall stateDestroySpringboardJump(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::SpringboardJump); destroyState(value,nullptr,flags); } //004447d4
const NativeAIStateStackMethods stateTableSpringboardJump{ //009c4700
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroySpringboardJump),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameSpringboardJump),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&strategyEmptyLoad),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_0044e730),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_0044e768),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameTurboSkidAlign(NativeAIStateStack*, void*) { return "TurboSkidAlign"; } //00444844,MOV EAX literal
void __fastcall stateDestroyTurboSkidAlign(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::TurboSkidAlign); destroyState(value,nullptr,flags); } //004447f4
const NativeAIStateStackMethods stateTableTurboSkidAlign{ //009c4720
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyTurboSkidAlign),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameTurboSkidAlign),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadTurboAlign),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_0044e85c),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&stateKernel_0044e894),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_004492a0),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_0044e89c),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDriftRaceRoot(NativeAIStateStack*, void*) { return "DriftRaceRoot"; } //00445f40,MOV EAX literal
void __fastcall stateDestroyDriftRaceRoot(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DriftRaceRoot); destroyState(value,nullptr,flags); } //00445f48
const NativeAIStateStackMethods stateTableDriftRaceRoot{ //009c4870
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDriftRaceRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDriftRaceRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadDriftRace),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00445cb0),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_0044c9ec),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00445ca8),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDriftDrive(NativeAIStateStack*, void*) { return "DriftDrive"; } //00445af4,MOV EAX literal
void __fastcall stateDestroyDriftDrive(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DriftDrive); destroyState(value,nullptr,flags); } //004459f0
const NativeAIStateStackMethods stateTableDriftDrive{ //009c4890
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDriftDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDriftDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadDriftDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00445afc),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_0044e304),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00445b54),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameJumpRaceRoot(NativeAIStateStack*, void*) { return "JumpRaceRoot"; } //00446378,MOV EAX literal
void __fastcall stateDestroyJumpRaceRoot(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::JumpRaceRoot); destroyState(value,nullptr,flags); } //00445f68
const NativeAIStateStackMethods stateTableJumpRaceRoot{ //009c49f0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyJumpRaceRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameJumpRaceRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadJumpRace),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00446398),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_0044c9ec),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00446908),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameJumpDrive(NativeAIStateStack*, void*) { return "JumpDrive"; } //00446380,MOV EAX literal
void __fastcall stateDestroyJumpDrive(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::JumpDrive); destroyState(value,nullptr,flags); } //0044606c
const NativeAIStateStackMethods stateTableJumpDrive{ //009c4a10
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyJumpDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameJumpDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&strategyEmptyLoad),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00446910),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_0044e304),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00446cc0),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameJumpByHelper(NativeAIStateStack*, void*) { return "JumpByHelper"; } //00446388,MOV EAX literal
void __fastcall stateDestroyJumpByHelper(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::JumpByHelper); destroyState(value,nullptr,flags); } //00446170
const NativeAIStateStackMethods stateTableJumpByHelper{ //009c4a30
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyJumpByHelper),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameJumpByHelper),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&strategyEmptyLoad),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00446cec),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00446d3c),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameJumpFlyRoll(NativeAIStateStack*, void*) { return "JumpFlyRoll"; } //00446390,MOV EAX literal
void __fastcall stateDestroyJumpFlyRoll(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::JumpFlyRoll); destroyState(value,nullptr,flags); } //00446274
const NativeAIStateStackMethods stateTableJumpFlyRoll{ //009c4a50
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyJumpFlyRoll),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameJumpFlyRoll),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&strategyEmptyLoad),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00446d58),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00446f40),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameTwoWheelTrick(NativeAIStateStack*, void*) { return "TwoWheelTrick"; } //00447770,MOV EAX literal
void __fastcall stateDestroyTwoWheelTrick(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::TwoWheelTrick); destroyState(value,nullptr,flags); } //0044766c
const NativeAIStateStackMethods stateTableTwoWheelTrick{ //009c4b28
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyTwoWheelTrick),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameTwoWheelTrick),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadTwoWheel),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00447778),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&stateKernel_004477d0),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_00447858),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_0044787c),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMRoot(NativeAIStateStack*, void*) { return "DMRoot"; } //00448578,MOV EAX literal
void __fastcall stateDestroyDMRoot(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMRoot); destroyState(value,nullptr,flags); } //00447d58
const NativeAIStateStackMethods stateTableDMRoot{ //009c4f00
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadDeathMatch),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_004485b8),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_0044c9ec),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_004486cc),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMSeek(NativeAIStateStack*, void*) { return "DMSeek"; } //00448580,MOV EAX literal
void __fastcall stateDestroyDMSeek(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMSeek); destroyState(value,nullptr,flags); } //00447e5c
const NativeAIStateStackMethods stateTableDMSeek{ //009c4f20
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMSeek),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMSeek),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadSeek),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_004486d4),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&stateKernel_00448d7c),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_00448d88),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00448dd0),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMEvade(NativeAIStateStack*, void*) { return "DMEvade"; } //00448588,MOV EAX literal
void __fastcall stateDestroyDMEvade(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMEvade); destroyState(value,nullptr,flags); } //00447f60
const NativeAIStateStackMethods stateTableDMEvade{ //009c4f40
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMEvade),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMEvade),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadEvade),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00448e00),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&stateKernel_00448ef0),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_00448efc),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00448f18),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMGatherSpeed(NativeAIStateStack*, void*) { return "DMGatherSpeed"; } //00448590,MOV EAX literal
void __fastcall stateDestroyDMGatherSpeed(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMGatherSpeed); destroyState(value,nullptr,flags); } //00448064
const NativeAIStateStackMethods stateTableDMGatherSpeed{ //009c4f60
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMGatherSpeed),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMGatherSpeed),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadGatherSpeed),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_004491e0),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&stateKernel_00449208),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_004492a0),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_004492a8),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMAttackRoot(NativeAIStateStack*, void*) { return "DMAttackRoot"; } //00448598,MOV EAX literal
void __fastcall stateDestroyDMAttackRoot(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMAttackRoot); destroyState(value,nullptr,flags); } //00448168
const NativeAIStateStackMethods stateTableDMAttackRoot{ //009c4f80
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMAttackRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMAttackRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadAttackRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00449840),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_0044c9ec),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00449888),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMPush(NativeAIStateStack*, void*) { return "DMPush"; } //004485a0,MOV EAX literal
void __fastcall stateDestroyDMPush(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMPush); destroyState(value,nullptr,flags); } //0044826c
const NativeAIStateStackMethods stateTableDMPush{ //009c4fa0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMPush),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMPush),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadPush),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_004499bc),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&stateKernel_00449a9c),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00449aa8),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMAdrAttack(NativeAIStateStack*, void*) { return "DMAdrAttack"; } //004485a8,MOV EAX literal
void __fastcall stateDestroyDMAdrAttack(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMAdrAttack); destroyState(value,nullptr,flags); } //00448370
const NativeAIStateStackMethods stateTableDMAdrAttack{ //009c4fc0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMAdrAttack),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMAdrAttack),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadAdrAttack),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00449abc),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00449b88),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMAdrShockWave(NativeAIStateStack*, void*) { return "DMAdrShockWave"; } //004485b0,MOV EAX literal
void __fastcall stateDestroyDMAdrShockWave(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMAdrShockWave); destroyState(value,nullptr,flags); } //00448474
const NativeAIStateStackMethods stateTableDMAdrShockWave{ //009c4fe0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMAdrShockWave),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMAdrShockWave),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadAdrShock),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00449d98),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00449e2c),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameMaxSpeedRoot(NativeAIStateStack*, void*) { return "MaxSpeedRoot"; } //0044c90c,MOV EAX literal
void __fastcall stateDestroyMaxSpeedRoot(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::MaxSpeedRoot); destroyState(value,nullptr,flags); } //0044c600
const NativeAIStateStackMethods stateTableMaxSpeedRoot{ //009c5250
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyMaxSpeedRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameMaxSpeedRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadMaximumSpeed),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_0044c924),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_0044c9ec),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_0044c9f4),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameMaxSpeedDriveNoHurry(NativeAIStateStack*, void*) { return "MaxSpeedDriveNoHurry"; } //0044c914,MOV EAX literal
void __fastcall stateDestroyMaxSpeedDriveNoHurry(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::MaxSpeedDriveNoHurry); destroyState(value,nullptr,flags); } //0044c704
const NativeAIStateStackMethods stateTableMaxSpeedDriveNoHurry{ //009c5270
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyMaxSpeedDriveNoHurry),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameMaxSpeedDriveNoHurry),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadNoHurry),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_0044c9fc),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&stateKernel_0044cf48),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_0044cf64),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameMaxSpeedAccel(NativeAIStateStack*, void*) { return "MaxSpeedAccel"; } //0044c91c,MOV EAX literal
void __fastcall stateDestroyMaxSpeedAccel(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::MaxSpeedAccel); destroyState(value,nullptr,flags); } //0044c808
const NativeAIStateStackMethods stateTableMaxSpeedAccel{ //009c5290
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyMaxSpeedAccel),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameMaxSpeedAccel),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&strategyEmptyLoad),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_0044cf84),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_0044d234),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameMaxTricksRoot(NativeAIStateStack*, void*) { return "MaxTricksRoot"; } //00450e38,MOV EAX literal
void __fastcall stateDestroyMaxTricksRoot(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::MaxTricksRoot); destroyState(value,nullptr,flags); } //00450da8
const NativeAIStateStackMethods stateTableMaxTricksRoot{ //009c5b54
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyMaxTricksRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameMaxTricksRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadMaxTricks),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&stateKernel_00446398),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_0044c9ec),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00446908),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const NativeAIStateStackMethods& stateMethods(StateKind kind) {
    switch(kind) {
    case StateKind::Abstract: return stateTableabstract;
    case StateKind::StandardRaceRoot: return stateTableStandardRaceRoot;
    case StateKind::Blocking: return stateTableBlocking;
    case StateKind::RaceAttack: return stateTableRaceAttack;
    case StateKind::NormalDrive: return stateTableNormalDrive;
    case StateKind::AirAutoAdjust: return stateTableAirAutoAdjust;
    case StateKind::SpringboardJump: return stateTableSpringboardJump;
    case StateKind::TurboSkidAlign: return stateTableTurboSkidAlign;
    case StateKind::DriftRaceRoot: return stateTableDriftRaceRoot;
    case StateKind::DriftDrive: return stateTableDriftDrive;
    case StateKind::JumpRaceRoot: return stateTableJumpRaceRoot;
    case StateKind::JumpDrive: return stateTableJumpDrive;
    case StateKind::JumpByHelper: return stateTableJumpByHelper;
    case StateKind::JumpFlyRoll: return stateTableJumpFlyRoll;
    case StateKind::TwoWheelTrick: return stateTableTwoWheelTrick;
    case StateKind::DMRoot: return stateTableDMRoot;
    case StateKind::DMSeek: return stateTableDMSeek;
    case StateKind::DMEvade: return stateTableDMEvade;
    case StateKind::DMGatherSpeed: return stateTableDMGatherSpeed;
    case StateKind::DMAttackRoot: return stateTableDMAttackRoot;
    case StateKind::DMPush: return stateTableDMPush;
    case StateKind::DMAdrAttack: return stateTableDMAdrAttack;
    case StateKind::DMAdrShockWave: return stateTableDMAdrShockWave;
    case StateKind::MaxSpeedRoot: return stateTableMaxSpeedRoot;
    case StateKind::MaxSpeedDriveNoHurry: return stateTableMaxSpeedDriveNoHurry;
    case StateKind::MaxSpeedAccel: return stateTableMaxSpeedAccel;
    case StateKind::MaxTricksRoot: return stateTableMaxTricksRoot;
    }
    throw std::logic_error("Unknown native AI state kind");
}
// END AI STRATEGY SOURCE KERNELS
}

GameAIStrategyServices::GameAIStrategyServices(NativeAIStrategyState native) noexcept : state(native) {}
GameAIStrategyServices::~GameAIStrategyServices() { Deactivate(); }
void GameAIStrategyServices::Activate() {
    if (activeStrategy && activeStrategy != this) throw std::logic_error("AI strategy owner already active");
    activeStrategy = this;
    strategyBrakeLookupStart = &state.brakeLookupStart;
    strategyBrakeLookupEnd = &state.brakeLookupEnd;
    strategyBrakeMaximumSpeed = &state.brakeMaximumSpeed;
    strategyCell9315e0 = &state.nativeCell9315e0;
    strategyCell9315e4 = &state.nativeCell9315e4;
    strategyCell931600 = &state.nativeCell931600;
    strategyCell93166c = &state.nativeCell93166c;
    strategyCell9316bc = &state.nativeCell9316bc;
    strategyCell9316c8 = &state.nativeCell9316c8;
    strategyStraightCount = &state.roadMarkup.groundGapSections.count; //00930f2c,original gap Tab
    strategyStraightEntries = &state.roadMarkup.groundGapSections.entries; //00930f30
    strategyHandbrakeCount = &state.roadMarkup.straightSections.count; //00930f3c,original straight Tab
    strategyHandbrakeEntries = &state.roadMarkup.straightSections.entries; //00930f40
    strategyJumpParameter = &state.jumpMarkup.parameter;
    strategyJumpCount = &state.jumpMarkup.sections.count;
    strategyJumpEntries = &state.jumpMarkup.sections.entries;
}
void GameAIStrategyServices::Deactivate() noexcept { if (activeStrategy == this) activeStrategy = nullptr; }
GameAIStrategyServices& GameAIStrategyServices::Required() {
    if (!activeStrategy) throw std::logic_error("Native AI strategy services are not bound");
    return *activeStrategy;
}
void BuildAIPlayerStateStack(NativeAIPlayer* value) { //00452afc
    std::memset(value->preserved154, 0, sizeof value->preserved154);
    auto kind = StateKind::StandardRaceRoot;
    auto bytes = 0x20u;
    const auto mode = value->raceMode;
    if (mode == 1) { kind = StateKind::DMRoot; bytes = 0x28; }
    else if (mode == 2) kind = StateKind::MaxSpeedRoot;
    else if (mode == 6) {
        auto* race = ScoreGameplayContext::Required().races.getCurrentRace();
        const char* text = race->modifierName.characters && race->modifierName.count > 0 ? race->modifierName.characters : "";
        if (std::strcmp(text, "jump") == 0) kind = StateKind::JumpRaceRoot;
        else if (std::strcmp(text, "skid") == 0) kind = StateKind::DriftRaceRoot;
        else kind = StateKind::MaxTricksRoot;
    } else if (mode == 3) kind = StateKind::MaxTricksRoot;
    else if (mode != 0 && mode != 5 && mode != 8) (void)PlayerModeName(mode); //native discarded lookup
    value->stateStack = createState(value, kind, bytes); //does not release a previous root
    foundation::DataBlock block;
    LoadActorDataBlock(block, "resources/game/ai.blk");
    value->stateStack->methods->load(value->stateStack, &block);
}
}
