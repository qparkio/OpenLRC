#include "GameAIBehavior.h"
#include "GamePlayerActors.h"
#include "GamePlayerCar.h"
#include "GameAISourceBindings.h"
#include "GamePlayerInput.h"
#include "GameCarPlayerPaths.h"
#include "integration/GameLuaStrings.h"
#include "integration/GameFoundationBridge.h"
#include "core/CommandDispatcher.h"
#include <cstring>
#include <algorithm>
#include <new>
#include <cmath>
#include "GameRoadSpline.h"
#include "GameVehiclePhysicalStorage.h"

namespace lrc::game {
namespace {
float divideVelocity(float value) { return value / 3.6f; }
float multiplyAngle(float value) { return value * 0.01745329252f; }
const foundation::DataBlock& skillBlock(const foundation::DataBlock& block) {
    GameLuaString name("");
    const std::int32_t difficulty = NativeUserOptions()->difficulty;
    if (name.value.characters) lrc_score_host::formatString(&name.value, 0x10, "skill%d", &difficulty); //009c5110
    return AIBehaviorChild(block, name.CStr());
}
}
const foundation::DataBlock& AIBehaviorChild(const foundation::DataBlock& block, const char* name) {
    auto& empty = GamePlayerCarServices::Required().EmptyBlock(); //always resets009a10e8 first
    const auto id = block.FindName(name);
    const auto* child = block.FindNextBlock(id, -1);
    return child ? *child : empty;
}
void ConstructAIHandbrakeTurn(NativeAIHandbrakeTurn* value) { //0044f180
    *value = {};
    for (auto& word : value->debugValues) word = 0xffffffffu;
}
void DestroyAIHandbrakeTurn(NativeAIHandbrakeTurn* value, std::uint32_t flags) { //0044f20c/00450bdc
    if (value->yawSamples) lrc_score_host::releaseAnyMemory(value->yawSamples);
    value->yawSamples = nullptr;
    if (value->curvatureSamples) lrc_score_host::releaseAnyMemory(value->curvatureSamples);
    value->curvatureSamples = nullptr;
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
void __fastcall ResetAIHandbrakeSamples(NativeAIHandbrakeTurn* value, void*) { // 004502f0
    auto* allocator = GameFoundationBridge::Required().RequiredScoreAllocator();
    const auto samples = [allocator](int size) {
        auto* data = static_cast<float*>(allocator->methods->allocate(allocator, size * sizeof(float)));
        if (!data) throw std::bad_alloc();
        std::fill_n(data, size, 0.0f);
        return data;
    };
    constexpr int curvatureSize = 10, yawSize = 5;
    float* curvature = samples(curvatureSize);
    float* yaw;
    try { yaw = samples(yawSize); }
    catch (...) {
        lrc_score_host::releaseAnyMemory(curvature);
        throw;
    }
    if (value->curvatureSamples) lrc_score_host::releaseAnyMemory(value->curvatureSamples);
    if (value->yawSamples) lrc_score_host::releaseAnyMemory(value->yawSamples);
    value->curvatureSamples = curvature;
    value->curvatureCapacity = curvatureSize;
    value->yawSamples = yaw;
    value->yawCapacity = yawSize;
    value->curvatureIndex = value->yawIndex = 0;
    value->curvatureSum = value->yawSum = 0;
}
void LoadAIHandbrakeTurn(NativeAIHandbrakeTurn* value, NativeAIPlayer* owner, const foundation::DataBlock& block) { //004509d8
    value->owner = owner;
    value->lookupStartFixed = block.GetReal("hbLookupStartFixed", 2);
    value->lookupStartVelocity = block.GetReal("hbLookupStartVel", 1);
    value->lookupEndFixed = block.GetReal("hbLookupEndFixed", 2);
    value->lookupEndVelocity = block.GetReal("hbLookupEndVel", 10);
    value->useVelocity = divideVelocity(block.GetReal("hbUseCvel", 80));
    value->releaseVelocity = divideVelocity(block.GetReal("hbReleaseCvel", 70));
    value->wheelVelocityRatioOn = block.GetReal("hbWvelRatioOn", 1.2f);
    value->wheelVelocityRatioOff = block.GetReal("hbWvelRatioOff", 1);
    value->minimumOnCurvature = block.GetReal("hbMinOnCurv", 0.03f);
    value->minimumOffCurvature = block.GetReal("hbMinOffCurv", 0.02f);
    value->timeout = block.GetReal("hbTimeOut", 0.5f);
    value->maximumWheelAngle = multiplyAngle(block.GetReal("hbMaxWheelAng", 5));
    value->requestGrowth = block.GetReal("hbReqGrow", 1);
    value->requestFall = block.GetReal("hbReqFall", 1);
    value->maximumRequest = block.GetReal("hbReqMax", 2);
    value->activateRequest = block.GetReal("hbReqActivate", 1);
    value->debug = block.GetBool("debug", 0);
    ResetAIHandbrakeSamples(value);
    if (value->debug) {
        for (auto& word : value->debugValues) word = 0xffffffffu;
        auto& commands = GameAIPlayerServices::Required().commands;
        commands.Execute("ds cvok"); //009c56d0
        commands.Execute("ds wvok"); //009c56d8
        commands.Execute("ds curvok"); //009c56e0
    }
}
void LoadAIDriveBack(NativeAIDriveBack* value, NativeAIPlayer* owner, const foundation::DataBlock& block) { //0045097c
    value->owner = owner;
    value->reversing = 0;
    value->stoppedTime = value->reverseTime = 0;
    value->bumpedTimeout = block.GetReal("bumpedTimeout", 1.5f);
    value->driveBackTime = block.GetReal("driveBackTime", 1.5f);
    value->minimumSpeed = block.GetReal("minSpeed", 3);
}
void LoadAISelectBlocking(NativeAISelectBlocking* value, NativeAIPlayer* owner, const foundation::DataBlock& block) { //00450924
    value->owner = owner;
    value->elapsed = 0;
    value->reselectTime = block.GetReal("reselectTime", 1.5f);
    value->distance = block.GetReal("backDistance", 50);
    value->probability = block.GetReal("probability", 0.3f);
}
void LoadAISelectAttack(NativeAISelectAttack* value, NativeAIPlayer* owner, const foundation::DataBlock& block) { //004508cc
    value->owner = owner;
    value->elapsed = 0;
    value->reselectTime = block.GetReal("reselectTime", 1.5f);
    value->distance = block.GetReal("frontDistance", 20);
    value->probability = block.GetReal("probability", 0.3f);
}
void LoadAIWaitForHuman(NativeAIWaitForHuman* value, NativeAIPlayer* owner, const foundation::DataBlock& block) { //004505f8
    value->owner = owner;
    value->expired = value->waiting = 0;
    value->elapsed = value->speedLimit = 0;
    const auto& selected = skillBlock(block);
    value->maximumWaitTime = selected.GetReal("maxWaitTime", 30);
    value->enabled = selected.GetBool("enabled", 1);
    value->worldDistance = selected.GetReal("worldDist", 200);
    value->splineDistanceBegin = selected.GetReal("splineDistBegin", 300);
    value->splineDistanceEnd = selected.GetReal("splineDistEnd", 250);
    value->splineDistanceMinimumSpeed = selected.GetReal("splineDistMinSpeed", 450);
    value->waitSpeedHigh = divideVelocity(selected.GetReal("waitSpeedHigh", 150));
    value->waitSpeedLow = divideVelocity(selected.GetReal("waitSpeedLow", 60));
    value->drainAdrenalineDistance = selected.GetReal("drainAdrenalinDist", 10000);
    value->drainAdrenalineSpeed = selected.GetReal("drainAdrenalinSpeed", 0);
}
void LoadAIAdjustToHuman(NativeAIAdjustToHuman* value, NativeAIPlayer* owner,
    const foundation::DataBlock& block, std::int32_t mode) { //00450380
    value->owner = owner;
    value->mode = mode;
    const auto& selected = skillBlock(block);
    value->enabled = selected.GetBool("enabled", 1);
    value->adrenalineGrowth = selected.GetReal("adrGrowRate", 1);
    value->adrenalineGainDistance = selected.GetReal("adrGainDistance", 300);
    value->maximumTricksLastPlace = selected.GetInt("maxTricksLastPlace", 0);
    value->deathMatchLastPlace = selected.GetInt("deathMatchLastPlace", 0);
    value->torqueDistance = selected.GetReal("torqueDist", 1000);
    value->torqueAddition = selected.GetReal("torqueAdd", 20);
    value->boostActive = 0;
    value->savedDrag = 0;
}

void __fastcall ResetAIPathTracking(NativeAIPathTracking* track, void*) { // 0044f104
    track->resetValue = 0;
    track->resetRate = 1;
    track->flag08 = track->flag09 = track->flag10 = 0;
    track->mode2c = 0;
    const auto* car = track->owner ? track->owner->base.vehicle : nullptr;
    if (!car) return;
    // These two vectors belong to the cached pose at +60. A path reset
    // targets the point ten units ahead without requesting a physics update.
    struct { NativeScoreVector forward, position; } pose;
    std::memcpy(&pose, reinterpret_cast<const std::uint8_t*>(car) + 0x78, sizeof pose);
    const auto& p = pose.position;
    const auto& f = pose.forward;
    track->target = {p.x + 10 * f.x, p.y + 10 * f.y, p.z + 10 * f.z};
    track->targetMode = 0;
}

void __fastcall ConstructAIPathTracking(NativeAIPathTracking* track, void*, NativeAIPlayer* owner) {
    track->owner = owner;
    ResetAIPathTracking(track, nullptr);
}

namespace {
float addSample(float* samples, int capacity, int& index, float& sum, float value) {
    sum = static_cast<float>(static_cast<double>(sum) - samples[index] + value);
    samples[index] = value;
    if (++index == capacity) index = 0;
    return sum / capacity;
}

struct HorizontalDirection {
    double x, z;
    HorizontalDirection(double x, double z) : x(x), z(z) {
        const auto length = std::sqrt(x*x + z*z);
        if (length > 0) {
            this->x /= length;
            this->z /= length;
        }
    }
};

float curveAt(const NativeScoreSpline& spline, float distance) {
    if (spline.closed && spline.length > 0) {
        if (distance > spline.length || distance < 0) distance = std::fmod(distance, spline.length);
        if (distance < 0) distance += spline.length;
    } else if (distance > spline.length) distance = spline.length - 0.0001f;
    else if (distance < 0) distance = 0;
    const auto point = LocateRoadSplinePoint(spline, distance);
    return point.segment ? point.horizontalCurvature() : 0;
}

struct Bend { float angle = 0, curvature = 0; };
Bend upcomingBend(NativeAIHandbrakeTurn& state, const NativeScoreVehicle& car, float speed) {
    auto& player = state.owner->base;
    auto* controller = reinterpret_cast<NativeScoreModifierOwner*>(&player);
    auto* roads = aiRoadRegistry();
    const auto roadId = player.methods->roadId(controller);
    const auto* spline = roads->findSpline(roadId);
    const float parameter = player.methods->roadParameter(controller);
    float start = parameter + (state.lookupStartFixed + speed * state.lookupStartVelocity);
    float end = parameter + (state.lookupEndFixed + speed * state.lookupEndVelocity);
    NativeScoreVector tangent{};
    if (player.path) {
        WriteGameCarPathTangent(player.path, nullptr, &tangent, player.roadSegment, player.pathParameter);
    } else {
        if (!spline) return {};
        start = (std::min)(start, spline->length);
        end = (std::min)(end, spline->length);
        roads->WriteTangent(&tangent, parameter, roadId);
    }
    const HorizontalDirection forward(tangent.x, tangent.z);
    const float step = (std::max)(0.5f, (end - start) * 0.1f);
    float smallestDot = 2;
    Bend bend;
    // Sample at most eleven positions. Rounding may otherwise leave a very
    // large floating-point parameter unchanged after adding a short step.
    for (int n = 0; n < 11 && start < end; ++n, start += step) {
        NativeScoreVector position{}, direction{};
        float curvature;
        if (player.path) {
            curvature = player.path->curvature(player.roadSegment, player.pathParameter);
            WriteGameCarPathPosition(player.path, nullptr, &position, player.roadSegment, start);
        } else {
            curvature = curveAt(*spline, start);
            WriteGameRoadFrame(roads, nullptr, start, &position, &direction, roadId);
        }
        const HorizontalDirection delta(position.x - car.position.x, position.z - car.position.z);
        const double dot = delta.x * forward.x + delta.z * forward.z;
        if (!(dot < smallestDot)) continue;
        smallestDot = static_cast<float>(dot);
        bend.angle = static_cast<float>(std::atan2(delta.x * forward.z - delta.z * forward.x, dot));
        bend.curvature = bend.angle < 0 ? -curvature : curvature;
    }
    return bend;
}
}

void __fastcall AdvanceAIHandbrakeTurn(NativeAIHandbrakeTurn* state, void*, float dt) { // 0044f238
    auto* car = state->owner->base.vehicle;
    if (!car) return;
    car->methods->command(car, 0x10000001u);
    state->turnCurvature = 0;
    const auto& v = car->velocity;
    const float speed = std::sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
    if (speed < state->minimumOnCurvature || speed < state->minimumOffCurvature ||
        !state->curvatureSamples || !state->yawSamples) {
        state->active = 0;
        return;
    }
    const auto bend = upcomingBend(*state, *car, speed);
    const auto curvature = addSample(state->curvatureSamples, state->curvatureCapacity,
        state->curvatureIndex, state->curvatureSum, bend.curvature);
    float yaw;
    std::memcpy(&yaw, reinterpret_cast<const std::uint8_t*>(car) + 0x178, sizeof yaw);
    const auto averageYaw = addSample(state->yawSamples, state->yawCapacity,
        state->yawIndex, state->yawSum, yaw);

    const bool active = state->active != 0;
    const auto requiredYaw = speed * curvature;
    const bool yawOk = std::abs(requiredYaw) >= 0.001f && averageYaw / requiredYaw <
        (active ? state->wheelVelocityRatioOff : state->wheelVelocityRatioOn);
    const bool speedOk = speed > (active ? state->releaseVelocity : state->useVelocity);
    const bool curveOk = curvature > (active ? state->minimumOffCurvature : state->minimumOnCurvature);
    const bool timeOk = state->elapsed < state->timeout;
    const bool engage = yawOk && speedOk && curveOk && timeOk;
    if (state->debug && engage != active) {
        const auto show = [](const char* text) { aiAddDebugText(text, nullptr, nullptr, 0xffff0000u); };
        if (engage) show("HANDBRAKE");
        else if (!yawOk || !timeOk) {
            if (!yawOk) show("wvel hb off");
            if (!timeOk) show("time hb off");
        } else {
            if (!speedOk) show("cvel hbr off");
            if (!curveOk) show("curv hbr off");
        }
    }
    state->active = engage ? 1.0f : 0.0f;
    state->elapsed = engage ? state->elapsed + dt : 0;
    state->turnCurvature = engage ? curvature : 0;
    if (engage) state->turnAngle = bend.angle;
}

void __fastcall AdvanceAIDriveBack(NativeAIDriveBack* state, void*, float dt) { // 0044fc48
    auto* car = state->owner->specialVehicle;
    if (!car) return;
    const bool reverseGear = (PhysicalVehicleDirectionNegative(car, nullptr) & 0xffu) != 0;
    if (state->reversing) {
        if (!reverseGear) return;
        state->reverseTime += dt;
        if (state->reverseTime > state->driveBackTime) {
            state->reversing = 0;
            state->reverseTime = 0;
        }
        return;
    }
    if (reverseGear) return;
    NativeScoreVector velocity;
    car->methods->writeVelocity(car, &velocity);
    const double x = velocity.x, y = velocity.y, z = velocity.z;
    if (std::sqrt(x*x + y*y + z*z) >= state->minimumSpeed) {
        state->stoppedTime = 0;
        return;
    }
    state->stoppedTime += dt;
    if (state->stoppedTime > state->bumpedTimeout) {
        state->reversing = 1;
        state->stoppedTime = state->reverseTime = 0;
    }
}

namespace {
// Both decisions consume exactly one random value per selection interval.
// Keep the old target until the interval expires, even on a skipped frame.
template<class Selector>
bool shouldReselect(Selector& state, float dt, NativeScorePlayer*& target) {
    state.elapsed -= dt;
    if (state.elapsed > 0) return false;
    state.elapsed = state.reselectTime;
    target = nullptr;
    auto& random = GamePlayerActorServices::Required().animationRandom;
    random = random * 0x41c64e6du + 0x3039u;
    const auto draw = static_cast<float>((random >> 16) & 0x7fffu) / 32768.0f;
    return draw < state.probability;
}
}

void __fastcall AdvanceAISelectBlocking(NativeAISelectBlocking* state, void*, float dt) { // 0044fd20
    auto& owner = *state->owner;
    if (!shouldReselect(*state, dt, owner.targets.blocking)) return;
    float nearest = -state->distance - 20;
    for (int i = 0; i < aiActivePlayerCount(); ++i) {
        auto* player = aiActivePlayer(i);
        if (!player || !player->liveCar) continue;
        auto* other = GameCarPlayerStorage(player->liveCar);
        if (other == &owner.base) continue;
        float behind, lateral;
        if (!(CompareAIPlayerRoadPositions(&owner.base, nullptr, other, &behind, &lateral) & 0xffu))
            continue;
        if (behind < -1 && behind > -state->distance && behind > nearest) {
            nearest = behind;
            owner.targets.blocking = player;
        }
    }
}

void __fastcall AdvanceAISelectAttack(NativeAISelectAttack* state, void*, float dt) { // 0044fe38
    auto& owner = *state->owner;
    if (!shouldReselect(*state, dt, owner.targets.attack)) return;
    float nearest = state->distance + 20;
    for (int i = 0; i < aiActivePlayerCount(); ++i) {
        auto* player = aiActivePlayer(i);
        if (!player || !player->liveCar) continue;
        auto* other = GameCarPlayerStorage(player->liveCar);
        if (other == &owner.base) continue;
        float ahead;
        if (!(AIPlayerFollowingDistance(&owner.base, nullptr, other, 100, &ahead) & 0xffu)) continue;
        if (ahead > 2 && ahead < state->distance && ahead < nearest) {
            nearest = ahead;
            owner.targets.attack = player;
        }
    }
}

void __fastcall AdvanceAIWaitForHuman(NativeAIWaitForHuman* state, void*, float dt) { // 0044ff40
    if (!state->enabled) return;
    auto& owner = *state->owner;
    const auto trace = [&](const char* message, std::uint32_t color = 0xff00c800u) {
        if (owner.debug) aiAddDebugText(message, nullptr, nullptr, color);
    };
    if (!state->expired && state->waiting) {
        state->elapsed += dt;
        if (state->elapsed > state->maximumWaitTime) {
            state->expired = 1;
            state->waiting = 0;
            trace("WAIT EXPIRED!", 0xffff0000u);
            return;
        }
    }
    auto* human = aiLocalPlayer();
    if (!human || !human->liveCar || !owner.base.player || !owner.specialVehicle) return;
    const float gap = owner.base.progressc4 - human->liveCar->progressc4;
    const float margin = 20.0f * (aiActivePlayerCount() - owner.base.player->rankingField - 1);
    const float limit = state->waiting ? state->splineDistanceEnd : state->splineDistanceBegin;
    bool wait = false;
    if (gap > limit + margin) {
        auto* target = PhysicalPlayerVehicle(human);
        if (!target) return;
        const auto& a = owner.specialVehicle->position;
        const auto& b = target->position;
        const double x = a.x - b.x, y = a.y - b.y, z = a.z - b.z;
        wait = x*x + y*y + z*z > double(state->worldDistance) * state->worldDistance;
    }
    if (state->expired) {
        if (!wait) {
            state->expired = state->waiting = 0;
            trace("AI Wait: Human successfully came close");
        }
        return;
    }
    if (wait != (state->waiting != 0)) {
        state->elapsed = 0;
        state->waiting = wait;
        trace(wait ? "Wait started" : "Wait ended");
    }
    if (wait) {
        const float span = state->splineDistanceMinimumSpeed - state->splineDistanceEnd;
        const auto weight = span > 0 ? (std::min)(gap / span, 1.0f) : 1.0f;
        state->speedLimit = state->waitSpeedHigh - (state->waitSpeedHigh - state->waitSpeedLow) * weight;
    }
    if (gap > state->drainAdrenalineDistance) {
        auto& energy = owner.specialVehicle->energy;
        energy = (std::max)(0.0f, energy - dt * state->drainAdrenalineSpeed);
    }
}

void __fastcall AdvanceAIAdjustToHuman(NativeAIAdjustToHuman* state, void*, float) { // 004501b4
    if (!state->enabled) return;
    auto* human = aiLocalPlayer();
    auto& owner = *state->owner;
    if (!human || !human->liveCar || !owner.base.player || !owner.specialVehicle) return;
    const auto& leader = *GameCarPlayerStorage(human->liveCar);
    const bool boost = state->mode == 7
        ? static_cast<std::int64_t>(leader.rankingCounter) - owner.base.rankingCounter > 2
        : leader.progress94 - owner.base.progress94 > state->torqueDistance;
    if (boost == (state->boostActive != 0)) return;

    auto& car = *reinterpret_cast<NativePhysicalVehicleStorage*>(owner.specialVehicle);
    static_assert(offsetof(NativePhysicalObjectStorage, aeroCX0) == 0x278);
    car.engineTorqueAdjustment = boost ? state->torqueAddition : 0;
    aiTorqueCoefficients(owner.specialVehicle, nullptr);
    if (boost) {
        state->savedDrag = car.base.aeroCX0;
        car.base.aeroCX0 = 0;
    } else {
        car.base.aeroCX0 = state->savedDrag;
    }
    state->boostActive = boost;
}

void __fastcall AdvanceAIBehaviorTimers(NativeAIPlayer* bot, void*, float dt) { // 004525f0
    if (bot->driveBack) AdvanceAIDriveBack(bot->driveBack, nullptr, dt);
    if (bot->selectBlocking) AdvanceAISelectBlocking(bot->selectBlocking, nullptr, dt);
    if (bot->selectAttack) AdvanceAISelectAttack(bot->selectAttack, nullptr, dt);
    if (bot->waitForHuman) AdvanceAIWaitForHuman(bot->waitForHuman, nullptr, dt);
    if (bot->adjustToHuman) AdvanceAIAdjustToHuman(bot->adjustToHuman, nullptr, dt);
}
}
