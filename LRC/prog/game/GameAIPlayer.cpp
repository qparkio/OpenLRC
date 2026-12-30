#include "GameAIPlayer.h"
#include "GameRoadSpline.h"
#include "GamePhysicalVector.h"
#include "GameVehicleCarStorage.h"
#include "GameParticleMath.h"
#include <limits>
#include "integration/GameCameraSelection.h"
#include "GameAIBehavior.h"
#include "GameAIPathPlanner.h"
#include "GameAIStrategy.h"
#include "GameAIDebug.h"
#include "GameAISourceBindings.h"
#include "GamePlayerInput.h"
#include "GameVehicleFactoryParameters.h"
#include "GameCarPlayerPaths.h"
#include "GameVehiclePhysicsControls.h"
#include "GamePlayerActors.h"
#include "GamePlayer.h"
#include "PlayerTab.h"
#include "ScoreReplayServices.h"
#include "ScoreGameplayContext.h"
#include "integration/GameActorEngine.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include "integration/GameLuaStrings.h"
#include "core/CommandDispatcher.h"
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <stdexcept>

namespace lrc::game {
void __fastcall LoadAIPlayerParameters(NativeAIPlayer*, void*, const foundation::IniReader*); //004515ac
namespace {
GameAIPlayerServices* activeAI = nullptr;
template<class T> T* allocate(NativeScoreAllocator* allocator, std::uint32_t bytes = sizeof(T)) {
    return static_cast<T*>(allocator->methods->allocate(allocator, bytes));
}
template<class T, class F> T slot(F function) { return reinterpret_cast<T>(function); }
void __fastcall aiDestroy(NativeScoreModifierOwner* value, void*, std::uint32_t flags) {
    DestroyAIPlayer(reinterpret_cast<NativeAIPlayer*>(value), flags);
}
void __fastcall aiRelease(NativeScoreModifierOwner* value, void*) { //004b3f04,virtual deleting call
    CarPlayerMethods(value).destroy(value, 1);
}
void __fastcall aiAdvance(NativeScoreModifierOwner* value, void*, float delta) {
    AdvanceAIPlayer(reinterpret_cast<NativeAIPlayer*>(value), nullptr, delta);
}
std::uint32_t __fastcall aiQuery(NativeScoreModifierOwner* value, void*, std::uint32_t id) { //00450e08
    return id == 0x24f815d4u || (BaseCarPlayerMethods().query(value, id) & 0xffu);
}
std::uint32_t __fastcall aiInitialize(NativeScoreModifierOwner* value, void*) {
    return InitializeAIPlayer(reinterpret_cast<NativeAIPlayer*>(value));
}
void __fastcall aiRecordEvent(NativeScoreModifierOwner* value, void*, std::uint32_t first, std::uint32_t second) { //00452650
    BaseCarPlayerMethods().recordEvent(value, first, second);
    auto& obstacles = reinterpret_cast<NativeAIPlayer*>(value)->obstacles;
    if (obstacles.entries) obstacles.allocator->methods->release(obstacles.allocator, obstacles.entries);
    obstacles.entries = nullptr;
    obstacles.count = obstacles.capacity = 0;
}
void __fastcall aiFinish(NativeScoreModifierOwner* value, void*) { //00452a68
    FinishGameCarPlayer(GameCarPlayerStorage(value));
    if (value->player) value->player->finished = 1;
    if (value->vehicle) {
        SetPhysicalVehicleResetValue(value->vehicle, nullptr, 0);
        SetPhysicalVehicleResetRates(value->vehicle, nullptr, 1);
        QueuePhysicalVehicleUpdate(value->vehicle);
    }
}
NativeGameCarPlayerMethods makeAIPlayerMethods() {
    auto methods = BaseCarPlayerMethods(); //both source tables have15 slots
    methods.destroy = slot<decltype(methods.destroy)>(&aiDestroy);
    methods.release = slot<decltype(methods.release)>(&aiRelease);
    methods.advance = slot<decltype(methods.advance)>(&aiAdvance);
    methods.query = slot<decltype(methods.query)>(&aiQuery);
    methods.initialize = slot<decltype(methods.initialize)>(&aiInitialize);
    methods.recordEvent = slot<decltype(methods.recordEvent)>(&aiRecordEvent);
    methods.finish = slot<decltype(methods.finish)>(&aiFinish);
    return methods;
}
const NativeGameCarPlayerMethods aiMethods = makeAIPlayerMethods(); //009c5b00
std::int32_t truncate(float input) {
    return input >= -2147483648.f && input < 2147483648.f
        ? int(input) : (std::numeric_limits<int>::min)();
}
double __fastcall aiIniReal(const foundation::IniReader* value, void*, const char* name, float fallback) {
    return ScoreIniReal(*value, name, fallback); //007994e0,double parser before the native FSTP
}
void LoadAIPlayerRules(NativeAIPlayer* value) { //00453020
    foundation::DataBlock block;
    LoadActorDataBlock(block, "resources/game/ai.blk");
    value->maximumOvertakeRadius = block.GetReal("maxRadiusOvertake", 0);
    value->minimumOvertakeRadius = block.GetReal("minRadiusOvertake", 0);
    value->maximumOvertakeTime = block.GetReal("maxTimeOvertake", 0);
    value->actionRate = AIBehaviorChild(block, "general").GetReal("actRate", 0.05f);
}
void initializeActionTimer(NativeAIPlayer* value) {
    const auto count = lrc_score_players::getActivePlayerCount(); //captured exactly once
    std::int32_t selected = -1;
    for (std::int32_t i = 0; i < count; ++i) {
        const auto* player = lrc_score_players::getActivePlayer(i);
        if (player && player->liveCar == ScoreCarOwner(&value->base)) selected = i;
    }
    if (selected >= 0) value->actionTimer = float(double(selected) * value->actionRate / count);
    else {
        auto& random = GamePlayerActorServices::Required().animationRandom;
        value->actionTimer = float(ParticleRandom(random) * value->actionRate);
    }
}
void releaseObstaclesAndBase(NativeAIPlayer* value) {
    if (value->obstacles.entries)
        value->obstacles.allocator->methods->release(value->obstacles.allocator, value->obstacles.entries);
    DestroyGameCarPlayer(&value->base, 0);
}
}

GameAIPlayerServices::GameAIPlayerServices(NativeGameAIPlayerState state,
    console::CommandDispatcher& commands, AIPlayerTrafficBoundary& traffic) noexcept
    : state(state), commands(commands), traffic(traffic) {}
GameAIPlayerServices::~GameAIPlayerServices() { Deactivate(); }
void GameAIPlayerServices::Activate() {
    if (activeAI && activeAI != this) throw std::logic_error("AI player owner already active");
    activeAI = this;
}
void GameAIPlayerServices::Deactivate() noexcept {
    if (activeAI == this) activeAI = nullptr;
}
GameAIPlayerServices& GameAIPlayerServices::Required() {
    if (!activeAI) throw std::logic_error("AI player owner is not active");
    return *activeAI;
}
NativeReplaySceneStage* GameAIPlayerServices::CurrentSceneStage() { //006e0bc4/006e0264
    return CurrentGameCameraStage(&state.sceneGate); //one canonical source body and owner
}
NativeAISharedState* AcquireAISharedState() { //00453904
    auto& state = GameAIPlayerServices::Required().state;
    if (state.sharedReferences == 0) {
        auto* value = allocate<NativeAISharedState>(lrc_score_host::temporaryAllocator, 0x0d);
        if (value) { //00453944,three words and one byte only
            value->words[0] = value->words[1] = value->words[2] = 0;
            value->flag = 0;
        }
        state.sharedState = value;
    }
    ++state.sharedReferences;
    return state.sharedState;
}
void ReleaseAISharedState() { //00453954,preserves underflow
    auto& state = GameAIPlayerServices::Required().state;
    if (--state.sharedReferences == 0 && state.sharedState) {
        lrc_score_host::releaseAnyMemory(state.sharedState);
        state.sharedState = nullptr;
    }
}
const NativeGameCarPlayerMethods& AIPlayerMethods() { return aiMethods; }

NativeAIPlayer* ConstructAIPlayer(NativeAIPlayer* value, NativeScoreVehicle* vehicle,
    NativeScorePlayer* player, const char* configuration) { //00451314
    ConstructGameCarPlayer(&value->base, vehicle, player, 1);
    value->base.methods = &aiMethods;
    value->planner = nullptr;
    value->stateStack = nullptr;
    value->obstacles.initialize(lrc_score_host::scoreAllocator);
    try {
        value->pathTracking = nullptr;
        value->handbrakeTurn = nullptr;
        value->driveBack = nullptr;
        value->selectBlocking = nullptr;
        value->selectAttack = nullptr;
        value->waitForHuman = nullptr;
        value->adjustToHuman = nullptr;
        value->initialized = 0;
        std::memset(&value->minimumOvertakeRadius, 0, 0x10);
        std::memset(&value->wordf8, 0, 0x0c);
        auto* callback = allocate<NativeAIPathCallback>(lrc_score_host::scoreAllocator, 8);
        if (callback) callback->methods = &AIPathCallbackMethods();
        auto* planner = allocate<NativeAIPathPlanner>(lrc_score_host::scoreAllocator, 0xfd4);
        value->planner = planner ? ConstructAIPathPlanner(planner, callback, 1) : nullptr;
        value->raceMode = 0;
        if (auto* race = ScoreGameplayContext::Required().races.getCurrentRace())
            if (race->mode != -1) value->raceMode = race->mode;
        const auto pilot = player->characterIndex;
        for (int channel = 0; channel < 3; ++channel)
            value->stylePreference[channel] = pilotDefinitions.entries[pilot].stylePreference[channel];
        value->specialVehicle = (vehicle->methods->command(vehicle, 0x10000001u) & 0xffu) ? vehicle : nullptr;
        foundation::IniReader reader;
        GameIniFiles files(GameFoundationBridge::Required().Files());
        reader.LoadFileAndSelect(configuration, "ai", files);
        LoadAIPlayerParameters(value, nullptr, &reader);
        LoadAIPlayerRules(value);
        value->planner->positiveLimit = truncate(value->maximumObstacleDistance);
        reader.SelectSection("debug");
        value->debug = reader.GetBool("debug", false);
        value->sharedState = nullptr;
        return value;
    } catch (...) {
        releaseObstaclesAndBase(value); //native construction unwind states1/0
        throw;
    }
}
NativeAIPlayer* CreateAIPlayer(NativeScoreVehicle* vehicle, NativeScorePlayer* player,
    const char* configuration) {
    auto* allocator = lrc_score_host::scoreAllocator; //00516b18 allocation
    auto* value = allocate<NativeAIPlayer>(allocator, 0x18c);
    if (!value) return nullptr;
    try { return ConstructAIPlayer(value, vehicle, player, configuration); }
    catch (...) { allocator->methods->release(allocator, value); throw; }
}
void DestroyAIPlayer(NativeAIPlayer* value, std::uint32_t flags) { //00450c1c/00450bfc
    value->base.methods = &aiMethods;
    struct BaseLifetime { NativeAIPlayer* value; ~BaseLifetime() { releaseObstaclesAndBase(value); } };
    {
        BaseLifetime lifetime{value}; //native two unwind owners
        if (value->planner) { DestroyAIPathPlanner(value->planner, 1); value->planner = nullptr; }
        if (value->handbrakeTurn) { DestroyAIHandbrakeTurn(value->handbrakeTurn, 1); value->handbrakeTurn = nullptr; }
        if (value->pathTracking) { lrc_score_host::releaseAnyMemory(value->pathTracking); value->pathTracking = nullptr; }
        if (value->driveBack) { lrc_score_host::releaseAnyMemory(value->driveBack); value->driveBack = nullptr; }
        if (value->selectBlocking) { lrc_score_host::releaseAnyMemory(value->selectBlocking); value->selectBlocking = nullptr; }
        if (value->selectAttack) { lrc_score_host::releaseAnyMemory(value->selectAttack); value->selectAttack = nullptr; }
        if (value->waitForHuman) { lrc_score_host::releaseAnyMemory(value->waitForHuman); value->waitForHuman = nullptr; }
        //00450c1c never destroys adjustToHuman+150 or stateStack+104.
        if (value->sharedState) { ReleaseAISharedState(); value->sharedState = nullptr; }
    }
    if (flags & 1u) lrc_score_host::releaseAnyMemory(value);
}
std::uint32_t InitializeAIPlayer(NativeAIPlayer* value) { //00453160
    InitializeGameCarPlayer(&value->base);
    initializeActionTimer(value);
    std::memcpy(&value->overtakeTimeLeft, &value->maximumOvertakeTime, 4);
    *reinterpret_cast<std::uint8_t*>(&value->word100) = 0;
    auto& obstacles = value->obstacles;
    if (obstacles.entries) obstacles.allocator->methods->release(obstacles.allocator, obstacles.entries);
    obstacles.entries = nullptr;
    obstacles.count = obstacles.capacity = 0;
    const auto roadCount = ScoreGameplayContext::Required().roads.Registry().roads.count;
    if (roadCount > 1 && obstacles.capacity < obstacles.count + roadCount - 1) {
        auto* allocator = obstacles.allocator;
        const auto bytes = static_cast<std::uint32_t>(obstacles.count + roadCount - 1) * 4;
        auto* allocation = static_cast<std::int32_t*>(allocator->methods->reallocate(allocator, obstacles.entries, bytes));
        const auto actual = allocator->methods->blockSize(allocator, allocation); //called even if allocation fails
        if (allocation) { obstacles.capacity = actual >> 2; obstacles.entries = allocation; }
    }
    if (value->debug) {
        auto& context = ScoreGameplayContext::Required();
        context.AddDebugText("", &AIBehaviorDebug, value, 0xffffffffu);
        context.AddDebugText("", &AIControlDebug, value, 0xffffffffu);
    }
    foundation::DataBlock block;
    LoadActorDataBlock(block, "resources/game/ai.blk");
    auto* allocator = lrc_score_host::temporaryAllocator;
    value->pathTracking = allocate<NativeAIPathTracking>(allocator, 0x34);
    ConstructAIPathTracking(value->pathTracking, nullptr, value); //native calls even if allocation is NULL
    auto* handbrake = allocate<NativeAIHandbrakeTurn>(allocator, 0x9c);
    if (handbrake) ConstructAIHandbrakeTurn(handbrake);
    value->handbrakeTurn = handbrake;
    LoadAIHandbrakeTurn(handbrake, value, AIBehaviorChild(block, "handbrakeTurn"));
    value->driveBack = allocate<NativeAIDriveBack>(allocator, 0x1c);
    LoadAIDriveBack(value->driveBack, value, AIBehaviorChild(block, "driveBack"));
    if (value->raceMode == 0 || value->raceMode == 5) {
        value->selectBlocking = allocate<NativeAISelectBlocking>(allocator, 0x14);
        LoadAISelectBlocking(value->selectBlocking, value, AIBehaviorChild(block, "selectBlocking"));
        value->selectAttack = allocate<NativeAISelectAttack>(allocator, 0x14);
        LoadAISelectAttack(value->selectAttack, value, AIBehaviorChild(block, "selectAttack"));
        if (value->raceMode == 0) {
            value->waitForHuman = allocate<NativeAIWaitForHuman>(allocator, 0x38);
            LoadAIWaitForHuman(value->waitForHuman, value, AIBehaviorChild(block, "waitForHuman"));
        }
    }
    value->adjustToHuman = allocate<NativeAIAdjustToHuman>(allocator, 0x2c);
    LoadAIAdjustToHuman(value->adjustToHuman, value, AIBehaviorChild(block, "adjustToHuman"), value->raceMode);
    BuildAIPlayerStateStack(value);
    value->sharedState = AcquireAISharedState();
    value->initialized = 1;
    return 1;
}

void SelectAIPlayerOptionalRoad(NativeAIPlayer* value) { //004521ac,plainRET
    if (value->base.roadIndex != 0) return;
    auto& roads = ScoreGameplayContext::Required().roads.Registry();
    const auto candidate = aiFindOptionalRoad(&roads, nullptr, value->base.mainRoadPosition);
    if (candidate <= 0) return;
    auto* target = value->targets.attack ? value->targets.attack : value->targets.fallback;
    bool selected = false;
    if (target && target->liveCar) {
        if (value->base.path) {
            auto& diagnostics = GameFoundationBridge::Required().Diagnostics();
            diagnostics.SetContext("../..\\LRC/prog/ai\\AICarPlayer.cpp", 0x29d); //009c5d64
            diagnostics.FatalWithShutdown("TODO"); //native continues if fatal callback returns
        }
        auto* targetRange = GameCarPlayerStorage(target->liveCar)->roadRange;
        auto* ownRange = value->base.roadRange;
        if (targetRange && ownRange) {
            for (std::int32_t index = 0; index < 2; ++index) {
                if (targetRange == ownRange->previous[index] || targetRange == ownRange->next[index]) {
                    value->base.roadIndex = targetRange->roadIndex;
                    if (value->debug) {
                        GameLuaString text("");
                        const auto road = value->base.roadIndex;
                        if (text.value.characters) lrc_score_host::formatString(&text.value, 0x20, "Selected %d road", &road);
                        ScoreGameplayContext::Required().AddDebugText(text.CStr(), nullptr, nullptr, 0xffffffffu);
                    }
                    selected = true;
                    break;
                }
            }
        }
    }
    if (selected) return;
    auto& random = GamePlayerActorServices::Required().animationRandom;
    const auto sample = NextGameRandom(random) % 100 + 1;
    if (sample >= value->optionalSelectCoefficient) {
        std::int32_t at = 0;
        for (; at < value->obstacles.count; ++at) if (value->obstacles.entries[at] == candidate) break;
        if (at == value->obstacles.count) value->base.roadIndex = candidate;
    }
    if (value->raceMode != 1 && value->raceMode != 6) value->obstacles.append(candidate);
}

NativeScoreRoadRegistry* aiRoadRegistry() { return &ScoreGameplayContext::Required().roads.Registry(); }
std::int32_t __fastcall aiRoadCount(NativeScoreRoadRegistry* value, void*) { return value->roads.count; }
NativeScoreSpline* __fastcall aiFindSpline(NativeScoreRoadRegistry* value, void*, std::int32_t id) { return value->findSpline(id); }
float __fastcall aiTrackLength(NativeScoreRoadRegistry* value, void*, std::int32_t id) { return value->TrackLength(id); }
float __fastcall aiRoadParameter(NativeScoreRoadRegistry* value, void*, const NativeScoreVector* point, std::int32_t id) {
    return value->PositionParameter(*point, id);
}
void __fastcall aiRoadTangent(NativeScoreRoadRegistry* value, void*, NativeScoreVector* out, float parameter, std::int32_t id) {
    value->WriteTangent(out, parameter, id);
}
NativeScorePlayer* __fastcall aiActivePlayer(std::int32_t index) { return lrc_score_players::getActivePlayer(index); }
std::int32_t aiActivePlayerCount() { return lrc_score_players::getActivePlayerCount(); }
NativeScorePlayer* aiLocalPlayer() { return lrc_score_players::getLocalPlayer(); }
NativeScoreVehicle* __fastcall aiPlayerVehicle(NativeScorePlayer* value, void*) { return PhysicalPlayerVehicle(value); }
NativeScoreVector* __fastcall aiVehiclePosition(NativeScoreVehicle* value, void*, NativeScoreVector* out) { return ModifierVehiclePosition(value, out); }
void __fastcall aiTorqueCoefficients(NativeScoreVehicle* value, void*) { CalculatePhysicalTorqueCoefficients(value); }
void __fastcall aiBaseAdvance(NativeGameCarPlayer* value, void*, float delta) { AdvanceGameCarPlayer(value, delta); }
NativeScoreRaceRegistry* aiRaceRegistry() { return &ScoreGameplayContext::Required().races; }
void __fastcall aiSelectOptionalRoad(NativeAIPlayer* value, void*) { SelectAIPlayerOptionalRoad(value); }
void __fastcall aiAddDebugText(const char* text, ScoreDebugCallback callback, void* context, std::uint32_t color) {
    ScoreGameplayContext::Required().AddDebugText(text, callback, context, color);
}
void __cdecl aiChoiceExit() {} //00453994 is literally RET
std::int32_t __cdecl aiRegisterExit(void (__cdecl* function)()) { return std::atexit(function); }

void ReadAIPlayerParameters(NativeAIPlayer* player, const foundation::IniReader* file, std::uint32_t& random) {
    player->fixedTargetDistance = float(aiIniReal(file, nullptr, "fixed_targ_dist", 6));
    player->velocityTargetDistance = float(aiIniReal(file, nullptr, "vel_targ_dist", 0.1f));
    player->maximumObstacleDistance = float(aiIniReal(file, nullptr, "obstacle_max_dist", 40));
    const auto variation = aiIniReal(file, nullptr, "random_targ_fp_change", 0);
    if (variation > 0) {
        const int offset = 2 * int(NextGameRandom(random)) - 32768;
        const auto distance = player->fixedTargetDistance + variation * (offset / 32768.0);
        player->fixedTargetDistance = distance < 1 ? 1.0f : float(distance);
    }
    player->optionalSelectCoefficient = float(aiIniReal(file, nullptr, "optional_select_coeff", 50));
}

void __fastcall LoadAIPlayerParameters(NativeAIPlayer* player, void*, const foundation::IniReader* file) {
    ReadAIPlayerParameters(player, file, GamePlayerActorServices::Required().animationRandom);
}

void AdvanceAIPlayerFrame(NativeAIPlayer* player, float dt, const std::uint8_t& enabled,
    BaseCarAdvance advanceBase, PlannerAdvance advancePlanner) {
    auto& car = player->base;
    if (!car.vehicle || !car.vehicle->activeInRace) return;
    if (!player->initialized)
        car.methods->initialize(reinterpret_cast<NativeScoreModifierOwner*>(&car));
    if (!car.resetRequested) {
        advanceBase(&car, dt);
        if (enabled) {
            if ((!aiRoadCount(aiRoadRegistry(), nullptr) && !car.path) || !car.vehicle) return;
            const auto time = double(player->actionTimer) + dt;
            const float period = player->actionRate;
            if (period > time) {
                player->actionTimer = float(time);
                return;
            }
            // One decision per frame. Keep the unconsumed time for the next update.
            player->actionTimer = float(time - period);
            const float step = period > dt ? period : dt;
            aiSelectOptionalRoad(player, nullptr);
            UpdateAIPlayerRoadParameter(player, nullptr, &car.vehicle->position);
            UpdateGameCarPlayerRoadRange(&car, nullptr);
            SetAIPathPlannerOwner(player->planner, nullptr, player);
            advancePlanner(player->planner);
            AdvanceAIBehaviorTimers(player, nullptr, step);
            if (auto* stack = player->stateStack) stack->methods->advance(stack, step);
            ApplyAIPlayerControls(player, nullptr, step);
            return;
        }
    }
    ResetAIPathTracking(player->pathTracking, nullptr);
    ApplyAIPlayerControls(player, nullptr, dt);
}

void __fastcall AdvanceAIPlayer(NativeAIPlayer* player, void*, float dt) {
    AdvanceAIPlayerFrame(player, dt, GameAIPlayerServices::Required().state.enabled,
        reinterpret_cast<BaseCarAdvance>(aiBaseAdvance), reinterpret_cast<PlannerAdvance>(AdvanceAIPathPlanner));
}

void __fastcall ApplyAIPlayerControls(NativeAIPlayer* player, void*, float dt) {
    auto* controls = player->specialVehicle;
    auto* vehicle = player->base.vehicle;
    auto& path = *player->pathTracking;
    SetPhysicalVehicleResetValue(controls, nullptr, path.resetValue);
    SetPhysicalVehicleResetRates(controls, nullptr, path.resetRate);
    SetPhysicalVehicleFlag300(controls, nullptr, dt, path.boost);
    auto& body = *reinterpret_cast<NativePhysicalVehicleStorage*>(vehicle);
    body.field4d8 = path.handbrake != 0;
    if (path.handbrake) {
        SetPhysicalVehicleTurn(vehicle, nullptr, path.turn);
        for (auto index : {body.field4cc, body.field4d0})
            SetPhysicalVehicleResetRate(vehicle, nullptr, index, 1);
    } else {
        const auto pose = vehicle->currentTransform;
        UpdateAIPlayerSteering(player, nullptr, &pose, dt);
    }
    controls->deviceRequested = path.device != 0;
    controls->requestedDevice = path.device;
    reinterpret_cast<NativePhysicalCarStorage*>(controls)->fielda1d = path.directionAssist;
}

void __fastcall UpdateAIPlayerSteering(NativeAIPlayer* player, void*, const NativeScoreTransform* pose, float) {
    auto& path = *player->pathTracking;
    auto target = path.target;
    if (path.targetMode) WriteAIPlayerTarget(player, nullptr, &target, path.lateral, path.reverse);
    const auto* axis = pose->columns + 6;
    double x = double(target.x) - axis[3], z = double(target.z) - axis[5];
    double fx = axis[0], fz = axis[2];
    const auto distance = std::sqrt(x*x + z*z);
    const auto length = std::sqrt(fx*fx + fz*fz);
    if (distance > 0) { x /= distance; z /= distance; }
    else x = z = 0;
    if (length > 0) { fx /= length; fz /= length; }
    else fx = fz = 0;
    float turn = float(std::atan2(x*fz - z*fx, x*fx + z*fz));
    if (PhysicalVehicleDirectionNegative(player->base.vehicle, nullptr)) turn = -turn;
    SetPhysicalVehicleTurn(player->base.vehicle, nullptr, turn);
}

namespace {
using vehicle_math::Vector;

Vector pathTarget(const NativeGameCarPlayer& car, float lateral, float lookAhead, bool reverse) {
    NativeScoreVector point, direction;
    const double distance = double(car.pathParameter) + lookAhead;
    WriteGameCarPathPosition(car.path, nullptr, &point, car.roadSegment, float(distance));
    WriteGameCarPathTangent(car.path, nullptr, &direction, car.roadSegment, car.pathParameter);
    const Vector tangent(direction);
    const auto side = tangent.cross({0, 1, 0}).unit();
    const auto target = Vector(point) + side*lateral;
    if (!reverse || distance >= 0) return target;

    // Beyond the first waypoint continue backwards along the current tangent.
    const double length = float(tangent.length());
    if (length == 0) return target;
    const Vector axis{tangent.x / length, tangent.y / length, float(tangent.z / length)};
    return target + axis*distance;
}

Vector roadTarget(const NativeGameCarPlayer& car, float lateral, float lookAhead, bool reverse) {
    const auto* spline = aiRoadRegistry()->findSpline(car.roadIndex);
    if (!spline || !spline->segments || spline->segmentCount < 1 || !(spline->length > 0))
        return car.vehicle->position;
    const auto sample = [&](double distance) {
        const double d = RoadSampleDistance(distance, spline->length, spline->closed != 0);
        auto point = LocateRoadSplinePoint(*spline, d);
        point.t = float(point.t);
        return point;
    };
    const double distance = double(car.roadPosition) + lookAhead;
    const auto point = sample(distance);
    const auto here = sample(car.roadPosition);
    // The cubic evaluation keeps X and the horizontal tangent in working
    // precision. Y and Z pass through the single-precision sample buffer.
    Vector target{point.coordinate(&NativeScoreVector::x), float(point.coordinate(&NativeScoreVector::y)),
                  float(point.coordinate(&NativeScoreVector::z))};
    const Vector tangent{here.derivative(&NativeScoreVector::x), here.derivative(&NativeScoreVector::y),
                         here.derivative(&NativeScoreVector::z)};
    const auto side = tangent.cross({0, 1, 0});
    const double span = float(side.length());
    if (span != 0) target = target + (side/span)*lateral;
    if (!reverse || distance >= 0) return target;

    const Vector slope(tangent.store());
    const double length = slope.length();
    if (length == 0) return target;
    target.z = float(target.z);
    const Vector axis{float(slope.x / length), slope.y / length, float(slope.z / length)};
    return target + axis*distance;
}
} // namespace

NativeScoreVector* __fastcall WriteAIPlayerTarget(NativeAIPlayer* player, void*, NativeScoreVector* output,
                                                 float lateral, std::uint8_t reverse) {
    auto& car = player->base;
    NativeScoreVector velocity;
    car.vehicle->methods->writeVelocity(car.vehicle, &velocity);
    const double speed = float(Vector(velocity).length());
    const float distance = float(speed * player->velocityTargetDistance + player->fixedTargetDistance);
    const float lookAhead = reverse ? -distance : distance;
    *output = (car.path ? pathTarget(car, lateral, lookAhead, reverse != 0)
                        : roadTarget(car, lateral, lookAhead, reverse != 0)).store();
    return output;
}

void __fastcall UpdateAIPlayerRoadParameter(NativeAIPlayer* player, void*, const NativeScoreVector* point) {
    auto& car = player->base;
    if (car.roadIndex) {
        car.roadPosition = aiRoadParameter(aiRoadRegistry(), nullptr, point, car.roadIndex);
        if (aiTrackLength(aiRoadRegistry(), nullptr, car.roadIndex) - 4.0 > car.roadPosition) return;
        car.roadIndex = 0;
    }
    car.roadPosition = car.mainRoadPosition;
}
static float roadParameterOf(NativeGameCarPlayer* car) {
    return car->methods->roadParameter(reinterpret_cast<NativeScoreModifierOwner*>(car));
}

static int roadIndexOf(NativeGameCarPlayer* car) {
    return car->methods->roadId(reinterpret_cast<NativeScoreModifierOwner*>(car));
}

void __fastcall UpdateGameCarPlayerRoadRange(NativeGameCarPlayer* car, void*) {
    auto contains = [car](const NativeScoreRoadConnection& range) {
        return range.roadIndex == car->roadIndex && range.mainStart <= car->mainRoadPosition &&
            car->mainRoadPosition <= range.mainEnd;
    };
    if (car->roadRange && contains(*car->roadRange)) return;
    auto& connections = aiRoadRegistry()->field24;
    for (int i = 0; i < connections.count; ++i) {
        if (contains(connections.entries[i])) {
            car->roadRange = &connections.entries[i];
            break;
        }
    }
    // Outside all ranges the previous connection stays selected.
}

std::uint32_t __fastcall AIPlayerFollowingDistance(NativeGameCarPlayer* car, void*,
    NativeGameCarPlayer* other, float radius, float* result) {
    if (!car || !car->vehicle || !other || !other->vehicle) return 0;
    NativeScoreVector a, b;
    aiVehiclePosition(car->vehicle, nullptr, &a);
    aiVehiclePosition(other->vehicle, nullptr, &b);
    const double x = double(a.x) - b.x, y = double(a.y) - b.y, z = double(a.z) - b.z;
    if (!(double(radius) * radius >= x*x + y*y + z*z)) return 0;
    auto* here = car->roadRange;
    auto* there = other->roadRange;
    if (!here || !there) return 0;
    if (here == there) {
        const float target = roadParameterOf(other);
        *result = target - roadParameterOf(car);
        return 1;
    }
    for (int i = 0; i < 2; ++i) {
        if (here->previous[i] == there) {
            const float distance = roadParameterOf(car) - here->localStart;
            *result = -float(double(there->localEnd) - roadParameterOf(other) + distance);
            return 1;
        }
        if (here->next[i] == there) {
            const float distance = here->localEnd - roadParameterOf(car);
            *result = float(double(roadParameterOf(other)) - there->localStart + distance);
            return 1;
        }
    }
    return 0;
}

std::uint32_t __fastcall CompareAIPlayerRoadPositions(NativeGameCarPlayer* car, void*,
    NativeGameCarPlayer* other, float* along, float* across) {
    if (!car || !other) return 0;
    const auto road = roadIndexOf(other);
    if (road != roadIndexOf(car)) return 0;
    const float target = roadParameterOf(other);
    *along = target - roadParameterOf(car);
    if (roadIndexOf(car) == 0 && *along > 0) {
        const int length = int(aiTrackLength(aiRoadRegistry(), nullptr, -1));
        const int half = length / 2;
        if (roadParameterOf(other) < half && roadParameterOf(car) > half)
            *along = float(double(*along) - length);
    }
    *across = other->lateralOffset - car->lateralOffset;
    return 1;
}

float __fastcall AIPlayerPathClearance(NativeAIPlayer* player, void*) {
    float lateral, distance;
    if (!(ChooseAIPathPlannerTarget(player->planner, nullptr, &lateral, &distance) & 0xff)) return 0;
    const auto& car = player->base;
    if (car.path) {
        NativeCarPathWidth bounds;
        WriteGameCarPathWidth(car.path, nullptr, &bounds, car.roadSegment, car.pathParameter);
        const float width = reinterpret_cast<NativePhysicalVehicleStorage*>(car.vehicle)->halfFrontWidth;
        if (lateral < bounds.first) lateral = float(double(bounds.first) + 0.2f + width);
        else if (lateral > bounds.second) lateral = float(double(bounds.second) - 0.2f - width);
    }
    return distance >= 0 && distance <= player->maximumObstacleDistance ? lateral : 0.0f;
}
std::uint32_t __fastcall IsAIPlayerFeaturedRace() {
    return aiRaceRegistry()->directionBypassed();
}
std::uint32_t __fastcall CanAIPlayerUseStyle(NativeAIPlayer* player, void*) {
    return player->raceMode != 1 || player->stylePreference[0] > .6f;
}
float __fastcall EvaluatePhysicalVehicleTorque(NativeScoreVehicle* car, void*, float rpm) {
    return PhysicalVehicleTorque(car, nullptr, rpm);
}
const NativeScoreRoadWidths* __fastcall aiRoadCurve(NativeScoreRoadRegistry* registry, void*,
                                                      float distance, int roadId) {
    const auto* road = registry->getRoad(roadId);
    if (!road || !road->widths.entries || road->widths.count <= 0) return &registry->defaultWidths;
    // The original half-metre bias is rounded using the active FP mode.
    const float index = std::nearbyint(distance - .5f);
    if (!(index > 0)) return road->widths.entries;
    if (index >= road->widths.count) return road->widths.entries + road->widths.count - 1;
    return road->widths.entries + int(index);
}
std::int32_t __fastcall aiFindOptionalRoad(NativeScoreRoadRegistry* registry, void*, float position) {
    // Road zero is the main route. Side roads can run in either direction.
    const auto index = truncate(position);
    for (int i = 1; i < registry->roads.count; ++i) {
        const auto& road = *registry->roads.entries[i];
        const int start = road.selectAreaStart, end = road.selectAreaEnd;
        if ((index >= start && index <= end) || (index >= end && index <= start)) return i;
    }
    return -1;
}
}
