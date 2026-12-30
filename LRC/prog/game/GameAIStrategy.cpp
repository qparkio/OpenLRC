#include "GameAIStrategy.h"
#include "ScoreAffineTransform.h"
#include "GamePhysicalVector.h"
#include "GameParticleMath.h"
#include "ScoreContactEvents.h"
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
// Retail 0048fda8 returns false for every device. Keep the corresponding
// branches separate from ownership checks at state construction time.
constexpr bool canTriggerDevice(unsigned) { return false; }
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
    value->onEvent = nullptr;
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
float divideVelocity(float value) { return value / 3.6f; }
float squaredVelocity(float value) {
    const auto speed = double(value) / 3.6f;
    return float(speed * speed);
}
float multiplyVelocity(float value) { return value * 3.6f; }
float randomizedTime(float base, float scale, std::int32_t sample) {
    return float((sample / 32768.) * scale + base);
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
    for (int i = 0; i < state->children.count; ++i) {
        auto* child = state->children.entries[i];
        if (auto handler = child->onEvent)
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
    state.active = state.reverse = 0;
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
    state.reselectIn = state.reverseLock = 0;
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
    state.active = 0;
}
void __fastcall loadNoHurry(NativeAIStateStack* value, void*, const foundation::DataBlock* block) { //0044d310
    auto& state = stateView<NativeAINoHurryState>(value);
    state.resetDelay = 0;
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
    value->onEvent = reinterpret_cast<NativeAIStateStack::Handler>(&strategyPushDispatch); //00449ab0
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
    value->onEvent = reinterpret_cast<NativeAIStateStack::Handler>(&strategyDispatchChildren); //004443cc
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
    value->onEvent = reinterpret_cast<NativeAIStateStack::Handler>(&strategyDispatchChildren);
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
    path->boost = path->handbrake = path->directionAssist = 0;
    path->device = 0;
}
void __fastcall strategyTrackingPoint(NativeAIPathTracking* path, void*, const NativeScoreVector* target) {
    resetTracking(path);
    path->target = *target;
    path->targetMode = 0;
}
void __fastcall strategyTrackingRoad(NativeAIPathTracking* path, void*, float distance, std::uint8_t flag) {
    resetTracking(path);
    path->lateral = distance;
    path->reverse = flag;
    path->targetMode = 1;
}
void __fastcall strategyTrackingTurn(NativeAIPathTracking* path, void*, float turn) {
    path->handbrake = 1;
    path->turn = turn;
    path->boost = 0;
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
    const auto& pose = vehicle.currentTransform;
    return {vehicle_math::axis(pose, 0).store(), vehicle_math::axis(pose, 1).store(),
            vehicle_math::axis(pose, 2).store()};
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
        if (canTriggerDevice(7)) player.pathTracking->device = 7;
        return;
    }
    auto& data = stateView<NativeAIAirAdjustState>(state);
    if (axes.up.y < 0.2f) {
        const double roll = localRollRate(axes, car.angularVelocity);
        if (std::abs(roll) > data.minimumGroundRotationVelocity) {
            const float direction = roll > 0 ? -1.0f : 1.0f;
            car.rollDirection = direction;
            player.pathTracking->device = 4;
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
        return canTriggerDevice(7) ? 0.9f : 0;
    }
    if (stateView<NativeAIAirAdjustState>(state).elapsed > 2 ||
        !canTriggerDevice(4)) return 0;
    return vehicleAxes(*player.base.vehicle).up.y < 0.2f ? 0.4f : 0;
}
float __fastcall springboardPriority(NativeAIStateStack* state, void*) {
    auto& base = state->owner->base;
    auto* player = reinterpret_cast<NativeScoreModifierOwner*>(&base);
    const float position = base.methods->roadParameter(player);
    const auto& v = state->owner->specialVehicle->velocity;
    const double speedSquared = double(v.x)*v.x + double(v.y)*v.y + double(v.z)*v.z;
    if (!(speedSquared > 378.08643f) || !canTriggerDevice(3)) return 0;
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
        !canTriggerDevice(5)) return 0;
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
    state->owner->pathTracking->device = 3;
}
void __fastcall advanceTurboAlign(NativeAIStateStack* state, void*, float) {
    const auto clearance = AIPlayerPathClearance(state->owner, nullptr);
    strategyTrackingRoad(state->owner->pathTracking, nullptr, clearance, 0);
    state->owner->pathTracking->device = 5;
}
void __fastcall advanceGatherSpeed(NativeAIStateStack* state, void*, float) {
    auto& data = stateView<NativeAIDMGatherState>(state);
    auto* target = state->owner->targets.fallback->liveCar;
    float distance;
    std::memcpy(&distance, target->unknown0c, sizeof(distance));
    const auto flag = data.reverse;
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
    const unsigned first = 2 - (NextGameRandom(seed) & 1);
    for (unsigned side : {first, 3u - first}) {
        data.reserved = std::uint8_t(strategyClaimSharedFlag(state->owner->sharedState, nullptr, side));
        if (data.reserved) {
            data.side = side;
            return;
        }
    }
}
void __fastcall activateTwoWheel(NativeAIStateStack* state, void*) {
    chooseTwoWheelSide(state, GamePlayerActorServices::Required().animationRandom);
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
    const float distance = data.reserved ? owner->base.lateralOffset : AIPlayerPathClearance(owner, nullptr);
    strategyTrackingRoad(owner->pathTracking, nullptr, distance, 0);
    if (data.reserved) owner->pathTracking->device = data.side;
}

static void trackAhead(NativeAIPlayer& player, float distance) {
    const auto& pose = player.base.vehicle->currentTransform;
    const auto target = (vehicle_math::axis(pose, 3) + vehicle_math::axis(pose, 2) * distance).store();
    strategyTrackingPoint(player.pathTracking, nullptr, &target);
}
void __fastcall advanceShockWave(NativeAIStateStack* state, void*, float) {
    auto& player = *state->owner;
    trackAhead(player, 10);
    if (!strategyClaimSharedFlag(player.sharedState, nullptr, 10)) return;
    const auto timeout = stateView<NativeAIDMAdrShockState>(state).usageTimeout;
    player.targets.shockCooldown = timeout;
    player.pathTracking->device = 10;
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
    player.pathTracking->boost = 1;
    if (!strategyClaimSharedFlag(player.sharedState, nullptr, 3)) return;
    player.pathTracking->device = 3;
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
    auto& targets = player.targets;
    targets.seekHuman = elapsed > data.maximumFarFromHumanTime;
    if (targets.shockCooldown > 0) {
        targets.shockCooldown -= dt;
        if (targets.shockCooldown <= 0) strategyReleaseSharedFlag(player.sharedState, nullptr, 10);
    }
    if (targets.attackCooldown > 0) targets.attackCooldown -= dt;
    advanceSelectedAIState(state, nullptr, dt);
}

void __fastcall activateGatherSpeed(NativeAIStateStack* state, void*) {
    auto& player = *state->owner;
    auto* target = player.targets.fallback;
    bool reverse = false;
    if (target && target->liveCar) {
        const auto* car = reinterpret_cast<const NativeGameCarPlayer*>(target->liveCar);
        float distance = car->mainRoadPosition - player.base.mainRoadPosition;
        const double length = aiTrackLength(aiRoadRegistry(), nullptr, -1);
        if (distance < -length * 0.5) distance = float(distance + length);
        else if (distance > length * 0.5) distance = float(distance - length);
        reverse = distance < 0;
    }
    auto& gather = stateView<NativeAIDMGatherState>(state);
    gather.active = 1;
    gather.reverse = reverse;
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
    player.targets.attackCooldown = timeout;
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
            const double current = player.base.lateralOffset;
            const double delta = other->lateralOffset - current;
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
    player.pathTracking->boost = 1;
    if (distance > 10 && approachAlignment(car.velocity, car.position, to) > strategyCosFloat(.08726646f)) {
        if (canTriggerDevice(8)) player.pathTracking->device = 8;
        else if (canTriggerDevice(9)) player.pathTracking->device = 9;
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
    if (!onStraight(base) || !canTriggerDevice(1)) return 0;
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
        !canTriggerDevice(3)) return 0;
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
    if (data.active) {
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
    return player.targets.attackCooldown > 0;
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
    const bool first = canTriggerDevice(8) != 0;
    const bool second = canTriggerDevice(9) != 0;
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
    const auto& transform = car.currentTransform;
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
static bool applyHandbrake(NativeAIPlayer& player, float dt) {
    auto& turn = *player.handbrakeTurn;
    AdvanceAIHandbrakeTurn(&turn, nullptr, dt);
    if (!turn.active) return false;
    const float limit = turn.maximumWheelAngle;
    const float angle = turn.turnAngle > limit ? limit : turn.turnAngle < -limit ? -limit : turn.turnAngle;
    strategyTrackingTurn(player.pathTracking, nullptr, angle);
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
        if (!applyHandbrake(player, dt) && !brakeForCurve(player)) {
            const auto cost = GameAIStrategyServices::Required().state.nativeCell9315e0;
            if (car->energy > (data.accelerating ? 2.0 : 8.0)*cost) {
                auto* human = reinterpret_cast<NativeGameCarPlayer*>(aiLocalPlayer()->liveCar);
                if (human && !path.boost && double(player.base.mainRoadPosition)-human->mainRoadPosition <
                        data.sportAccelerationDistance) path.boost = 1;
            }
        }
    }
    data.accelerating = path.boost;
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
        !canTriggerDevice(10)) return 0;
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
using vehicle_math::Vector;

float __fastcall rootPriority(NativeAIStateStack*, void*) { return 1; }

void __fastcall strategyPushDispatch(NativeAIStateStack* state, void*, std::uint32_t, std::uint32_t, std::uint32_t) {
    stateView<NativeAIDMPushState>(state).strength = 1;
}

void __fastcall activateTurboAlign(NativeAIStateStack* state, void*) {
    stateView<NativeAITurboAlignState>(state).active = 1;
}
void __fastcall deactivateTurboAlign(NativeAIStateStack* state, void*) {
    stateView<NativeAITurboAlignState>(state).active = 0;
}
void __fastcall deactivateGather(NativeAIStateStack* state, void*) {
    stateView<NativeAIDMGatherState>(state).active = 0;
}

NativeScoreVector roadTangent(NativeGameCarPlayer& base) {
    auto* roads = aiRoadRegistry();
    auto* owner = ScoreCarOwner(&base);
    const float distance = base.methods->roadParameter(owner);
    const int road = base.methods->roadId(owner);
    NativeScoreVector direction;
    roads->WriteTangent(&direction, distance, road);
    return direction;
}

float __fastcall jumpDrivePriority(NativeAIStateStack* state, void*) {
    const auto& player = *state->owner;
    return player.driveBack->reversing && !player.base.vehicle->airborne ? .95f : .2f;
}

void __fastcall advanceJumpDrive(NativeAIStateStack* state, void*, float) {
    auto& player = *state->owner;
    const auto lateral = AIPlayerPathClearance(&player, nullptr);
    const auto& body = *player.base.vehicle;
    const auto forward = vehicle_math::axis(body.currentTransform, 2);
    const auto alignment = strategyCosFloat(.17453292f);
    if (forward.y > alignment && Vector(body.velocity).unit().dot(forward) > alignment) {
        trackAhead(player, 10);
        player.pathTracking->boost = 1;
        if (canTriggerDevice(5)) player.pathTracking->device = 5;
        return;
    }
    const Vector tangent = roadTangent(player.base);
    const bool turnBack = IsAIPlayerFeaturedRace() && tangent.dot(forward) < -.1f;
    strategyTrackingRoad(player.pathTracking, nullptr, lateral, turnBack);

    auto* car = player.specialVehicle;
    const bool reverse = player.driveBack->reversing != 0;
    if (!reverse) {
        if (speedOf(body.velocity) > 33.333336f && onStraight(player.base) && canTriggerDevice(3)) {
            player.pathTracking->device = 3;
            player.targets.jumpDelay = 1;
        } else if (car->energy > 10.0 * GameAIStrategyServices::Required().state.nativeCell9315e0) {
            player.pathTracking->boost = 1;
            if (canTriggerDevice(5)) player.pathTracking->device = 5;
        }
    }
    if (reverse != bool(PhysicalVehicleDirectionNegative(car, nullptr)))
        ReversePhysicalVehicleDirection(car, nullptr);
}

float __fastcall helperJumpPriority(NativeAIStateStack* state, void*) {
    return state->owner->targets.jump ? .85f : 0;
}
void __fastcall advanceHelperJump(NativeAIStateStack* state, void*, float) {
    auto& player = *state->owner;
    if (const auto* jump = player.targets.jump) {
        strategyTrackingPoint(player.pathTracking, nullptr, &jump->secondCopy);
        player.pathTracking->boost = 1;
        player.pathTracking->device = 5;
    } else ResetAIPathTracking(player.pathTracking, nullptr);
}

float __fastcall jumpRollPriority(NativeAIStateStack* state, void*) {
    const auto& player = *state->owner;
    if (player.targets.airborneTime < .5f || !player.specialVehicle->airborne) return 0;
    const double rollCost = GameAIStrategyServices::Required().state.nativeCell9315e4;
    return rollCost * .2f > player.specialVehicle->energy ? 0 : .96f;
}
void __fastcall advanceJumpRoll(NativeAIStateStack* state, void*, float) {
    auto& player = *state->owner;
    ResetAIPathTracking(player.pathTracking, nullptr);
    player.pathTracking->resetValue = 1;
    player.pathTracking->device = 4;
    const auto& car = *player.base.vehicle;
    const double roll = localRollRate(vehicleAxes(car), car.angularVelocity);
    player.specialVehicle->rollDirection = roll >= 0 ? -1.0f : 1.0f;
}

void __fastcall activateEvade(NativeAIStateStack* state, void*) {
    auto& evade = stateView<NativeAIDMEvadeState>(state);
    evade.remaining = evade.activeTime;
    evade.jumping = 0;
}
void __fastcall activateSeek(NativeAIStateStack* state, void*) {
    auto& seek = stateView<NativeAIDMSeekState>(state);
    seek.reselectIn = seek.reverseLock = 0;
}
void __fastcall deactivateSeek(NativeAIStateStack* state, void*) {
    deactivateNormalDrive(state, nullptr);
    if (stateView<NativeAIDMSeekState>(state).reverseLock > 0)
        strategyReleaseSharedFlag(state->owner->sharedState, nullptr, 12);
}
float __fastcall seekPriority(NativeAIStateStack* state, void*) {
    auto& player = *state->owner;
    if (player.driveBack->reversing) return .95f;
    return player.targets.seekHuman ? .85f : .1f;
}

NativeScorePlayer* chooseOpponent(NativeAIPlayer& player) {
    auto& target = player.targets.fallback;
    if (player.targets.seekHuman) {
        auto* local = aiLocalPlayer();
        if (local && local->liveCar && !GameCarPlayerStorage(local->liveCar)->preserved43) return local;
    }
    const auto* previous = target;
    target = nullptr;
    float best = 0;
    for (int i = 0; i < aiActivePlayerCount(); ++i) {
        auto* candidate = aiActivePlayer(i);
        if (!candidate || !candidate->liveCar) continue;
        auto* other = GameCarPlayerStorage(candidate->liveCar);
        if (other == &player.base || other->preserved43) continue;
        const auto* car = aiPlayerVehicle(candidate, nullptr);
        float distance;
        if (!car || car->resetting ||
            !AIPlayerFollowingDistance(&player.base, nullptr, other, 1000, &distance)) continue;

        // Prefer nearby damaged cars. Keep the RNG sequence stable for
        // close contacts, the previous target and the local player.
        double score = (100.0 - other->durability) / 100 + 1;
        if (std::abs(distance) < 1) score *= 10;
        else {
            const float weight = float(score / std::abs(distance));
            if (candidate == previous) score = 2.5 * weight;
            else if (candidate == aiLocalPlayer()) score = 10.0 * weight;
            else score = (1 + ParticleRandom(GamePlayerActorServices::Required().animationRandom) * .8f) * weight;
        }
        if (score > best) {
            best = float(score);
            target = candidate;
        }
    }
    return target ? target : aiLocalPlayer();
}

void trackOpponentOnRoad(NativeAIPlayer& player, NativeScorePlayer* target) {
    auto& base = player.base;
    auto* tracking = player.pathTracking;
    if (!target || !target->liveCar) {
        ResetAIPathTracking(tracking, nullptr);
        return;
    }
    auto* other = GameCarPlayerStorage(target->liveCar);
    float distance;
    if (AIPlayerFollowingDistance(&base, nullptr, other, 1000, &distance)) {
        float lateral = 0;
        if (std::abs(distance) < 150) {
            auto* roads = aiRoadRegistry();
            const auto param = base.methods->roadParameter(ScoreCarOwner(&base));
            const auto road = base.methods->roadId(ScoreCarOwner(&base));
            const auto* width = aiRoadCurve(roads, nullptr, param, road);
            lateral = other->lateralOffset;
            if (lateral < width->left) lateral = width->left;
            else if (lateral > width->right) lateral = width->right;
            const auto from = base.vehicle->position;
            const auto* opponent = aiPlayerVehicle(target, nullptr);
            if (opponent && lateral != other->lateralOffset) {
                const auto point = opponent->position;
                const auto displacement = Vector(point) - from;
                const auto delta = displacement.store();
                if (!TracePhysicalGroundDistance(&from, &delta, float(displacement.length()))) {
                    strategyTrackingPoint(tracking, nullptr, &point);
                    return;
                }
            }
        }
        strategyTrackingRoad(tracking, nullptr, lateral, distance < 0);
        return;
    }

    auto* races = aiRaceRegistry();
    const auto* group = races->getGroup(races->selectedGroupIndex);
    const double gap = double(other->mainRoadPosition) - base.mainRoadPosition;
    bool reverse = false;
    bool checkSeam = true;
    if (gap < 10) {
        const auto* opponent = aiPlayerVehicle(target, nullptr);
        checkSeam = opponent && squaredSeparation(opponent->position, base.vehicle->position) <= 144;
        reverse = checkSeam && float(gap) < 0;
    }
    if (!reverse && checkSeam && group) reverse = float(gap) > group->length * .5;
    strategyTrackingRoad(tracking, nullptr, 0, reverse);
}

void __fastcall advanceSeek(NativeAIStateStack* state, void*, float dt) {
    auto& seek = stateView<NativeAIDMSeekState>(state);
    auto& player = *state->owner;
    const double remaining = double(seek.reselectIn) - dt;
    seek.reselectIn = float(remaining);
    if (remaining <= 0) {
        player.targets.fallback = chooseOpponent(player);
        seek.reselectIn = seek.selectionRate;
    }
    if (seek.reverseLock > 0) {
        const double lock = double(seek.reverseLock) - dt;
        seek.reverseLock = float(lock);
        if (lock <= 0) strategyReleaseSharedFlag(player.sharedState, nullptr, 12);
    }
    trackOpponentOnRoad(player, player.targets.fallback);

    const bool reversing = player.driveBack->reversing != 0;
    auto* car = player.specialVehicle;
    if (reversing != bool(PhysicalVehicleDirectionNegative(car, nullptr)) &&
        (!reversing || strategySharedFlagFree(player.sharedState, nullptr, 12))) {
        ReversePhysicalVehicleDirection(car, nullptr);
        if (reversing) {
            strategyClaimSharedFlag(player.sharedState, nullptr, 12);
            seek.reverseLock = .5f;
        }
    }
    const double cost = GameAIStrategyServices::Required().state.nativeCell9316c8;
    auto& path = *player.pathTracking;
    if (!reversing && aiActivePlayerCount() == 2 && car->energy > cost*2 &&
        Vector(player.base.vehicle->velocity).squared() > 192.90125f)
        path.boost = 1;
    const float health = player.base.durability;
    if (!path.boost && !path.device && ((health < 80 && car->energy > cost*2) || health < 20) &&
        canTriggerDevice(11)) path.device = 11;
}

void __fastcall advanceSpeedRace(NativeAIStateStack* state, void*, float dt) {
    auto& player = *state->owner;
    player.targets.roadDirection = Vector(roadTangent(player.base)).unit().store();
    advanceSelectedAIState(state, nullptr, dt);
}

void resetBumpedVehicle(NativeAINoHurryState& state, float dt) {
    if (state.resetInterval < 0) return;
    double delay = state.resetDelay;
    if (delay > 0) {
        delay -= dt;
        state.resetDelay = float(delay);
    }
    if (delay > 0) return;
    auto& player = *state.base.owner;
    const auto& body = *player.base.vehicle;
    const Vector velocity = body.velocity, road = player.targets.roadDirection;
    const double speed = state.minimumVelocityBeforeReset;
    const float threshold = float(speed * speed);
    auto* car = player.specialVehicle;
    const char* reason;
    if (road.dot(velocity) < .3f) {
        const auto forward = vehicle_math::axis(body.currentTransform, 2);
        if (forward.dot(road) >= 0 && velocity.squared() >= threshold) return;
        reason = "go back reset";
    } else {
        if (velocity.squared() >= threshold) return;
        const double impulse = state.bumpedResetWorldImpulse;
        if (car->contacts && Vector(car->contacts->filtered).squared() > impulse * impulse)
            reason = "bumped reset";
        else if (body.currentTransform.columns[4] < .1f && !car->airborne)
            reason = "overturn reset";
        else return;
    }
    if (player.debug) aiAddDebugText(reason, nullptr, nullptr, 0xff64ff64u);
    car->speedLimitWarning = 1;
    state.resetDelay = state.resetInterval;
}

void __fastcall activateSpeedCruise(NativeAIStateStack* state, void*) {
    ResetAIHandbrakeSamples(state->owner->handbrakeTurn);
    auto& cruise = stateView<NativeAINoHurryState>(state);
    cruise.resetDelay = cruise.resetInterval;
}
void __fastcall advanceSpeedCruise(NativeAIStateStack* state, void*, float dt) {
    auto& player = *state->owner;
    followRoad(player);
    if (!applyHandbrake(player, dt)) {
        auto& base = player.base;
        const auto& car = *player.specialVehicle;
        const double time = base.fallSpeedTime;
        const double capacity = base.player->energyLimit;
        if (base.belowLimitTime * double(.8f) > time - base.belowLimitTime &&
            capacity * .3f < car.energy && onStraight(base)) {
            player.pathTracking->boost = 1;
        } else if (NativeUserOptions()->difficulty > 0 && !car.airborne &&
                   capacity * .8f > car.energy && onStraight(base)) {
            const auto forward = vehicle_math::axis(base.vehicle->currentTransform, 2);
            const float dot = float(forward.dot(player.targets.roadDirection));
            if (dot > strategyCosFloat(.08726646f)) player.pathTracking->directionAssist = 1;
        }
    }
    resetBumpedVehicle(stateView<NativeAINoHurryState>(state), dt);
}

float __fastcall accelerationPriority(NativeAIStateStack* state, void*) {
    auto& player = *state->owner;
    const auto& base = player.base;
    const float time = base.fallSpeedTime;
    const float remaining = time - base.belowLimitTime;
    auto* car = player.specialVehicle;
    if (car->methods->speed(car) >= base.speedLimit || remaining >= double(time) * .5) return 0;
    return car->energy > 0 ? 1.f : 0.f;
}
void __fastcall advanceAcceleration(NativeAIStateStack* state, void*, float dt) {
    auto& player = *state->owner;
    auto& base = player.base;
    followRoad(player);
    if (canTriggerDevice(5) && onStraight(base)) {
        auto tangent = Vector(roadTangent(base)).unit();
        tangent.x = float(tangent.x);
        const auto forward = vehicle_math::axis(base.vehicle->currentTransform, 2);
        if (float(tangent.dot(forward)) > strategyCosFloat(1.0471976f))
            player.pathTracking->device = 5;
        return;
    }
    const double time = base.fallSpeedTime;
    if (time - base.belowLimitTime < time * .2f && NativeUserOptions()->difficulty > 0) {
        if (canTriggerDevice(8)) player.pathTracking->device = 8;
        else if (canTriggerDevice(9)) player.pathTracking->device = 9;
        if (player.pathTracking->device) return;
    }
    applyHandbrake(player, dt);
    player.pathTracking->boost = 1;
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&rootPriority),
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&activateTurboAlign),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&deactivateTurboAlign),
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&rootPriority),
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&rootPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameJumpDrive(NativeAIStateStack*, void*) { return "JumpDrive"; } //00446380,MOV EAX literal
void __fastcall stateDestroyJumpDrive(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::JumpDrive); destroyState(value,nullptr,flags); } //0044606c
const NativeAIStateStackMethods stateTableJumpDrive{ //009c4a10
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyJumpDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameJumpDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&strategyEmptyLoad),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceJumpDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&deactivateNormalDrive),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&jumpDrivePriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameJumpByHelper(NativeAIStateStack*, void*) { return "JumpByHelper"; } //00446388,MOV EAX literal
void __fastcall stateDestroyJumpByHelper(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::JumpByHelper); destroyState(value,nullptr,flags); } //00446170
const NativeAIStateStackMethods stateTableJumpByHelper{ //009c4a30
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyJumpByHelper),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameJumpByHelper),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&strategyEmptyLoad),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceHelperJump),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&helperJumpPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameJumpFlyRoll(NativeAIStateStack*, void*) { return "JumpFlyRoll"; } //00446390,MOV EAX literal
void __fastcall stateDestroyJumpFlyRoll(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::JumpFlyRoll); destroyState(value,nullptr,flags); } //00446274
const NativeAIStateStackMethods stateTableJumpFlyRoll{ //009c4a50
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyJumpFlyRoll),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameJumpFlyRoll),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&strategyEmptyLoad),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceJumpRoll),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&jumpRollPriority),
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&rootPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMSeek(NativeAIStateStack*, void*) { return "DMSeek"; } //00448580,MOV EAX literal
void __fastcall stateDestroyDMSeek(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMSeek); destroyState(value,nullptr,flags); } //00447e5c
const NativeAIStateStackMethods stateTableDMSeek{ //009c4f20
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMSeek),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMSeek),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadSeek),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceSeek),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&activateSeek),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&deactivateSeek),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&seekPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameDMEvade(NativeAIStateStack*, void*) { return "DMEvade"; } //00448588,MOV EAX literal
void __fastcall stateDestroyDMEvade(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::DMEvade); destroyState(value,nullptr,flags); } //00447f60
const NativeAIStateStackMethods stateTableDMEvade{ //009c4f40
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyDMEvade),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameDMEvade),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadEvade),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceEvade),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&activateEvade),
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&deactivateGather),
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceSpeedRace),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&strategyDeactivateChild),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&rootPriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameMaxSpeedDriveNoHurry(NativeAIStateStack*, void*) { return "MaxSpeedDriveNoHurry"; } //0044c914,MOV EAX literal
void __fastcall stateDestroyMaxSpeedDriveNoHurry(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::MaxSpeedDriveNoHurry); destroyState(value,nullptr,flags); } //0044c704
const NativeAIStateStackMethods stateTableMaxSpeedDriveNoHurry{ //009c5270
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyMaxSpeedDriveNoHurry),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameMaxSpeedDriveNoHurry),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&loadNoHurry),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceSpeedCruise),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&activateSpeedCruise),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&driftDrivePriority),
    reinterpret_cast<decltype(NativeAIStateStackMethods::emptyResult)>(&strategyZeroResult)
};
const char* __fastcall stateNameMaxSpeedAccel(NativeAIStateStack*, void*) { return "MaxSpeedAccel"; } //0044c91c,MOV EAX literal
void __fastcall stateDestroyMaxSpeedAccel(NativeAIStateStack* value, void*, std::uint32_t flags) { value->methods=&stateMethods(StateKind::MaxSpeedAccel); destroyState(value,nullptr,flags); } //0044c808
const NativeAIStateStackMethods stateTableMaxSpeedAccel{ //009c5290
    reinterpret_cast<decltype(NativeAIStateStackMethods::destroy)>(&stateDestroyMaxSpeedAccel),
    reinterpret_cast<decltype(NativeAIStateStackMethods::name)>(&stateNameMaxSpeedAccel),
    reinterpret_cast<decltype(NativeAIStateStackMethods::load)>(&strategyEmptyLoad),
    reinterpret_cast<decltype(NativeAIStateStackMethods::advance)>(&advanceAcceleration),
    reinterpret_cast<decltype(NativeAIStateStackMethods::activate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::deactivate)>(&aiChoiceExit),
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&accelerationPriority),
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
    reinterpret_cast<decltype(NativeAIStateStackMethods::priority)>(&rootPriority),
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
}

GameAIStrategyServices::GameAIStrategyServices(NativeAIStrategyState native) noexcept : state(native) {}
GameAIStrategyServices::~GameAIStrategyServices() { Deactivate(); }
void GameAIStrategyServices::Activate() {
    if (activeStrategy && activeStrategy != this) throw std::logic_error("AI strategy owner already active");
    activeStrategy = this;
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
