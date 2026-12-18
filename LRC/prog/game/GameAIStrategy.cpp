#include "GameAIStrategy.h"
#include "ScoreAffineTransform.h"
#include "integration/GameState.h"
#include "recovery/foundation.h"
#include "GameAIStateCallbacks.h"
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
#include <cmath>
#include <stdexcept>

extern "C" int __cdecl _purecall();

namespace lrc::game {
namespace {
GameAIStrategyServices* activeStrategy = nullptr;
float* strategyCell9315e0 = nullptr;
float* strategyCell9315e4 = nullptr;
float* strategyCell9316c8 = nullptr;
std::int32_t* strategyHandbrakeCount = nullptr;
NativeAIRoadMarkupSection** strategyHandbrakeEntries = nullptr;

enum class StateKind {
    Abstract, StandardRaceRoot, Blocking, RaceAttack, NormalDrive, AirAutoAdjust,
    SpringboardJump, TurboSkidAlign, DriftRaceRoot, DriftDrive, JumpRaceRoot,
    JumpDrive, JumpByHelper, JumpFlyRoll, TwoWheelTrick, DMRoot, DMSeek, DMEvade,
    DMGatherSpeed, DMAttackRoot, DMPush, DMAdrAttack, DMAdrShockWave,
    MaxSpeedRoot, MaxSpeedDriveNoHurry, MaxSpeedAccel, MaxTricksRoot
};
const NativeAIStateStackMethods& stateMethods(StateKind);
void __fastcall strategyPushDispatch(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall strategyEmptyLoad(NativeAIStateStack*, void*, const foundation::DataBlock*) {}
std::uint32_t __fastcall strategyZeroArgument(NativeAIStateStack*, void*, std::uint32_t) { return 0; }
std::uint32_t __fastcall strategyZeroResult(NativeAIStateStack*, void*) { return 0; }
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
void __fastcall destroyState(NativeAIStateStack* state, void*, std::uint32_t flags) {
    state->methods = &stateMethods(StateKind::Abstract);
    ai_strategy::destroyChildren(state, flags);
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

} // namespace

namespace ai_strategy {
void destroyChildren(NativeAIStateStack* value, std::uint32_t flags) {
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

// Common state transitions for both the AI player and the race method tables.
void __fastcall strategyDeactivateChild(NativeAIStateStack* state, void*) {
    if (auto* child = state->activeChild) {
        child->methods->deactivate(child);
        state->activeChild = nullptr;
    }
}

void __fastcall strategyDispatchChildren(NativeAIStateStack* state, void*,
        std::uint32_t first, std::uint32_t second, std::uint32_t third) {
    using Handler = void (__thiscall*)(NativeAIStateStack*, std::uint32_t, std::uint32_t, std::uint32_t);
    for (int i = 0; i < state->children.count; ++i) {
        auto* child = state->children.entries[i];
        if (auto handler = reinterpret_cast<Handler>(child->stateWord))
            handler(child, first, second, third);
    }
}

void __fastcall strategySelectChild(NativeAIStateStack* state, void*) {
    float best = -1000.0f;
    NativeAIStateStack* next = nullptr;
    for (int i = 0; i < state->children.count; ++i) {
        auto* child = state->children.entries[i];
        const float priority = child->methods->priority(child);
        // Strict comparison preserves the first winner on ties and skips NaN.
        if (priority > best) {
            best = priority;
            next = state->children.entries[i];
        }
    }
    auto* previous = state->activeChild;
    if (previous == next) return;
    if (previous) previous->methods->deactivate(previous);
    if (next) next->methods->activate(next);
    state->activeChild = next;
}

void __fastcall advanceSelectedAIState(NativeAIStateStack* state, void*, float dt) {
    strategySelectChild(state, nullptr);
    if (auto* child = state->activeChild) child->methods->advance(child, dt);
}

void __fastcall advanceStandardRaceAI(NativeAIStateStack* state, void*, float dt) {
    auto& timer = state->owner->targets.raceTimer;
    if (timer > 0 || timer < 0) timer -= dt;
    advanceSelectedAIState(state, nullptr, dt);
}

void __fastcall advanceDeathMatchAI(NativeAIStateStack* state, void*, float dt) {
    if (auto* target = state->owner->targets.fallback) {
        if (aiPlayerVehicle(target, nullptr)->resetting)
            state->owner->targets.fallback = nullptr;
    }
    advanceSelectedAIState(state, nullptr, dt);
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
    state.remaining = 0;
    state.jumping = 0;
    std::memset(state.padding, 0, sizeof(state.padding));
}
void __fastcall loadSeek(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044bc5c
    auto& state = stateView<NativeAIDMSeekState>(value);
    state.selectionRate = namedBlock(value, block).GetReal("selTargetRate", 1);
    state.words20[0] = state.words20[1] = 0;
}
void __fastcall loadAirAdjust(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044ebc0
    auto& state = stateView<NativeAIAirAdjustState>(value);
    state.elapsed = 0;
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
    state.accelerating = 0;
    std::memset(state.padding, 0, sizeof(state.padding));
    state.turboDelay = 0;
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
    state.strength = state.elapsed = 0;
    // Set by the source-kernel declaration below, not a pointer into the EXE.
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
    state.side = state.reserved = 0;
    std::memset(state.padding, 0, sizeof(state.padding));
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

void resetTracking(NativeAIPathTracking* path) {
    path->resetValue = 1;
    path->resetRate = 0;
    path->flag08 = path->flag09 = path->flag10 = 0;
    path->mode2c = 0;
}
void __fastcall strategyTrackingPoint(NativeAIPathTracking* path, void*, const NativeScoreVector* target) {
    resetTracking(path);
    path->target = *target;
    path->targetMode = 0;
}
void __fastcall strategyTrackingRoad(NativeAIPathTracking* path, void*, float distance, std::uint8_t flag) {
    resetTracking(path);
    std::memcpy(path->words24, &distance, sizeof(distance));
    std::memcpy(path->words24 + 1, &flag, sizeof(flag));
    path->targetMode = 1;
}
void __fastcall strategyTrackingTurn(NativeAIPathTracking* path, void*, float turn) {
    path->flag09 = 1;
    path->turn = turn;
    path->flag08 = 0;
    path->resetValue = 0;
}

float __fastcall blockingPriority(NativeAIStateStack* state, void*) {
    return state->owner->targets.blocking ? 0.3f : 0.0f;
}
float __fastcall attackPriority(NativeAIStateStack* state, void*) {
    return state->owner->targets.attack ? 0.7f : 0.0f;
}
float __fastcall driftDrivePriority(NativeAIStateStack* state, void*) {
    return state->owner->driveBack->reversing ? 0.95f : 0.2f;
}
float __fastcall normalDrivePriority(NativeAIStateStack* state, void*) {
    if (!(state->owner->base.progressc4 >= 50.0f)) return 0.99f;
    return driftDrivePriority(state, nullptr);
}
void __fastcall activateNormalDrive(NativeAIStateStack* state, void*) {
    ResetAIHandbrakeSamples(state->owner->handbrakeTurn);
    auto& data = stateView<NativeAINormalDriveState>(state);
    data.accelerating = 0;
    data.turboDelay = 0;
}
void __fastcall deactivateNormalDrive(NativeAIStateStack* state, void*) {
    if (PhysicalVehicleDirectionNegative(state->owner->specialVehicle, nullptr))
        ReversePhysicalVehicleDirection(state->owner->specialVehicle, nullptr);
}
struct VehicleAxes {
    NativeScoreVector side, up, forward;
};
static VehicleAxes vehicleAxes(const NativeScoreVehicle& vehicle) {
    VehicleAxes axes;
    const auto* body = reinterpret_cast<const unsigned char*>(&vehicle);
    std::memcpy(&axes, body + 0x60, sizeof(axes));
    return axes;
}
static double axisElevation(const NativeScoreVector& axis) {
    const auto horizontal = std::sqrt(double(axis.x) * axis.x + double(axis.z) * axis.z);
    if (horizontal > 0.0001f) return std::atan2(double(axis.y), horizontal);
    return axis.y > 0 ? 1.5707964f : -1.5707964f;
}

// Only the forward component of the local angular velocity is needed.
// Use the inverse basis. A dot product assumes perfectly orthogonal axes.
static double localRollRate(const VehicleAxes& axes, const NativeScoreVector& omega) {
    const double a = axes.side.x, b = axes.side.y, c = axes.side.z;
    const double d = axes.up.x, e = axes.up.y, f = axes.up.z;
    const double g = axes.forward.x, h = axes.forward.y, i = axes.forward.z;
    const double det = a*e*i + b*f*g + d*h*c - g*(c*e) - d*b*i - f*h*a;
    if (det == 0) return 0;
    const double x = float((double(float(b*f)) - e*c) / det);
    const double y = (c*d - f*a) / det;
    const double z = (double(float(a*e)) - d*b) / det;
    return (z * omega.z + y * omega.y) + x * omega.x;
}

void __fastcall resetAirAdjust(NativeAIStateStack* state, void*) {
    stateView<NativeAIAirAdjustState>(state).elapsed = 0;
}
void __fastcall advanceAirAdjust(NativeAIStateStack* state, void*, float dt) {
    const float clearance = AIPlayerPathClearance(state->owner, nullptr);
    strategyTrackingRoad(state->owner->pathTracking, nullptr, clearance, 0);
    auto& player = *state->owner;
    auto& car = *player.specialVehicle;
    const auto axes = vehicleAxes(*player.base.vehicle);
    if (car.airborne) {
        constexpr float threshold = 0.034906585f; // two degrees
        if (std::abs(float(axisElevation(axes.forward))) < threshold &&
            std::abs(axisElevation(axes.side)) < threshold) return;
        if (strategyZeroArgument(state, nullptr, 7)) player.pathTracking->mode2c = 7;
        return;
    }
    auto& data = stateView<NativeAIAirAdjustState>(state);
    if (axes.up.y < 0.2f) {
        NativeScoreVector omega;
        std::memcpy(&omega, car.unknown174, sizeof(omega));
        const double roll = localRollRate(axes, omega);
        if (std::abs(roll) > data.minimumGroundRotationVelocity) {
            const float direction = roll > 0 ? -1.0f : 1.0f;
            std::memcpy(reinterpret_cast<unsigned char*>(&car) + 0x608, &direction, sizeof(direction));
            player.pathTracking->mode2c = 4;
        }
    }
    data.elapsed += dt;
}

// Device availability on this build goes through the same fixed query
// (0048fda8) as the other AI states. Preserve the checks and their order.
float __fastcall airAdjustPriority(NativeAIStateStack* state, void*) {
    const auto& player = *state->owner;
    const auto& car = *player.specialVehicle;
    if (car.airborne) {
        const auto delay = player.targets.jumpDelay;
        if (!(car.velocity.y < 0 && delay <= 0)) return 0;
        return strategyZeroArgument(state, nullptr, 7) ? 0.9f : 0;
    }
    if (stateView<NativeAIAirAdjustState>(state).elapsed > 2 ||
        !strategyZeroArgument(state, nullptr, 4)) return 0;
    return vehicleAxes(*player.base.vehicle).up.y < 0.2f ? 0.4f : 0;
}
float __fastcall springboardPriority(NativeAIStateStack* state, void*) {
    auto& base = state->owner->base;
    auto* player = reinterpret_cast<NativeScoreModifierOwner*>(&base);
    const float position = base.methods->roadParameter(player);
    const auto& v = state->owner->specialVehicle->velocity;
    const double speedSquared = double(v.x)*v.x + double(v.y)*v.y + double(v.z)*v.z;
    if (!(speedSquared > 378.08643f) || !strategyZeroArgument(state, nullptr, 3)) return 0;
    const int road = base.methods->roadId(player);
    const auto& gaps = GameAIStrategyServices::Required().state.roadMarkup.groundGapSections;
    for (int i = 0; i < gaps.count; ++i) {
        const auto& gap = gaps.entries[i];
        if (road == gap.road && position > gap.begin && position < gap.end)
            return position < double(gap.begin) + 10 ? 0.85f : 0;
    }
    return 0;
}
float __fastcall turboAlignPriority(NativeAIStateStack* state, void*) {
    const auto& data = stateView<NativeAITurboAlignState>(state);
    auto& base = state->owner->base;
    if (state->owner->specialVehicle->energy < GameAIStrategyServices::Required().state.nativeCell93166c ||
        !strategyZeroArgument(state, nullptr, 5)) return 0;
    const auto axes = vehicleAxes(*base.vehicle);
    const auto& v = base.vehicle->velocity;
    const auto& side = axes.side;
    const double slip = double(side.x)*v.x + double(side.y)*v.y + double(side.z)*v.z;
    if (std::abs(slip) < data.sideSpeed) return 0;

    NativeScoreVector tangent;
    if (base.path) {
        WriteGameCarPathTangent(base.path, nullptr, &tangent, base.roadSegment,
            base.pathParameter + data.lookupDistance);
    } else {
        auto* registry = aiRoadRegistry();
        auto* player = reinterpret_cast<NativeScoreModifierOwner*>(&base);
        const float distance = base.methods->roadParameter(player);
        const int road = base.methods->roadId(player);
        aiRoadTangent(registry, nullptr, &tangent, distance + data.lookupDistance, road);
    }
    const double length = std::sqrt(double(tangent.x)*tangent.x + double(tangent.y)*tangent.y +
        double(tangent.z)*tangent.z);
    if (!(length > 0)) return 0;
    const auto forward = vehicleAxes(*base.vehicle).forward;
    const float alignment = float(double(float(tangent.x / length)) * forward.x +
        (tangent.y / length) * forward.y + (tangent.z / length) * forward.z);
    return alignment >= strategyCosFloat(0.08726646f) ? 0.89f : 0;
}

void __fastcall advanceSpringboardJump(NativeAIStateStack* state, void*, float) {
    const auto clearance = AIPlayerPathClearance(state->owner, nullptr);
    strategyTrackingRoad(state->owner->pathTracking, nullptr, clearance, 0);
    state->owner->pathTracking->mode2c = 3;
}
void __fastcall advanceTurboAlign(NativeAIStateStack* state, void*, float) {
    const auto clearance = AIPlayerPathClearance(state->owner, nullptr);
    strategyTrackingRoad(state->owner->pathTracking, nullptr, clearance, 0);
    state->owner->pathTracking->mode2c = 5;
}
void __fastcall advanceGatherSpeed(NativeAIStateStack* state, void*, float) {
    auto& data = stateView<NativeAIDMGatherState>(state);
    auto* target = state->owner->targets.fallback->liveCar;
    float distance;
    std::memcpy(&distance, target->unknown0c, sizeof(distance));
    const auto flag = static_cast<std::uint8_t>(data.word20 >> 8);
    strategyTrackingRoad(state->owner->pathTracking, nullptr, distance, flag);
}

void __fastcall advanceDriftDrive(NativeAIStateStack* state, void*, float) {
    auto* owner = state->owner;
    const auto clearance = AIPlayerPathClearance(owner, nullptr);
    strategyTrackingRoad(owner->pathTracking, nullptr, clearance, 0);
    const auto reversing = owner->driveBack->reversing;
    if (reversing != (PhysicalVehicleDirectionNegative(owner->specialVehicle, nullptr) & 0xff))
        ReversePhysicalVehicleDirection(owner->specialVehicle, nullptr);
}

// Each manoeuvre reserves one byte of the shared 13-byte state.
std::uint32_t __fastcall strategySharedFlagFree(NativeAISharedState* flags, void*, std::uint32_t index) {
    return reinterpret_cast<const std::uint8_t*>(flags)[index] == 0;
}
std::uint32_t __fastcall strategyClaimSharedFlag(NativeAISharedState* flags, void*, std::uint32_t index) {
    if (!strategySharedFlagFree(flags, nullptr, index)) return 0;
    reinterpret_cast<std::uint8_t*>(flags)[index] = 1;
    return 1;
}
void __fastcall strategyReleaseSharedFlag(NativeAISharedState* flags, void*, std::uint32_t index) {
    reinterpret_cast<std::uint8_t*>(flags)[index] = 0;
}

void chooseTwoWheelSide(NativeAIStateStack* state, std::uint32_t& seed) {
    auto& data = stateView<NativeAITwoWheelState>(state);
    seed = seed * 0x41c64e6du + 0x3039u;
    const unsigned first = 2 - ((seed >> 16) & 1);
    for (unsigned side : {first, 3u - first}) {
        data.reserved = std::uint8_t(strategyClaimSharedFlag(state->owner->sharedState, nullptr, side));
        if (data.reserved) {
            data.side = side;
            return;
        }
    }
}
void __fastcall activateTwoWheel(NativeAIStateStack* state, void*) {
    chooseTwoWheelSide(state, *aiRandomWord);
}
void __fastcall deactivateTwoWheel(NativeAIStateStack* state, void*) {
    auto& data = stateView<NativeAITwoWheelState>(state);
    if (!data.reserved) return;
    strategyReleaseSharedFlag(state->owner->sharedState, nullptr, data.side);
    data.reserved = 0;
}
void __fastcall advanceTwoWheel(NativeAIStateStack* state, void*, float) {
    const auto& data = stateView<NativeAITwoWheelState>(state);
    auto* owner = state->owner;
    float distance;
    if (data.reserved) std::memcpy(&distance, &owner->base.word0c, sizeof(distance));
    else distance = AIPlayerPathClearance(owner, nullptr);
    strategyTrackingRoad(owner->pathTracking, nullptr, distance, 0);
    if (data.reserved) owner->pathTracking->mode2c = data.side;
}

static void trackAhead(NativeAIPlayer& player, float distance) {
    NativeScoreVector forward, position;
    const auto* bytes = reinterpret_cast<const std::uint8_t*>(player.base.vehicle);
    std::memcpy(&forward, bytes + 0x78, sizeof(forward));
    std::memcpy(&position, bytes + 0x84, sizeof(position));
    NativeScoreVector target{float(double(forward.x) * distance + position.x),
        float(double(forward.y) * distance + position.y), float(double(forward.z) * distance + position.z)};
    strategyTrackingPoint(player.pathTracking, nullptr, &target);
}
void __fastcall advanceShockWave(NativeAIStateStack* state, void*, float) {
    auto& player = *state->owner;
    trackAhead(player, 10);
    if (!strategyClaimSharedFlag(player.sharedState, nullptr, 10)) return;
    const auto timeout = stateView<NativeAIDMAdrShockState>(state).usageTimeout;
    std::memcpy(&player.targets.other[1], &timeout, sizeof(timeout));
    player.pathTracking->mode2c = 10;
}
void __fastcall deactivateEvade(NativeAIStateStack* state, void*) {
    if (stateView<NativeAIDMEvadeState>(state).jumping)
        strategyReleaseSharedFlag(state->owner->sharedState, nullptr, 3);
}
void advanceEvasion(NativeAIStateStack* state, float dt, void (*notify)()) {
    auto& data = stateView<NativeAIDMEvadeState>(state);
    if (data.remaining > 0) data.remaining -= dt;
    if (data.jumping) return;
    auto& player = *state->owner;
    trackAhead(player, 5);
    player.pathTracking->flag08 = 1;
    if (!strategyClaimSharedFlag(player.sharedState, nullptr, 3)) return;
    player.pathTracking->mode2c = 3;
    notify();
    data.jumping = 1;
}
void __fastcall advanceEvade(NativeAIStateStack* state, void*, float dt) {
    advanceEvasion(state, dt, [] { aiAddDebugText("evasion: jumping", nullptr, nullptr, 0xffff0000u); });
}


static double squaredSeparation(const NativeScoreVector& a, const NativeScoreVector& b) {
    const double x = double(a.x) - b.x, y = double(a.y) - b.y, z = double(a.z) - b.z;
    return x * x + y * y + z * z;
}

void __fastcall advanceDeathMatchRoot(NativeAIStateStack* state, void*, float dt) {
    auto& data = stateView<NativeAIDMRootState>(state);
    auto& player = *state->owner;
    auto* local = aiLocalPlayer();
    auto* human = local ? aiPlayerVehicle(local, nullptr) : nullptr;
    const bool far = human && player.base.vehicle &&
        squaredSeparation(player.base.vehicle->position, human->position) >= 10000;
    const double elapsed = far ? double(data.timeAway) + dt : 0;
    data.timeAway = float(elapsed);
    auto& flags = player.targets.other;
    const std::uint8_t tooFar = elapsed > data.maximumFarFromHumanTime;
    std::memcpy(&flags[0], &tooFar, sizeof(tooFar));

    for (int i = 1; i <= 2; ++i) {
        float remaining;
        std::memcpy(&remaining, &flags[i], sizeof(remaining));
        if (!(remaining > 0)) continue;
        remaining -= dt;
        std::memcpy(&flags[i], &remaining, sizeof(remaining));
        if (i == 1 && remaining <= 0) strategyReleaseSharedFlag(player.sharedState, nullptr, 10);
    }
    advanceSelectedAIState(state, nullptr, dt);
}

void __fastcall activateGatherSpeed(NativeAIStateStack* state, void*) {
    auto& player = *state->owner;
    auto* target = player.targets.fallback;
    bool reverse = false;
    if (target && target->liveCar) {
        const auto* car = reinterpret_cast<const NativeGameCarPlayer*>(target->liveCar);
        float distance = car->roadPosition90 - player.base.roadPosition90;
        const double length = aiTrackLength(aiRoadRegistry(), nullptr, -1);
        if (distance < -length * 0.5) distance = float(distance + length);
        else if (distance > length * 0.5) distance = float(distance - length);
        reverse = distance < 0;
    }
    const std::uint8_t flags[2]{1, std::uint8_t(reverse)};
    std::memcpy(&stateView<NativeAIDMGatherState>(state).word20, flags, sizeof(flags));
}

float __fastcall deathMatchAttackPriority(NativeAIStateStack* state, void*) {
    auto& player = *state->owner;
    auto* target = player.targets.fallback;
    auto* opponent = target ? aiPlayerVehicle(target, nullptr) : nullptr;
    if (!opponent || !target->liveCar || !player.base.vehicle) return 0;
    const auto& from = player.base.vehicle->position;
    const auto& to = opponent->position;
    const auto limit = stateView<NativeAIDMAttackRootState>(state).attackDistance;
    const double squared = squaredSeparation(to, from);
    if (!(squared <= double(limit) * limit)) return 0;
    const auto otherRoad = target->liveCar->methods->roadId(target->liveCar);
    const auto road = player.base.methods->roadId(reinterpret_cast<NativeScoreModifierOwner*>(&player.base));
    const auto distanceSquared = float(squared);
    if (otherRoad != road && distanceSquared > 25) {
        const NativeScoreVector direction{to.x - from.x, to.y - from.y, to.z - from.z};
        if (TracePhysicalGroundDistance(&from, &direction, std::sqrt(distanceSquared))) return 0;
    }
    return 0.5f;
}

static bool trackOpponent(NativeAIPlayer& player) {
    auto* target = player.targets.fallback;
    auto* vehicle = target ? aiPlayerVehicle(target, nullptr) : nullptr;
    if (!vehicle) {
        ResetAIPathTracking(player.pathTracking, nullptr);
        return false;
    }
    NativeScoreVector position{};
    aiVehiclePosition(vehicle, nullptr, &position);
    strategyTrackingPoint(player.pathTracking, nullptr, &position);
    return true;
}

void __fastcall activatePush(NativeAIStateStack* state, void*) {
    auto& push = stateView<NativeAIDMPushState>(state);
    push.strength = push.elapsed = 0;
}

float __fastcall pushPriority(NativeAIStateStack*, void*) { return 0.1f; }

void __fastcall advancePush(NativeAIStateStack* state, void*, float dt) {
    auto& push = stateView<NativeAIDMPushState>(state);
    const double strength = push.strength > 0
        ? double(push.strength) - double(dt) * push.accumulatedFallSpeed : push.strength;
    push.strength = float(strength);
    if (strength < 0) push.elapsed = 0;
    if (!trackOpponent(*state->owner)) {
        push.elapsed = 0;
        return;
    }
    const auto elapsed = double(push.elapsed) + dt;
    push.elapsed = float(elapsed);
    if (push.strength > 0 && elapsed > push.pushTime) {
        state->owner->pathTracking->resetValue = 0;
        state->owner->pathTracking->resetRate = 1;
        if (double(push.pushTime) + push.releaseTime < push.elapsed) push.elapsed = 0;
    }
}

void __fastcall advanceAdrenalineAttack(NativeAIStateStack* state, void*, float) {
    auto& player = *state->owner;
    if (!trackOpponent(player)) return;
    // The original device checks for slots 8 and 9 both call the fixed
    // false query (0048fda8). Only target tracking and the cooldown take effect.
    const auto timeout = stateView<NativeAIDMAdrAttackState>(state).usageTimeout;
    std::memcpy(&player.targets.other[2], &timeout, sizeof(timeout));
}

static bool onStraight(NativeGameCarPlayer& base) {
    auto* player = reinterpret_cast<NativeScoreModifierOwner*>(&base);
    const int road = base.methods->roadId(player);
    const float position = base.methods->roadParameter(player);
    const auto& straight = GameAIStrategyServices::Required().state.roadMarkup.straightSections;
    for (int i = 0; i < straight.count; ++i) {
        const auto& section = straight.entries[i];
        if (section.road == road && position > section.begin && position < section.end) return true;
    }
    return false;
}
static void followRoad(NativeAIPlayer& player) {
    const auto clearance = AIPlayerPathClearance(&player, nullptr);
    strategyTrackingRoad(player.pathTracking, nullptr, clearance, 0);
}
static double speedOf(const NativeScoreVector& velocity) {
    return std::sqrt(squaredSeparation(velocity, {}));
}
static float lateralPosition(const NativeGameCarPlayer& player) {
    float offset;
    std::memcpy(&offset, &player.word0c, sizeof(offset));
    return offset;
}
void __fastcall advanceBlocking(NativeAIStateStack* state, void*, float dt) {
    auto& player = *state->owner;
    auto*& target = player.targets.blocking;
    auto* other = target ? reinterpret_cast<NativeGameCarPlayer*>(target->liveCar) : nullptr;
    float along, across;
    if (other && CompareAIPlayerRoadPositions(&player.base, nullptr, other, &along, &across) &&
        onStraight(player.base)) {
        if (along > 0 || along < -10.0 - player.selectBlocking->distance) {
            target = nullptr;
        } else {
            const double current = lateralPosition(player.base);
            const double delta = lateralPosition(*other) - current;
            const double limit = double(stateView<NativeAIBlockingState>(state).maximumLateralVelocity) * dt;
            const double movement = delta > limit ? limit : delta < -limit ? -limit : delta;
            strategyTrackingRoad(player.pathTracking, nullptr, float(current + movement), 0);
            return;
        }
    }
    followRoad(player);
}

static float approachAlignment(const NativeScoreVector& velocity,
                               const NativeScoreVector& from, const NativeScoreVector& to) {
    const double speed = speedOf(velocity);
    const double distance = std::sqrt(squaredSeparation(to, from));
    if (!speed || !distance) return 0;
    const float vx = float(velocity.x / speed);
    const double dx = float(to.x - from.x) / distance;
    const double dy = (double(to.y) - from.y) / distance;
    const double dz = (double(to.z) - from.z) / distance;
    return float(vx*dx + (velocity.y/speed)*dy + (velocity.z/speed)*dz);
}
void __fastcall advanceRaceAttack(NativeAIStateStack* state, void*, float) {
    auto& player = *state->owner;
    auto*& target = player.targets.attack;
    auto* other = target ? reinterpret_cast<NativeGameCarPlayer*>(target->liveCar) : nullptr;
    float along, across;
    if (!other || !CompareAIPlayerRoadPositions(&player.base, nullptr, other, &along, &across)) {
        followRoad(player);
        return;
    }
    if (along < 0 || along > player.selectAttack->distance) {
        target = nullptr;
        followRoad(player);
        return;
    }
    auto* vehicle = aiPlayerVehicle(target, nullptr);
    if (!vehicle) { followRoad(player); return; }
    const auto& car = *player.specialVehicle;
    const auto& to = vehicle->position;
    const auto& v = vehicle->velocity;
    const auto speed = speedOf(car.velocity);
    const float distance = float(std::sqrt(squaredSeparation(to, car.position)));
    const double time = speed > 1 ? distance/speed : 0;
    const NativeScoreVector aim{float(to.x + time*v.x), float(to.y + time*v.y), float(to.z + time*v.z)};
    strategyTrackingPoint(player.pathTracking, nullptr, &aim);
    player.pathTracking->flag08 = 1;
    if (distance > 10 && approachAlignment(car.velocity, car.position, to) > strategyCosFloat(.08726646f)) {
        if (strategyZeroArgument(state, nullptr, 8)) player.pathTracking->mode2c = 8;
        else if (strategyZeroArgument(state, nullptr, 9)) player.pathTracking->mode2c = 9;
    }
}

// This manoeuvre uses the same mantissa lookup as the road spline sampler.
static float tangentLength(const NativeScoreVector& tangent) {
    const float square = float(squaredSeparation(tangent, {}));
    if (!square) return 0;
    std::uint32_t bits;
    std::memcpy(&bits, &square, sizeof(bits));
    const auto& roots = raceSceneShadows.get<foundation::MathTables::Mantissas, 0x35c0>();
    const auto index = (bits >> 8) & 0xffff;
    bits = ((((bits + 0xc0800000u) >> 1) + 0x3f800000u) & 0x7f800000u) | roots[index];
    float length;
    std::memcpy(&length, &bits, sizeof(length));
    return length;
}
float __fastcall twoWheelPriority(NativeAIStateStack* state, void*) {
    auto& owner = *state->owner;
    auto& base = owner.base;
    const double minimum = GameAIStrategyServices::Required().state.nativeCell931600;
    if (squaredSeparation(base.vehicle->velocity, {}) < minimum*minimum) return 0;
    if (!stateView<NativeAITwoWheelState>(state).reserved &&
        !strategySharedFlagFree(owner.sharedState, nullptr, 1) &&
        !strategySharedFlagFree(owner.sharedState, nullptr, 2)) return 0;
    if (!onStraight(base) || !strategyZeroArgument(state, nullptr, 1)) return 0;
    auto* registry = aiRoadRegistry();
    auto* player = reinterpret_cast<NativeScoreModifierOwner*>(&base);
    const float position = base.methods->roadParameter(player);
    const int road = base.methods->roadId(player);
    NativeScoreVector tangent;
    aiRoadTangent(registry, nullptr, &tangent, position, road);
    const double length = tangentLength(tangent);
    if (!length) return 0;
    const auto forward = vehicleAxes(*base.vehicle).forward;
    const float dot = float(double(float(tangent.x/length))*forward.x +
                            tangent.y/length*forward.y + tangent.z/length*forward.z);
    return dot >= strategyCosFloat(.17453292f) ? .97f : 0;
}
float __fastcall evadePriority(NativeAIStateStack* state, void*) {
    auto& player = *state->owner;
    if (stateView<NativeAIDMEvadeState>(state).remaining > 0) return .6f;
    const auto& car = *player.base.vehicle;
    if (speedOf(car.velocity) < 22.222223f || !strategySharedFlagFree(player.sharedState, nullptr, 3) ||
        !strategyZeroArgument(state, nullptr, 3)) return 0;
    for (int i = 0; i < aiActivePlayerCount(); ++i) {
        auto* candidate = aiActivePlayer(i);
        if (!candidate || candidate == player.base.player) continue;
        auto* threat = aiPlayerVehicle(candidate, nullptr);
        if (!threat || !((threat->flags5f4 | threat->flags5f5) & 1)) continue;
        const double squared = squaredSeparation(car.position, threat->position);
        if (squared > 16 && squared < 900 &&
            approachAlignment(threat->velocity, threat->position, car.position) > strategyCosFloat(.17453292f))
            return .9f;
    }
    return 0;
}

float __fastcall gatherSpeedPriority(NativeAIStateStack* state, void*) {
    const auto& data = stateView<NativeAIDMGatherState>(state);
    auto& player = *state->owner;
    auto* target = player.targets.fallback;
    if (!target) return 0;
    auto* opponent = aiPlayerVehicle(target, nullptr);
    const auto& car = *player.specialVehicle;
    if (data.word20 & 0xff) {
        if (!opponent || squaredSeparation(opponent->position, car.position) >=
            double(data.neededDistance)*data.neededDistance) return 0;
        const auto& v = car.velocity;
        const auto& u = opponent->velocity;
        const double dot = double(u.x)*v.x + double(u.y)*v.y + double(u.z)*v.z;
        return dot < 0 ? .8f : 0;
    }
    opponent = target->liveCar ? target->liveCar->vehicle : nullptr;
    if (!opponent || squaredSeparation(opponent->position, car.position) >= 225) return 0;
    const auto& u = opponent->velocity;
    const auto& v = car.velocity;
    const double speed = speedOf(u);
    const float ownSpeed = float(speedOf(v));
    if (!speed || !ownSpeed) return 0;
    const float alignment = float(double(float(u.x/speed))*(v.x/double(ownSpeed)) +
        u.y/speed*(v.y/double(ownSpeed)) + u.z/speed*(v.z/double(ownSpeed)));
    // The old code also computed two local coordinates on the stack. Neither
    // coordinate was observed by the priority result or stored in the state.
    return alignment < -strategyCosFloat(.5235988f) ? .8f : 0;
}

static bool attackCoolingDown(const NativeAIPlayer& player) {
    float remaining;
    std::memcpy(&remaining, &player.targets.other[2], sizeof(remaining));
    return remaining > 0;
}
float __fastcall adrenalineAttackPriority(NativeAIStateStack* state, void*) {
    auto& player = *state->owner;
    if (attackCoolingDown(player) || !player.targets.fallback) return 0;
    auto* other = aiPlayerVehicle(player.targets.fallback, nullptr);
    if (!other) return 0;
    NativeScoreVector to, from;
    aiVehiclePosition(other, nullptr, &to);
    aiVehiclePosition(player.specialVehicle, nullptr, &from);
    const double range = stateView<NativeAIDMAdrAttackState>(state).attackDistance;
    if (squaredSeparation(to, from) > range*range) return 0;
    const double minimum = GameAIStrategyServices::Required().state.nativeCell9316bc;
    if (squaredSeparation(player.specialVehicle->velocity, {}) < minimum*minimum) return 0;
    const bool first = strategyZeroArgument(state, nullptr, 8) != 0;
    const bool second = strategyZeroArgument(state, nullptr, 9) != 0;
    if (!first && !second) return 0;
    aiVehiclePosition(other, nullptr, &to);
    aiVehiclePosition(player.specialVehicle, nullptr, &from);
    const auto forward = vehicleAxes(*player.base.vehicle).forward;
    const double distance = std::sqrt(squaredSeparation(to, from));
    if (!distance) return 0;
    const float dot = float(double(float(float(to.x - from.x)/distance))*forward.x +
        (double(to.y)-from.y)/distance*forward.y + (double(to.z)-from.z)/distance*forward.z);
    return dot >= strategyCosFloat(.08726646f) ? .5f : 0;
}
static double directionDot(const NativeScoreVector& direction, double x, double y, double z) {
    return direction.x*x + direction.y*y + direction.z*z;
}
static double jumpDistanceSquared(const NativeAIJumpMarkupRecord& zone, const NativeScoreVector& p,
                                  bool useStoredProjection) {
    const double x = double(p.x)-zone.firstCopy.x;
    const double y = double(p.y)-zone.firstCopy.y;
    const double z = double(p.z)-zone.firstCopy.z;
    double t = directionDot(zone.inverseLengthDisplacement, x,y,z);
    if (t < 0) t = 0;
    if (t > 1) t = 1;
    if (useStoredProjection) t = float(t);
    const auto& d = zone.displacement;
    const auto dx = x-t*d.x, dy = y-t*d.y, dz = z-t*d.z;
    return dx*dx + dy*dy + dz*dz;
}
static float jumpCenterScore(const NativeAIJumpMarkupRecord& zone, const NativeScoreVector& p) {
    const auto& a = zone.firstCopy;
    const auto& n = zone.normalizedDisplacement;
    const float along = float(directionDot(n, double(p.x)-a.x, double(p.y)-a.y, double(p.z)-a.z));
    double distance;
    if (along < 0) distance = squaredSeparation(p, a);
    else if (along > zone.length) distance = squaredSeparation(p, zone.secondCopy);
    else {
        const double x = a.x + double(n.x)*along - p.x;
        const double y = a.y + double(n.y)*along - p.y;
        const double z = a.z + double(n.z)*along - p.z;
        distance = x*x + y*y + z*z;
    }
    return float(distance / zone.radiusSquared);
}
static const NativeAIJumpMarkupRecord* selectJump(const NativeAIJumpMarkupCache& jumps,
        const NativeScoreVehicle& car, const NativeAIJumpMarkupRecord* previous) {
    const auto& v = car.velocity;
    const auto speed = speedOf(v);
    const auto movingForward = [&](const NativeAIJumpMarkupRecord& zone) {
        return directionDot(zone.normalizedDisplacement, v.x,v.y,v.z) > 0;
    };
    const NativeAIJumpMarkupRecord* selected = nullptr;
    float best = 0;
    if (speed > jumps.parameter) {
        for (int i = 0; i < jumps.sections.count; ++i) {
            const auto& zone = jumps.sections.entries[i];
            if (!movingForward(zone) || jumpDistanceSquared(zone, car.position, false) > zone.radiusSquared) continue;
            const auto score = jumpCenterScore(zone, car.position);
            if (!selected || score < best) {
                best = score;
                selected = &zone;
            }
        }
    }
    // A bound jump stays active at lower speeds until the car leaves or reverses.
    if (!selected && previous && speed > jumps.parameter * .25 && movingForward(*previous) &&
        jumpDistanceSquared(*previous, car.position, true) <= previous->radiusSquared) return previous;
    return selected;
}
void __fastcall advanceJumpSelection(NativeAIStateStack* state, void*, float dt) {
    auto& owner = *state->owner;
    auto& timers = owner.targets;
    const auto& car = *owner.base.vehicle;
    const auto& jumps = GameAIStrategyServices::Required().state.jumpMarkup;
    auto* selected = selectJump(jumps, car, timers.jump);
    if (timers.jump != selected) {
        if (owner.debug) aiAddDebugText(selected ? "selected capsule" : "unbound", nullptr, nullptr, 0xffffffffu);
        timers.jump = selected;
        timers.jumpElapsed = 0;
    }
    if (timers.jump) timers.jumpElapsed += dt;
    if (timers.jumpDelay > 0) timers.jumpDelay -= dt;
    timers.airborneTime = car.airborne ? timers.airborneTime + dt : 0;
    advanceSelectedAIState(state, nullptr, dt);
}

static bool brakeForCurve(NativeAIPlayer& player) {
    const auto& base = player.base;
    const auto& config = GameAIStrategyServices::Required().state;
    const auto& car = *base.vehicle;
    if (!base.path || vehicleAxes(car).up.y <= .8f ||
        squaredSeparation(car.velocity, {}) <= double(config.brakeMaximumSpeed)*config.brakeMaximumSpeed)
        return false;
    NativeScoreVector ahead;
    WriteGameCarPathPosition(base.path, nullptr, &ahead, base.roadSegment,
                             base.pathParameter + config.brakeLookupEnd);
    NativeScoreTransform transform;
    std::memcpy(&transform, reinterpret_cast<const unsigned char*>(&car)+0x60, sizeof(transform));
    const auto inverse = inverseAxes(transform);
    const auto* origin = transform.columns+9;
    const float x = float(inverse[0]), y = float(inverse[3]), z = float(inverse[6]);
    const double offset = -(double(origin[2])*inverse[6] + double(origin[1])*y) - double(origin[0])*x;
    const double lateral = offset + double(ahead.z)*z + double(ahead.y)*y + double(ahead.x)*x;
    if (!(std::fabs(lateral) > config.brakeLookupStart)) return false;
    player.pathTracking->resetValue = 0;
    player.pathTracking->resetRate = .3f;
    return true;
}
void __fastcall advanceNormalDrive(NativeAIStateStack* state, void*, float dt) {
    auto& data = stateView<NativeAINormalDriveState>(state);
    auto& player = *state->owner;
    followRoad(player);
    const auto* wait = player.waitForHuman;
    const bool waiting = wait && wait->waiting && !wait->expired;
    auto& path = *player.pathTracking;
    auto* car = player.specialVehicle;
    if (waiting && speedOf(car->velocity) > wait->speedLimit) path.resetValue = 0;
    if (data.turboDelay > 0) data.turboDelay -= dt;
    if (!PhysicalVehicleDirectionNegative(car, nullptr) && !waiting) {
        auto& turn = *player.handbrakeTurn;
        AdvanceAIHandbrakeTurn(&turn, nullptr, dt);
        if (turn.active) {
            const float limit = turn.maximumWheelAngle;
            const auto angle = turn.turnAngle > limit ? limit : turn.turnAngle < -limit ? -limit : turn.turnAngle;
            strategyTrackingTurn(&path, nullptr, angle);
        } else if (!brakeForCurve(player)) {
            const auto cost = GameAIStrategyServices::Required().state.nativeCell9315e0;
            if (car->energy > (data.accelerating ? 2.0 : 8.0)*cost) {
                auto* human = reinterpret_cast<NativeGameCarPlayer*>(aiLocalPlayer()->liveCar);
                if (human && !path.flag08 && double(player.base.roadPosition90)-human->roadPosition90 <
                        data.sportAccelerationDistance) path.flag08 = 1;
            }
        }
    }
    data.accelerating = path.flag08;
    if (player.driveBack->reversing != PhysicalVehicleDirectionNegative(car, nullptr))
        ReversePhysicalVehicleDirection(car, nullptr);
}

struct ShockSweep {
    NativeScoreVector start, direction;
    float length;
};
static ShockSweep predictShockSweep(const NativeScoreVehicle& car, float lead, float seconds) {
    const auto& v = car.velocity;
    const auto speed = speedOf(v);
    const auto& p = car.position;
    if (speed == 0) return {p, {1,0,0}, 0};
    const auto x = v.x/speed, y = v.y/speed, z = v.z/speed;
    return {{float(p.x + x*lead), float(p.y + y*lead), float(p.z + z*lead)},
            {float(x), float(y), float(z)}, float(speed*seconds)};
}
static bool shockIntersects(const ShockSweep& a, const ShockSweep& b) {
    const auto& u = a.direction;
    const auto& v = b.direction;
    const double x = double(b.start.x)-a.start.x, y = double(b.start.y)-a.start.y, z = double(b.start.z)-a.start.z;
    const double uv = directionDot(u, v.x,v.y,v.z);
    const double divisor = 1 - uv*uv;
    const auto clamp = [](double distance, float length) {
        return distance < 0 ? 0.f : distance > length ? length : float(distance);
    };
    // Project the closest pair onto both finite segments. Parallel sweeps
    // use the same half-unit starting parameter as the original test.
    const auto guess = divisor == 0 ? .5 : directionDot({float(u.x-uv*v.x),float(u.y-uv*v.y),float(u.z-uv*v.z)},
                                                  x,y,z) / divisor;
    const double first = clamp(guess, a.length);
    const double t = clamp(directionDot(v, first*u.x-x, first*u.y-y, first*u.z-z), b.length);
    const double s = clamp(directionDot(u, x+t*v.x, y+t*v.y, z+t*v.z), a.length);
    const double dx = x+t*v.x-s*u.x, dy = y+t*v.y-s*u.y, dz = z+t*v.z-s*u.z;
    constexpr double radius = 10;
    return dx*dx + dy*dy + dz*dz < (2*radius)*(2*radius);
}
float __fastcall shockPriority(NativeAIStateStack* state, void*) {
    const auto& player = *state->owner;
    if (attackCoolingDown(player) || !strategySharedFlagFree(player.sharedState, nullptr, 10) ||
        !strategyZeroArgument(state, nullptr, 10)) return 0;
    // The threshold is compared with the sum of squares without a square root.
    if (squaredSeparation(player.specialVehicle->velocity, {}) < 13.888889f) return 0;
    const auto sweep = predictShockSweep(*player.base.vehicle, 5, 2);
    int hits = 0;
    for (int i = 0; i < aiActivePlayerCount(); ++i) {
        auto* active = aiActivePlayer(i);
        auto* other = active ? aiPlayerVehicle(active, nullptr) : nullptr;
        if (!other || other == player.specialVehicle) continue;
        if (shockIntersects(sweep, predictShockSweep(*other, 0, 1))) ++hits;
    }
    return hits > 2 ? .7f : hits ? .4f : 0;
}

} // namespace ai_strategy

namespace {
using namespace ai_strategy;
// BEGIN AI STRATEGY SOURCE KERNELS
float __fastcall stateKernel_00444968(NativeAIStateStack*, void*);
void __fastcall stateKernel_0044e894(NativeAIStateStack*, void*);
void __fastcall stateKernel_004492a0(NativeAIStateStack*, void*);
float __fastcall stateKernel_00445ca8(NativeAIStateStack*, void*);
float __fastcall stateKernel_00446908(NativeAIStateStack*, void*);
void __fastcall stateKernel_00446910(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00446cc0(NativeAIStateStack*, void*);
void __fastcall stateKernel_00446cec(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00446d3c(NativeAIStateStack*, void*);
void __fastcall stateKernel_00446d58(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_00446f40(NativeAIStateStack*, void*);
float __fastcall stateKernel_004486cc(NativeAIStateStack*, void*);
void __fastcall stateKernel_004486d4(NativeAIStateStack*, void*, float);
void __fastcall stateKernel_00448d7c(NativeAIStateStack*, void*);
void __fastcall stateKernel_00448d88(NativeAIStateStack*, void*);
float __fastcall stateKernel_00448dd0(NativeAIStateStack*, void*);
void __fastcall stateKernel_00448ef0(NativeAIStateStack*, void*);
void __fastcall stateKernel_0044c924(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_0044c9f4(NativeAIStateStack*, void*);
void __fastcall stateKernel_0044c9fc(NativeAIStateStack*, void*, float);
void __fastcall stateKernel_0044cf48(NativeAIStateStack*, void*);
float __fastcall stateKernel_0044cf64(NativeAIStateStack*, void*);
void __fastcall stateKernel_0044cf84(NativeAIStateStack*, void*, float);
float __fastcall stateKernel_0044d234(NativeAIStateStack*, void*);
void __fastcall strategyPushDispatch(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t);
void __fastcall strategyResetBumpedVehicle(NativeAIStateStack*, void*, float);
const std::uint32_t strategyLiteral_008f9da4 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9da8 = 0x3f800000u;
const std::uint32_t strategyLiteral_008f9db8 = 0x3e99999au;
const std::uint32_t strategyLiteral_008f9db4 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9dd0 = 0x3f333333u;
const std::uint32_t strategyLiteral_008f9dcc = 0x00000000u;
const std::uint32_t strategyLiteral_008fa018 = 0x42480000u;
const std::uint32_t strategyLiteral_008fa024 = 0x3f7d70a4u;
const std::uint32_t strategyLiteral_008fa020 = 0x3f733333u;
const std::uint32_t strategyLiteral_008fa01c = 0x3e4ccccdu;
const std::uint32_t strategyLiteral_008f9df0 = 0x3f800000u;
const std::uint32_t strategyLiteral_008f9de4 = 0x3f733333u;
const std::uint32_t strategyLiteral_008f9de0 = 0x3e4ccccdu;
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
const std::uint32_t strategyLiteral_008f9ef8 = 0x3f000000u;
const std::uint32_t strategyLiteral_008f9efc = 0x00000000u;
const std::uint32_t strategyLiteral_008f9f18 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9f14 = 0x41c80000u;
const std::uint32_t strategyLiteral_008f9f1c = 0x3f000000u;
const std::uint32_t strategyLiteral_008f9f20 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9f2c = 0x3dcccccdu;
const std::uint32_t strategyLiteral_008f9f40 = 0x41200000u;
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
const std::uint32_t strategyLiteral_008f9fc4 = 0x00000000u;
const std::uint32_t strategyLiteral_008f9fc8 = 0x3e99999au;
const std::uint32_t strategyLiteral_008f9fcc = 0x3dcccccdu;
const char strategyString_009c5324[] = "\x67\x6f\x20\x62\x61\x63\x6b\x20\x72\x65\x73\x65\x74";
const char strategyString_009c5334[] = "\x62\x75\x6d\x70\x65\x64\x20\x72\x65\x73\x65\x74";
const char strategyString_009c5344[] = "\x6f\x76\x65\x72\x74\x75\x72\x6e\x20\x72\x65\x73\x65\x74";
__declspec(naked) float __fastcall stateKernel_00444968(NativeAIStateStack*, void*) { //00444968
    __asm {
    stateKernel_00444968_00444968:
        FLD dword ptr [strategyLiteral_008f9da8]
    stateKernel_00444968_0044496e:
        RET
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
__declspec(naked) float __fastcall stateKernel_00445ca8(NativeAIStateStack*, void*) { //00445ca8
    __asm {
    stateKernel_00445ca8_00445ca8:
        FLD dword ptr [strategyLiteral_008f9df0]
    stateKernel_00445ca8_00445cae:
        RET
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
__declspec(naked) void __fastcall strategyPushDispatch(NativeAIStateStack*, void*, std::uint32_t, std::uint32_t, std::uint32_t) { //00449ab0
    __asm {
    strategyPushDispatch_00449ab0:
        MOV dword ptr [ecx + 0x2c], 0x3f800000
    strategyPushDispatch_00449ab7:
        RET 0xc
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceStandardRaceAI),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&strategyDeactivateChild),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00444968),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameBlocking(NativeAIStateStack*, void*) { return "Blocking"; } //0044481c,MOV EAX literal
void __fastcall stateDestroyBlocking(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::Blocking); destroyState(value,nullptr,flags); } //0044458c
const NativeAIStateStackMethods stateTableBlocking{ //009c4680
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyBlocking),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameBlocking),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadBlocking),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceBlocking),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&blockingPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameRaceAttack(NativeAIStateStack*, void*) { return "RaceAttack"; } //00444824,MOV EAX literal
void __fastcall stateDestroyRaceAttack(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::RaceAttack); destroyState(value,nullptr,flags); } //00444690
const NativeAIStateStackMethods stateTableRaceAttack{ //009c46a0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyRaceAttack),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameRaceAttack),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&strategyEmptyLoad),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceRaceAttack),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&attackPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameNormalDrive(NativeAIStateStack*, void*) { return "NormalDrive"; } //0044482c,MOV EAX literal
void __fastcall stateDestroyNormalDrive(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::NormalDrive); destroyState(value,nullptr,flags); } //00444794
const NativeAIStateStackMethods stateTableNormalDrive{ //009c46c0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyNormalDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameNormalDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadNormalDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceNormalDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&activateNormalDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&deactivateNormalDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&normalDrivePriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameAirAutoAdjust(NativeAIStateStack*, void*) { return "AirAutoAdjust"; } //00444834,MOV EAX literal
void __fastcall stateDestroyAirAutoAdjust(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::AirAutoAdjust); destroyState(value,nullptr,flags); } //004447b4
const NativeAIStateStackMethods stateTableAirAutoAdjust{ //009c46e0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyAirAutoAdjust),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameAirAutoAdjust),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadAirAdjust),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceAirAdjust),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&resetAirAdjust),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&resetAirAdjust),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&airAdjustPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameSpringboardJump(NativeAIStateStack*, void*) { return "SpringboardJump"; } //0044483c,MOV EAX literal
void __fastcall stateDestroySpringboardJump(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::SpringboardJump); destroyState(value,nullptr,flags); } //004447d4
const NativeAIStateStackMethods stateTableSpringboardJump{ //009c4700
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroySpringboardJump),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameSpringboardJump),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&strategyEmptyLoad),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceSpringboardJump),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&springboardPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameTurboSkidAlign(NativeAIStateStack*, void*) { return "TurboSkidAlign"; } //00444844,MOV EAX literal
void __fastcall stateDestroyTurboSkidAlign(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::TurboSkidAlign); destroyState(value,nullptr,flags); } //004447f4
const NativeAIStateStackMethods stateTableTurboSkidAlign{ //009c4720
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyTurboSkidAlign),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameTurboSkidAlign),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadTurboAlign),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceTurboAlign),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&stateKernel_0044e894),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_004492a0),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&turboAlignPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDriftRaceRoot(NativeAIStateStack*, void*) { return "DriftRaceRoot"; } //00445f40,MOV EAX literal
void __fastcall stateDestroyDriftRaceRoot(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DriftRaceRoot); destroyState(value,nullptr,flags); } //00445f48
const NativeAIStateStackMethods stateTableDriftRaceRoot{ //009c4870
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDriftRaceRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDriftRaceRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadDriftRace),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceSelectedAIState),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&strategyDeactivateChild),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&stateKernel_00445ca8),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDriftDrive(NativeAIStateStack*, void*) { return "DriftDrive"; } //00445af4,MOV EAX literal
void __fastcall stateDestroyDriftDrive(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DriftDrive); destroyState(value,nullptr,flags); } //004459f0
const NativeAIStateStackMethods stateTableDriftDrive{ //009c4890
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDriftDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDriftDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadDriftDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceDriftDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&deactivateNormalDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&driftDrivePriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameJumpRaceRoot(NativeAIStateStack*, void*) { return "JumpRaceRoot"; } //00446378,MOV EAX literal
void __fastcall stateDestroyJumpRaceRoot(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::JumpRaceRoot); destroyState(value,nullptr,flags); } //00445f68
const NativeAIStateStackMethods stateTableJumpRaceRoot{ //009c49f0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyJumpRaceRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameJumpRaceRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadJumpRace),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceJumpSelection),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&strategyDeactivateChild),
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&deactivateNormalDrive),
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceTwoWheel),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&activateTwoWheel),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&deactivateTwoWheel),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&twoWheelPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMRoot(NativeAIStateStack*, void*) { return "DMRoot"; } //00448578,MOV EAX literal
void __fastcall stateDestroyDMRoot(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMRoot); destroyState(value,nullptr,flags); } //00447d58
const NativeAIStateStackMethods stateTableDMRoot{ //009c4f00
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadDeathMatch),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceDeathMatchRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&strategyDeactivateChild),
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceEvade),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&stateKernel_00448ef0),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&deactivateEvade),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&evadePriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMGatherSpeed(NativeAIStateStack*, void*) { return "DMGatherSpeed"; } //00448590,MOV EAX literal
void __fastcall stateDestroyDMGatherSpeed(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMGatherSpeed); destroyState(value,nullptr,flags); } //00448064
const NativeAIStateStackMethods stateTableDMGatherSpeed{ //009c4f60
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMGatherSpeed),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMGatherSpeed),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadGatherSpeed),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceGatherSpeed),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&activateGatherSpeed),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&stateKernel_004492a0),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&gatherSpeedPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMAttackRoot(NativeAIStateStack*, void*) { return "DMAttackRoot"; } //00448598,MOV EAX literal
void __fastcall stateDestroyDMAttackRoot(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMAttackRoot); destroyState(value,nullptr,flags); } //00448168
const NativeAIStateStackMethods stateTableDMAttackRoot{ //009c4f80
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMAttackRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMAttackRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadAttackRoot),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceDeathMatchAI),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&strategyDeactivateChild),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&deathMatchAttackPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMPush(NativeAIStateStack*, void*) { return "DMPush"; } //004485a0,MOV EAX literal
void __fastcall stateDestroyDMPush(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMPush); destroyState(value,nullptr,flags); } //0044826c
const NativeAIStateStackMethods stateTableDMPush{ //009c4fa0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMPush),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMPush),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadPush),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advancePush),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&activatePush),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&pushPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMAdrAttack(NativeAIStateStack*, void*) { return "DMAdrAttack"; } //004485a8,MOV EAX literal
void __fastcall stateDestroyDMAdrAttack(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMAdrAttack); destroyState(value,nullptr,flags); } //00448370
const NativeAIStateStackMethods stateTableDMAdrAttack{ //009c4fc0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMAdrAttack),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMAdrAttack),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadAdrAttack),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceAdrenalineAttack),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&adrenalineAttackPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMAdrShockWave(NativeAIStateStack*, void*) { return "DMAdrShockWave"; } //004485b0,MOV EAX literal
void __fastcall stateDestroyDMAdrShockWave(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMAdrShockWave); destroyState(value,nullptr,flags); } //00448474
const NativeAIStateStackMethods stateTableDMAdrShockWave{ //009c4fe0
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMAdrShockWave),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMAdrShockWave),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadAdrShock),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceShockWave),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&shockPriority),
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&strategyDeactivateChild),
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceJumpSelection),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&strategyDeactivateChild),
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
    strategyCell9315e0 = &state.nativeCell9315e0;
    strategyCell9315e4 = &state.nativeCell9315e4;
    strategyCell9316c8 = &state.nativeCell9316c8;
    strategyHandbrakeCount = &state.roadMarkup.straightSections.count; //00930f3c,original straight Tab
    strategyHandbrakeEntries = &state.roadMarkup.straightSections.entries; //00930f40
}
void GameAIStrategyServices::Deactivate() noexcept { if (activeStrategy == this) activeStrategy = nullptr; }
GameAIStrategyServices& GameAIStrategyServices::Required() {
    if (!activeStrategy) throw std::logic_error("Native AI strategy services are not bound");
    return *activeStrategy;
}
void BuildAIPlayerStateStack(NativeAIPlayer* value) { //00452afc
    value->targets = {};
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
