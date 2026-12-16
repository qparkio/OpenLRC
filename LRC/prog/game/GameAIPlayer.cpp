#include "GameAIPlayer.h"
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
    NativeScorePlayer* target;
    std::memcpy(&target, value->preserved154 + 0x14, 4); //player+168
    if (!target) std::memcpy(&target, value->preserved154, 4); //fallback+154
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
                NativeCarPlayerRoadRange* first;
                NativeCarPlayerRoadRange* second;
                std::memcpy(&first, reinterpret_cast<const std::uint8_t*>(ownRange) + 0x14 + index * 4, 4);
                std::memcpy(&second, reinterpret_cast<const std::uint8_t*>(ownRange) + 0x1c + index * 4, 4);
                if (targetRange == first || targetRange == second) {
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
const std::uint32_t aiplayerLiteral_008fa1ec = 0x00000000u;
const std::uint32_t aiplayerLiteral_008fa1f0 = 0x38000000u;
const std::uint32_t aiplayerLiteral_008fa1f4 = 0x3f800000u;
const std::uint32_t aiplayerLiteral_008fa200 = 0x00000000u;
const std::uint32_t aiplayerLiteral_008fa204 = 0x00000000u;
const std::uint32_t aiplayerLiteral_008fa208 = 0xb8d1b717u;
const std::uint32_t aiplayerLiteral_008fa20c = 0x3f800000u;
const std::uint32_t aiplayerLiteral_008fa210 = 0x40400000u;
const std::uint32_t aiplayerLiteral_008fa214 = 0x40000000u;
const std::uint32_t aiplayerLiteral_008fa218 = 0xc0800000u;
const std::uint32_t aiplayerLiteral_008fa220 = 0x3e4ccccdu;
const std::uint32_t aiplayerLiteral_008fa21c = 0xbe4ccccdu;
const std::uint32_t aiplayerLiteral_008fa224 = 0x00000000u;
const std::uint32_t aiplayerLiteral_008fa228 = 0x00000000u;
const std::uint32_t aiplayerLiteral_008fa22c = 0x3f19999au;
const std::uint32_t aiplayerLiteral_008faf20 = 0x3f800000u;
const std::uint32_t aiplayerLiteral_008faf24 = 0x00000000u;
const std::uint32_t aiplayerLiteral_008fa350 = 0xbf000000u;
const char aiplayerString_009c5cc0[] = "\x66\x69\x78\x65\x64\x5f\x74\x61\x72\x67\x5f\x64\x69\x73\x74";
const char aiplayerString_009c5cd0[] = "\x76\x65\x6c\x5f\x74\x61\x72\x67\x5f\x64\x69\x73\x74";
const char aiplayerString_009c5ce0[] = "\x6f\x62\x73\x74\x61\x63\x6c\x65\x5f\x6d\x61\x78\x5f\x64\x69\x73\x74";
const char aiplayerString_009c5cf4[] = "\x72\x61\x6e\x64\x6f\x6d\x5f\x74\x61\x72\x67\x5f\x66\x70\x5f\x63\x68\x61\x6e\x67\x65";
const char aiplayerString_009c5d0c[] = "\x6f\x70\x74\x69\x6f\x6e\x61\x6c\x5f\x73\x65\x6c\x65\x63\x74\x5f\x63\x6f\x65\x66\x66";
void __fastcall LoadAIPlayerParameters(NativeAIPlayer*, void*, const foundation::IniReader*);
void __fastcall AdvanceAIPlayer(NativeAIPlayer*, void*, float);
void __fastcall ApplyAIPlayerControls(NativeAIPlayer*, void*, float);
void __fastcall UpdateAIPlayerSteering(NativeAIPlayer*, void*, const NativeScoreTransform*, float);
NativeScoreVector* __fastcall WriteAIPlayerTarget(NativeAIPlayer*, void*, NativeScoreVector*, std::uint8_t, std::uint8_t);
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
__declspec(naked) void __fastcall LoadAIPlayerParameters(NativeAIPlayer*, void*, const foundation::IniReader*) { //004515ac
    __asm {
    LoadAIPlayerParameters_004515ac:
        PUSH ebp
    LoadAIPlayerParameters_004515ad:
        PUSH ebx
    LoadAIPlayerParameters_004515ae:
        SUB esp, 8
    LoadAIPlayerParameters_004515b1:
        MOV ebp, ecx
    LoadAIPlayerParameters_004515b3:
        MOV ebx, dword ptr [esp + 0x14]
    LoadAIPlayerParameters_004515b7:
        MOV ecx, ebx
    LoadAIPlayerParameters_004515b9:
        PUSH 0x40c00000
    LoadAIPlayerParameters_004515be:
        PUSH OFFSET aiplayerString_009c5cc0
    LoadAIPlayerParameters_004515c3:
        CALL aiIniReal
    LoadAIPlayerParameters_004515c8:
        FSTP dword ptr [ebp + 0x110]
    LoadAIPlayerParameters_004515ce:
        MOV ecx, ebx
    LoadAIPlayerParameters_004515d0:
        PUSH 0x3dcccccd
    LoadAIPlayerParameters_004515d5:
        PUSH OFFSET aiplayerString_009c5cd0
    LoadAIPlayerParameters_004515da:
        CALL aiIniReal
    LoadAIPlayerParameters_004515df:
        FSTP dword ptr [ebp + 0x114]
    LoadAIPlayerParameters_004515e5:
        MOV ecx, ebx
    LoadAIPlayerParameters_004515e7:
        PUSH 0x42200000
    LoadAIPlayerParameters_004515ec:
        PUSH OFFSET aiplayerString_009c5ce0
    LoadAIPlayerParameters_004515f1:
        CALL aiIniReal
    LoadAIPlayerParameters_004515f6:
        FSTP dword ptr [ebp + 0x118]
    LoadAIPlayerParameters_004515fc:
        MOV ecx, ebx
    LoadAIPlayerParameters_004515fe:
        PUSH 0
    LoadAIPlayerParameters_00451600:
        PUSH OFFSET aiplayerString_009c5cf4
    LoadAIPlayerParameters_00451605:
        CALL aiIniReal
    LoadAIPlayerParameters_0045160a:
        FCOM dword ptr [aiplayerLiteral_008fa1ec]
    LoadAIPlayerParameters_00451610:
        FNSTSW ax
    LoadAIPlayerParameters_00451612:
        SAHF
    LoadAIPlayerParameters_00451613:
        JBE LoadAIPlayerParameters_00451666
    LoadAIPlayerParameters_00451615:
        PUSH eax
        MOV eax, dword ptr [aiRandomWord]
        IMUL edx, dword ptr [eax], 0x41c64e6d
        POP eax
    LoadAIPlayerParameters_0045161f:
        ADD edx, 0x3039
    LoadAIPlayerParameters_00451625:
        PUSH eax
        MOV eax, dword ptr [aiRandomWord]
        MOV dword ptr [eax], edx
        POP eax
    LoadAIPlayerParameters_0045162b:
        SHR edx, 0x10
    LoadAIPlayerParameters_0045162e:
        AND edx, 0x7fff
    LoadAIPlayerParameters_00451634:
        LEA eax, [edx + edx - 0x8000]
    LoadAIPlayerParameters_0045163b:
        MOV dword ptr [esp], eax
    LoadAIPlayerParameters_0045163e:
        FILD dword ptr [esp]
    LoadAIPlayerParameters_00451641:
        FMUL dword ptr [aiplayerLiteral_008fa1f0]
    LoadAIPlayerParameters_00451647:
        FMULP st(1), st(0)
    LoadAIPlayerParameters_00451649:
        FADD dword ptr [ebp + 0x110]
    LoadAIPlayerParameters_0045164f:
        FLD dword ptr [aiplayerLiteral_008fa1f4]
    LoadAIPlayerParameters_00451655:
        FCOM st(1)
    LoadAIPlayerParameters_00451657:
        FNSTSW ax
    LoadAIPlayerParameters_00451659:
        SAHF
    LoadAIPlayerParameters_0045165a:
        JBE LoadAIPlayerParameters_0045165e
    LoadAIPlayerParameters_0045165c:
        FST st(1)
    LoadAIPlayerParameters_0045165e:
        FSTP st(0)
    LoadAIPlayerParameters_00451660:
        FST dword ptr [ebp + 0x110]
    LoadAIPlayerParameters_00451666:
        FSTP st(0)
    LoadAIPlayerParameters_00451668:
        PUSH 0x42480000
    LoadAIPlayerParameters_0045166d:
        MOV ecx, ebx
    LoadAIPlayerParameters_0045166f:
        PUSH OFFSET aiplayerString_009c5d0c
    LoadAIPlayerParameters_00451674:
        CALL aiIniReal
    LoadAIPlayerParameters_00451679:
        FSTP dword ptr [ebp + 0x11c]
    LoadAIPlayerParameters_0045167f:
        ADD esp, 8
    LoadAIPlayerParameters_00451682:
        POP ebx
    LoadAIPlayerParameters_00451683:
        POP ebp
    LoadAIPlayerParameters_00451684:
        RET 4
    }
}
__declspec(naked) void __fastcall AdvanceAIPlayer(NativeAIPlayer*, void*, float) { //00451688
    __asm {
    AdvanceAIPlayer_00451688:
        PUSH edi
    AdvanceAIPlayer_00451689:
        PUSH esi
    AdvanceAIPlayer_0045168a:
        MOV edi, ecx
    AdvanceAIPlayer_0045168c:
        MOV eax, dword ptr [edi + 8]
    AdvanceAIPlayer_0045168f:
        MOVZX edx, byte ptr [eax + 0x90]
    AdvanceAIPlayer_00451696:
        TEST edx, edx
    AdvanceAIPlayer_00451698:
        JE AdvanceAIPlayer_004517d0
    AdvanceAIPlayer_0045169e:
        MOVZX eax, byte ptr [edi + 0x108]
    AdvanceAIPlayer_004516a5:
        TEST eax, eax
    AdvanceAIPlayer_004516a7:
        JNE AdvanceAIPlayer_004516b0
    AdvanceAIPlayer_004516a9:
        MOV eax, dword ptr [edi]
    AdvanceAIPlayer_004516ab:
        MOV ecx, edi
    AdvanceAIPlayer_004516ad:
        CALL dword ptr [eax + 0x18]
    AdvanceAIPlayer_004516b0:
        MOVZX eax, byte ptr [edi + 0x10]
    AdvanceAIPlayer_004516b4:
        TEST eax, eax
    AdvanceAIPlayer_004516b6:
        JE AdvanceAIPlayer_004516d4
    AdvanceAIPlayer_004516b8:
        MOV ecx, dword ptr [edi + 0x134]
    AdvanceAIPlayer_004516be:
        CALL ResetAIPathTracking
    AdvanceAIPlayer_004516c3:
        MOV eax, dword ptr [esp + 0xc]
    AdvanceAIPlayer_004516c7:
        MOV ecx, edi
    AdvanceAIPlayer_004516c9:
        PUSH eax
    AdvanceAIPlayer_004516ca:
        CALL ApplyAIPlayerControls
    AdvanceAIPlayer_004516cf:
        POP ecx
    AdvanceAIPlayer_004516d0:
        POP edi
    AdvanceAIPlayer_004516d1:
        RET 4
    AdvanceAIPlayer_004516d4:
        MOV eax, dword ptr [esp + 0xc]
    AdvanceAIPlayer_004516d8:
        MOV ecx, edi
    AdvanceAIPlayer_004516da:
        PUSH eax
    AdvanceAIPlayer_004516db:
        CALL aiBaseAdvance
    AdvanceAIPlayer_004516e0:
        PUSH edx
        MOV edx, dword ptr [aiEnabledWord]
        MOVZX eax, byte ptr [edx]
        POP edx
    AdvanceAIPlayer_004516e7:
        TEST eax, eax
    AdvanceAIPlayer_004516e9:
        JNE AdvanceAIPlayer_00451707
    AdvanceAIPlayer_004516eb:
        MOV ecx, dword ptr [edi + 0x134]
    AdvanceAIPlayer_004516f1:
        CALL ResetAIPathTracking
    AdvanceAIPlayer_004516f6:
        MOV eax, dword ptr [esp + 0xc]
    AdvanceAIPlayer_004516fa:
        MOV ecx, edi
    AdvanceAIPlayer_004516fc:
        PUSH eax
    AdvanceAIPlayer_004516fd:
        CALL ApplyAIPlayerControls
    AdvanceAIPlayer_00451702:
        POP ecx
    AdvanceAIPlayer_00451703:
        POP edi
    AdvanceAIPlayer_00451704:
        RET 4
    AdvanceAIPlayer_00451707:
        CALL aiRoadRegistry
    AdvanceAIPlayer_0045170c:
        MOV ecx, eax
    AdvanceAIPlayer_0045170e:
        CALL aiRoadCount
    AdvanceAIPlayer_00451713:
        TEST eax, eax
    AdvanceAIPlayer_00451715:
        JNE AdvanceAIPlayer_00451721
    AdvanceAIPlayer_00451717:
        CMP dword ptr [edi + 0x24], 0
    AdvanceAIPlayer_0045171b:
        JE AdvanceAIPlayer_004517d0
    AdvanceAIPlayer_00451721:
        CMP dword ptr [edi + 8], 0
    AdvanceAIPlayer_00451725:
        JE AdvanceAIPlayer_004517d0
    AdvanceAIPlayer_0045172b:
        FLD dword ptr [edi + 0x120]
    AdvanceAIPlayer_00451731:
        FLD dword ptr [esp + 0xc]
    AdvanceAIPlayer_00451735:
        FADDP st(1), st(0)
    AdvanceAIPlayer_00451737:
        FLD dword ptr [edi + 0xf4]
    AdvanceAIPlayer_0045173d:
        FCOM st(1)
    AdvanceAIPlayer_0045173f:
        FNSTSW ax
    AdvanceAIPlayer_00451741:
        SAHF
    AdvanceAIPlayer_00451742:
        JA AdvanceAIPlayer_004517d5
    AdvanceAIPlayer_00451748:
        FCOM dword ptr [esp + 0xc]
    AdvanceAIPlayer_0045174c:
        FNSTSW ax
    AdvanceAIPlayer_0045174e:
        SAHF
    AdvanceAIPlayer_0045174f:
        FSUB st(1), st(0)
    AdvanceAIPlayer_00451751:
        FLD dword ptr [esp + 0xc]
    AdvanceAIPlayer_00451755:
        MOV ecx, edi
    AdvanceAIPlayer_00451757:
        FXCH st(1)
    AdvanceAIPlayer_00451759:
        JBE AdvanceAIPlayer_0045175d
    AdvanceAIPlayer_0045175b:
        FST st(1)
    AdvanceAIPlayer_0045175d:
        FSTP st(0)
    AdvanceAIPlayer_0045175f:
        FSTP dword ptr [esp]
    AdvanceAIPlayer_00451762:
        FSTP dword ptr [edi + 0x120]
    AdvanceAIPlayer_00451768:
        CALL aiSelectOptionalRoad
    AdvanceAIPlayer_0045176d:
        MOV eax, dword ptr [edi + 8]
    AdvanceAIPlayer_00451770:
        ADD eax, 0x180
    AdvanceAIPlayer_00451775:
        MOV ecx, edi
    AdvanceAIPlayer_00451777:
        PUSH eax
    AdvanceAIPlayer_00451778:
        CALL UpdateAIPlayerRoadParameter
    AdvanceAIPlayer_0045177d:
        MOV ecx, edi
    AdvanceAIPlayer_0045177f:
        CALL UpdateGameCarPlayerRoadRange
    AdvanceAIPlayer_00451784:
        PUSH edi
    AdvanceAIPlayer_00451785:
        MOV ecx, dword ptr [edi + 0xd4]
    AdvanceAIPlayer_0045178b:
        CALL SetAIPathPlannerOwner
    AdvanceAIPlayer_00451790:
        MOV ecx, dword ptr [edi + 0xd4]
    AdvanceAIPlayer_00451796:
        CALL AdvanceAIPathPlanner
    AdvanceAIPlayer_0045179b:
        PUSH edi
    AdvanceAIPlayer_0045179c:
        MOV ecx, edi
    AdvanceAIPlayer_0045179e:
        FLD dword ptr [esp + 4]
    AdvanceAIPlayer_004517a2:
        FSTP dword ptr [esp]
    AdvanceAIPlayer_004517a5:
        CALL AdvanceAIBehaviorTimers
    AdvanceAIPlayer_004517aa:
        MOV ecx, dword ptr [edi + 0x104]
    AdvanceAIPlayer_004517b0:
        TEST ecx, ecx
    AdvanceAIPlayer_004517b2:
        JE AdvanceAIPlayer_004517c1
    AdvanceAIPlayer_004517b4:
        MOV eax, dword ptr [ecx]
    AdvanceAIPlayer_004517b6:
        PUSH edi
    AdvanceAIPlayer_004517b7:
        FLD dword ptr [esp + 4]
    AdvanceAIPlayer_004517bb:
        FSTP dword ptr [esp]
    AdvanceAIPlayer_004517be:
        CALL dword ptr [eax + 0xc]
    AdvanceAIPlayer_004517c1:
        PUSH edi
    AdvanceAIPlayer_004517c2:
        MOV ecx, edi
    AdvanceAIPlayer_004517c4:
        FLD dword ptr [esp + 4]
    AdvanceAIPlayer_004517c8:
        FSTP dword ptr [esp]
    AdvanceAIPlayer_004517cb:
        CALL ApplyAIPlayerControls
    AdvanceAIPlayer_004517d0:
        POP ecx
    AdvanceAIPlayer_004517d1:
        POP edi
    AdvanceAIPlayer_004517d2:
        RET 4
    AdvanceAIPlayer_004517d5:
        FSTP st(0)
    AdvanceAIPlayer_004517d7:
        FSTP dword ptr [edi + 0x120]
    AdvanceAIPlayer_004517dd:
        POP ecx
    AdvanceAIPlayer_004517de:
        POP edi
    AdvanceAIPlayer_004517df:
        RET 4
    }
}
__declspec(naked) void __fastcall ApplyAIPlayerControls(NativeAIPlayer*, void*, float) { //004517e4
    __asm {
    ApplyAIPlayerControls_004517e4:
        PUSH edi
    ApplyAIPlayerControls_004517e5:
        PUSH esi
    ApplyAIPlayerControls_004517e6:
        MOV edi, ecx
    ApplyAIPlayerControls_004517e8:
        MOV esi, dword ptr [esp + 0xc]
    ApplyAIPlayerControls_004517ec:
        MOV eax, dword ptr [edi + 0x134]
    ApplyAIPlayerControls_004517f2:
        MOV ecx, dword ptr [edi + 0xd0]
    ApplyAIPlayerControls_004517f8:
        PUSH dword ptr [eax]
    ApplyAIPlayerControls_004517fa:
        CALL SetPhysicalVehicleResetValue
    ApplyAIPlayerControls_004517ff:
        MOV eax, dword ptr [edi + 0x134]
    ApplyAIPlayerControls_00451805:
        MOV ecx, dword ptr [edi + 0xd0]
    ApplyAIPlayerControls_0045180b:
        PUSH dword ptr [eax + 4]
    ApplyAIPlayerControls_0045180e:
        CALL SetPhysicalVehicleResetRates
    ApplyAIPlayerControls_00451813:
        MOV eax, dword ptr [edi + 0x134]
    ApplyAIPlayerControls_00451819:
        MOVZX edx, byte ptr [eax + 8]
    ApplyAIPlayerControls_0045181d:
        MOV ecx, dword ptr [edi + 0xd0]
    ApplyAIPlayerControls_00451823:
        PUSH edx
    ApplyAIPlayerControls_00451824:
        PUSH esi
    ApplyAIPlayerControls_00451825:
        CALL SetPhysicalVehicleFlag300
    ApplyAIPlayerControls_0045182a:
        MOV eax, dword ptr [edi + 0x134]
    ApplyAIPlayerControls_00451830:
        MOVZX edx, byte ptr [eax + 9]
    ApplyAIPlayerControls_00451834:
        TEST edx, edx
    ApplyAIPlayerControls_00451836:
        JE ApplyAIPlayerControls_0045187b
    ApplyAIPlayerControls_00451838:
        MOV eax, dword ptr [edi + 8]
    ApplyAIPlayerControls_0045183b:
        MOV byte ptr [eax + 0x4d8], 1
    ApplyAIPlayerControls_00451842:
        MOV edx, dword ptr [edi + 0x134]
    ApplyAIPlayerControls_00451848:
        MOV ecx, dword ptr [edi + 8]
    ApplyAIPlayerControls_0045184b:
        PUSH dword ptr [edx + 0xc]
    ApplyAIPlayerControls_0045184e:
        CALL SetPhysicalVehicleTurn
    ApplyAIPlayerControls_00451853:
        MOV ecx, dword ptr [edi + 8]
    ApplyAIPlayerControls_00451856:
        PUSH 0x3f800000
    ApplyAIPlayerControls_0045185b:
        PUSH dword ptr [ecx + 0x4cc]
    ApplyAIPlayerControls_00451861:
        CALL SetPhysicalVehicleResetRate
    ApplyAIPlayerControls_00451866:
        MOV ecx, dword ptr [edi + 8]
    ApplyAIPlayerControls_00451869:
        PUSH 0x3f800000
    ApplyAIPlayerControls_0045186e:
        PUSH dword ptr [ecx + 0x4d0]
    ApplyAIPlayerControls_00451874:
        CALL SetPhysicalVehicleResetRate
    ApplyAIPlayerControls_00451879:
        JMP ApplyAIPlayerControls_00451894
    ApplyAIPlayerControls_0045187b:
        MOV eax, dword ptr [edi + 8]
    ApplyAIPlayerControls_0045187e:
        MOV ecx, edi
    ApplyAIPlayerControls_00451880:
        MOV byte ptr [eax + 0x4d8], 0
    ApplyAIPlayerControls_00451887:
        MOV edx, dword ptr [edi + 8]
    ApplyAIPlayerControls_0045188a:
        ADD edx, 0x60
    ApplyAIPlayerControls_0045188d:
        PUSH esi
    ApplyAIPlayerControls_0045188e:
        PUSH edx
    ApplyAIPlayerControls_0045188f:
        CALL UpdateAIPlayerSteering
    ApplyAIPlayerControls_00451894:
        MOV eax, dword ptr [edi + 0x134]
    ApplyAIPlayerControls_0045189a:
        CMP dword ptr [eax + 0x2c], 0
    ApplyAIPlayerControls_0045189e:
        MOV edx, 0
    ApplyAIPlayerControls_004518a3:
        SETNE dl
    ApplyAIPlayerControls_004518a6:
        MOV esi, dword ptr [edi + 0xd0]
    ApplyAIPlayerControls_004518ac:
        MOV byte ptr [esi + 0x5fc], dl
    ApplyAIPlayerControls_004518b2:
        MOV eax, dword ptr [edi + 0x134]
    ApplyAIPlayerControls_004518b8:
        MOV edx, dword ptr [edi + 0xd0]
    ApplyAIPlayerControls_004518be:
        MOV eax, dword ptr [eax + 0x2c]
    ApplyAIPlayerControls_004518c1:
        MOV dword ptr [edx + 0x600], eax
    ApplyAIPlayerControls_004518c7:
        MOV edx, dword ptr [edi + 0xd0]
    ApplyAIPlayerControls_004518cd:
        MOV ecx, dword ptr [edi + 0x134]
    ApplyAIPlayerControls_004518d3:
        MOVZX eax, byte ptr [ecx + 0x10]
    ApplyAIPlayerControls_004518d7:
        MOV byte ptr [edx + 0xa1d], al
    ApplyAIPlayerControls_004518dd:
        POP esi
    ApplyAIPlayerControls_004518de:
        POP edi
    ApplyAIPlayerControls_004518df:
        RET 4
    }
}
__declspec(naked) void __fastcall UpdateAIPlayerSteering(NativeAIPlayer*, void*, const NativeScoreTransform*, float) { //004518e4
    __asm {
    UpdateAIPlayerSteering_004518e4:
        PUSH esi
    UpdateAIPlayerSteering_004518e5:
        PUSH ebp
    UpdateAIPlayerSteering_004518e6:
        SUB esp, 0x14
    UpdateAIPlayerSteering_004518e9:
        MOV ebp, ecx
    UpdateAIPlayerSteering_004518eb:
        MOV esi, dword ptr [esp + 0x20]
    UpdateAIPlayerSteering_004518ef:
        MOV edx, dword ptr [ebp + 0x134]
    UpdateAIPlayerSteering_004518f5:
        CMP dword ptr [edx + 0x14], 0
    UpdateAIPlayerSteering_004518f9:
        FLD dword ptr [esi + 0x24]
    UpdateAIPlayerSteering_004518fc:
        FSTP dword ptr [esp + 0xc]
    UpdateAIPlayerSteering_00451900:
        FLD dword ptr [esi + 0x2c]
    UpdateAIPlayerSteering_00451903:
        FSTP dword ptr [esp + 0x10]
    UpdateAIPlayerSteering_00451907:
        JNE UpdateAIPlayerSteering_00451911
    UpdateAIPlayerSteering_00451909:
        FLD dword ptr [edx + 0x18]
    UpdateAIPlayerSteering_0045190c:
        FLD dword ptr [edx + 0x20]
    UpdateAIPlayerSteering_0045190f:
        JMP UpdateAIPlayerSteering_0045192b
    UpdateAIPlayerSteering_00451911:
        LEA ecx, [esp]
    UpdateAIPlayerSteering_00451914:
        MOVZX eax, byte ptr [edx + 0x28]
    UpdateAIPlayerSteering_00451918:
        PUSH eax
    UpdateAIPlayerSteering_00451919:
        PUSH dword ptr [edx + 0x24]
    UpdateAIPlayerSteering_0045191c:
        PUSH ecx
    UpdateAIPlayerSteering_0045191d:
        MOV ecx, ebp
    UpdateAIPlayerSteering_0045191f:
        CALL WriteAIPlayerTarget
    UpdateAIPlayerSteering_00451924:
        FLD dword ptr [esp]
    UpdateAIPlayerSteering_00451927:
        FLD dword ptr [esp + 8]
    UpdateAIPlayerSteering_0045192b:
        FXCH st(1)
    UpdateAIPlayerSteering_0045192d:
        FSUB dword ptr [esp + 0xc]
    UpdateAIPlayerSteering_00451931:
        FLD st(0)
    UpdateAIPlayerSteering_00451933:
        FMUL st(0), st(0)
    UpdateAIPlayerSteering_00451935:
        FXCH st(2)
    UpdateAIPlayerSteering_00451937:
        FSUB dword ptr [esp + 0x10]
    UpdateAIPlayerSteering_0045193b:
        FLD st(0)
    UpdateAIPlayerSteering_0045193d:
        FMUL st(0), st(0)
    UpdateAIPlayerSteering_0045193f:
        FADDP st(3), st(0)
    UpdateAIPlayerSteering_00451941:
        FXCH st(2)
    UpdateAIPlayerSteering_00451943:
        FSQRT
    UpdateAIPlayerSteering_00451945:
        FLD dword ptr [aiplayerLiteral_008fa200]
    UpdateAIPlayerSteering_0045194b:
        FCOM st(1)
    UpdateAIPlayerSteering_0045194d:
        FNSTSW ax
    UpdateAIPlayerSteering_0045194f:
        SAHF
    UpdateAIPlayerSteering_00451950:
        JE UpdateAIPlayerSteering_004519dc
    UpdateAIPlayerSteering_00451956:
        FXCH st(1)
    UpdateAIPlayerSteering_00451958:
        FDIV st(2), st(0)
    UpdateAIPlayerSteering_0045195a:
        FDIVP st(3), st(0)
    UpdateAIPlayerSteering_0045195c:
        FLD dword ptr [esi + 0x18]
    UpdateAIPlayerSteering_0045195f:
        FLD st(0)
    UpdateAIPlayerSteering_00451961:
        FMUL st(0), st(0)
    UpdateAIPlayerSteering_00451963:
        FLD dword ptr [esi + 0x20]
    UpdateAIPlayerSteering_00451966:
        FLD st(0)
    UpdateAIPlayerSteering_00451968:
        FMUL st(0), st(0)
    UpdateAIPlayerSteering_0045196a:
        FADDP st(2), st(0)
    UpdateAIPlayerSteering_0045196c:
        FXCH st(1)
    UpdateAIPlayerSteering_0045196e:
        FSQRT
    UpdateAIPlayerSteering_00451970:
        FCOM st(3)
    UpdateAIPlayerSteering_00451972:
        FNSTSW ax
    UpdateAIPlayerSteering_00451974:
        SAHF
    UpdateAIPlayerSteering_00451975:
        JE UpdateAIPlayerSteering_004519ce
    UpdateAIPlayerSteering_00451977:
        FSTP st(3)
    UpdateAIPlayerSteering_00451979:
        FXCH st(1)
    UpdateAIPlayerSteering_0045197b:
        FDIV st(0), st(2)
    UpdateAIPlayerSteering_0045197d:
        FXCH st(2)
    UpdateAIPlayerSteering_0045197f:
        FDIVP st(1), st(0)
    UpdateAIPlayerSteering_00451981:
        FLD st(2)
    UpdateAIPlayerSteering_00451983:
        FMUL st(0), st(2)
    UpdateAIPlayerSteering_00451985:
        FLD st(4)
    UpdateAIPlayerSteering_00451987:
        FMUL st(0), st(2)
    UpdateAIPlayerSteering_00451989:
        FADDP st(1), st(0)
    UpdateAIPlayerSteering_0045198b:
        FXCH st(4)
    UpdateAIPlayerSteering_0045198d:
        FCHS
    UpdateAIPlayerSteering_0045198f:
        FMULP st(2), st(0)
    UpdateAIPlayerSteering_00451991:
        FMULP st(2), st(0)
    UpdateAIPlayerSteering_00451993:
        FADDP st(1), st(0)
    UpdateAIPlayerSteering_00451995:
        FXCH st(1)
    UpdateAIPlayerSteering_00451997:
        FPATAN
    UpdateAIPlayerSteering_00451999:
        FSTP dword ptr [esp + 0x10]
    UpdateAIPlayerSteering_0045199d:
        MOV ecx, dword ptr [ebp + 8]
    UpdateAIPlayerSteering_004519a0:
        CALL PhysicalVehicleDirectionNegative
    UpdateAIPlayerSteering_004519a5:
        MOVZX eax, al
    UpdateAIPlayerSteering_004519a8:
        TEST eax, eax
    UpdateAIPlayerSteering_004519aa:
        JE UpdateAIPlayerSteering_004519b6
    UpdateAIPlayerSteering_004519ac:
        FLD dword ptr [esp + 0x10]
    UpdateAIPlayerSteering_004519b0:
        FCHS
    UpdateAIPlayerSteering_004519b2:
        FSTP dword ptr [esp + 0x10]
    UpdateAIPlayerSteering_004519b6:
        PUSH edi
    UpdateAIPlayerSteering_004519b7:
        MOV ecx, dword ptr [ebp + 8]
    UpdateAIPlayerSteering_004519ba:
        FLD dword ptr [esp + 0x14]
    UpdateAIPlayerSteering_004519be:
        FSTP dword ptr [esp]
    UpdateAIPlayerSteering_004519c1:
        CALL SetPhysicalVehicleTurn
    UpdateAIPlayerSteering_004519c6:
        ADD esp, 0x14
    UpdateAIPlayerSteering_004519c9:
        POP ebp
    UpdateAIPlayerSteering_004519ca:
        POP esi
    UpdateAIPlayerSteering_004519cb:
        RET 8
    UpdateAIPlayerSteering_004519ce:
        FSTP st(1)
    UpdateAIPlayerSteering_004519d0:
        FSTP st(1)
    UpdateAIPlayerSteering_004519d2:
        FSTP st(0)
    UpdateAIPlayerSteering_004519d4:
        FLD dword ptr [aiplayerLiteral_008fa200]
    UpdateAIPlayerSteering_004519da:
        JMP UpdateAIPlayerSteering_00451981
    UpdateAIPlayerSteering_004519dc:
        FSTP st(3)
    UpdateAIPlayerSteering_004519de:
        FSTP st(1)
    UpdateAIPlayerSteering_004519e0:
        FSTP st(0)
    UpdateAIPlayerSteering_004519e2:
        FLD dword ptr [aiplayerLiteral_008fa200]
    UpdateAIPlayerSteering_004519e8:
        FLD dword ptr [aiplayerLiteral_008fa200]
    UpdateAIPlayerSteering_004519ee:
        FXCH st(1)
    UpdateAIPlayerSteering_004519f0:
        FXCH st(2)
    UpdateAIPlayerSteering_004519f2:
        JMP UpdateAIPlayerSteering_0045195c
    }
}
__declspec(naked) NativeScoreVector* __fastcall WriteAIPlayerTarget(NativeAIPlayer*, void*, NativeScoreVector*, std::uint8_t, std::uint8_t) { //004519f8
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
__declspec(naked) void __fastcall UpdateAIPlayerRoadParameter(NativeAIPlayer*, void*, const NativeScoreVector*) { //00452578
    __asm {
    UpdateAIPlayerRoadParameter_00452578:
        PUSH esi
    UpdateAIPlayerRoadParameter_00452579:
        MOV esi, ecx
    UpdateAIPlayerRoadParameter_0045257b:
        CMP dword ptr [esi + 0x84], 0
    UpdateAIPlayerRoadParameter_00452582:
        JNE UpdateAIPlayerRoadParameter_00452594
    UpdateAIPlayerRoadParameter_00452584:
        MOV eax, dword ptr [esi + 0x90]
    UpdateAIPlayerRoadParameter_0045258a:
        MOV dword ptr [esi + 0x88], eax
    UpdateAIPlayerRoadParameter_00452590:
        POP esi
    UpdateAIPlayerRoadParameter_00452591:
        RET 4
    UpdateAIPlayerRoadParameter_00452594:
        CALL aiRoadRegistry
    UpdateAIPlayerRoadParameter_00452599:
        PUSH dword ptr [esi + 0x84]
    UpdateAIPlayerRoadParameter_0045259f:
        MOV ecx, eax
    UpdateAIPlayerRoadParameter_004525a1:
        PUSH dword ptr [esp + 0xc]
    UpdateAIPlayerRoadParameter_004525a5:
        CALL aiRoadParameter
    UpdateAIPlayerRoadParameter_004525aa:
        FSTP dword ptr [esi + 0x88]
    UpdateAIPlayerRoadParameter_004525b0:
        CALL aiRoadRegistry
    UpdateAIPlayerRoadParameter_004525b5:
        PUSH dword ptr [esi + 0x84]
    UpdateAIPlayerRoadParameter_004525bb:
        MOV ecx, eax
    UpdateAIPlayerRoadParameter_004525bd:
        CALL aiTrackLength
    UpdateAIPlayerRoadParameter_004525c2:
        FLD dword ptr [aiplayerLiteral_008fa218]
    UpdateAIPlayerRoadParameter_004525c8:
        FADDP st(1), st(0)
    UpdateAIPlayerRoadParameter_004525ca:
        FCOMP dword ptr [esi + 0x88]
    UpdateAIPlayerRoadParameter_004525d0:
        FNSTSW ax
    UpdateAIPlayerRoadParameter_004525d2:
        SAHF
    UpdateAIPlayerRoadParameter_004525d3:
        JA UpdateAIPlayerRoadParameter_004525eb
    UpdateAIPlayerRoadParameter_004525d5:
        MOV dword ptr [esi + 0x84], 0
    UpdateAIPlayerRoadParameter_004525df:
        MOV eax, dword ptr [esi + 0x90]
    UpdateAIPlayerRoadParameter_004525e5:
        MOV dword ptr [esi + 0x88], eax
    UpdateAIPlayerRoadParameter_004525eb:
        POP esi
    UpdateAIPlayerRoadParameter_004525ec:
        RET 4
    }
}
__declspec(naked) void __fastcall UpdateGameCarPlayerRoadRange(NativeGameCarPlayer*, void*) { //0046843c
    __asm {
    UpdateGameCarPlayerRoadRange_0046843c:
        PUSH edi
    UpdateGameCarPlayerRoadRange_0046843d:
        PUSH esi
    UpdateGameCarPlayerRoadRange_0046843e:
        PUSH ebp
    UpdateGameCarPlayerRoadRange_0046843f:
        PUSH ebx
    UpdateGameCarPlayerRoadRange_00468440:
        SUB esp, 8
    UpdateGameCarPlayerRoadRange_00468443:
        MOV ebp, ecx
    UpdateGameCarPlayerRoadRange_00468445:
        MOV ebx, dword ptr [ebp + 0x14]
    UpdateGameCarPlayerRoadRange_00468448:
        TEST ebx, ebx
    UpdateGameCarPlayerRoadRange_0046844a:
        JE UpdateGameCarPlayerRoadRange_00468478
    UpdateGameCarPlayerRoadRange_0046844c:
        MOV eax, dword ptr [ebx]
    UpdateGameCarPlayerRoadRange_0046844e:
        CMP eax, dword ptr [ebp + 0x84]
    UpdateGameCarPlayerRoadRange_00468454:
        JNE UpdateGameCarPlayerRoadRange_00468478
    UpdateGameCarPlayerRoadRange_00468456:
        FLD dword ptr [ebp + 0x90]
    UpdateGameCarPlayerRoadRange_0046845c:
        FCOM dword ptr [ebx + 4]
    UpdateGameCarPlayerRoadRange_0046845f:
        FNSTSW ax
    UpdateGameCarPlayerRoadRange_00468461:
        SAHF
    UpdateGameCarPlayerRoadRange_00468462:
        JB UpdateGameCarPlayerRoadRange_004684fe
    UpdateGameCarPlayerRoadRange_00468468:
        FCOMP dword ptr [ebx + 8]
    UpdateGameCarPlayerRoadRange_0046846b:
        FNSTSW ax
    UpdateGameCarPlayerRoadRange_0046846d:
        SAHF
    UpdateGameCarPlayerRoadRange_0046846e:
        JA UpdateGameCarPlayerRoadRange_00468478
    UpdateGameCarPlayerRoadRange_00468470:
        ADD esp, 8
    UpdateGameCarPlayerRoadRange_00468473:
        POP ebx
    UpdateGameCarPlayerRoadRange_00468474:
        POP ebp
    UpdateGameCarPlayerRoadRange_00468475:
        POP esi
    UpdateGameCarPlayerRoadRange_00468476:
        POP edi
    UpdateGameCarPlayerRoadRange_00468477:
        RET
    UpdateGameCarPlayerRoadRange_00468478:
        MOV dword ptr [ebp + 0x14], 0
    UpdateGameCarPlayerRoadRange_0046847f:
        CALL aiRoadRegistry
    UpdateGameCarPlayerRoadRange_00468484:
        MOV edx, eax
    UpdateGameCarPlayerRoadRange_00468486:
        XOR eax, eax
    UpdateGameCarPlayerRoadRange_00468488:
        MOV edi, dword ptr [edx + 0x28]
    UpdateGameCarPlayerRoadRange_0046848b:
        TEST edi, edi
    UpdateGameCarPlayerRoadRange_0046848d:
        JLE UpdateGameCarPlayerRoadRange_004684f9
    UpdateGameCarPlayerRoadRange_0046848f:
        MOV esi, dword ptr [edx + 0x2c]
    UpdateGameCarPlayerRoadRange_00468492:
        MOV ecx, dword ptr [ebp + 0x84]
    UpdateGameCarPlayerRoadRange_00468498:
        LEA edx, [eax + eax]
    UpdateGameCarPlayerRoadRange_0046849b:
        ADD edx, edx
    UpdateGameCarPlayerRoadRange_0046849d:
        LEA edx, [edx + edx*8]
    UpdateGameCarPlayerRoadRange_004684a0:
        MOV dword ptr [esp], ebx
    UpdateGameCarPlayerRoadRange_004684a3:
        MOV dword ptr [esp + 4], ebp
    UpdateGameCarPlayerRoadRange_004684a7:
        MOV ebp, eax
    UpdateGameCarPlayerRoadRange_004684a9:
        LEA ebx, [esi + edx]
    UpdateGameCarPlayerRoadRange_004684ac:
        CMP ecx, dword ptr [ebx]
    UpdateGameCarPlayerRoadRange_004684ae:
        JNE UpdateGameCarPlayerRoadRange_004684ca
    UpdateGameCarPlayerRoadRange_004684b0:
        MOV eax, dword ptr [esp + 4]
    UpdateGameCarPlayerRoadRange_004684b4:
        FLD dword ptr [eax + 0x90]
    UpdateGameCarPlayerRoadRange_004684ba:
        FCOM dword ptr [ebx + 4]
    UpdateGameCarPlayerRoadRange_004684bd:
        FNSTSW ax
    UpdateGameCarPlayerRoadRange_004684bf:
        SAHF
    UpdateGameCarPlayerRoadRange_004684c0:
        JB UpdateGameCarPlayerRoadRange_00468505
    UpdateGameCarPlayerRoadRange_004684c2:
        FCOMP dword ptr [ebx + 8]
    UpdateGameCarPlayerRoadRange_004684c5:
        FNSTSW ax
    UpdateGameCarPlayerRoadRange_004684c7:
        SAHF
    UpdateGameCarPlayerRoadRange_004684c8:
        JBE UpdateGameCarPlayerRoadRange_004684eb
    UpdateGameCarPlayerRoadRange_004684ca:
        ADD edx, 0x24
    UpdateGameCarPlayerRoadRange_004684cd:
        INC ebp
    UpdateGameCarPlayerRoadRange_004684ce:
        CMP ebp, edi
    UpdateGameCarPlayerRoadRange_004684d0:
        JL UpdateGameCarPlayerRoadRange_004684a9
    UpdateGameCarPlayerRoadRange_004684d2:
        MOV ebx, dword ptr [esp]
    UpdateGameCarPlayerRoadRange_004684d5:
        MOV ebp, dword ptr [esp + 4]
    UpdateGameCarPlayerRoadRange_004684d9:
        MOV eax, dword ptr [ebp + 0x14]
    UpdateGameCarPlayerRoadRange_004684dc:
        TEST eax, eax
    UpdateGameCarPlayerRoadRange_004684de:
        JNE UpdateGameCarPlayerRoadRange_004684e3
    UpdateGameCarPlayerRoadRange_004684e0:
        MOV dword ptr [ebp + 0x14], ebx
    UpdateGameCarPlayerRoadRange_004684e3:
        ADD esp, 8
    UpdateGameCarPlayerRoadRange_004684e6:
        POP ebx
    UpdateGameCarPlayerRoadRange_004684e7:
        POP ebp
    UpdateGameCarPlayerRoadRange_004684e8:
        POP esi
    UpdateGameCarPlayerRoadRange_004684e9:
        POP edi
    UpdateGameCarPlayerRoadRange_004684ea:
        RET
    UpdateGameCarPlayerRoadRange_004684eb:
        MOV eax, ebx
    UpdateGameCarPlayerRoadRange_004684ed:
        MOV ebx, dword ptr [esp]
    UpdateGameCarPlayerRoadRange_004684f0:
        MOV ebp, dword ptr [esp + 4]
    UpdateGameCarPlayerRoadRange_004684f4:
        MOV dword ptr [ebp + 0x14], eax
    UpdateGameCarPlayerRoadRange_004684f7:
        JMP UpdateGameCarPlayerRoadRange_004684dc
    UpdateGameCarPlayerRoadRange_004684f9:
        MOV eax, dword ptr [ebp + 0x14]
    UpdateGameCarPlayerRoadRange_004684fc:
        JMP UpdateGameCarPlayerRoadRange_004684dc
    UpdateGameCarPlayerRoadRange_004684fe:
        FSTP st(0)
    UpdateGameCarPlayerRoadRange_00468500:
        JMP UpdateGameCarPlayerRoadRange_00468478
    UpdateGameCarPlayerRoadRange_00468505:
        FSTP st(0)
    UpdateGameCarPlayerRoadRange_00468507:
        JMP UpdateGameCarPlayerRoadRange_004684ca
    }
}
__declspec(naked) std::uint32_t __fastcall AIPlayerFollowingDistance(NativeGameCarPlayer*, void*, NativeGameCarPlayer*, float, float*) { //00452690
    __asm {
    AIPlayerFollowingDistance_00452690:
        PUSH edi
    AIPlayerFollowingDistance_00452691:
        PUSH esi
    AIPlayerFollowingDistance_00452692:
        PUSH ebp
    AIPlayerFollowingDistance_00452693:
        PUSH ebx
    AIPlayerFollowingDistance_00452694:
        SUB esp, 0x1c
    AIPlayerFollowingDistance_00452697:
        MOV esi, ecx
    AIPlayerFollowingDistance_00452699:
        MOV ebp, dword ptr [esp + 0x30]
    AIPlayerFollowingDistance_0045269d:
        MOV ecx, dword ptr [esi + 8]
    AIPlayerFollowingDistance_004526a0:
        TEST ecx, ecx
    AIPlayerFollowingDistance_004526a2:
        JE AIPlayerFollowingDistance_004527dc
    AIPlayerFollowingDistance_004526a8:
        TEST ebp, ebp
    AIPlayerFollowingDistance_004526aa:
        JE AIPlayerFollowingDistance_004527dc
    AIPlayerFollowingDistance_004526b0:
        CMP dword ptr [ebp + 8], 0
    AIPlayerFollowingDistance_004526b4:
        JE AIPlayerFollowingDistance_004527dc
    AIPlayerFollowingDistance_004526ba:
        LEA eax, [esp + 0x10]
    AIPlayerFollowingDistance_004526be:
        PUSH eax
    AIPlayerFollowingDistance_004526bf:
        CALL aiVehiclePosition
    AIPlayerFollowingDistance_004526c4:
        LEA eax, [esp + 4]
    AIPlayerFollowingDistance_004526c8:
        MOV ecx, dword ptr [ebp + 8]
    AIPlayerFollowingDistance_004526cb:
        PUSH eax
    AIPlayerFollowingDistance_004526cc:
        CALL aiVehiclePosition
    AIPlayerFollowingDistance_004526d1:
        FLD dword ptr [esp + 0x10]
    AIPlayerFollowingDistance_004526d5:
        FSUB dword ptr [esp + 4]
    AIPlayerFollowingDistance_004526d9:
        FLD dword ptr [esp + 0x14]
    AIPlayerFollowingDistance_004526dd:
        FXCH st(1)
    AIPlayerFollowingDistance_004526df:
        FMUL st(0), st(0)
    AIPlayerFollowingDistance_004526e1:
        FXCH st(1)
    AIPlayerFollowingDistance_004526e3:
        FSUB dword ptr [esp + 8]
    AIPlayerFollowingDistance_004526e7:
        FMUL st(0), st(0)
    AIPlayerFollowingDistance_004526e9:
        FADDP st(1), st(0)
    AIPlayerFollowingDistance_004526eb:
        FLD dword ptr [esp + 0x18]
    AIPlayerFollowingDistance_004526ef:
        FSUB dword ptr [esp + 0xc]
    AIPlayerFollowingDistance_004526f3:
        FMUL st(0), st(0)
    AIPlayerFollowingDistance_004526f5:
        FADDP st(1), st(0)
    AIPlayerFollowingDistance_004526f7:
        FLD dword ptr [esp + 0x34]
    AIPlayerFollowingDistance_004526fb:
        FMUL st(0), st(0)
    AIPlayerFollowingDistance_004526fd:
        FCOMPP
    AIPlayerFollowingDistance_004526ff:
        FNSTSW ax
    AIPlayerFollowingDistance_00452701:
        SAHF
    AIPlayerFollowingDistance_00452702:
        JB AIPlayerFollowingDistance_004527dc
    AIPlayerFollowingDistance_00452708:
        MOV ebx, dword ptr [esi + 0x14]
    AIPlayerFollowingDistance_0045270b:
        TEST ebx, ebx
    AIPlayerFollowingDistance_0045270d:
        JE AIPlayerFollowingDistance_004527dc
    AIPlayerFollowingDistance_00452713:
        MOV edi, dword ptr [ebp + 0x14]
    AIPlayerFollowingDistance_00452716:
        TEST edi, edi
    AIPlayerFollowingDistance_00452718:
        JE AIPlayerFollowingDistance_004527dc
    AIPlayerFollowingDistance_0045271e:
        CMP ebx, edi
    AIPlayerFollowingDistance_00452720:
        JE AIPlayerFollowingDistance_004527b0
    AIPlayerFollowingDistance_00452726:
        XOR ecx, ecx
    AIPlayerFollowingDistance_00452728:
        LEA edx, [ebx + 0x14]
    AIPlayerFollowingDistance_0045272b:
        LEA eax, [ebx + 0x1c]
    AIPlayerFollowingDistance_0045272e:
        CMP edi, dword ptr [edx]
    AIPlayerFollowingDistance_00452730:
        JE AIPlayerFollowingDistance_00452779
    AIPlayerFollowingDistance_00452732:
        CMP edi, dword ptr [edx + 8]
    AIPlayerFollowingDistance_00452735:
        JE AIPlayerFollowingDistance_0045274a
    AIPlayerFollowingDistance_00452737:
        ADD edx, 4
    AIPlayerFollowingDistance_0045273a:
        CMP eax, edx
    AIPlayerFollowingDistance_0045273c:
        JA AIPlayerFollowingDistance_0045272e
    AIPlayerFollowingDistance_0045273e:
        MOV eax, ecx
    AIPlayerFollowingDistance_00452740:
        ADD esp, 0x1c
    AIPlayerFollowingDistance_00452743:
        POP ebx
    AIPlayerFollowingDistance_00452744:
        POP ebp
    AIPlayerFollowingDistance_00452745:
        POP esi
    AIPlayerFollowingDistance_00452746:
        POP edi
    AIPlayerFollowingDistance_00452747:
        RET 0xc
    AIPlayerFollowingDistance_0045274a:
        MOV eax, dword ptr [esi]
    AIPlayerFollowingDistance_0045274c:
        MOV ecx, esi
    AIPlayerFollowingDistance_0045274e:
        CALL dword ptr [eax + 0x34]
    AIPlayerFollowingDistance_00452751:
        FLD dword ptr [ebx + 0x10]
    AIPlayerFollowingDistance_00452754:
        FSUBRP st(1), st(0)
    AIPlayerFollowingDistance_00452756:
        MOV eax, dword ptr [ebp]
    AIPlayerFollowingDistance_00452759:
        FSTP dword ptr [esp]
    AIPlayerFollowingDistance_0045275c:
        MOV ecx, ebp
    AIPlayerFollowingDistance_0045275e:
        CALL dword ptr [eax + 0x34]
    AIPlayerFollowingDistance_00452761:
        MOV eax, dword ptr [ebp + 0x14]
    AIPlayerFollowingDistance_00452764:
        MOV edx, dword ptr [esp + 0x38]
    AIPlayerFollowingDistance_00452768:
        MOV ecx, 1
    AIPlayerFollowingDistance_0045276d:
        FSUB dword ptr [eax + 0xc]
    AIPlayerFollowingDistance_00452770:
        FLD dword ptr [esp]
    AIPlayerFollowingDistance_00452773:
        FADDP st(1), st(0)
    AIPlayerFollowingDistance_00452775:
        FSTP dword ptr [edx]
    AIPlayerFollowingDistance_00452777:
        JMP AIPlayerFollowingDistance_0045273e
    AIPlayerFollowingDistance_00452779:
        MOV eax, dword ptr [esi]
    AIPlayerFollowingDistance_0045277b:
        MOV ecx, esi
    AIPlayerFollowingDistance_0045277d:
        CALL dword ptr [eax + 0x34]
    AIPlayerFollowingDistance_00452780:
        FSTP dword ptr [esp]
    AIPlayerFollowingDistance_00452783:
        FLD dword ptr [esp]
    AIPlayerFollowingDistance_00452786:
        MOV eax, dword ptr [ebp]
    AIPlayerFollowingDistance_00452789:
        MOV ecx, ebp
    AIPlayerFollowingDistance_0045278b:
        FSUB dword ptr [ebx + 0xc]
    AIPlayerFollowingDistance_0045278e:
        FSTP dword ptr [esp]
    AIPlayerFollowingDistance_00452791:
        CALL dword ptr [eax + 0x34]
    AIPlayerFollowingDistance_00452794:
        MOV eax, dword ptr [ebp + 0x14]
    AIPlayerFollowingDistance_00452797:
        MOV edx, dword ptr [esp + 0x38]
    AIPlayerFollowingDistance_0045279b:
        MOV ecx, 1
    AIPlayerFollowingDistance_004527a0:
        FLD dword ptr [eax + 0x10]
    AIPlayerFollowingDistance_004527a3:
        FSUBRP st(1), st(0)
    AIPlayerFollowingDistance_004527a5:
        FLD dword ptr [esp]
    AIPlayerFollowingDistance_004527a8:
        FADDP st(1), st(0)
    AIPlayerFollowingDistance_004527aa:
        FCHS
    AIPlayerFollowingDistance_004527ac:
        FSTP dword ptr [edx]
    AIPlayerFollowingDistance_004527ae:
        JMP AIPlayerFollowingDistance_0045273e
    AIPlayerFollowingDistance_004527b0:
        MOV eax, dword ptr [ebp]
    AIPlayerFollowingDistance_004527b3:
        MOV ecx, ebp
    AIPlayerFollowingDistance_004527b5:
        CALL dword ptr [eax + 0x34]
    AIPlayerFollowingDistance_004527b8:
        FSTP dword ptr [esp]
    AIPlayerFollowingDistance_004527bb:
        MOV eax, dword ptr [esi]
    AIPlayerFollowingDistance_004527bd:
        MOV ecx, esi
    AIPlayerFollowingDistance_004527bf:
        CALL dword ptr [eax + 0x34]
    AIPlayerFollowingDistance_004527c2:
        FLD dword ptr [esp]
    AIPlayerFollowingDistance_004527c5:
        FSUBRP st(1), st(0)
    AIPlayerFollowingDistance_004527c7:
        MOV edx, dword ptr [esp + 0x38]
    AIPlayerFollowingDistance_004527cb:
        FSTP dword ptr [edx]
    AIPlayerFollowingDistance_004527cd:
        MOV eax, 1
    AIPlayerFollowingDistance_004527d2:
        ADD esp, 0x1c
    AIPlayerFollowingDistance_004527d5:
        POP ebx
    AIPlayerFollowingDistance_004527d6:
        POP ebp
    AIPlayerFollowingDistance_004527d7:
        POP esi
    AIPlayerFollowingDistance_004527d8:
        POP edi
    AIPlayerFollowingDistance_004527d9:
        RET 0xc
    AIPlayerFollowingDistance_004527dc:
        XOR eax, eax
    AIPlayerFollowingDistance_004527de:
        ADD esp, 0x1c
    AIPlayerFollowingDistance_004527e1:
        POP ebx
    AIPlayerFollowingDistance_004527e2:
        POP ebp
    AIPlayerFollowingDistance_004527e3:
        POP esi
    AIPlayerFollowingDistance_004527e4:
        POP edi
    AIPlayerFollowingDistance_004527e5:
        RET 0xc
    }
}
__declspec(naked) float __fastcall AIPlayerPathClearance(NativeAIPlayer*, void*) { //004527e8
    __asm {
    AIPlayerPathClearance_004527e8:
        PUSH ebp
    AIPlayerPathClearance_004527e9:
        MOV ebp, esp
    AIPlayerPathClearance_004527eb:
        AND esp, 0xfffffff8
    AIPlayerPathClearance_004527ee:
        PUSH edi
    AIPlayerPathClearance_004527ef:
        SUB esp, 0x14
    AIPlayerPathClearance_004527f2:
        MOV edi, ecx
    AIPlayerPathClearance_004527f4:
        LEA edx, [esp + 0xc]
    AIPlayerPathClearance_004527f8:
        LEA eax, [esp + 8]
    AIPlayerPathClearance_004527fc:
        MOV ecx, dword ptr [edi + 0xd4]
    AIPlayerPathClearance_00452802:
        PUSH eax
    AIPlayerPathClearance_00452803:
        PUSH edx
    AIPlayerPathClearance_00452804:
        CALL ChooseAIPathPlannerTarget
    AIPlayerPathClearance_00452809:
        MOVZX eax, al
    AIPlayerPathClearance_0045280c:
        TEST eax, eax
    AIPlayerPathClearance_0045280e:
        JE AIPlayerPathClearance_004528a7
    AIPlayerPathClearance_00452814:
        MOV ecx, dword ptr [edi + 0x24]
    AIPlayerPathClearance_00452817:
        TEST ecx, ecx
    AIPlayerPathClearance_00452819:
        JE AIPlayerPathClearance_004528b5
    AIPlayerPathClearance_0045281f:
        LEA eax, [esp]
    AIPlayerPathClearance_00452822:
        PUSH dword ptr [edi + 0x2c]
    AIPlayerPathClearance_00452825:
        PUSH dword ptr [edi + 0x28]
    AIPlayerPathClearance_00452828:
        PUSH eax
    AIPlayerPathClearance_00452829:
        CALL WriteGameCarPathWidth
    AIPlayerPathClearance_0045282e:
        FLD dword ptr [esp + 0xc]
    AIPlayerPathClearance_00452832:
        FLD dword ptr [esp]
    AIPlayerPathClearance_00452835:
        FCOM st(1)
    AIPlayerPathClearance_00452837:
        FNSTSW ax
    AIPlayerPathClearance_00452839:
        SAHF
    AIPlayerPathClearance_0045283a:
        JBE AIPlayerPathClearance_00452855
    AIPlayerPathClearance_0045283c:
        FSTP st(1)
    AIPlayerPathClearance_0045283e:
        MOV eax, dword ptr [edi + 8]
    AIPlayerPathClearance_00452841:
        FLD dword ptr [aiplayerLiteral_008fa220]
    AIPlayerPathClearance_00452847:
        FADDP st(1), st(0)
    AIPlayerPathClearance_00452849:
        FADD dword ptr [eax + 0x2e4]
    AIPlayerPathClearance_0045284f:
        FSTP dword ptr [esp + 0xc]
    AIPlayerPathClearance_00452853:
        JMP AIPlayerPathClearance_0045287d
    AIPlayerPathClearance_00452855:
        FSTP st(0)
    AIPlayerPathClearance_00452857:
        FLD dword ptr [esp + 4]
    AIPlayerPathClearance_0045285b:
        FXCH st(1)
    AIPlayerPathClearance_0045285d:
        FCOMP st(1)
    AIPlayerPathClearance_0045285f:
        FNSTSW ax
    AIPlayerPathClearance_00452861:
        SAHF
    AIPlayerPathClearance_00452862:
        JA AIPlayerPathClearance_00452868
    AIPlayerPathClearance_00452864:
        FSTP st(0)
    AIPlayerPathClearance_00452866:
        JMP AIPlayerPathClearance_0045287d
    AIPlayerPathClearance_00452868:
        MOV eax, dword ptr [edi + 8]
    AIPlayerPathClearance_0045286b:
        FLD dword ptr [aiplayerLiteral_008fa21c]
    AIPlayerPathClearance_00452871:
        FADDP st(1), st(0)
    AIPlayerPathClearance_00452873:
        FSUB dword ptr [eax + 0x2e4]
    AIPlayerPathClearance_00452879:
        FSTP dword ptr [esp + 0xc]
    AIPlayerPathClearance_0045287d:
        FLD dword ptr [aiplayerLiteral_008fa224]
    AIPlayerPathClearance_00452883:
        FLD dword ptr [esp + 8]
    AIPlayerPathClearance_00452887:
        FCOM st(1)
    AIPlayerPathClearance_00452889:
        FNSTSW ax
    AIPlayerPathClearance_0045288b:
        SAHF
    AIPlayerPathClearance_0045288c:
        JB AIPlayerPathClearance_004528cf
    AIPlayerPathClearance_0045288e:
        FCOMP dword ptr [edi + 0x118]
    AIPlayerPathClearance_00452894:
        FNSTSW ax
    AIPlayerPathClearance_00452896:
        SAHF
    AIPlayerPathClearance_00452897:
        JA AIPlayerPathClearance_004528ad
    AIPlayerPathClearance_00452899:
        FSTP st(0)
    AIPlayerPathClearance_0045289b:
        FLD dword ptr [esp + 0xc]
    AIPlayerPathClearance_0045289f:
        ADD esp, 0x14
    AIPlayerPathClearance_004528a2:
        POP edi
    AIPlayerPathClearance_004528a3:
        MOV esp, ebp
    AIPlayerPathClearance_004528a5:
        POP ebp
    AIPlayerPathClearance_004528a6:
        RET
    AIPlayerPathClearance_004528a7:
        FLD dword ptr [aiplayerLiteral_008fa224]
    AIPlayerPathClearance_004528ad:
        ADD esp, 0x14
    AIPlayerPathClearance_004528b0:
        POP edi
    AIPlayerPathClearance_004528b1:
        MOV esp, ebp
    AIPlayerPathClearance_004528b3:
        POP ebp
    AIPlayerPathClearance_004528b4:
        RET
    AIPlayerPathClearance_004528b5:
        CALL aiRoadRegistry
    AIPlayerPathClearance_004528ba:
        PUSH dword ptr [edi + 0x84]
    AIPlayerPathClearance_004528c0:
        MOV ecx, eax
    AIPlayerPathClearance_004528c2:
        PUSH dword ptr [edi + 0x88]
    AIPlayerPathClearance_004528c8:
        CALL aiRoadCurve
    AIPlayerPathClearance_004528cd:
        JMP AIPlayerPathClearance_0045287d
    AIPlayerPathClearance_004528cf:
        FSTP st(0)
    AIPlayerPathClearance_004528d1:
        ADD esp, 0x14
    AIPlayerPathClearance_004528d4:
        POP edi
    AIPlayerPathClearance_004528d5:
        MOV esp, ebp
    AIPlayerPathClearance_004528d7:
        POP ebp
    AIPlayerPathClearance_004528d8:
        RET
    }
}
__declspec(naked) std::uint32_t __fastcall CompareAIPlayerRoadPositions(NativeGameCarPlayer*, void*, NativeGameCarPlayer*, float*, float*) { //004528dc
    __asm {
    CompareAIPlayerRoadPositions_004528dc:
        PUSH edi
    CompareAIPlayerRoadPositions_004528dd:
        PUSH ebp
    CompareAIPlayerRoadPositions_004528de:
        PUSH ebx
    CompareAIPlayerRoadPositions_004528df:
        SUB esp, 0x24
    CompareAIPlayerRoadPositions_004528e2:
        MOV ebp, ecx
    CompareAIPlayerRoadPositions_004528e4:
        MOV ebx, dword ptr [esp + 0x34]
    CompareAIPlayerRoadPositions_004528e8:
        TEST ebp, ebp
    CompareAIPlayerRoadPositions_004528ea:
        JE CompareAIPlayerRoadPositions_004529e2
    CompareAIPlayerRoadPositions_004528f0:
        TEST ebx, ebx
    CompareAIPlayerRoadPositions_004528f2:
        JE CompareAIPlayerRoadPositions_004529e2
    CompareAIPlayerRoadPositions_004528f8:
        MOV eax, dword ptr [ebx]
    CompareAIPlayerRoadPositions_004528fa:
        MOV ecx, ebx
    CompareAIPlayerRoadPositions_004528fc:
        CALL dword ptr [eax + 0x30]
    CompareAIPlayerRoadPositions_004528ff:
        MOV edi, eax
    CompareAIPlayerRoadPositions_00452901:
        MOV edx, dword ptr [ebp]
    CompareAIPlayerRoadPositions_00452904:
        MOV ecx, ebp
    CompareAIPlayerRoadPositions_00452906:
        CALL dword ptr [edx + 0x30]
    CompareAIPlayerRoadPositions_00452909:
        CMP edi, eax
    CompareAIPlayerRoadPositions_0045290b:
        JNE CompareAIPlayerRoadPositions_004529e2
    CompareAIPlayerRoadPositions_00452911:
        MOV eax, dword ptr [ebx]
    CompareAIPlayerRoadPositions_00452913:
        MOV ecx, ebx
    CompareAIPlayerRoadPositions_00452915:
        CALL dword ptr [eax + 0x34]
    CompareAIPlayerRoadPositions_00452918:
        FSTP dword ptr [esp + 0x20]
    CompareAIPlayerRoadPositions_0045291c:
        MOV eax, dword ptr [ebp]
    CompareAIPlayerRoadPositions_0045291f:
        MOV ecx, ebp
    CompareAIPlayerRoadPositions_00452921:
        CALL dword ptr [eax + 0x34]
    CompareAIPlayerRoadPositions_00452924:
        FLD dword ptr [esp + 0x20]
    CompareAIPlayerRoadPositions_00452928:
        FSUBRP st(1), st(0)
    CompareAIPlayerRoadPositions_0045292a:
        MOV eax, dword ptr [esp + 0x38]
    CompareAIPlayerRoadPositions_0045292e:
        FSTP dword ptr [eax]
    CompareAIPlayerRoadPositions_00452930:
        MOV edx, dword ptr [ebp]
    CompareAIPlayerRoadPositions_00452933:
        MOV ecx, ebp
    CompareAIPlayerRoadPositions_00452935:
        CALL dword ptr [edx + 0x30]
    CompareAIPlayerRoadPositions_00452938:
        TEST eax, eax
    CompareAIPlayerRoadPositions_0045293a:
        JNE CompareAIPlayerRoadPositions_004529c8
    CompareAIPlayerRoadPositions_00452940:
        MOV edx, dword ptr [esp + 0x38]
    CompareAIPlayerRoadPositions_00452944:
        FLD dword ptr [edx]
    CompareAIPlayerRoadPositions_00452946:
        FCOMP dword ptr [aiplayerLiteral_008fa228]
    CompareAIPlayerRoadPositions_0045294c:
        FNSTSW ax
    CompareAIPlayerRoadPositions_0045294e:
        SAHF
    CompareAIPlayerRoadPositions_0045294f:
        JBE CompareAIPlayerRoadPositions_004529c8
    CompareAIPlayerRoadPositions_00452951:
        CALL aiRoadRegistry
    CompareAIPlayerRoadPositions_00452956:
        PUSH -1
    CompareAIPlayerRoadPositions_00452958:
        MOV ecx, eax
    CompareAIPlayerRoadPositions_0045295a:
        CALL aiTrackLength
    CompareAIPlayerRoadPositions_0045295f:
        MOV ecx, ebx
    CompareAIPlayerRoadPositions_00452961:
        FNSTCW word ptr [esp]
    CompareAIPlayerRoadPositions_00452964:
        MOVZX eax, word ptr [esp]
    CompareAIPlayerRoadPositions_00452968:
        OR eax, 0xc00
    CompareAIPlayerRoadPositions_0045296d:
        MOV dword ptr [esp + 8], eax
    CompareAIPlayerRoadPositions_00452971:
        FLDCW word ptr [esp + 8]
    CompareAIPlayerRoadPositions_00452975:
        FISTP dword ptr [esp + 0x10]
    CompareAIPlayerRoadPositions_00452979:
        FLDCW word ptr [esp]
    CompareAIPlayerRoadPositions_0045297c:
        MOV edi, dword ptr [esp + 0x10]
    CompareAIPlayerRoadPositions_00452980:
        MOV eax, dword ptr [ebx]
    CompareAIPlayerRoadPositions_00452982:
        CALL dword ptr [eax + 0x34]
    CompareAIPlayerRoadPositions_00452985:
        MOV edx, edi
    CompareAIPlayerRoadPositions_00452987:
        SHR edx, 0x1f
    CompareAIPlayerRoadPositions_0045298a:
        ADD edx, edi
    CompareAIPlayerRoadPositions_0045298c:
        SAR edx, 1
    CompareAIPlayerRoadPositions_0045298e:
        MOV dword ptr [esp + 0x18], edx
    CompareAIPlayerRoadPositions_00452992:
        FILD dword ptr [esp + 0x18]
    CompareAIPlayerRoadPositions_00452996:
        FXCH st(1)
    CompareAIPlayerRoadPositions_00452998:
        FCOMP st(1)
    CompareAIPlayerRoadPositions_0045299a:
        FNSTSW ax
    CompareAIPlayerRoadPositions_0045299c:
        SAHF
    CompareAIPlayerRoadPositions_0045299d:
        FSTP dword ptr [esp + 0x20]
    CompareAIPlayerRoadPositions_004529a1:
        JAE CompareAIPlayerRoadPositions_004529c8
    CompareAIPlayerRoadPositions_004529a3:
        MOV eax, dword ptr [ebp]
    CompareAIPlayerRoadPositions_004529a6:
        MOV ecx, ebp
    CompareAIPlayerRoadPositions_004529a8:
        CALL dword ptr [eax + 0x34]
    CompareAIPlayerRoadPositions_004529ab:
        FCOMP dword ptr [esp + 0x20]
    CompareAIPlayerRoadPositions_004529af:
        FNSTSW ax
    CompareAIPlayerRoadPositions_004529b1:
        SAHF
    CompareAIPlayerRoadPositions_004529b2:
        JBE CompareAIPlayerRoadPositions_004529c8
    CompareAIPlayerRoadPositions_004529b4:
        MOV dword ptr [esp + 0x18], edi
    CompareAIPlayerRoadPositions_004529b8:
        MOV eax, dword ptr [esp + 0x38]
    CompareAIPlayerRoadPositions_004529bc:
        MOV edx, dword ptr [esp + 0x38]
    CompareAIPlayerRoadPositions_004529c0:
        FILD dword ptr [esp + 0x18]
    CompareAIPlayerRoadPositions_004529c4:
        FSUBR dword ptr [eax]
    CompareAIPlayerRoadPositions_004529c6:
        FSTP dword ptr [edx]
    CompareAIPlayerRoadPositions_004529c8:
        FLD dword ptr [ebx + 0xc]
    CompareAIPlayerRoadPositions_004529cb:
        MOV edx, dword ptr [esp + 0x3c]
    CompareAIPlayerRoadPositions_004529cf:
        MOV eax, 1
    CompareAIPlayerRoadPositions_004529d4:
        FSUB dword ptr [ebp + 0xc]
    CompareAIPlayerRoadPositions_004529d7:
        FSTP dword ptr [edx]
    CompareAIPlayerRoadPositions_004529d9:
        ADD esp, 0x24
    CompareAIPlayerRoadPositions_004529dc:
        POP ebx
    CompareAIPlayerRoadPositions_004529dd:
        POP ebp
    CompareAIPlayerRoadPositions_004529de:
        POP edi
    CompareAIPlayerRoadPositions_004529df:
        RET 0xc
    CompareAIPlayerRoadPositions_004529e2:
        XOR eax, eax
    CompareAIPlayerRoadPositions_004529e4:
        ADD esp, 0x24
    CompareAIPlayerRoadPositions_004529e7:
        POP ebx
    CompareAIPlayerRoadPositions_004529e8:
        POP ebp
    CompareAIPlayerRoadPositions_004529e9:
        POP edi
    CompareAIPlayerRoadPositions_004529ea:
        RET 0xc
    }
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
__declspec(naked) float __fastcall EvaluatePhysicalVehicleTorque(NativeScoreVehicle*, void*, float) { //0049cf54
    __asm {
    EvaluatePhysicalVehicleTorque_0049cf54:
        FLD dword ptr [esp + 4]
    EvaluatePhysicalVehicleTorque_0049cf58:
        FLD dword ptr [aiplayerLiteral_008faf20]
    EvaluatePhysicalVehicleTorque_0049cf5e:
        FADD dword ptr [ecx + 0x304]
    EvaluatePhysicalVehicleTorque_0049cf64:
        FXCH st(1)
    EvaluatePhysicalVehicleTorque_0049cf66:
        FCOM dword ptr [ecx + 0x510]
    EvaluatePhysicalVehicleTorque_0049cf6c:
        FNSTSW ax
    EvaluatePhysicalVehicleTorque_0049cf6e:
        SAHF
    EvaluatePhysicalVehicleTorque_0049cf6f:
        JA EvaluatePhysicalVehicleTorque_0049cf9a
    EvaluatePhysicalVehicleTorque_0049cf71:
        FLD dword ptr [aiplayerLiteral_008faf24]
    EvaluatePhysicalVehicleTorque_0049cf77:
        FCOM st(1)
    EvaluatePhysicalVehicleTorque_0049cf79:
        FNSTSW ax
    EvaluatePhysicalVehicleTorque_0049cf7b:
        SAHF
    EvaluatePhysicalVehicleTorque_0049cf7c:
        JB EvaluatePhysicalVehicleTorque_0049cf85
    EvaluatePhysicalVehicleTorque_0049cf7e:
        FSTP st(1)
    EvaluatePhysicalVehicleTorque_0049cf80:
        FSTP st(1)
    EvaluatePhysicalVehicleTorque_0049cf82:
        RET 4
    EvaluatePhysicalVehicleTorque_0049cf85:
        FSTP st(0)
    EvaluatePhysicalVehicleTorque_0049cf87:
        FLD dword ptr [ecx + 0x594]
    EvaluatePhysicalVehicleTorque_0049cf8d:
        FMULP st(1), st(0)
    EvaluatePhysicalVehicleTorque_0049cf8f:
        FADD dword ptr [ecx + 0x598]
    EvaluatePhysicalVehicleTorque_0049cf95:
        FMULP st(1), st(0)
    EvaluatePhysicalVehicleTorque_0049cf97:
        RET 4
    EvaluatePhysicalVehicleTorque_0049cf9a:
        FCOM dword ptr [ecx + 0x514]
    EvaluatePhysicalVehicleTorque_0049cfa0:
        FNSTSW ax
    EvaluatePhysicalVehicleTorque_0049cfa2:
        SAHF
    EvaluatePhysicalVehicleTorque_0049cfa3:
        JBE EvaluatePhysicalVehicleTorque_0049cfd8
    EvaluatePhysicalVehicleTorque_0049cfa5:
        FCOM dword ptr [ecx + 0x53c]
    EvaluatePhysicalVehicleTorque_0049cfab:
        FNSTSW ax
    EvaluatePhysicalVehicleTorque_0049cfad:
        SAHF
    EvaluatePhysicalVehicleTorque_0049cfae:
        JB EvaluatePhysicalVehicleTorque_0049cfbd
    EvaluatePhysicalVehicleTorque_0049cfb0:
        FSTP st(0)
    EvaluatePhysicalVehicleTorque_0049cfb2:
        FSTP st(0)
    EvaluatePhysicalVehicleTorque_0049cfb4:
        FLD dword ptr [aiplayerLiteral_008faf24]
    EvaluatePhysicalVehicleTorque_0049cfba:
        RET 4
    EvaluatePhysicalVehicleTorque_0049cfbd:
        FLD dword ptr [ecx + 0x59c]
    EvaluatePhysicalVehicleTorque_0049cfc3:
        FMUL st(0), st(1)
    EvaluatePhysicalVehicleTorque_0049cfc5:
        FADD dword ptr [ecx + 0x5a0]
    EvaluatePhysicalVehicleTorque_0049cfcb:
        FMULP st(1), st(0)
    EvaluatePhysicalVehicleTorque_0049cfcd:
        FADD dword ptr [ecx + 0x5a4]
    EvaluatePhysicalVehicleTorque_0049cfd3:
        FMULP st(1), st(0)
    EvaluatePhysicalVehicleTorque_0049cfd5:
        RET 4
    EvaluatePhysicalVehicleTorque_0049cfd8:
        FLD dword ptr [ecx + 0x58c]
    EvaluatePhysicalVehicleTorque_0049cfde:
        FMULP st(1), st(0)
    EvaluatePhysicalVehicleTorque_0049cfe0:
        FADD dword ptr [ecx + 0x590]
    EvaluatePhysicalVehicleTorque_0049cfe6:
        FMULP st(1), st(0)
    EvaluatePhysicalVehicleTorque_0049cfe8:
        RET 4
    }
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
__declspec(naked) std::int32_t __fastcall aiFindOptionalRoad(NativeScoreRoadRegistry*, void*, float) { //00456cbc
    __asm {
    aiFindOptionalRoad_00456cbc:
        SUB esp, 0x30
    aiFindOptionalRoad_00456cbf:
        MOV eax, ecx
    aiFindOptionalRoad_00456cc1:
        MOV edx, 1
    aiFindOptionalRoad_00456cc6:
        MOV ecx, dword ptr [eax + 0x14]
    aiFindOptionalRoad_00456cc9:
        CMP ecx, 1
    aiFindOptionalRoad_00456ccc:
        JLE aiFindOptionalRoad_00456d64
    aiFindOptionalRoad_00456cd2:
        MOV eax, dword ptr [eax + 0x18]
    aiFindOptionalRoad_00456cd5:
        MOV dword ptr [esp + 0x2c], eax
    aiFindOptionalRoad_00456cd9:
        FLD dword ptr [esp + 0x34]
    aiFindOptionalRoad_00456cdd:
        FNSTCW word ptr [esp]
    aiFindOptionalRoad_00456ce0:
        MOVZX eax, word ptr [esp]
    aiFindOptionalRoad_00456ce4:
        OR eax, 0xc00
    aiFindOptionalRoad_00456ce9:
        MOV dword ptr [esp + 8], eax
    aiFindOptionalRoad_00456ced:
        FLDCW word ptr [esp + 8]
    aiFindOptionalRoad_00456cf1:
        FISTP dword ptr [esp + 0x10]
    aiFindOptionalRoad_00456cf5:
        FLDCW word ptr [esp]
    aiFindOptionalRoad_00456cf8:
        MOV eax, dword ptr [esp + 0x10]
    aiFindOptionalRoad_00456cfc:
        MOV dword ptr [esp + 0x24], ebx
    aiFindOptionalRoad_00456d00:
        MOV dword ptr [esp + 0x20], esi
    aiFindOptionalRoad_00456d04:
        MOV dword ptr [esp + 0x1c], edi
    aiFindOptionalRoad_00456d08:
        MOV dword ptr [esp + 0x18], ebp
    aiFindOptionalRoad_00456d0c:
        MOV ebx, dword ptr [esp + 0x2c]
    aiFindOptionalRoad_00456d10:
        MOV esi, dword ptr [ebx + edx*4]
    aiFindOptionalRoad_00456d13:
        LEA ebx, [esi + 0x10]
    aiFindOptionalRoad_00456d16:
        ADD esi, 0x14
    aiFindOptionalRoad_00456d19:
        MOV edi, dword ptr [ebx]
    aiFindOptionalRoad_00456d1b:
        MOV ebp, dword ptr [ebx + 4]
    aiFindOptionalRoad_00456d1e:
        MOV dword ptr [esp + 0x28], edi
    aiFindOptionalRoad_00456d22:
        CMP edi, ebp
    aiFindOptionalRoad_00456d24:
        JGE aiFindOptionalRoad_00456d2a
    aiFindOptionalRoad_00456d26:
        MOV edi, ebx
    aiFindOptionalRoad_00456d28:
        JMP aiFindOptionalRoad_00456d2c
    aiFindOptionalRoad_00456d2a:
        MOV edi, esi
    aiFindOptionalRoad_00456d2c:
        CMP eax, dword ptr [edi]
    aiFindOptionalRoad_00456d2e:
        JGE aiFindOptionalRoad_00456d34
    aiFindOptionalRoad_00456d30:
        XOR ebx, ebx
    aiFindOptionalRoad_00456d32:
        JMP aiFindOptionalRoad_00456d4b
    aiFindOptionalRoad_00456d34:
        MOV edi, dword ptr [esp + 0x28]
    aiFindOptionalRoad_00456d38:
        CMP edi, ebp
    aiFindOptionalRoad_00456d3a:
        JG aiFindOptionalRoad_00456d3e
    aiFindOptionalRoad_00456d3c:
        MOV ebx, esi
    aiFindOptionalRoad_00456d3e:
        CMP eax, dword ptr [ebx]
    aiFindOptionalRoad_00456d40:
        JG aiFindOptionalRoad_00456d49
    aiFindOptionalRoad_00456d42:
        MOV ebx, 1
    aiFindOptionalRoad_00456d47:
        JMP aiFindOptionalRoad_00456d4b
    aiFindOptionalRoad_00456d49:
        XOR ebx, ebx
    aiFindOptionalRoad_00456d4b:
        TEST ebx, ebx
    aiFindOptionalRoad_00456d4d:
        JNE aiFindOptionalRoad_00456d6f
    aiFindOptionalRoad_00456d4f:
        INC edx
    aiFindOptionalRoad_00456d50:
        CMP edx, ecx
    aiFindOptionalRoad_00456d52:
        JL aiFindOptionalRoad_00456d0c
    aiFindOptionalRoad_00456d54:
        MOV ebx, dword ptr [esp + 0x24]
    aiFindOptionalRoad_00456d58:
        MOV esi, dword ptr [esp + 0x20]
    aiFindOptionalRoad_00456d5c:
        MOV edi, dword ptr [esp + 0x1c]
    aiFindOptionalRoad_00456d60:
        MOV ebp, dword ptr [esp + 0x18]
    aiFindOptionalRoad_00456d64:
        MOV eax, 0xffffffff
    aiFindOptionalRoad_00456d69:
        ADD esp, 0x30
    aiFindOptionalRoad_00456d6c:
        RET 4
    aiFindOptionalRoad_00456d6f:
        MOV ebx, dword ptr [esp + 0x24]
    aiFindOptionalRoad_00456d73:
        MOV esi, dword ptr [esp + 0x20]
    aiFindOptionalRoad_00456d77:
        MOV edi, dword ptr [esp + 0x1c]
    aiFindOptionalRoad_00456d7b:
        MOV ebp, dword ptr [esp + 0x18]
    aiFindOptionalRoad_00456d7f:
        MOV eax, edx
    aiFindOptionalRoad_00456d81:
        ADD esp, 0x30
    aiFindOptionalRoad_00456d84:
        RET 4
    }
}
// END AI PLAYER SOURCE KERNELS
}
