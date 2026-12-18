#include "GameDynamicActors.h"
#include "GameRaceComposition.h"
#include "GameLiftedTraffic.h"
#include "GameRaceTraffic.h"

#include "GameApplicationWorld.h"
#include "GameState.h"
#include "GameRaceModuleState.h"
#include "GameReplayEffects.h"
#include "GameProcessCameraGate.h"
#include "GameProcessFoundation.h"
#include "GameProcessPhysicalConsole.h"
#include "GameProcessPhysicalControls.h"
#include "GameProcessPhysicalObjects.h"
#include "GameProcessPhysicalSceneInput.h"
#include "GameProcessPhysics.h"
#include "GameProcessScreenLog.h"
#include "GameProcessStreamingEnvironment.h"
#include "GameRacePhysicalSceneServices.h"
#include "GameRaceReplayLifecycle.h"
#include "GameReplayOrdinaryScene.h"
#include "GameReplaySceneTable.h"
#include "OrdinaryReplayPose.h"
#include "GameRaceSessionServices.h"
#include "GameProcessVehicleEffectPrototypes.h"
#include "GameRadioProfiles.h"
#include "game/GamePlayerCar.h"
#include "game/GameVehicleEffectServices.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "game/PlayerTab.h"
#include "game/ScoreReplayServices.h"
#include "game/EndRace.h"
#include "game/TrackInfo.h"
#include "../lifted/Lifted_race.h"
#include <cstring>

// 00406781: bind the game thread before calling the traffic DLL's cdecl entry point.
extern "C" void __cdecl lrcInitTraffic(void* host,int mode,const char* config) {
    using Init=void (__cdecl*)(void*,int,const char*);
    lrc::game::BindGameTrafficHornThread();
    raceProcess.get<Init, 0x4>()(host,mode,config);
}

namespace lrc::game {
namespace {
void RebuildNativePlayerVehicles(std::uint8_t mode) { //004db3d4, native CL = mode
    __asm { movzx ecx, mode
            call lrcFn_004db3d4 }
}

//Backend bodies reconstructed by lifting the original machine code (see tools/lift).
class LiftedRaceBackend final : public GameRaceSessionBackend {
public:
    void RebuildPlayerVehicles(std::uint8_t mode) override { RebuildNativePlayerVehicles(mode); }
    void ReloadTrafficDefinitions() override { __asm call lrcFn_004061fc }
    void PrepareTrafficActors() override { traffic::prepareActors(); }
    void ClearTrafficActors() override { traffic::clearActors(); }
    void InitializeCheckpointActors() override { lrc::game::InitializeCheckpointActors(); }
    void ClearCheckpointActors() override { lrc::game::ClearCheckpointActors(); }
    void BeginNetworkRace() override { BeginNetworkRaceSession(); }
    void StopReplayPlayback(std::uint8_t resumeGame) override { //00510b34, native CL
        StopGameReplayPlayback(resumeGame);
    }
};

template<class T>
NativeRaceReplayHandler Handler(T body) { return reinterpret_cast<NativeRaceReplayHandler>(body); }

const NativeDefaultRaceReplayHandlers& DefaultReplayHandlers() {
    static const NativeDefaultRaceReplayHandlers handlers{
        Handler(race_events::damage), Handler(race_events::window), Handler(race_events::particle), Handler(race_events::flare),
        Handler(race_events::reset), Handler(race_events::zeroDamage), Handler(race_events::driver), Handler(race_events::trash),
        Handler(race_events::explosion), Handler(race_events::trick), Handler(race_events::adrenaline)};
    return handlers;
}


enum class FileEventOwner { Vehicle, Transient, Damage, WheelEffects, Particle };

std::int32_t ReadReplayIndex(const void* payload, std::size_t offset) {
    std::int32_t value;
    std::memcpy(&value, static_cast<const std::uint8_t*>(payload) + offset, sizeof(value));
    return value;
}

bool HasVehicleEventOwner(const NativeScoreVehicle& vehicle, FileEventOwner owner) {
    switch (owner) {
    case FileEventOwner::Transient:
    case FileEventOwner::Particle:
        return vehicle.transientState != nullptr;
    case FileEventOwner::Damage:
        return vehicle.scoreDamage != nullptr;
    case FileEventOwner::WheelEffects: {
        // 004C7468 reads this borrowed wheel-effects receiver at +784.
        const void* wheelEffects;
        std::memcpy(&wheelEffects, reinterpret_cast<const std::uint8_t*>(&vehicle) + 0x784,
            sizeof(wheelEffects));
        return wheelEffects != nullptr;
    }
    case FileEventOwner::Vehicle:
        return true;
    }
    return false;
}

template<auto Body, std::int32_t MinimumSize, std::size_t VehicleOffset = 0,
    FileEventOwner Owner = FileEventOwner::Vehicle>
void __fastcall GuardFileReplayVehicleEvent(const void* payload, std::int32_t size, std::uint32_t auxiliary) {
    const auto& replay = ScoreReplayServices::Required();
    if (replay.PlaybackSceneActive()) {
        if (!payload || size < MinimumSize) return;
        if constexpr (Owner == FileEventOwner::Particle) {
            // Original 0046125C returns before resolving the vehicle for a negative emitter index.
            if (ReadReplayIndex(payload, 4) < 0) return;
        }
        const auto index = ReadReplayIndex(payload, VehicleOffset);
        const auto& vehicles = replay.NativeState().vehicles; // raw 0093130C, including ambient traffic
        if (index < 0 || index >= vehicles.count || !vehicles.entries) return;
        const auto* vehicle = vehicles.entries[index];
        if (!vehicle || !HasVehicleEventOwner(*vehicle, Owner)) return;
    }
    using EventBody = void (__fastcall*)(const void*, std::int32_t, std::uint32_t);
    reinterpret_cast<EventBody>(Body)(payload, size, auxiliary);
}

const NativeDefaultRaceReplayHandlers& FileReplayHandlers() {
    static const NativeDefaultRaceReplayHandlers handlers{
        reinterpret_cast<NativeRaceReplayHandler>(&GuardFileReplayVehicleEvent<race_events::damage, 12, 0, FileEventOwner::Damage>),
        reinterpret_cast<NativeRaceReplayHandler>(&GuardFileReplayVehicleEvent<race_events::window, 12, 0, FileEventOwner::WheelEffects>),
        reinterpret_cast<NativeRaceReplayHandler>(&GuardFileReplayVehicleEvent<race_events::particle, 8, 0, FileEventOwner::Particle>),
        reinterpret_cast<NativeRaceReplayHandler>(&GuardFileReplayVehicleEvent<race_events::flare, 8, 0, FileEventOwner::Transient>),
        reinterpret_cast<NativeRaceReplayHandler>(&GuardFileReplayVehicleEvent<race_events::reset, 4>),
        reinterpret_cast<NativeRaceReplayHandler>(&GuardFileReplayVehicleEvent<race_events::zeroDamage, 4>),
        reinterpret_cast<NativeRaceReplayHandler>(&GuardFileReplayVehicleEvent<race_events::driver, 6>),
        Handler(race_events::trash),
        reinterpret_cast<NativeRaceReplayHandler>(&GuardFileReplayVehicleEvent<race_events::explosion, 8, 4>),
        reinterpret_cast<NativeRaceReplayHandler>(&GuardFileReplayVehicleEvent<race_events::trick, 8, 4>),
        reinterpret_cast<NativeRaceReplayHandler>(&GuardFileReplayVehicleEvent<race_events::adrenaline, 8, 4>)};
    return handlers;
}

class CommandLineReplayWorld final : public ScoreReplayWorldServices {
public:
    void ClearGame() override {
        // A file replay can reach InitializeLatest without entering a race.
        if (!GameRaceSessionServices::Bound()) RunRaceCompositionProvider();
        (void)GameRaceSessionServices::Required();
        lrc_score_players::ClearPlayers();
    }
    void LoadPilotDefinitions() override { lrc::game::LoadPilotDefinitions(); }
    void PreparePlayers() override { lrc_score_players::PreparePlayers(); }
    bool CreatePlayer(std::int32_t index, const char* config) override {
        return lrc_score_players::CreatePlayer(index, config);
    }
    NativeScoreEquipment* ModelIndex(const char* name) override { return lrc::game::ModelIndex(name); }
    void AddCar(NativeScorePlayer* player, NativeScoreEquipment* model, bool select) override {
        AddGarageCar(player, model, select);
    }
    void LoadCarConfiguration(NativeScoreCar* car, const foundation::DataBlock& block, bool loadModel) override {
        lrc::game::LoadCarConfiguration(car, &block, loadModel);
    }
    void SetCharacter(NativeScorePlayer* player, std::int32_t character) override {
        player->setCharacter(character);
    }
    void SelectPlayer(std::int32_t index) override { lrc_score_players::SelectPlayer(index); }
    void RebuildWorld(bool mode) override { RebuildNativePlayerVehicles(static_cast<std::uint8_t>(mode)); }
    void SpawnVehicle(NativeScorePlayer* player, bool visible) override {
        // 004f5710 exposes the character actor after the vehicle rebuild.
        player->setActorsVisible(static_cast<std::uint8_t>(visible));
    }
    void InitializeScene() override {
        GameProcessPhysicalControls::Required().InitializeReplayBindings();
        GameRaceReplayLifecycleServices::Required().PreparePlayback(FileReplayHandlers());
        InitializeGameRacePhysicalScene();
    }
};
}

ScoreReplayWorldServices& GameCommandLineReplayWorld() {
    static CommandLineReplayWorld world;
    return world;
}

void InitializeRaceModules() {
    static const bool ready = [] {
        race_modules::initScene();
        race_modules::initDialogs();
        race_modules::initPause();
        race_modules::initEndRace();
        return true;
    }();
    (void)ready;
}

void ModeOwnerCall0050dde4() {
    GameRaceReplayLifecycleServices::Required().UnregisterDefaultHandlers(DefaultReplayHandlers());
}

void ComposeRaceSession(GameRaceCompositionInputs& in) {
    InitializeRaceModules();
    static GameRaceFinishServices finish(GameRaceFinishState{
        raceReplay.get<NativeReplaySceneActivation, 0x1a0>(),
        raceReplay.get<std::uint8_t, 0x1f8>(),
        raceReplay.get<std::uint8_t, 0x1fc>()});
    finish.Activate();
    //The 14-slot physical scene methods are the lifted original table 009c97e0.
    in.controls.SceneStorage().originalTableToken = reinterpret_cast<std::uint32_t>(lrcVt_009c97e0);




    static NativeRaceReplayLifecycleState state{
        NativeRaceReplayConfiguration{
            raceSamplePeriod, raceSampleCount,
            raceReplayRange, raceReplayScale,
            raceReplaySpeed, raceReplayDuration,
            raceReplayClock, raceReplayName.get<NativeScoreString>(),
            raceReplayEnabled, raceReplayInterval,
            raceReplayStep, raceReplayPending,
            raceReplayPaused, raceReplayDistance},
        raceReplay.get<ScoreNativeTable<NativeRaceReplayHandlerRecord>, 0xa4>(),
        raceReplay.get<ScoreNativeTable<NativeRaceReplayHandlerRecord>, 0xb4>()};
    if (!state.ordinaryHandlers.allocator) state.ordinaryHandlers.initialize(lrc_score_host::manager2Allocator);
    if (!state.smartHandlers.allocator) state.smartHandlers.initialize(lrc_score_host::manager2Allocator);
    if (!state.configuration.preStartCameraPrefix.allocator)
        state.configuration.preStartCameraPrefix = NativeScoreString{0, 0, nullptr, lrc_score_host::stringAllocator};
    static GameRaceReplayLifecycleServices lifecycle(state, in.replay, in.replayLua);
    lifecycle.ActivateBindings();

    static auto& placements = raceEffects.get<ScoreNativeTable<NativeRacePhysicalPlacementRecord>, 0x160>();
    if (!placements.allocator) placements.initialize(lrc_score_host::manager2Allocator);
    static GameRacePhysicalSceneServices physicalScene(in.process, GameModeServices::Required(), in.physics,
        in.controls, in.gate, in.objects, in.console, in.input, in.physical, in.replay, in.tracks,
        placements, racePlacementMode);
    physicalScene.ActivateBindings();

    static LiftedRaceBackend backend;
    static GameRaceSessionServices session(in.process, GameModeServices::Required(), in.world,
        in.environment, in.controls, in.gate, in.physical, in.replay, lifecycle, DefaultReplayHandlers(), in.screenLog,
        physicalScene, reinterpret_cast<NativeReplaySceneActivation&>(in.controls.SceneStorage()), backend);
    session.ActivateBindings();
    using Scene = NativeGameExtendedSceneMethods;
    PublishOrdinaryReplayScene({
        reinterpret_cast<decltype(Scene::activate)>(&ReplayOrdinaryActivate),
        reinterpret_cast<decltype(Scene::deactivate)>(&ReplayOrdinaryDeactivate),
        reinterpret_cast<decltype(Scene::key)>(&ReplayOrdinaryKeyboard),
        reinterpret_cast<decltype(Scene::beginFrame)>(&ReplayOrdinaryBeginFrame)});
}
namespace {
std::function<void()>& Provider() { static std::function<void()> provider; return provider; }
}
void SetRaceCompositionProvider(std::function<void()> provider) { Provider() = std::move(provider); }
void RunRaceCompositionProvider() {
    auto provider = std::move(Provider());
    Provider() = nullptr;
    if (provider) provider();
}
}
