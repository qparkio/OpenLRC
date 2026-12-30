#include "GameDynamicActors.h"
#include "GameRaceComposition.h"
#include "GameRacePlayerVehicleBindings.h"
#include "GameLiftedTraffic.h"
#include "GameRaceTraffic.h"

#include "GameApplicationWorld.h"
#include "GameState.h"
#include "GameRaceModuleState.h"
#include "GameCurrentScene.h"
#include "GameAudioScene.h"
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

#include "GameIniFiles.h"
#include "GameNativeConsoleProcessors.h"
#include "game/GameCareer.h"
#include "game/GameTrackStorage.h"
#include "game/GameCarPlayer.h"
#include "game/LadaGameMode.h"
#include <algorithm>
#include <stdexcept>
#include <string>
#include <windows.h>

namespace lrc::game::traffic {
namespace {
struct Obstacle {
    void** methods;
    NativeScoreVehicle* vehicle;
};
static_assert(sizeof(PlayerVehicle) == 0x50 && offsetof(PlayerVehicle, flags) == 0x4c);
static_assert(sizeof(Obstacle) == 8);

template<class T> T* allocate() {
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4438>();
    auto* data = heap->methods->allocate(heap, sizeof(T));
    if (!data) throw std::bad_alloc();
    return new(data) T{};
}

Host* makeHost() {
    auto* host = allocate<Host>();
    auto* heap = raceEditor.get<NativeScoreAllocator*, 0x4430>();
    host->methods = lrcVt_009bc4c0;
    host->drivers.initialize(heap);
    host->objects.initialize(heap);
    host->cars.initialize(heap);
    host->extra.initialize(heap);
    for (auto& table : host->scratch) table.initialize(heap);
    try {
        using namespace lrc_score_players;
        for (int i = 0; i < getActivePlayerCount(); ++i) {
            auto* player = getActivePlayer(i);
            const int slot = host->objects.append(nullptr);
            auto* car = allocate<PlayerVehicle>();
            host->objects.entries[slot] = car;
            car->methods = lrcVt_009bc410;
            car->vehicle = PhysicalPlayerVehicle(player);
            car->type = player == getLocalPlayer() ? 2 : 4;
            std::fill_n(car->timers, 8, -1.0f);
        }
        auto& vehicles = raceVehiclePhysics.get<ScoreNativeTable<NativeScoreVehicle*>, 0xc>();
        for (int i = 0; i < vehicles.count; ++i) {
            auto* vehicle = vehicles.entries[i];
            if (vehicle->methods->command(vehicle, 0x10000001) & 0xff) continue;
            const int slot = host->extra.append(nullptr);
            auto* obstacle = allocate<Obstacle>();
            host->extra.entries[slot] = obstacle;
            obstacle->methods = lrcVt_009bc3f8;
            obstacle->vehicle = vehicles.entries[i];
        }
    } catch (...) {
        destroyHost(*host);
        throw;
    }
    return host;
}

bool bindModule() {
    auto& module = raceProcess.get<HMODULE>();
    if (module) return true;
    char filename[MAX_PATH]{};
    const auto length = GetModuleFileNameA(nullptr, filename, MAX_PATH);
    if (length > 8 && length < MAX_PATH && !_stricmp(filename + length - 8, "-dev.exe"))
        module = LoadLibraryA("GameTraffic-dev.dll");
    if (!module) module = LoadLibraryA("GameTraffic.dll");
    if (!module) return false;
    using Version = int (__cdecl*)();
    const auto version = reinterpret_cast<Version>(GetProcAddress(module, "get_traffic_version"));
    if (!version || version() != 8) {
        FreeLibrary(module);
        module = nullptr;
        throw std::runtime_error("GameTraffic.dll requires interface version 8");
    }
    raceProcess.get<FARPROC, 0x04>() = GetProcAddress(module, "init_traffic");
    raceProcess.get<FARPROC, 0x08>() = GetProcAddress(module, "close_traffic");
    raceProcess.get<FARPROC, 0x0c>() = GetProcAddress(module, "act_traffic");
    raceProcess.get<FARPROC, 0x10>() = GetProcAddress(module, "traffic_process_console_command");
    raceProcess.get<FARPROC, 0x14>() = GetProcAddress(module, "render_traffic");
    raceProcess.get<FARPROC, 0x18>() = GetProcAddress(module, "traffic_on_game_event");
    return true;
}

std::string configFile() {
    auto* mode = racePlayers.get<NativeLadaGameMode*, 0x1c0>();
    if (mode->methods->startup(mode) == 1) {
        GameIniFiles files(GameFoundationBridge::Required().Files());
        foundation::IniReader settings;
        settings.LoadFileAndSelect(raceSettingsFile, "game", files);
        return settings.GetString("traffic_cfg", "");
    }
    auto* career = racePlayers.get<NativeGameCareer*, 0x1e4>();
    if (!career || !career->currentRace) return {};
    const auto& race = *career->currentRace;
    return track_storage::Text(raceShop.get<std::uint8_t, 0x138>()
        ? race.freeRideTrafficConfig : race.trafficConfig);
}

int trafficMode(const NativeScoreRace* race) {
    if (!race) return -1;
    switch (race->mode) {
    case 0: return 0;
    case 5: return 2;
    case 7: return 1;
    default: return -1;
    }
}
} // namespace

void reloadDefinitions() {
    if (!bindModule()) return;
    current() = makeHost();
    if (raceProcess.get<FARPROC, 0x10>())
        RegisterGameNativeConsoleProcessor(&raceProcess.get<NativeGameConsoleProcessor, 0x20>());
    using Init = void (__cdecl*)(void*, int, const char*);
    if (auto init = raceProcess.get<Init, 4>()) {
        auto* race = NativeTrackCatalog().getCurrentRace();
        const auto config = configFile();
        BindGameTrafficHornThread();
        init(current(), trafficMode(race), config.c_str());
    }
    raceProcess.get<int, 0x58>() = 0;
}
} // namespace lrc::game::traffic

namespace lrc::game {
namespace {
class RaceSessionBackend final : public GameRaceSessionBackend {
public:
    void RebuildPlayerVehicles(std::uint8_t mode) override { RebuildRaceVehicles(mode); }
    void ReloadTrafficDefinitions() override { traffic::reloadDefinitions(); }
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
    void RebuildWorld(bool mode) override { RebuildRaceVehicles(static_cast<std::uint8_t>(mode)); }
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

namespace {
bool raceModulesReady = false;

void InitializeRaceModules() {
    if (raceModulesReady) return;
    race_modules::initScene();
    race_modules::initDialogs();
    race_modules::initPause();
    race_modules::initEndRace();
    raceModulesReady = true;
}
}

void ShutdownRaceModules() {
    if (!raceModulesReady) return;
    auto& finish = raceReplay.get<NativeReplaySceneActivation, 0x1a0>();
    if (GameCurrentScene() == &finish) SetGameSceneActivation(nullptr);
    if (reinterpret_cast<const void*>(finish.methods) == lrcVt_009d32f8)
        GameExtendedSceneDispatch(finish).destroy(&finish, 0);
    ReleaseGamePauseFrame();
    raceModulesReady = false;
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

    static RaceSessionBackend backend;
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
