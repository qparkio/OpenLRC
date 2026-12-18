#include "GameAIPlayer.h"
#include "GameVehiclePhysicsControls.h"
#include "ScoreRoadGeometry.h"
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
std::uint8_t* aiEnabledWord = nullptr;
std::uint32_t* aiRandomWord = nullptr;
std::uint8_t* aiChoiceFlagsWord = nullptr;
float* aiChoiceMinimumWord = nullptr;
float* aiChoiceMaximumWord = nullptr;
float* aiChoiceSearchLimitWord = nullptr;
void __fastcall LoadAIPlayerParameters(NativeAIPlayer*, void*, const foundation::IniReader*); //004515ac
namespace {
GameAIPlayerServices* activeAI = nullptr;
const std::uint32_t aiTimerScale = 0x38000000u; //008fa248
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
    std::uint16_t saved, truncating;
    std::int32_t output;
    __asm {
        fld input
        fnstcw saved
    }
    truncating = saved | 0x0c00u;
    __asm {
        fldcw truncating
        fistp output
        fldcw saved
    }
    return output;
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
    if (selected >= 0) {
        __asm {
            mov edx, value
            fild selected
            fmul dword ptr [edx + 0f4h]
            fild count
            fdivp st(1), st(0)
            fstp dword ptr [edx + 120h]
        }
    } else {
        auto& random = GamePlayerActorServices::Required().animationRandom;
        random = random * 0x41c64e6du + 0x3039u;
        const auto sample = static_cast<std::int32_t>((random >> 16) & 0x7fffu);
        __asm {
            mov edx, value
            fild sample
            fmul dword ptr [aiTimerScale]
            fmul dword ptr [edx + 0f4h]
            fstp dword ptr [edx + 120h]
        }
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
    aiEnabledWord = &state.enabled;
    aiRandomWord = &GamePlayerActorServices::Required().animationRandom;
    aiChoiceFlagsWord = &state.choiceFlags;
    aiChoiceMinimumWord = &state.choiceMinimum;
    aiChoiceMaximumWord = &state.choiceMaximum;
    aiChoiceSearchLimitWord = &state.choiceSearchLimit;
}
void GameAIPlayerServices::Deactivate() noexcept {
    if (activeAI == this) {
        activeAI = nullptr; aiEnabledWord = nullptr; aiRandomWord = nullptr;
        aiChoiceFlagsWord = nullptr; aiChoiceMinimumWord = aiChoiceMaximumWord = aiChoiceSearchLimitWord = nullptr;
    }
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
        for (std::int32_t channel = 0; channel < 3; ++channel) { //004dd228,unchecked index
            const auto input = pilotDefinitions.entries[pilot].stylePreference[channel];
            auto* output = &value->stylePreference[channel];
            __asm {
                fld input
                mov eax, output
                fstp dword ptr [eax]
            }
        }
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
    const auto candidate = aiFindOptionalRoad(&roads, nullptr, value->base.roadPosition90);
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
    random = random * 0x41c64e6du + 0x3039u;
    const auto sample = static_cast<std::int32_t>((random >> 16) & 0x7fffu) % 100 + 1;
    std::uint8_t choose;
    __asm {
        mov edx, value
        fild sample
        fcomp dword ptr [edx + 11ch]
        fnstsw ax
        sahf
        setae choose
    }
    if (choose) {
        std::int32_t at = 0;
        for (; at < value->obstacles.count; ++at) if (value->obstacles.entries[at] == candidate) break;
        if (at == value->obstacles.count) value->base.roadIndex = candidate;
    }
    if (value->raceMode != 1 && value->raceMode != 6) value->obstacles.append(candidate);
}

NativeScoreRoadRegistry* aiRoadRegistry() { return &ScoreGameplayContext::Required().roads.Registry(); }
std::int32_t __fastcall aiRoadCount(NativeScoreRoadRegistry* value, void*) { return value->roads.count; }
NativeScoreRoad* __fastcall aiGetRoad(NativeScoreRoadRegistry* value, void*, std::int32_t id) { return value->getRoad(id); }
NativeScoreSpline* __fastcall aiFindSpline(NativeScoreRoadRegistry* value, void*, std::int32_t id) { return value->findSpline(id); }
float __fastcall aiTrackLength(NativeScoreRoadRegistry* value, void*, std::int32_t id) { return value->TrackLength(id); }
float __fastcall aiRoadParameter(NativeScoreRoadRegistry* value, void*, const NativeScoreVector* point, std::int32_t id) {
    return value->PositionParameter(*point, id);
}
void __fastcall aiRoadTangent(NativeScoreRoadRegistry* value, void*, NativeScoreVector* out, float parameter, std::int32_t id) {
    value->WriteTangent(out, parameter, id);
}
float __fastcall aiPathCurvature(NativeScorePath* value, void*, std::int32_t hint, float distance) { return value->curvature(hint, distance); }
NativeScorePlayer* __fastcall aiActivePlayer(std::int32_t index) { return lrc_score_players::getActivePlayer(index); }
std::int32_t aiActivePlayerCount() { return lrc_score_players::getActivePlayerCount(); }
NativeScorePlayer* aiLocalPlayer() { return lrc_score_players::getLocalPlayer(); }
NativeScoreVehicle* __fastcall aiPlayerVehicle(NativeScorePlayer* value, void*) { return PhysicalPlayerVehicle(value); }
NativeScoreVector* __fastcall aiVehiclePosition(NativeScoreVehicle* value, void*, NativeScoreVector* out) { return ModifierVehiclePosition(value, out); }
void __fastcall aiTorqueCoefficients(NativeScoreVehicle* value, void*) { CalculatePhysicalTorqueCoefficients(value); }
void __fastcall aiBaseAdvance(NativeGameCarPlayer* value, void*, float delta) { AdvanceGameCarPlayer(value, delta); }
NativeScoreRaceRegistry* aiRaceRegistry() { return &ScoreGameplayContext::Required().races; }
NativeScoreRaceGroup* __fastcall aiRaceGroup(NativeScoreRaceRegistry* value, void*, std::int32_t index) { return value->getGroup(index); }
NativeScoreRace* __fastcall aiGroupRace(NativeScoreRaceGroup* value, void*, std::int32_t index) { return value->getRace(index); }
void __fastcall aiSelectOptionalRoad(NativeAIPlayer* value, void*) { SelectAIPlayerOptionalRoad(value); }
void __fastcall aiAddDebugText(const char* text, ScoreDebugCallback callback, void* context, std::uint32_t color) {
    ScoreGameplayContext::Required().AddDebugText(text, callback, context, color);
}
void __cdecl aiChoiceExit() {} //00453994 is literally RET
std::int32_t __cdecl aiRegisterExit(void (__cdecl* function)()) { return std::atexit(function); }

// BEGIN AI PLAYER SOURCE KERNELS
const std::uint32_t aiplayerLiteral_008fa204 = 0x00000000u;
const std::uint32_t aiplayerLiteral_008fa208 = 0xb8d1b717u;
const std::uint32_t aiplayerLiteral_008fa20c = 0x3f800000u;
const std::uint32_t aiplayerLiteral_008fa210 = 0x40400000u;
const std::uint32_t aiplayerLiteral_008fa214 = 0x40000000u;
const std::uint32_t aiplayerLiteral_008fa22c = 0x3f19999au;
const std::uint32_t aiplayerLiteral_008faf20 = 0x3f800000u;
const std::uint32_t aiplayerLiteral_008faf24 = 0x00000000u;
const std::uint32_t aiplayerLiteral_008fa350 = 0xbf000000u;
void __fastcall LoadAIPlayerParameters(NativeAIPlayer*, void*, const foundation::IniReader*);
void __fastcall AdvanceAIPlayer(NativeAIPlayer*, void*, float);
void __fastcall ApplyAIPlayerControls(NativeAIPlayer*, void*, float);
void __fastcall UpdateAIPlayerSteering(NativeAIPlayer*, void*, const NativeScoreTransform*, float);
NativeScoreVector* __fastcall WriteAIPlayerTarget(NativeAIPlayer*, void*, NativeScoreVector*, float, std::uint8_t);
void __fastcall UpdateAIPlayerRoadParameter(NativeAIPlayer*, void*, const NativeScoreVector*);
void __fastcall UpdateGameCarPlayerRoadRange(NativeGameCarPlayer*, void*);
std::uint32_t __fastcall AIPlayerFollowingDistance(NativeGameCarPlayer*, void*, NativeGameCarPlayer*, float, float*);
float __fastcall AIPlayerPathClearance(NativeAIPlayer*, void*);
std::uint32_t __fastcall CompareAIPlayerRoadPositions(NativeGameCarPlayer*, void*, NativeGameCarPlayer*, float*, float*);
std::uint32_t __fastcall IsAIPlayerFeaturedRace();
std::uint32_t __fastcall CanAIPlayerUseStyle(NativeAIPlayer*, void*);
float __fastcall EvaluatePhysicalVehicleTorque(NativeScoreVehicle*, void*, float);
NativeAIRoadCurveSample* __fastcall aiRoadCurve(NativeScoreRoadRegistry*, void*, float, std::int32_t);
std::int32_t __fastcall aiFindOptionalRoad(NativeScoreRoadRegistry*, void*, float);
void ReadAIPlayerParameters(NativeAIPlayer* player, const foundation::IniReader* file, std::uint32_t& random) {
    player->fixedTargetDistance = float(aiIniReal(file, nullptr, "fixed_targ_dist", 6));
    player->velocityTargetDistance = float(aiIniReal(file, nullptr, "vel_targ_dist", 0.1f));
    player->maximumObstacleDistance = float(aiIniReal(file, nullptr, "obstacle_max_dist", 40));
    const auto variation = aiIniReal(file, nullptr, "random_targ_fp_change", 0);
    if (variation > 0) {
        random = random * 0x41c64e6du + 0x3039u;
        const int offset = 2 * int((random >> 16) & 0x7fff) - 32768;
        const auto distance = player->fixedTargetDistance + variation * (offset / 32768.0);
        player->fixedTargetDistance = distance < 1 ? 1.0f : float(distance);
    }
    player->optionalSelectCoefficient = float(aiIniReal(file, nullptr, "optional_select_coeff", 50));
}

void __fastcall LoadAIPlayerParameters(NativeAIPlayer* player, void*, const foundation::IniReader* file) {
    ReadAIPlayerParameters(player, file, *aiRandomWord);
}

void AdvanceAIPlayerFrame(NativeAIPlayer* player, float dt, const std::uint8_t& enabled,
    BaseCarAdvance advanceBase, PlannerAdvance advancePlanner) {
    auto& car = player->base;
    if (!car.vehicle || !reinterpret_cast<const std::uint8_t*>(car.vehicle)[0x90]) return;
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
    AdvanceAIPlayerFrame(player, dt, *aiEnabledWord,
        reinterpret_cast<BaseCarAdvance>(aiBaseAdvance), reinterpret_cast<PlannerAdvance>(AdvanceAIPathPlanner));
}

void __fastcall ApplyAIPlayerControls(NativeAIPlayer* player, void*, float dt) {
    auto* controls = player->specialVehicle;
    auto* vehicle = player->base.vehicle;
    auto& path = *player->pathTracking;
    SetPhysicalVehicleResetValue(controls, nullptr, path.resetValue);
    SetPhysicalVehicleResetRates(controls, nullptr, path.resetRate);
    SetPhysicalVehicleFlag300(controls, nullptr, dt, path.flag08);
    auto* body = reinterpret_cast<std::uint8_t*>(vehicle);
    body[0x4d8] = path.flag09 != 0;
    if (path.flag09) {
        SetPhysicalVehicleTurn(vehicle, nullptr, path.turn);
        std::int32_t wheels[2];
        std::memcpy(wheels, body + 0x4cc, sizeof(wheels));
        for (auto index : wheels) SetPhysicalVehicleResetRate(vehicle, nullptr, index, 1);
    } else {
        NativeScoreTransform pose;
        std::memcpy(&pose, body + 0x60, sizeof(pose));
        UpdateAIPlayerSteering(player, nullptr, &pose, dt);
    }
    // The full physics vehicle extends beyond the score subsystem's prefix.
    auto* device = reinterpret_cast<std::uint8_t*>(controls);
    device[0x5fc] = path.mode2c != 0;
    std::memcpy(device + 0x600, &path.mode2c, sizeof(path.mode2c));
    device[0xa1d] = path.flag10;
}

void __fastcall UpdateAIPlayerSteering(NativeAIPlayer* player, void*, const NativeScoreTransform* pose, float) {
    auto& path = *player->pathTracking;
    auto target = path.target;
    if (path.targetMode) {
        float distance;
        std::memcpy(&distance, path.words24, sizeof(distance));
        WriteAIPlayerTarget(player, nullptr, &target, distance, std::uint8_t(path.words24[1]));
    }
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

__declspec(naked) NativeScoreVector* __fastcall WriteAIPlayerTarget(NativeAIPlayer*, void*, NativeScoreVector*, float, std::uint8_t) { //004519f8
    __asm {
    WriteAIPlayerTarget_004519f8:
        PUSH edi
    WriteAIPlayerTarget_004519f9:
        PUSH esi
    WriteAIPlayerTarget_004519fa:
        PUSH ebp
    WriteAIPlayerTarget_004519fb:
        PUSH ebx
    WriteAIPlayerTarget_004519fc:
        SUB esp, 0x60
    WriteAIPlayerTarget_004519ff:
        MOV ebx, ecx
    WriteAIPlayerTarget_00451a01:
        MOV ebp, dword ptr [esp + 0x74]
    WriteAIPlayerTarget_00451a05:
        MOVZX esi, byte ptr [esp + 0x7c]
    WriteAIPlayerTarget_00451a0a:
        MOV ecx, dword ptr [ebx + 8]
    WriteAIPlayerTarget_00451a0d:
        MOV edx, dword ptr [ecx]
    WriteAIPlayerTarget_00451a0f:
        LEA eax, [esp + 0x20]
    WriteAIPlayerTarget_00451a13:
        PUSH eax
    WriteAIPlayerTarget_00451a14:
        CALL dword ptr [edx + 4]
    WriteAIPlayerTarget_00451a17:
        FLD dword ptr [esp + 0x20]
    WriteAIPlayerTarget_00451a1b:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00451a1d:
        TEST esi, esi
    WriteAIPlayerTarget_00451a1f:
        FLD dword ptr [esp + 0x24]
    WriteAIPlayerTarget_00451a23:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00451a25:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00451a27:
        FLD dword ptr [esp + 0x28]
    WriteAIPlayerTarget_00451a2b:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00451a2d:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00451a2f:
        FSQRT
    WriteAIPlayerTarget_00451a31:
        FSTP dword ptr [esp + 0x54]
    WriteAIPlayerTarget_00451a35:
        JE WriteAIPlayerTarget_00451a3e
    WriteAIPlayerTarget_00451a37:
        MOV eax, 0xffffffff
    WriteAIPlayerTarget_00451a3c:
        JMP WriteAIPlayerTarget_00451a43
    WriteAIPlayerTarget_00451a3e:
        MOV eax, 1
    WriteAIPlayerTarget_00451a43:
        FLD dword ptr [esp + 0x54]
    WriteAIPlayerTarget_00451a47:
        MOV ecx, dword ptr [ebx + 0x24]
    WriteAIPlayerTarget_00451a4a:
        TEST ecx, ecx
    WriteAIPlayerTarget_00451a4c:
        FMUL dword ptr [ebx + 0x114]
    WriteAIPlayerTarget_00451a52:
        FADD dword ptr [ebx + 0x110]
    WriteAIPlayerTarget_00451a58:
        MOV dword ptr [esp + 0x2c], eax
    WriteAIPlayerTarget_00451a5c:
        FILD dword ptr [esp + 0x2c]
    WriteAIPlayerTarget_00451a60:
        FMULP st(1), st(0)
    WriteAIPlayerTarget_00451a62:
        FSTP dword ptr [esp + 0x54]
    WriteAIPlayerTarget_00451a66:
        JE WriteAIPlayerTarget_00451bf0
    WriteAIPlayerTarget_00451a6c:
        ADD esp, -0xc
    WriteAIPlayerTarget_00451a6f:
        LEA eax, [esp + 0x14]
    WriteAIPlayerTarget_00451a73:
        MOV edx, dword ptr [ebx + 0x28]
    WriteAIPlayerTarget_00451a76:
        MOV dword ptr [esp], eax
    WriteAIPlayerTarget_00451a79:
        MOV dword ptr [esp + 4], edx
    WriteAIPlayerTarget_00451a7d:
        FLD dword ptr [ebx + 0x2c]
    WriteAIPlayerTarget_00451a80:
        FADD dword ptr [esp + 0x60]
    WriteAIPlayerTarget_00451a84:
        FSTP dword ptr [esp + 8]
    WriteAIPlayerTarget_00451a88:
        CALL WriteGameCarPathPosition
    WriteAIPlayerTarget_00451a8d:
        LEA eax, [esp + 0x14]
    WriteAIPlayerTarget_00451a91:
        MOV ecx, dword ptr [ebx + 0x24]
    WriteAIPlayerTarget_00451a94:
        PUSH dword ptr [ebx + 0x2c]
    WriteAIPlayerTarget_00451a97:
        PUSH dword ptr [ebx + 0x28]
    WriteAIPlayerTarget_00451a9a:
        PUSH eax
    WriteAIPlayerTarget_00451a9b:
        CALL WriteGameCarPathTangent
    WriteAIPlayerTarget_00451aa0:
        FLD dword ptr [aiplayerLiteral_008fa204]
    WriteAIPlayerTarget_00451aa6:
        FLD dword ptr [esp + 0x18]
    WriteAIPlayerTarget_00451aaa:
        FMUL st(0), st(1)
    WriteAIPlayerTarget_00451aac:
        FLD dword ptr [esp + 0x1c]
    WriteAIPlayerTarget_00451ab0:
        FLD st(0)
    WriteAIPlayerTarget_00451ab2:
        FSUBR st(0), st(2)
    WriteAIPlayerTarget_00451ab4:
        FXCH st(1)
    WriteAIPlayerTarget_00451ab6:
        FMUL st(0), st(3)
    WriteAIPlayerTarget_00451ab8:
        FLD dword ptr [esp + 0x14]
    WriteAIPlayerTarget_00451abc:
        FLD st(0)
    WriteAIPlayerTarget_00451abe:
        FMUL st(0), st(5)
    WriteAIPlayerTarget_00451ac0:
        FSUBP st(2), st(0)
    WriteAIPlayerTarget_00451ac2:
        FSUBRP st(3), st(0)
    WriteAIPlayerTarget_00451ac4:
        FLD st(1)
    WriteAIPlayerTarget_00451ac6:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00451ac8:
        FLD st(1)
    WriteAIPlayerTarget_00451aca:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00451acc:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00451ace:
        FLD st(3)
    WriteAIPlayerTarget_00451ad0:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00451ad2:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00451ad4:
        FSQRT
    WriteAIPlayerTarget_00451ad6:
        FCOM st(4)
    WriteAIPlayerTarget_00451ad8:
        FNSTSW ax
    WriteAIPlayerTarget_00451ada:
        SAHF
    WriteAIPlayerTarget_00451adb:
        JE WriteAIPlayerTarget_00451bcf
    WriteAIPlayerTarget_00451ae1:
        FDIV st(2), st(0)
    WriteAIPlayerTarget_00451ae3:
        FDIV st(1), st(0)
    WriteAIPlayerTarget_00451ae5:
        FDIVP st(3), st(0)
    WriteAIPlayerTarget_00451ae7:
        FLD dword ptr [esp + 0x78]
    WriteAIPlayerTarget_00451aeb:
        FMUL st(2), st(0)
    WriteAIPlayerTarget_00451aed:
        FMUL st(1), st(0)
    WriteAIPlayerTarget_00451aef:
        FMULP st(3), st(0)
    WriteAIPlayerTarget_00451af1:
        TEST esi, esi
    WriteAIPlayerTarget_00451af3:
        FXCH st(1)
    WriteAIPlayerTarget_00451af5:
        FADD dword ptr [esp + 8]
    WriteAIPlayerTarget_00451af9:
        FXCH st(1)
    WriteAIPlayerTarget_00451afb:
        FADD dword ptr [esp + 0xc]
    WriteAIPlayerTarget_00451aff:
        FXCH st(2)
    WriteAIPlayerTarget_00451b01:
        FADD dword ptr [esp + 0x10]
    WriteAIPlayerTarget_00451b05:
        FXCH st(1)
    WriteAIPlayerTarget_00451b07:
        FST dword ptr [ebp]
    WriteAIPlayerTarget_00451b0a:
        FXCH st(2)
    WriteAIPlayerTarget_00451b0c:
        FST dword ptr [ebp + 4]
    WriteAIPlayerTarget_00451b0f:
        FXCH st(1)
    WriteAIPlayerTarget_00451b11:
        FST dword ptr [ebp + 8]
    WriteAIPlayerTarget_00451b14:
        JNE WriteAIPlayerTarget_00451b23
    WriteAIPlayerTarget_00451b16:
        FSTP st(1)
    WriteAIPlayerTarget_00451b18:
        FSTP st(0)
    WriteAIPlayerTarget_00451b1a:
        FSTP st(0)
    WriteAIPlayerTarget_00451b1c:
        FSTP st(0)
    WriteAIPlayerTarget_00451b1e:
        JMP WriteAIPlayerTarget_00451bad
    WriteAIPlayerTarget_00451b23:
        FLD dword ptr [ebx + 0x2c]
    WriteAIPlayerTarget_00451b26:
        FADD dword ptr [esp + 0x54]
    WriteAIPlayerTarget_00451b2a:
        FCOM st(4)
    WriteAIPlayerTarget_00451b2c:
        FNSTSW ax
    WriteAIPlayerTarget_00451b2e:
        SAHF
    WriteAIPlayerTarget_00451b2f:
        JB WriteAIPlayerTarget_00451b3d
    WriteAIPlayerTarget_00451b31:
        FSTP st(0)
    WriteAIPlayerTarget_00451b33:
        FSTP st(1)
    WriteAIPlayerTarget_00451b35:
        FSTP st(0)
    WriteAIPlayerTarget_00451b37:
        FSTP st(0)
    WriteAIPlayerTarget_00451b39:
        FSTP st(0)
    WriteAIPlayerTarget_00451b3b:
        JMP WriteAIPlayerTarget_00451bad
    WriteAIPlayerTarget_00451b3d:
        FLD dword ptr [esp + 0x1c]
    WriteAIPlayerTarget_00451b41:
        FST dword ptr [esp + 0x54]
    WriteAIPlayerTarget_00451b45:
        FLD dword ptr [esp + 0x14]
    WriteAIPlayerTarget_00451b49:
        FXCH st(1)
    WriteAIPlayerTarget_00451b4b:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00451b4d:
        FXCH st(1)
    WriteAIPlayerTarget_00451b4f:
        FST dword ptr [esp + 0x38]
    WriteAIPlayerTarget_00451b53:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00451b55:
        FLD dword ptr [esp + 0x18]
    WriteAIPlayerTarget_00451b59:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00451b5b:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00451b5d:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00451b5f:
        FSQRT
    WriteAIPlayerTarget_00451b61:
        FCOM st(5)
    WriteAIPlayerTarget_00451b63:
        FNSTSW ax
    WriteAIPlayerTarget_00451b65:
        FSTP dword ptr [esp + 0x40]
    WriteAIPlayerTarget_00451b69:
        SAHF
    WriteAIPlayerTarget_00451b6a:
        FLD dword ptr [esp + 0x18]
    WriteAIPlayerTarget_00451b6e:
        JE WriteAIPlayerTarget_00451bb9
    WriteAIPlayerTarget_00451b70:
        FSTP st(5)
    WriteAIPlayerTarget_00451b72:
        FLD dword ptr [esp + 0x38]
    WriteAIPlayerTarget_00451b76:
        FLD dword ptr [esp + 0x40]
    WriteAIPlayerTarget_00451b7a:
        FDIV st(1), st(0)
    WriteAIPlayerTarget_00451b7c:
        FDIV st(6), st(0)
    WriteAIPlayerTarget_00451b7e:
        FLD dword ptr [esp + 0x54]
    WriteAIPlayerTarget_00451b82:
        FDIVRP st(1), st(0)
    WriteAIPlayerTarget_00451b84:
        FSTP dword ptr [esp + 0x54]
    WriteAIPlayerTarget_00451b88:
        FMUL st(0), st(1)
    WriteAIPlayerTarget_00451b8a:
        FXCH st(1)
    WriteAIPlayerTarget_00451b8c:
        FMUL st(5), st(0)
    WriteAIPlayerTarget_00451b8e:
        FXCH st(1)
    WriteAIPlayerTarget_00451b90:
        FADDP st(4), st(0)
    WriteAIPlayerTarget_00451b92:
        FLD dword ptr [esp + 0x54]
    WriteAIPlayerTarget_00451b96:
        FMULP st(1), st(0)
    WriteAIPlayerTarget_00451b98:
        FXCH st(4)
    WriteAIPlayerTarget_00451b9a:
        FADDP st(2), st(0)
    WriteAIPlayerTarget_00451b9c:
        FXCH st(2)
    WriteAIPlayerTarget_00451b9e:
        FSTP dword ptr [ebp]
    WriteAIPlayerTarget_00451ba1:
        FXCH st(2)
    WriteAIPlayerTarget_00451ba3:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00451ba5:
        FXCH st(1)
    WriteAIPlayerTarget_00451ba7:
        FSTP dword ptr [ebp + 4]
    WriteAIPlayerTarget_00451baa:
        FSTP dword ptr [ebp + 8]
    WriteAIPlayerTarget_00451bad:
        MOV eax, ebp
    WriteAIPlayerTarget_00451baf:
        ADD esp, 0x60
    WriteAIPlayerTarget_00451bb2:
        POP ebx
    WriteAIPlayerTarget_00451bb3:
        POP ebp
    WriteAIPlayerTarget_00451bb4:
        POP esi
    WriteAIPlayerTarget_00451bb5:
        POP edi
    WriteAIPlayerTarget_00451bb6:
        RET 0xc
    WriteAIPlayerTarget_00451bb9:
        FSTP st(0)
    WriteAIPlayerTarget_00451bbb:
        FLD dword ptr [aiplayerLiteral_008fa204]
    WriteAIPlayerTarget_00451bc1:
        FLD dword ptr [aiplayerLiteral_008fa204]
    WriteAIPlayerTarget_00451bc7:
        FSTP dword ptr [esp + 0x54]
    WriteAIPlayerTarget_00451bcb:
        FXCH st(5)
    WriteAIPlayerTarget_00451bcd:
        JMP WriteAIPlayerTarget_00451b88
    WriteAIPlayerTarget_00451bcf:
        FSTP st(0)
    WriteAIPlayerTarget_00451bd1:
        FSTP st(0)
    WriteAIPlayerTarget_00451bd3:
        FSTP st(1)
    WriteAIPlayerTarget_00451bd5:
        FSTP st(0)
    WriteAIPlayerTarget_00451bd7:
        FLD dword ptr [aiplayerLiteral_008fa204]
    WriteAIPlayerTarget_00451bdd:
        FLD dword ptr [aiplayerLiteral_008fa204]
    WriteAIPlayerTarget_00451be3:
        FLD dword ptr [aiplayerLiteral_008fa204]
    WriteAIPlayerTarget_00451be9:
        FXCH st(1)
    WriteAIPlayerTarget_00451beb:
        JMP WriteAIPlayerTarget_00451ae7
    WriteAIPlayerTarget_00451bf0:
        CALL aiRoadRegistry
    WriteAIPlayerTarget_00451bf5:
        PUSH dword ptr [ebx + 0x84]
    WriteAIPlayerTarget_00451bfb:
        MOV ecx, eax
    WriteAIPlayerTarget_00451bfd:
        CALL aiFindSpline
    WriteAIPlayerTarget_00451c02:
        MOV ecx, eax
    WriteAIPlayerTarget_00451c04:
        FLD dword ptr [ebx + 0x88]
    WriteAIPlayerTarget_00451c0a:
        MOVZX edx, byte ptr [ecx + 0x14]
    WriteAIPlayerTarget_00451c0e:
        TEST edx, edx
    WriteAIPlayerTarget_00451c10:
        FADD dword ptr [esp + 0x54]
    WriteAIPlayerTarget_00451c14:
        JE WriteAIPlayerTarget_00451c58
    WriteAIPlayerTarget_00451c16:
        FLD dword ptr [ecx]
    WriteAIPlayerTarget_00451c18:
        FCOM st(1)
    WriteAIPlayerTarget_00451c1a:
        FNSTSW ax
    WriteAIPlayerTarget_00451c1c:
        SAHF
    WriteAIPlayerTarget_00451c1d:
        JAE WriteAIPlayerTarget_00451c28
    WriteAIPlayerTarget_00451c1f:
        FSUB st(1), st(0)
    WriteAIPlayerTarget_00451c21:
        FCOM st(1)
    WriteAIPlayerTarget_00451c23:
        FNSTSW ax
    WriteAIPlayerTarget_00451c25:
        SAHF
    WriteAIPlayerTarget_00451c26:
        JB WriteAIPlayerTarget_00451c1f
    WriteAIPlayerTarget_00451c28:
        FLD dword ptr [aiplayerLiteral_008fa204]
    WriteAIPlayerTarget_00451c2e:
        FCOM st(2)
    WriteAIPlayerTarget_00451c30:
        FNSTSW ax
    WriteAIPlayerTarget_00451c32:
        SAHF
    WriteAIPlayerTarget_00451c33:
        FSTP dword ptr [esp + 0x50]
    WriteAIPlayerTarget_00451c37:
        JBE WriteAIPlayerTarget_0045219c
    WriteAIPlayerTarget_00451c3d:
        FLD dword ptr [esp + 0x50]
    WriteAIPlayerTarget_00451c41:
        FXCH st(1)
    WriteAIPlayerTarget_00451c43:
        FADD st(2), st(0)
    WriteAIPlayerTarget_00451c45:
        FXCH st(2)
    WriteAIPlayerTarget_00451c47:
        FCOM st(1)
    WriteAIPlayerTarget_00451c49:
        FNSTSW ax
    WriteAIPlayerTarget_00451c4b:
        SAHF
    WriteAIPlayerTarget_00451c4c:
        FXCH st(2)
    WriteAIPlayerTarget_00451c4e:
        FXCH st(1)
    WriteAIPlayerTarget_00451c50:
        JB WriteAIPlayerTarget_00451c41
    WriteAIPlayerTarget_00451c52:
        FSTP st(1)
    WriteAIPlayerTarget_00451c54:
        FSTP st(0)
    WriteAIPlayerTarget_00451c56:
        JMP WriteAIPlayerTarget_00451c88
    WriteAIPlayerTarget_00451c58:
        FLD dword ptr [ecx]
    WriteAIPlayerTarget_00451c5a:
        FCOM st(1)
    WriteAIPlayerTarget_00451c5c:
        FNSTSW ax
    WriteAIPlayerTarget_00451c5e:
        SAHF
    WriteAIPlayerTarget_00451c5f:
        FLD dword ptr [aiplayerLiteral_008fa204]
    WriteAIPlayerTarget_00451c65:
        FSTP dword ptr [esp + 0x50]
    WriteAIPlayerTarget_00451c69:
        JAE WriteAIPlayerTarget_00451c77
    WriteAIPlayerTarget_00451c6b:
        FSTP st(1)
    WriteAIPlayerTarget_00451c6d:
        FLD dword ptr [aiplayerLiteral_008fa208]
    WriteAIPlayerTarget_00451c73:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00451c75:
        JMP WriteAIPlayerTarget_00451c88
    WriteAIPlayerTarget_00451c77:
        FSTP st(0)
    WriteAIPlayerTarget_00451c79:
        FLD dword ptr [esp + 0x50]
    WriteAIPlayerTarget_00451c7d:
        FCOM st(1)
    WriteAIPlayerTarget_00451c7f:
        FNSTSW ax
    WriteAIPlayerTarget_00451c81:
        SAHF
    WriteAIPlayerTarget_00451c82:
        JBE WriteAIPlayerTarget_00451c86
    WriteAIPlayerTarget_00451c84:
        FST st(1)
    WriteAIPlayerTarget_00451c86:
        FSTP st(0)
    WriteAIPlayerTarget_00451c88:
        XOR edx, edx
    WriteAIPlayerTarget_00451c8a:
        MOV dword ptr [esp + 0x3c], edx
    WriteAIPlayerTarget_00451c8e:
        MOV edx, dword ptr [ecx + 8]
    WriteAIPlayerTarget_00451c91:
        MOV dword ptr [esp + 0x44], edx
    WriteAIPlayerTarget_00451c95:
        DEC edx
    WriteAIPlayerTarget_00451c96:
        JNE WriteAIPlayerTarget_00451c9d
    WriteAIPlayerTarget_00451c98:
        MOV edi, dword ptr [ecx + 0xc]
    WriteAIPlayerTarget_00451c9b:
        JMP WriteAIPlayerTarget_00451ca8
    WriteAIPlayerTarget_00451c9d:
        MOV edi, dword ptr [ecx + 0xc]
    WriteAIPlayerTarget_00451ca0:
        FCOM dword ptr [edi + 4]
    WriteAIPlayerTarget_00451ca3:
        FNSTSW ax
    WriteAIPlayerTarget_00451ca5:
        SAHF
    WriteAIPlayerTarget_00451ca6:
        JA WriteAIPlayerTarget_00451cb5
    WriteAIPlayerTarget_00451ca8:
        FDIV dword ptr [edi]
    WriteAIPlayerTarget_00451caa:
        XOR edx, edx
    WriteAIPlayerTarget_00451cac:
        FSTP dword ptr [esp + 4]
    WriteAIPlayerTarget_00451cb0:
        JMP WriteAIPlayerTarget_00451d77
    WriteAIPlayerTarget_00451cb5:
        MOV eax, dword ptr [esp + 0x44]
    WriteAIPlayerTarget_00451cb9:
        LEA eax, [eax + eax - 2]
    WriteAIPlayerTarget_00451cbd:
        ADD eax, eax
    WriteAIPlayerTarget_00451cbf:
        ADD eax, eax
    WriteAIPlayerTarget_00451cc1:
        SUB eax, edx
    WriteAIPlayerTarget_00451cc3:
        FLD dword ptr [edi + eax*8 - 0x34]
    WriteAIPlayerTarget_00451cc7:
        FCOM st(1)
    WriteAIPlayerTarget_00451cc9:
        FNSTSW ax
    WriteAIPlayerTarget_00451ccb:
        SAHF
    WriteAIPlayerTarget_00451ccc:
        JBE WriteAIPlayerTarget_00451d60
    WriteAIPlayerTarget_00451cd2:
        FSTP st(0)
    WriteAIPlayerTarget_00451cd4:
        TEST edx, edx
    WriteAIPlayerTarget_00451cd6:
        JL WriteAIPlayerTarget_00451d44
    WriteAIPlayerTarget_00451cd8:
        MOV dword ptr [esp + 0x34], ebx
    WriteAIPlayerTarget_00451cdc:
        MOV esi, dword ptr [esp + 0x3c]
    WriteAIPlayerTarget_00451ce0:
        LEA ebp, [edx + esi]
    WriteAIPlayerTarget_00451ce3:
        MOV ebx, ebp
    WriteAIPlayerTarget_00451ce5:
        SHR ebx, 0x1f
    WriteAIPlayerTarget_00451ce8:
        ADD ebp, ebx
    WriteAIPlayerTarget_00451cea:
        SAR ebp, 1
    WriteAIPlayerTarget_00451cec:
        LEA ebx, [ebp + ebp]
    WriteAIPlayerTarget_00451cf0:
        ADD ebx, ebx
    WriteAIPlayerTarget_00451cf2:
        ADD ebx, ebx
    WriteAIPlayerTarget_00451cf4:
        SUB ebx, ebp
    WriteAIPlayerTarget_00451cf6:
        ADD ebx, ebx
    WriteAIPlayerTarget_00451cf8:
        ADD ebx, ebx
    WriteAIPlayerTarget_00451cfa:
        ADD ebx, ebx
    WriteAIPlayerTarget_00451cfc:
        ADD ebx, edi
    WriteAIPlayerTarget_00451cfe:
        CMP ebp, esi
    WriteAIPlayerTarget_00451d00:
        FLD dword ptr [ebx + 4]
    WriteAIPlayerTarget_00451d03:
        JE WriteAIPlayerTarget_004520f4
    WriteAIPlayerTarget_00451d09:
        FCOM st(1)
    WriteAIPlayerTarget_00451d0b:
        FNSTSW ax
    WriteAIPlayerTarget_00451d0d:
        SAHF
    WriteAIPlayerTarget_00451d0e:
        JAE WriteAIPlayerTarget_00451d16
    WriteAIPlayerTarget_00451d10:
        FSTP st(0)
    WriteAIPlayerTarget_00451d12:
        MOV esi, ebp
    WriteAIPlayerTarget_00451d14:
        JMP WriteAIPlayerTarget_00451d33
    WriteAIPlayerTarget_00451d16:
        LEA edx, [ebp + ebp]
    WriteAIPlayerTarget_00451d1a:
        ADD edx, edx
    WriteAIPlayerTarget_00451d1c:
        ADD edx, edx
    WriteAIPlayerTarget_00451d1e:
        SUB edx, ebp
    WriteAIPlayerTarget_00451d20:
        FXCH st(1)
    WriteAIPlayerTarget_00451d22:
        FCOM dword ptr [edi + edx*8 - 0x34]
    WriteAIPlayerTarget_00451d26:
        FNSTSW ax
    WriteAIPlayerTarget_00451d28:
        SAHF
    WriteAIPlayerTarget_00451d29:
        JAE WriteAIPlayerTarget_004520d0
    WriteAIPlayerTarget_00451d2f:
        FSTP st(1)
    WriteAIPlayerTarget_00451d31:
        MOV edx, ebp
    WriteAIPlayerTarget_00451d33:
        CMP esi, edx
    WriteAIPlayerTarget_00451d35:
        JLE WriteAIPlayerTarget_00451ce0
    WriteAIPlayerTarget_00451d37:
        MOVZX esi, byte ptr [esp + 0x7c]
    WriteAIPlayerTarget_00451d3c:
        MOV ebp, dword ptr [esp + 0x74]
    WriteAIPlayerTarget_00451d40:
        MOV ebx, dword ptr [esp + 0x34]
    WriteAIPlayerTarget_00451d44:
        LEA eax, [edx + edx]
    WriteAIPlayerTarget_00451d47:
        ADD eax, eax
    WriteAIPlayerTarget_00451d49:
        ADD eax, eax
    WriteAIPlayerTarget_00451d4b:
        SUB eax, edx
    WriteAIPlayerTarget_00451d4d:
        FSUB dword ptr [edi + eax*8 + 4]
    WriteAIPlayerTarget_00451d51:
        FDIV dword ptr [edi + eax*8]
    WriteAIPlayerTarget_00451d54:
        FADD dword ptr [aiplayerLiteral_008fa20c]
    WriteAIPlayerTarget_00451d5a:
        FSTP dword ptr [esp + 4]
    WriteAIPlayerTarget_00451d5e:
        JMP WriteAIPlayerTarget_00451d77
    WriteAIPlayerTarget_00451d60:
        MOV eax, dword ptr [esp + 0x44]
    WriteAIPlayerTarget_00451d64:
        LEA eax, [eax + eax - 2]
    WriteAIPlayerTarget_00451d68:
        ADD eax, eax
    WriteAIPlayerTarget_00451d6a:
        ADD eax, eax
    WriteAIPlayerTarget_00451d6c:
        SUB eax, edx
    WriteAIPlayerTarget_00451d6e:
        FSUBP st(1), st(0)
    WriteAIPlayerTarget_00451d70:
        FDIV dword ptr [edi + eax*8]
    WriteAIPlayerTarget_00451d73:
        FSTP dword ptr [esp + 4]
    WriteAIPlayerTarget_00451d77:
        MOV edi, dword ptr [ecx + 0xc]
    WriteAIPlayerTarget_00451d7a:
        LEA eax, [edx + edx]
    WriteAIPlayerTarget_00451d7d:
        ADD eax, eax
    WriteAIPlayerTarget_00451d7f:
        ADD eax, eax
    WriteAIPlayerTarget_00451d81:
        SUB eax, edx
    WriteAIPlayerTarget_00451d83:
        MOVZX edx, byte ptr [ecx + 0x14]
    WriteAIPlayerTarget_00451d87:
        FLD dword ptr [esp + 4]
    WriteAIPlayerTarget_00451d8b:
        TEST edx, edx
    WriteAIPlayerTarget_00451d8d:
        FLD dword ptr [edi + eax*8 + 0x2c]
    WriteAIPlayerTarget_00451d91:
        FMUL st(0), st(1)
    WriteAIPlayerTarget_00451d93:
        FLD dword ptr [edi + eax*8 + 0x30]
    WriteAIPlayerTarget_00451d97:
        FMUL st(0), st(2)
    WriteAIPlayerTarget_00451d99:
        FLD dword ptr [edi + eax*8 + 0x34]
    WriteAIPlayerTarget_00451d9d:
        FMUL st(0), st(3)
    WriteAIPlayerTarget_00451d9f:
        FXCH st(2)
    WriteAIPlayerTarget_00451da1:
        FADD dword ptr [edi + eax*8 + 0x20]
    WriteAIPlayerTarget_00451da5:
        FMUL st(0), st(3)
    WriteAIPlayerTarget_00451da7:
        FXCH st(1)
    WriteAIPlayerTarget_00451da9:
        FADD dword ptr [edi + eax*8 + 0x24]
    WriteAIPlayerTarget_00451dad:
        FMUL st(0), st(3)
    WriteAIPlayerTarget_00451daf:
        FXCH st(2)
    WriteAIPlayerTarget_00451db1:
        FADD dword ptr [edi + eax*8 + 0x28]
    WriteAIPlayerTarget_00451db5:
        FMUL st(0), st(3)
    WriteAIPlayerTarget_00451db7:
        FXCH st(1)
    WriteAIPlayerTarget_00451db9:
        FADD dword ptr [edi + eax*8 + 0x14]
    WriteAIPlayerTarget_00451dbd:
        FMUL st(0), st(3)
    WriteAIPlayerTarget_00451dbf:
        FXCH st(2)
    WriteAIPlayerTarget_00451dc1:
        FADD dword ptr [edi + eax*8 + 0x18]
    WriteAIPlayerTarget_00451dc5:
        FMUL st(0), st(3)
    WriteAIPlayerTarget_00451dc7:
        FXCH st(1)
    WriteAIPlayerTarget_00451dc9:
        FADD dword ptr [edi + eax*8 + 0x1c]
    WriteAIPlayerTarget_00451dcd:
        FMULP st(3), st(0)
    WriteAIPlayerTarget_00451dcf:
        FXCH st(1)
    WriteAIPlayerTarget_00451dd1:
        FADD dword ptr [edi + eax*8 + 8]
    WriteAIPlayerTarget_00451dd5:
        FXCH st(1)
    WriteAIPlayerTarget_00451dd7:
        FADD dword ptr [edi + eax*8 + 0xc]
    WriteAIPlayerTarget_00451ddb:
        FXCH st(2)
    WriteAIPlayerTarget_00451ddd:
        FADD dword ptr [edi + eax*8 + 0x10]
    WriteAIPlayerTarget_00451de1:
        FSTP dword ptr [esp + 0x40]
    WriteAIPlayerTarget_00451de5:
        FLD dword ptr [ebx + 0x88]
    WriteAIPlayerTarget_00451deb:
        JE WriteAIPlayerTarget_00451e25
    WriteAIPlayerTarget_00451ded:
        FLD dword ptr [ecx]
    WriteAIPlayerTarget_00451def:
        FCOM st(1)
    WriteAIPlayerTarget_00451df1:
        FNSTSW ax
    WriteAIPlayerTarget_00451df3:
        SAHF
    WriteAIPlayerTarget_00451df4:
        JAE WriteAIPlayerTarget_00451dff
    WriteAIPlayerTarget_00451df6:
        FSUB st(1), st(0)
    WriteAIPlayerTarget_00451df8:
        FCOM st(1)
    WriteAIPlayerTarget_00451dfa:
        FNSTSW ax
    WriteAIPlayerTarget_00451dfc:
        SAHF
    WriteAIPlayerTarget_00451dfd:
        JB WriteAIPlayerTarget_00451df6
    WriteAIPlayerTarget_00451dff:
        FXCH st(1)
    WriteAIPlayerTarget_00451e01:
        FCOM dword ptr [esp + 0x50]
    WriteAIPlayerTarget_00451e05:
        FNSTSW ax
    WriteAIPlayerTarget_00451e07:
        SAHF
    WriteAIPlayerTarget_00451e08:
        JAE WriteAIPlayerTarget_004521a3
    WriteAIPlayerTarget_00451e0e:
        FLD dword ptr [esp + 0x50]
    WriteAIPlayerTarget_00451e12:
        FXCH st(1)
    WriteAIPlayerTarget_00451e14:
        FADD st(0), st(2)
    WriteAIPlayerTarget_00451e16:
        FCOM st(1)
    WriteAIPlayerTarget_00451e18:
        FNSTSW ax
    WriteAIPlayerTarget_00451e1a:
        SAHF
    WriteAIPlayerTarget_00451e1b:
        FXCH st(1)
    WriteAIPlayerTarget_00451e1d:
        JB WriteAIPlayerTarget_00451e12
    WriteAIPlayerTarget_00451e1f:
        FSTP st(2)
    WriteAIPlayerTarget_00451e21:
        FSTP st(1)
    WriteAIPlayerTarget_00451e23:
        JMP WriteAIPlayerTarget_00451e4b
    WriteAIPlayerTarget_00451e25:
        FLD dword ptr [ecx]
    WriteAIPlayerTarget_00451e27:
        FCOM st(1)
    WriteAIPlayerTarget_00451e29:
        FNSTSW ax
    WriteAIPlayerTarget_00451e2b:
        SAHF
    WriteAIPlayerTarget_00451e2c:
        JAE WriteAIPlayerTarget_00451e3a
    WriteAIPlayerTarget_00451e2e:
        FSTP st(1)
    WriteAIPlayerTarget_00451e30:
        FLD dword ptr [aiplayerLiteral_008fa208]
    WriteAIPlayerTarget_00451e36:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00451e38:
        JMP WriteAIPlayerTarget_00451e4b
    WriteAIPlayerTarget_00451e3a:
        FSTP st(0)
    WriteAIPlayerTarget_00451e3c:
        FLD dword ptr [esp + 0x50]
    WriteAIPlayerTarget_00451e40:
        FCOM st(1)
    WriteAIPlayerTarget_00451e42:
        FNSTSW ax
    WriteAIPlayerTarget_00451e44:
        SAHF
    WriteAIPlayerTarget_00451e45:
        JBE WriteAIPlayerTarget_00451e49
    WriteAIPlayerTarget_00451e47:
        FST st(1)
    WriteAIPlayerTarget_00451e49:
        FSTP st(0)
    WriteAIPlayerTarget_00451e4b:
        XOR edx, edx
    WriteAIPlayerTarget_00451e4d:
        MOV dword ptr [esp + 0x3c], edx
    WriteAIPlayerTarget_00451e51:
        MOV edx, dword ptr [ecx + 8]
    WriteAIPlayerTarget_00451e54:
        MOV dword ptr [esp + 0x44], edx
    WriteAIPlayerTarget_00451e58:
        DEC edx
    WriteAIPlayerTarget_00451e59:
        JE WriteAIPlayerTarget_00451e63
    WriteAIPlayerTarget_00451e5b:
        FCOM dword ptr [edi + 4]
    WriteAIPlayerTarget_00451e5e:
        FNSTSW ax
    WriteAIPlayerTarget_00451e60:
        SAHF
    WriteAIPlayerTarget_00451e61:
        JA WriteAIPlayerTarget_00451e6f
    WriteAIPlayerTarget_00451e63:
        FDIV dword ptr [edi]
    WriteAIPlayerTarget_00451e65:
        XOR edx, edx
    WriteAIPlayerTarget_00451e67:
        FSTP dword ptr [esp]
    WriteAIPlayerTarget_00451e6a:
        JMP WriteAIPlayerTarget_00451f28
    WriteAIPlayerTarget_00451e6f:
        MOV eax, dword ptr [esp + 0x44]
    WriteAIPlayerTarget_00451e73:
        LEA eax, [eax + eax - 2]
    WriteAIPlayerTarget_00451e77:
        ADD eax, eax
    WriteAIPlayerTarget_00451e79:
        ADD eax, eax
    WriteAIPlayerTarget_00451e7b:
        SUB eax, edx
    WriteAIPlayerTarget_00451e7d:
        FLD dword ptr [edi + eax*8 - 0x34]
    WriteAIPlayerTarget_00451e81:
        FCOM st(1)
    WriteAIPlayerTarget_00451e83:
        FNSTSW ax
    WriteAIPlayerTarget_00451e85:
        SAHF
    WriteAIPlayerTarget_00451e86:
        JBE WriteAIPlayerTarget_00451f12
    WriteAIPlayerTarget_00451e8c:
        FSTP st(0)
    WriteAIPlayerTarget_00451e8e:
        TEST edx, edx
    WriteAIPlayerTarget_00451e90:
        JL WriteAIPlayerTarget_00451ef7
    WriteAIPlayerTarget_00451e92:
        MOV dword ptr [esp + 0x34], ebx
    WriteAIPlayerTarget_00451e96:
        MOV esi, dword ptr [esp + 0x3c]
    WriteAIPlayerTarget_00451e9a:
        LEA ebp, [edx + esi]
    WriteAIPlayerTarget_00451e9d:
        MOV ebx, ebp
    WriteAIPlayerTarget_00451e9f:
        SHR ebx, 0x1f
    WriteAIPlayerTarget_00451ea2:
        ADD ebp, ebx
    WriteAIPlayerTarget_00451ea4:
        SAR ebp, 1
    WriteAIPlayerTarget_00451ea6:
        LEA ebx, [ebp + ebp]
    WriteAIPlayerTarget_00451eaa:
        ADD ebx, ebx
    WriteAIPlayerTarget_00451eac:
        ADD ebx, ebx
    WriteAIPlayerTarget_00451eae:
        SUB ebx, ebp
    WriteAIPlayerTarget_00451eb0:
        FLD dword ptr [edi + ebx*8 + 4]
    WriteAIPlayerTarget_00451eb4:
        CMP ebp, esi
    WriteAIPlayerTarget_00451eb6:
        JE WriteAIPlayerTarget_00452142
    WriteAIPlayerTarget_00451ebc:
        FCOM st(1)
    WriteAIPlayerTarget_00451ebe:
        FNSTSW ax
    WriteAIPlayerTarget_00451ec0:
        SAHF
    WriteAIPlayerTarget_00451ec1:
        JAE WriteAIPlayerTarget_00451ec9
    WriteAIPlayerTarget_00451ec3:
        FSTP st(0)
    WriteAIPlayerTarget_00451ec5:
        MOV esi, ebp
    WriteAIPlayerTarget_00451ec7:
        JMP WriteAIPlayerTarget_00451ee6
    WriteAIPlayerTarget_00451ec9:
        LEA edx, [ebp + ebp]
    WriteAIPlayerTarget_00451ecd:
        ADD edx, edx
    WriteAIPlayerTarget_00451ecf:
        ADD edx, edx
    WriteAIPlayerTarget_00451ed1:
        SUB edx, ebp
    WriteAIPlayerTarget_00451ed3:
        FXCH st(1)
    WriteAIPlayerTarget_00451ed5:
        FCOM dword ptr [edi + edx*8 - 0x34]
    WriteAIPlayerTarget_00451ed9:
        FNSTSW ax
    WriteAIPlayerTarget_00451edb:
        SAHF
    WriteAIPlayerTarget_00451edc:
        JAE WriteAIPlayerTarget_0045211e
    WriteAIPlayerTarget_00451ee2:
        FSTP st(1)
    WriteAIPlayerTarget_00451ee4:
        MOV edx, ebp
    WriteAIPlayerTarget_00451ee6:
        CMP esi, edx
    WriteAIPlayerTarget_00451ee8:
        JLE WriteAIPlayerTarget_00451e9a
    WriteAIPlayerTarget_00451eea:
        MOVZX esi, byte ptr [esp + 0x7c]
    WriteAIPlayerTarget_00451eef:
        MOV ebp, dword ptr [esp + 0x74]
    WriteAIPlayerTarget_00451ef3:
        MOV ebx, dword ptr [esp + 0x34]
    WriteAIPlayerTarget_00451ef7:
        LEA eax, [edx + edx]
    WriteAIPlayerTarget_00451efa:
        ADD eax, eax
    WriteAIPlayerTarget_00451efc:
        ADD eax, eax
    WriteAIPlayerTarget_00451efe:
        SUB eax, edx
    WriteAIPlayerTarget_00451f00:
        FSUB dword ptr [edi + eax*8 + 4]
    WriteAIPlayerTarget_00451f04:
        FDIV dword ptr [edi + eax*8]
    WriteAIPlayerTarget_00451f07:
        FADD dword ptr [aiplayerLiteral_008fa20c]
    WriteAIPlayerTarget_00451f0d:
        FSTP dword ptr [esp]
    WriteAIPlayerTarget_00451f10:
        JMP WriteAIPlayerTarget_00451f28
    WriteAIPlayerTarget_00451f12:
        MOV eax, dword ptr [esp + 0x44]
    WriteAIPlayerTarget_00451f16:
        LEA eax, [eax + eax - 2]
    WriteAIPlayerTarget_00451f1a:
        ADD eax, eax
    WriteAIPlayerTarget_00451f1c:
        ADD eax, eax
    WriteAIPlayerTarget_00451f1e:
        SUB eax, edx
    WriteAIPlayerTarget_00451f20:
        FSUBP st(1), st(0)
    WriteAIPlayerTarget_00451f22:
        FDIV dword ptr [edi + eax*8]
    WriteAIPlayerTarget_00451f25:
        FSTP dword ptr [esp]
    WriteAIPlayerTarget_00451f28:
        FXCH st(1)
    WriteAIPlayerTarget_00451f2a:
        FSTP dword ptr [esp + 0x58]
    WriteAIPlayerTarget_00451f2e:
        LEA edi, [edx + edx]
    WriteAIPlayerTarget_00451f31:
        ADD edi, edi
    WriteAIPlayerTarget_00451f33:
        ADD edi, edi
    WriteAIPlayerTarget_00451f35:
        SUB edi, edx
    WriteAIPlayerTarget_00451f37:
        MOV edx, dword ptr [ecx + 0xc]
    WriteAIPlayerTarget_00451f3a:
        FLD dword ptr [edx + edi*8 + 0x2c]
    WriteAIPlayerTarget_00451f3e:
        FMUL dword ptr [aiplayerLiteral_008fa210]
    WriteAIPlayerTarget_00451f44:
        FLD dword ptr [edx + edi*8 + 0x30]
    WriteAIPlayerTarget_00451f48:
        FMUL dword ptr [aiplayerLiteral_008fa210]
    WriteAIPlayerTarget_00451f4e:
        FLD dword ptr [edx + edi*8 + 0x34]
    WriteAIPlayerTarget_00451f52:
        FMUL dword ptr [aiplayerLiteral_008fa210]
    WriteAIPlayerTarget_00451f58:
        FXCH st(2)
    WriteAIPlayerTarget_00451f5a:
        FMUL dword ptr [esp]
    WriteAIPlayerTarget_00451f5d:
        FXCH st(1)
    WriteAIPlayerTarget_00451f5f:
        FMUL dword ptr [esp]
    WriteAIPlayerTarget_00451f62:
        FXCH st(2)
    WriteAIPlayerTarget_00451f64:
        FMUL dword ptr [esp]
    WriteAIPlayerTarget_00451f67:
        FLD dword ptr [edx + edi*8 + 0x20]
    WriteAIPlayerTarget_00451f6b:
        FMUL dword ptr [aiplayerLiteral_008fa214]
    WriteAIPlayerTarget_00451f71:
        FADDP st(2), st(0)
    WriteAIPlayerTarget_00451f73:
        FLD dword ptr [edx + edi*8 + 0x24]
    WriteAIPlayerTarget_00451f77:
        FMUL dword ptr [aiplayerLiteral_008fa214]
    WriteAIPlayerTarget_00451f7d:
        FLD dword ptr [edx + edi*8 + 0x28]
    WriteAIPlayerTarget_00451f81:
        FXCH st(1)
    WriteAIPlayerTarget_00451f83:
        FADDP st(4), st(0)
    WriteAIPlayerTarget_00451f85:
        FMUL dword ptr [aiplayerLiteral_008fa214]
    WriteAIPlayerTarget_00451f8b:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00451f8d:
        FXCH st(1)
    WriteAIPlayerTarget_00451f8f:
        FMUL dword ptr [esp]
    WriteAIPlayerTarget_00451f92:
        FXCH st(2)
    WriteAIPlayerTarget_00451f94:
        FMUL dword ptr [esp]
    WriteAIPlayerTarget_00451f97:
        FXCH st(1)
    WriteAIPlayerTarget_00451f99:
        FMUL dword ptr [esp]
    WriteAIPlayerTarget_00451f9c:
        FXCH st(2)
    WriteAIPlayerTarget_00451f9e:
        FADD dword ptr [edx + edi*8 + 0x14]
    WriteAIPlayerTarget_00451fa2:
        FST dword ptr [esp + 0x48]
    WriteAIPlayerTarget_00451fa6:
        FXCH st(1)
    WriteAIPlayerTarget_00451fa8:
        FADD dword ptr [edx + edi*8 + 0x18]
    WriteAIPlayerTarget_00451fac:
        FST dword ptr [esp + 0x5c]
    WriteAIPlayerTarget_00451fb0:
        FXCH st(2)
    WriteAIPlayerTarget_00451fb2:
        FADD dword ptr [edx + edi*8 + 0x1c]
    WriteAIPlayerTarget_00451fb6:
        FST dword ptr [esp + 0x4c]
    WriteAIPlayerTarget_00451fba:
        FLD st(0)
    WriteAIPlayerTarget_00451fbc:
        FLD dword ptr [esp + 0x50]
    WriteAIPlayerTarget_00451fc0:
        FLD st(0)
    WriteAIPlayerTarget_00451fc2:
        FMULP st(5), st(0)
    WriteAIPlayerTarget_00451fc4:
        FXCH st(1)
    WriteAIPlayerTarget_00451fc6:
        FSUBR st(0), st(4)
    WriteAIPlayerTarget_00451fc8:
        FLD st(1)
    WriteAIPlayerTarget_00451fca:
        FMUL st(0), st(4)
    WriteAIPlayerTarget_00451fcc:
        FLD st(2)
    WriteAIPlayerTarget_00451fce:
        FMULP st(4), st(0)
    WriteAIPlayerTarget_00451fd0:
        FADDP st(3), st(0)
    WriteAIPlayerTarget_00451fd2:
        FXCH st(3)
    WriteAIPlayerTarget_00451fd4:
        FSUBRP st(4), st(0)
    WriteAIPlayerTarget_00451fd6:
        FLD st(2)
    WriteAIPlayerTarget_00451fd8:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00451fda:
        FLD st(2)
    WriteAIPlayerTarget_00451fdc:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00451fde:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00451fe0:
        FLD st(4)
    WriteAIPlayerTarget_00451fe2:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00451fe4:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00451fe6:
        FSQRT
    WriteAIPlayerTarget_00451fe8:
        FCOM st(1)
    WriteAIPlayerTarget_00451fea:
        FXCH st(1)
    WriteAIPlayerTarget_00451fec:
        FSTP st(0)
    WriteAIPlayerTarget_00451fee:
        FNSTSW ax
    WriteAIPlayerTarget_00451ff0:
        SAHF
    WriteAIPlayerTarget_00451ff1:
        FSTP dword ptr [esp + 0x38]
    WriteAIPlayerTarget_00451ff5:
        FLD dword ptr [esp + 0x5c]
    WriteAIPlayerTarget_00451ff9:
        FLD dword ptr [esp + 0x58]
    WriteAIPlayerTarget_00451ffd:
        JE WriteAIPlayerTarget_0045217f
    WriteAIPlayerTarget_00452003:
        FLD dword ptr [esp + 0x38]
    WriteAIPlayerTarget_00452007:
        FDIV st(4), st(0)
    WriteAIPlayerTarget_00452009:
        FDIV st(3), st(0)
    WriteAIPlayerTarget_0045200b:
        FDIVP st(5), st(0)
    WriteAIPlayerTarget_0045200d:
        FLD dword ptr [esp + 0x78]
    WriteAIPlayerTarget_00452011:
        FMUL st(4), st(0)
    WriteAIPlayerTarget_00452013:
        FMUL st(3), st(0)
    WriteAIPlayerTarget_00452015:
        FMULP st(5), st(0)
    WriteAIPlayerTarget_00452017:
        FXCH st(3)
    WriteAIPlayerTarget_00452019:
        FADDP st(5), st(0)
    WriteAIPlayerTarget_0045201b:
        FXCH st(1)
    WriteAIPlayerTarget_0045201d:
        FADDP st(2), st(0)
    WriteAIPlayerTarget_0045201f:
        FLD dword ptr [esp + 0x40]
    WriteAIPlayerTarget_00452023:
        FADDP st(3), st(0)
    WriteAIPlayerTarget_00452025:
        TEST esi, esi
    WriteAIPlayerTarget_00452027:
        FXCH st(2)
    WriteAIPlayerTarget_00452029:
        FST dword ptr [esp + 0x40]
    WriteAIPlayerTarget_0045202d:
        FXCH st(3)
    WriteAIPlayerTarget_0045202f:
        FST dword ptr [ebp]
    WriteAIPlayerTarget_00452032:
        FXCH st(1)
    WriteAIPlayerTarget_00452034:
        FST dword ptr [ebp + 4]
    WriteAIPlayerTarget_00452037:
        FXCH st(3)
    WriteAIPlayerTarget_00452039:
        FSTP dword ptr [ebp + 8]
    WriteAIPlayerTarget_0045203c:
        JNE WriteAIPlayerTarget_00452049
    WriteAIPlayerTarget_0045203e:
        FSTP st(2)
    WriteAIPlayerTarget_00452040:
        FSTP st(1)
    WriteAIPlayerTarget_00452042:
        FSTP st(0)
    WriteAIPlayerTarget_00452044:
        JMP WriteAIPlayerTarget_00451bad
    WriteAIPlayerTarget_00452049:
        FLD dword ptr [ebx + 0x88]
    WriteAIPlayerTarget_0045204f:
        FADD dword ptr [esp + 0x54]
    WriteAIPlayerTarget_00452053:
        FCOM dword ptr [esp + 0x50]
    WriteAIPlayerTarget_00452057:
        FNSTSW ax
    WriteAIPlayerTarget_00452059:
        SAHF
    WriteAIPlayerTarget_0045205a:
        JB WriteAIPlayerTarget_00452069
    WriteAIPlayerTarget_0045205c:
        FSTP st(3)
    WriteAIPlayerTarget_0045205e:
        FSTP st(2)
    WriteAIPlayerTarget_00452060:
        FSTP st(1)
    WriteAIPlayerTarget_00452062:
        FSTP st(0)
    WriteAIPlayerTarget_00452064:
        JMP WriteAIPlayerTarget_00451bad
    WriteAIPlayerTarget_00452069:
        FLD dword ptr [esp + 0x48]
    WriteAIPlayerTarget_0045206d:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_0045206f:
        FLD st(3)
    WriteAIPlayerTarget_00452071:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_00452073:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_00452075:
        FLD dword ptr [esp + 0x4c]
    WriteAIPlayerTarget_00452079:
        FMUL st(0), st(0)
    WriteAIPlayerTarget_0045207b:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_0045207d:
        FSQRT
    WriteAIPlayerTarget_0045207f:
        FCOM dword ptr [esp + 0x50]
    WriteAIPlayerTarget_00452083:
        FNSTSW ax
    WriteAIPlayerTarget_00452085:
        SAHF
    WriteAIPlayerTarget_00452086:
        JE WriteAIPlayerTarget_0045216c
    WriteAIPlayerTarget_0045208c:
        FLD dword ptr [esp + 0x48]
    WriteAIPlayerTarget_00452090:
        FDIV st(0), st(1)
    WriteAIPlayerTarget_00452092:
        FXCH st(1)
    WriteAIPlayerTarget_00452094:
        FDIV st(4), st(0)
    WriteAIPlayerTarget_00452096:
        FXCH st(1)
    WriteAIPlayerTarget_00452098:
        FSTP dword ptr [esp + 0x50]
    WriteAIPlayerTarget_0045209c:
        FLD dword ptr [esp + 0x4c]
    WriteAIPlayerTarget_004520a0:
        FDIVRP st(1), st(0)
    WriteAIPlayerTarget_004520a2:
        FSTP dword ptr [esp + 0x4c]
    WriteAIPlayerTarget_004520a6:
        FLD dword ptr [esp + 0x50]
    WriteAIPlayerTarget_004520aa:
        FMUL st(0), st(1)
    WriteAIPlayerTarget_004520ac:
        FXCH st(1)
    WriteAIPlayerTarget_004520ae:
        FMUL st(3), st(0)
    WriteAIPlayerTarget_004520b0:
        FLD dword ptr [esp + 0x4c]
    WriteAIPlayerTarget_004520b4:
        FMULP st(1), st(0)
    WriteAIPlayerTarget_004520b6:
        FXCH st(2)
    WriteAIPlayerTarget_004520b8:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_004520ba:
        FSTP dword ptr [ebp]
    WriteAIPlayerTarget_004520bd:
        FXCH st(2)
    WriteAIPlayerTarget_004520bf:
        FADDP st(1), st(0)
    WriteAIPlayerTarget_004520c1:
        FSTP dword ptr [ebp + 4]
    WriteAIPlayerTarget_004520c4:
        FADD dword ptr [esp + 0x40]
    WriteAIPlayerTarget_004520c8:
        FSTP dword ptr [ebp + 8]
    WriteAIPlayerTarget_004520cb:
        JMP WriteAIPlayerTarget_00451bad
    WriteAIPlayerTarget_004520d0:
        MOV eax, ebx
    WriteAIPlayerTarget_004520d2:
        MOV edx, ebp
    WriteAIPlayerTarget_004520d4:
        MOVZX esi, byte ptr [esp + 0x7c]
    WriteAIPlayerTarget_004520d9:
        MOV ebp, dword ptr [esp + 0x74]
    WriteAIPlayerTarget_004520dd:
        MOV ebx, dword ptr [esp + 0x34]
    WriteAIPlayerTarget_004520e1:
        FSUBRP st(1), st(0)
    WriteAIPlayerTarget_004520e3:
        FDIV dword ptr [eax]
    WriteAIPlayerTarget_004520e5:
        FADD dword ptr [aiplayerLiteral_008fa20c]
    WriteAIPlayerTarget_004520eb:
        FSTP dword ptr [esp + 4]
    WriteAIPlayerTarget_004520ef:
        JMP WriteAIPlayerTarget_00451d77
    WriteAIPlayerTarget_004520f4:
        MOV dword ptr [esp + 0x3c], esi
    WriteAIPlayerTarget_004520f8:
        MOV eax, ebx
    WriteAIPlayerTarget_004520fa:
        MOVZX esi, byte ptr [esp + 0x7c]
    WriteAIPlayerTarget_004520ff:
        MOV ebp, dword ptr [esp + 0x74]
    WriteAIPlayerTarget_00452103:
        MOV ebx, dword ptr [esp + 0x34]
    WriteAIPlayerTarget_00452107:
        FSUBP st(1), st(0)
    WriteAIPlayerTarget_00452109:
        FDIV dword ptr [eax]
    WriteAIPlayerTarget_0045210b:
        MOV edx, dword ptr [esp + 0x3c]
    WriteAIPlayerTarget_0045210f:
        FADD dword ptr [aiplayerLiteral_008fa20c]
    WriteAIPlayerTarget_00452115:
        FSTP dword ptr [esp + 4]
    WriteAIPlayerTarget_00452119:
        JMP WriteAIPlayerTarget_00451d77
    WriteAIPlayerTarget_0045211e:
        MOV eax, ebx
    WriteAIPlayerTarget_00452120:
        MOV edx, ebp
    WriteAIPlayerTarget_00452122:
        MOVZX esi, byte ptr [esp + 0x7c]
    WriteAIPlayerTarget_00452127:
        MOV ebp, dword ptr [esp + 0x74]
    WriteAIPlayerTarget_0045212b:
        MOV ebx, dword ptr [esp + 0x34]
    WriteAIPlayerTarget_0045212f:
        FSUBRP st(1), st(0)
    WriteAIPlayerTarget_00452131:
        FDIV dword ptr [edi + eax*8]
    WriteAIPlayerTarget_00452134:
        FADD dword ptr [aiplayerLiteral_008fa20c]
    WriteAIPlayerTarget_0045213a:
        FSTP dword ptr [esp]
    WriteAIPlayerTarget_0045213d:
        JMP WriteAIPlayerTarget_00451f28
    WriteAIPlayerTarget_00452142:
        MOV dword ptr [esp + 0x3c], esi
    WriteAIPlayerTarget_00452146:
        MOV eax, ebx
    WriteAIPlayerTarget_00452148:
        MOVZX esi, byte ptr [esp + 0x7c]
    WriteAIPlayerTarget_0045214d:
        MOV ebp, dword ptr [esp + 0x74]
    WriteAIPlayerTarget_00452151:
        MOV ebx, dword ptr [esp + 0x34]
    WriteAIPlayerTarget_00452155:
        FSUBP st(1), st(0)
    WriteAIPlayerTarget_00452157:
        FDIV dword ptr [edi + eax*8]
    WriteAIPlayerTarget_0045215a:
        MOV edx, dword ptr [esp + 0x3c]
    WriteAIPlayerTarget_0045215e:
        FADD dword ptr [aiplayerLiteral_008fa20c]
    WriteAIPlayerTarget_00452164:
        FSTP dword ptr [esp]
    WriteAIPlayerTarget_00452167:
        JMP WriteAIPlayerTarget_00451f28
    WriteAIPlayerTarget_0045216c:
        FSTP st(0)
    WriteAIPlayerTarget_0045216e:
        FSTP st(2)
    WriteAIPlayerTarget_00452170:
        FLD dword ptr [esp + 0x50]
    WriteAIPlayerTarget_00452174:
        FST dword ptr [esp + 0x4c]
    WriteAIPlayerTarget_00452178:
        FXCH st(2)
    WriteAIPlayerTarget_0045217a:
        JMP WriteAIPlayerTarget_004520a6
    WriteAIPlayerTarget_0045217f:
        FSTP st(3)
    WriteAIPlayerTarget_00452181:
        FSTP st(1)
    WriteAIPlayerTarget_00452183:
        FSTP st(2)
    WriteAIPlayerTarget_00452185:
        FLD dword ptr [esp + 0x50]
    WriteAIPlayerTarget_00452189:
        FLD st(0)
    WriteAIPlayerTarget_0045218b:
        FLD st(1)
    WriteAIPlayerTarget_0045218d:
        FXCH st(3)
    WriteAIPlayerTarget_0045218f:
        FXCH st(1)
    WriteAIPlayerTarget_00452191:
        FXCH st(2)
    WriteAIPlayerTarget_00452193:
        FXCH st(4)
    WriteAIPlayerTarget_00452195:
        FXCH st(1)
    WriteAIPlayerTarget_00452197:
        JMP WriteAIPlayerTarget_0045200d
    WriteAIPlayerTarget_0045219c:
        FSTP st(0)
    WriteAIPlayerTarget_0045219e:
        JMP WriteAIPlayerTarget_00451c88
    WriteAIPlayerTarget_004521a3:
        FSTP st(1)
    WriteAIPlayerTarget_004521a5:
        JMP WriteAIPlayerTarget_00451e4b
    }
}
void __fastcall UpdateAIPlayerRoadParameter(NativeAIPlayer* player, void*, const NativeScoreVector* point) {
    auto& car = player->base;
    if (car.roadIndex) {
        car.roadPosition = aiRoadParameter(aiRoadRegistry(), nullptr, point, car.roadIndex);
        if (aiTrackLength(aiRoadRegistry(), nullptr, car.roadIndex) - 4.0 > car.roadPosition) return;
        car.roadIndex = 0;
    }
    car.roadPosition = car.roadPosition90;
}
static float roadParameterOf(NativeGameCarPlayer* car) {
    return car->methods->roadParameter(reinterpret_cast<NativeScoreModifierOwner*>(car));
}

static int roadIndexOf(NativeGameCarPlayer* car) {
    return car->methods->roadId(reinterpret_cast<NativeScoreModifierOwner*>(car));
}

void __fastcall UpdateGameCarPlayerRoadRange(NativeGameCarPlayer* car, void*) {
    auto contains = [car](const NativeScoreRoadConnection& range) {
        return range.roadIndex == car->roadIndex && range.mainStart <= car->roadPosition90 &&
            car->roadPosition90 <= range.mainEnd;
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
    float left, right;
    std::memcpy(&left, &other->word0c, sizeof(left));
    std::memcpy(&right, &car->word0c, sizeof(right));
    *across = left - right;
    return 1;
}

float __fastcall AIPlayerPathClearance(NativeAIPlayer* player, void*) {
    float lateral, distance;
    if (!(ChooseAIPathPlannerTarget(player->planner, nullptr, &lateral, &distance) & 0xff)) return 0;
    const auto& car = player->base;
    if (car.path) {
        NativeCarPathWidth bounds;
        WriteGameCarPathWidth(car.path, nullptr, &bounds, car.roadSegment, car.pathParameter);
        float width;
        std::memcpy(&width, car.vehicle->unknown2e1 + 3, sizeof(width));
        if (lateral < bounds.first) lateral = float(double(bounds.first) + 0.2f + width);
        else if (lateral > bounds.second) lateral = float(double(bounds.second) - 0.2f - width);
    } else {
        // The registry updates its current curve sample even when no clipping is needed.
        aiRoadCurve(aiRoadRegistry(), nullptr, car.roadPosition, car.roadIndex);
    }
    return distance >= 0 && distance <= player->maximumObstacleDistance ? lateral : 0.0f;
}
__declspec(naked) std::uint32_t __fastcall IsAIPlayerFeaturedRace() { //004529f0
    __asm {
    IsAIPlayerFeaturedRace_004529f0:
        PUSH ebx
    IsAIPlayerFeaturedRace_004529f1:
        CALL aiRaceRegistry
    IsAIPlayerFeaturedRace_004529f6:
        PUSH dword ptr [eax + 0x18]
    IsAIPlayerFeaturedRace_004529f9:
        MOV ecx, eax
    IsAIPlayerFeaturedRace_004529fb:
        CALL aiRaceGroup
    IsAIPlayerFeaturedRace_00452a00:
        MOV ebx, eax
    IsAIPlayerFeaturedRace_00452a02:
        TEST ebx, ebx
    IsAIPlayerFeaturedRace_00452a04:
        JE IsAIPlayerFeaturedRace_00452a3a
    IsAIPlayerFeaturedRace_00452a06:
        MOVZX edx, byte ptr [ebx]
    IsAIPlayerFeaturedRace_00452a09:
        TEST edx, edx
    IsAIPlayerFeaturedRace_00452a0b:
        JE IsAIPlayerFeaturedRace_00452a14
    IsAIPlayerFeaturedRace_00452a0d:
        MOV eax, 1
    IsAIPlayerFeaturedRace_00452a12:
        POP ebx
    IsAIPlayerFeaturedRace_00452a13:
        RET
    IsAIPlayerFeaturedRace_00452a14:
        PUSH dword ptr [ebx + 0x8c]
    IsAIPlayerFeaturedRace_00452a1a:
        MOV ecx, ebx
    IsAIPlayerFeaturedRace_00452a1c:
        CALL aiGroupRace
    IsAIPlayerFeaturedRace_00452a21:
        TEST eax, eax
    IsAIPlayerFeaturedRace_00452a23:
        JE IsAIPlayerFeaturedRace_00452a3a
    IsAIPlayerFeaturedRace_00452a25:
        PUSH dword ptr [ebx + 0x8c]
    IsAIPlayerFeaturedRace_00452a2b:
        MOV ecx, ebx
    IsAIPlayerFeaturedRace_00452a2d:
        CALL aiGroupRace
    IsAIPlayerFeaturedRace_00452a32:
        MOVZX eax, byte ptr [eax + 9]
    IsAIPlayerFeaturedRace_00452a36:
        TEST eax, eax
    IsAIPlayerFeaturedRace_00452a38:
        JNE IsAIPlayerFeaturedRace_00452a0d
    IsAIPlayerFeaturedRace_00452a3a:
        XOR eax, eax
    IsAIPlayerFeaturedRace_00452a3c:
        POP ebx
    IsAIPlayerFeaturedRace_00452a3d:
        RET
    }
}
__declspec(naked) std::uint32_t __fastcall CanAIPlayerUseStyle(NativeAIPlayer*, void*) { //00452a40
    __asm {
    CanAIPlayerUseStyle_00452a40:
        MOV eax, dword ptr [ecx + 0x10c]
    CanAIPlayerUseStyle_00452a46:
        CMP eax, 1
    CanAIPlayerUseStyle_00452a49:
        JE CanAIPlayerUseStyle_00452a51
    CanAIPlayerUseStyle_00452a4b:
        MOV eax, 1
    CanAIPlayerUseStyle_00452a50:
        RET
    CanAIPlayerUseStyle_00452a51:
        FLD dword ptr [ecx + 0xd8]
    CanAIPlayerUseStyle_00452a57:
        FCOMP dword ptr [aiplayerLiteral_008fa22c]
    CanAIPlayerUseStyle_00452a5d:
        FNSTSW ax
    CanAIPlayerUseStyle_00452a5f:
        SAHF
    CanAIPlayerUseStyle_00452a60:
        JA CanAIPlayerUseStyle_00452a4b
    CanAIPlayerUseStyle_00452a62:
        XOR eax, eax
    CanAIPlayerUseStyle_00452a64:
        RET
    }
}
float __fastcall EvaluatePhysicalVehicleTorque(NativeScoreVehicle* car, void*, float rpm) {
    return PhysicalVehicleTorque(car, nullptr, rpm);
}
__declspec(naked) NativeAIRoadCurveSample* __fastcall aiRoadCurve(NativeScoreRoadRegistry*, void*, float, std::int32_t) { //00456c38
    __asm {
    aiRoadCurve_00456c38:
        PUSH esi
    aiRoadCurve_00456c39:
        SUB esp, 0xc
    aiRoadCurve_00456c3c:
        MOV esi, ecx
    aiRoadCurve_00456c3e:
        PUSH dword ptr [esp + 0x18]
    aiRoadCurve_00456c42:
        MOV ecx, esi
    aiRoadCurve_00456c44:
        CALL aiGetRoad
    aiRoadCurve_00456c49:
        TEST eax, eax
    aiRoadCurve_00456c4b:
        JE aiRoadCurve_00456c7d
    aiRoadCurve_00456c4d:
        CMP dword ptr [eax + 4], 0
    aiRoadCurve_00456c51:
        JE aiRoadCurve_00456c7d
    aiRoadCurve_00456c53:
        FLD dword ptr [aiplayerLiteral_008fa350]
    aiRoadCurve_00456c59:
        FADD dword ptr [esp + 0x14]
    aiRoadCurve_00456c5d:
        FSTP dword ptr [esp + 8]
    aiRoadCurve_00456c61:
        FLD dword ptr [esp + 8]
    aiRoadCurve_00456c65:
        FISTP dword ptr [esp]
    aiRoadCurve_00456c68:
        MOV edx, dword ptr [esp]
    aiRoadCurve_00456c6b:
        ADD edx, edx
    aiRoadCurve_00456c6d:
        ADD edx, edx
    aiRoadCurve_00456c6f:
        ADD edx, edx
    aiRoadCurve_00456c71:
        ADD edx, dword ptr [eax + 8]
    aiRoadCurve_00456c74:
        MOV eax, edx
    aiRoadCurve_00456c76:
        ADD esp, 0xc
    aiRoadCurve_00456c79:
        POP esi
    aiRoadCurve_00456c7a:
        RET 8
    aiRoadCurve_00456c7d:
        ADD esi, 0x34
    aiRoadCurve_00456c80:
        MOV eax, esi
    aiRoadCurve_00456c82:
        ADD esp, 0xc
    aiRoadCurve_00456c85:
        POP esi
    aiRoadCurve_00456c86:
        RET 8
    }
}
std::int32_t __fastcall aiFindOptionalRoad(NativeScoreRoadRegistry* registry, void*, float position) {
    // Road zero is the main route. Side roads can run in either direction.
    const auto index = position >= -2147483648.0f && position < 2147483648.0f
        ? static_cast<int>(position) : (std::numeric_limits<int>::min)();
    for (int i = 1; i < registry->roads.count; ++i) {
        const auto& road = *registry->roads.entries[i];
        const int start = road.selectAreaStart, end = road.selectAreaEnd;
        if ((index >= start && index <= end) || (index >= end && index <= start)) return i;
    }
    return -1;
}
// END AI PLAYER SOURCE KERNELS
}
