#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include "GameProcessMenuGame.h"
#include "GameState.h"
#include "GameLiftedGlobalNames.h"
#include "memory/MathPowerDouble.h"
#include "GameProcessInput.h"
#include "GameProcessMovies.h"
#include "GameProcessGui.h"
#include "GameApplicationStartup.h"
#include "GameGuiLua.h"
#include "GameGuiSounds.h"
#include "GameLocalizationBridge.h"
#include "LrcLog.h"
#include "game/GameCareer.h"
#include "game/GameGarageVisualServices.h"
#include "game/GamePlayer.h"
#include "game/GamePlayerActors.h"
#include "game/GameSavedProfiles.h"
#include "game/GameTrackStorage.h"
#include "game/PlayerTab.h"
#include "game/TrackInfo.h"
#include "net/GameNetworkNative.h"
#include "native_shader_names.h"
#include "native_dxt_encoder.h"
#include "memory/MathCpuDispatch.h"
#include <windows.h>
#include <cerrno>
#include <cstring>
#include <stdexcept>
#include <string>

namespace lrc::game {
namespace {
GameProcessMenuGame* activeMenuGame = nullptr;
struct FmodModules {
    HMODULE ex = nullptr, event = nullptr;
    FmodModules() {
        ex = ::LoadLibraryW(L"fmodex.dll");
        if (!ex) throw std::runtime_error("Cannot load shipped fmodex.dll (Win32 " + std::to_string(::GetLastError()) + ")");
        event = ::LoadLibraryW(L"fmod_event.dll");
        if (!event) {
            const auto error = ::GetLastError();
            ::FreeLibrary(ex); ex = nullptr;
            throw std::runtime_error("Cannot load shipped fmod_event.dll (Win32 " + std::to_string(error) + ")");
        }
    }
    ~FmodModules() { if (event) ::FreeLibrary(event); if (ex) ::FreeLibrary(ex); }
};
foundation::GlobalNameCallbacks playerNameCallbacks(GameProcessFoundation& foundation) {
    return {&foundation,
        [](void*, void* allocation, std::uint32_t bytes) { return memory::AllocationHasCapacity(allocation, bytes); },
        [](void* context, const char* file, std::int32_t line) {
            static_cast<GameProcessFoundation*>(context)->Diagnostics().SetContext(file, line);
        },
        [](void* context, std::int32_t count, const char* name, std::int32_t id, const char* map) {
            static_cast<GameProcessFoundation*>(context)->Diagnostics().FatalWithShutdown(
                "attempt to decrement refcount %d of name='%s', id=%d in global name map %s",
                count, name, id, map);
        }};
}
dagor_native::dx9::BufferAllocator bufferAllocator(foundation::ContainerAllocator& allocator) {
    return {&allocator,
        [](void* context, std::uint32_t bytes) { auto& memory = *static_cast<foundation::ContainerAllocator*>(context); return memory.allocate(memory.context, bytes); },
        [](void* context, void* allocation) { auto& memory = *static_cast<foundation::ContainerAllocator*>(context); return memory.getSize(memory.context, allocation); },
        [](void* context, void* allocation, std::uint32_t bytes) { auto& memory = *static_cast<foundation::ContainerAllocator*>(context); return memory.reallocate(memory.context, allocation, bytes); },
        [](void* context, void* allocation) { auto& memory = *static_cast<foundation::ContainerAllocator*>(context); memory.release(memory.context, allocation); }};
}
void preferenceMathError(void*, const math::FloatMathErrorRequest& request) {
    // The reconstructed exp/log routines already produce the exceptional
    // IEEE result. Supply the real host CRT error side effect, rather than
    // a successful no-op math provider or an identity exp/log substitute.
    errno = request.code == 0x10 || request.code == 0x11 ? ERANGE : EDOM;
    LrcLog("[PREFERENCES] Native exp/log math error: code=%u, input=%08X, result=%08X\n",
        request.code, *request.first, *request.result);
}
}

struct GameProcessMenuGame::State {
    GameProcessFoundation& foundation;
    GameProcessInput& input;
    resources::GameResources& resources;
    GameProcessMovies& movies;
    FmodModules audioModules;
    GameAudioImports imports;
    NativeAudioSystem*& audioSystem = raceAudioSystem.get<NativeAudioSystem*, 0xc>();
    NativeAudioEventSystem*& audioEvents = raceAudioSystem.get<NativeAudioEventSystem*, 0x10>();
    std::uint32_t& soundCreationMode = raceSoundCreationMode;
    GameAudioState audioState;
    GameAudioRuntime audio;
    ScoreNativeTable<NativeGameGuiSound*> guiSoundRecords{};
    std::unique_ptr<GameGuiSoundServices> guiSounds;
    NativeLadaGameMode*& mode = racePlayers.get<NativeLadaGameMode*, 0x1c0>(); //lifted code reads the mode through this cell
    std::uint8_t& gameActive = raceDialogs.get<std::uint8_t, 0x1e94>();
    std::uint8_t& quickRace = raceShop.get<std::uint8_t, 0x138>();
    std::uint8_t& restoreProfile = raceShop.get<std::uint8_t, 0x13c>();
    std::int32_t& previousProfile = racePreviousProfile; //PE -1
    NativeReplaySceneActivation*& currentScene = raceSceneTiming.get<NativeReplaySceneActivation*, 0x48>();
    std::unique_ptr<GameModeServices> modeServices;
    float visibilityCoefficient = 1.0f, masterSoundGain = 1.0f;
    NativePreferenceChannel*& radioChannel = raceRadio.get<NativePreferenceChannel*, 0x2c>(); //shared with the radio
    math::FloatMathErrorProvider preferenceErrors{nullptr, &preferenceMathError};
    UserPreferenceServices preferences;
    NativeGameCareer*& career = racePlayers.get<NativeGameCareer*, 0x1e4>();
    math::MathDispatchProvider careerMath{};
    GameCareerServices careers;
    NativeSavedProfiles profiles{};
    std::uint32_t profilesGuard = 0, sessionGuard = 0;
    NativeSavedProfileSession session{};
    GameSavedProfileServices savedProfiles;
    NativeScoreRaceRegistry trackCatalog{};
    std::uint32_t trackGuard = 0;
    GameTrackCatalogServices tracks;
    foundation::GlobalNameMap gameClassNames;
    foundation::GlobalNameMap playerNames;
    foundation::GlobalNameMap* playerNameCell;
    GamePlayerServices players;
    std::uint8_t initialRaceInformationPending = 0, textureUpdateInProgress = 0;
    ScoreNativeTable<NativeScorePlayer*> trainingOpponents{};
    GameGuiLuaServices gui;
    //The network session/processor cells are shared with the original network code and the session lock
    //created by static initializer 00542240.
    NativeGameNetworkSession& networkSession = raceMinimap.get<NativeGameNetworkSession, 0x60>();
    NativeGameNetworkClient*& networkClient = raceNetwork.get<NativeGameNetworkClient*, 0x20>();
    NativeScoreProfileBlock*& storedCarPreset = raceShop.get<NativeScoreProfileBlock*, 0x9c>();
    NativeScoreString& serverAddress = raceNetwork.get<NativeScoreString, 0x24>();
    std::uint8_t& networkEnabled = raceNetwork.get<std::uint8_t, 0xe8>();
    GameNetworkServices network;
    NativeGaragePalette*& palette = raceEffects.get<NativeGaragePalette*, 0x4a0>();
    NativeGarageVinylRegistry*& vinyls = raceVinyls.get<NativeGarageVinylRegistry*, 0x84>();
    std::uint8_t& lowTextureQuality = raceVideo.get<std::uint8_t, 0x4c>();
    const char*& vinylDirectory = raceVinylDirectory;
    const char*& vinylConfiguration = raceVinylConfig;
    std::uint32_t& decalMaskInitialized = raceDecals.get<std::uint32_t, 0x8>();
    NativeGarageBitMask& decalMask = raceDecals.get<NativeGarageBitMask, 0xc>();
    dagor_native::textures::DxtEncoderRuntime dxt;
    GameGarageVisualServices visuals;
    bool active = false, storageInitialized = false, globalsInitialized = false;
    bool audioInitialized = false, shutdown = false;

    State(GameProcessFoundation& memory, GameProcessInput& devices,
        resources::GameResources& gameResources, GameLocalizationBridge& localization,
        GameProcessMovies& videoMovies, dagor_native::shaders::ShaderNameRegistry& shaderNames)
        : foundation(memory), input(devices), resources(gameResources), movies(videoMovies),
          imports(GameAudioImports::FromLoadedModules(audioModules.event, audioModules.ex)),
          audioState{audioSystem, audioEvents, soundCreationMode}, audio(audioState, memory.Bridge(), imports),
          preferences(visibilityCoefficient, masterSoundGain, mode, radioChannel,
            imports.preferences, memory.MathCpuClassification(), preferenceErrors),
          careers(career, careerMath),
          savedProfiles(memory.Bridge(), profiles, profilesGuard, session, sessionGuard,
            memory.SavedArgumentCount(), memory.SavedArguments(), memory.Exits()),
          tracks(memory.Bridge(), localization, trackCatalog, trackGuard, memory.Exits()),
          gameClassNames("GameClassGlobalNameMap", memory.DefaultBackend(), memory.StringBackend(), playerNameCallbacks(memory)),
          playerNames("AdrenalinDevicesGlobalNameMap", memory.DefaultBackend(), memory.StringBackend(), playerNameCallbacks(memory)),
          playerNameCell(&playerNames), players(playerNameCell, localization),
          gui(initialRaceInformationPending, trainingOpponents, textureUpdateInProgress),
          network(memory.Bridge(), memory.Clock(), networkSession, networkClient,
            storedCarPreset, serverAddress, networkEnabled),
          dxt{{}, bufferAllocator(memory.DefaultBackend()), &memory,
            [](void* context, dagor_native::textures::DxtEncoderFailure failure, std::int32_t width, std::int32_t height) {
                static_cast<GameProcessFoundation*>(context)->Diagnostics().FatalWithShutdown(
                    "native DXT encoder rejected %dx%d texture (failure=%u)", width, height, static_cast<unsigned>(failure));
            },
            [](void* context) { (void)static_cast<GameProcessFoundation*>(context)->Clock().Milliseconds(); }},
          visuals({palette, vinyls, reinterpret_cast<NativeGarageModeOwner*&>(mode),
            lowTextureQuality, vinylDirectory, vinylConfiguration, decalMaskInitialized, decalMask},
            memory.Bridge(), shaderNames, dxt, videoMovies.Textures()) {
        careerMath.classification = &memory.MathCpuClassification();
        careerMath.initialize = [](void*, std::uint32_t& classification) { math::InitializeMathCpu(classification); };
        // Original CPU dispatch selects the transferred x87/SSE2 power body.
        // Both nonempty career history and race-result calculation use it.
        careerMath.binaryDouble = &math::PowDoubleDispatch;
        movies.SetAudio(audioState, imports);
    }
    void ReleaseOwnedStorage() {
        if (vinyls) { visuals.DestroyVinylRegistry(*vinyls, 1); vinyls = nullptr; }
        if (palette) {
            for (std::int32_t index = 0; index < palette->groups.count; ++index) {
                if (auto* group = palette->groups.entries[index]) {
                    track_storage::Release(group->name);
                    foundation.Bridge().ReleaseAnyMemory(group);
                }
            }
            palette->groups.release(); foundation.Bridge().ReleaseAnyMemory(palette); palette = nullptr;
        }
        if (career) {
            career->Clear(); career->statistics.release();
            foundation.Bridge().ReleaseAnyMemory(career); career = nullptr;
        }
        if (playerUserOptions) {
            foundation.Bridge().ReleaseAnyMemory(playerUserOptions);
            playerUserOptions = nullptr;
        }
        for (std::int32_t index = 0; index < pilotDefinitions.count; ++index) {
            auto& pilot = pilotDefinitions.entries[index];
            track_storage::Release(pilot.shop); track_storage::Release(pilot.car); track_storage::Release(pilot.suffix);
        }
        pilotDefinitions.release();
        auto& activePlayers = lrc_score_players::activePlayers;
        if (activePlayers.entries) activePlayers.allocator->methods->release(activePlayers.allocator, activePlayers.entries);
        activePlayers.entries = nullptr; activePlayers.capacity = activePlayers.count = 0;
        trainingOpponents.release();
        for (auto* text : {&networkSession.computerName, &networkSession.login,
            &networkSession.password, &serverAddress}) {
            track_storage::Release(*text);
            text->characters = nullptr; text->capacity = text->count = 0;
        }
        networkSession.messages.release(); networkSession.participants.release();
        if (storedCarPreset) { DestroyProfileBlock(storedCarPreset); storedCarPreset = nullptr; }
    }
};

GameProcessMenuGame::GameProcessMenuGame(GameProcessFoundation& foundation, GameProcessInput& input,
    resources::GameResources& resources, GameLocalizationBridge& localization, GameProcessMovies& movies,
    dagor_native::shaders::ShaderNameRegistry& shaderNames)
    : state_(std::make_unique<State>(foundation, input, resources, localization, movies, shaderNames)) {}
GameProcessMenuGame::~GameProcessMenuGame() {
    UnbindLiftedGlobalNames(state_->gameClassNames, state_->playerNames);
    if (activeMenuGame == this) activeMenuGame = nullptr;
}
GameProcessMenuGame& GameProcessMenuGame::Required() {
    if (!activeMenuGame) throw std::logic_error("The native main menu game owners are not composed");
    return *activeMenuGame;
}
void GameProcessMenuGame::Activate(dagor::script::GameLuaRuntime& lua) {
    auto& state = *state_;
    if (state.active) return;
    if (activeMenuGame && activeMenuGame != this)
        throw std::logic_error("The native main menu game owners are already composed");
    state.modeServices = std::make_unique<GameModeServices>(NativeGameModeState{
        state.mode, state.audioSystem, state.soundCreationMode, state.foundation.AnimationRandom(),
        state.gameActive, state.quickRace, state.restoreProfile, state.previousProfile, state.currentScene},
        state.foundation.Bridge(), state.resources, state.input.Events(), lua, state.imports);
    state.modeServices->Activate();
    state.guiSounds = std::make_unique<GameGuiSoundServices>(state.guiSoundRecords,
        GameProcessGui::Required().SoundNames(), state.audioSystem, state.soundCreationMode,
        state.imports);
    state.guiSounds->Activate();
    state.guiSounds->InitializeNameMap();
    state.preferences.Activate(); state.careers.Activate(); state.savedProfiles.Activate();
    state.tracks.Activate(); state.players.Activate(); state.gui.Activate();
    // These are separate ClassId domains in the original: the game-class map
    // (004DD318) and AdrenalinDevicesGlobalNameMap (00516A0C).
    BindLiftedGlobalNames(state.gameClassNames, state.playerNames);
    state.network.Activate(); state.visuals.Activate();
    state.active = true;
    activeMenuGame = this;
    LrcLog("[MENU_GAME] Native mode, profiles, career, players, preferences and FMOD imports composed\n");
}
void GameProcessMenuGame::InitializeStorage() {
    auto& state = *state_;
    if (!state.active) throw std::logic_error("Menu game owners must be active before storage initialization");
    if (state.storageInitialized) return;
    const auto allocator = state.foundation.Bridge().RequiredScoreAllocator();
    lrc_score_players::BindPlayerTableAllocators(allocator, allocator);
    state.trainingOpponents.initialize(allocator);
    state.guiSoundRecords.initialize(state.foundation.Bridge().RequiredDefaultAllocator());
    state.networkSession.messages.initialize(state.foundation.Bridge().RequiredDefaultAllocator());
    state.networkSession.participants.initialize(allocator);
    for (auto* text : {&state.networkSession.computerName, &state.networkSession.login,
        &state.networkSession.password, &state.serverAddress}) track_storage::Initialize(*text, true);
    (void)state.savedProfiles.Get(); (void)state.savedProfiles.Session(); (void)state.tracks.Get();
    LoadPilotDefinitions();
    InitializeMode();
    state.storageInitialized = true;
    LrcLog("[MENU_GAME] Loaded native pilot definitions: %d\n", PilotDefinitionCount());
}
void GameProcessMenuGame::InitializeGlobals() {
    auto& state = *state_;
    if (!state.storageInitialized) InitializeStorage();
    if (state.globalsInitialized) return;
    InitializeUserPreferences(); InitializeNativeGaragePalette();
    (void)state.visuals.VinylRegistry(); InitializeGameCareer();
    state.globalsInitialized = true;
    LrcLog("[MENU_GAME] Native user preferences, garage palette/vinyl catalog and career initialized: paintGroups=%d\n",
        state.palette ? state.palette->groups.count : 0);
}
void GameProcessMenuGame::InitializeAudio() {
    auto& state = *state_;
    if (state.audioInitialized) return;
    state.audio.Startup();
    state.audioInitialized = true;
    LoadGameGuiSounds("resources/gui_sounds.blk");
    NativeUserOptions()->applyVolumes(nullptr);
    LrcLog("[MENU_GAME] FMOD initialization: eventSystem=%p system=%p\n", state.audioEvents, state.audioSystem);
}
void GameProcessMenuGame::ShutdownAudio() {
    auto& state = *state_;
    // The GUI and intro owner may still hold FMOD streams after game-mode
    // shutdown. The actual audio module calls this after those owners close.
    if (!state.audioInitialized && !state.audioEvents) return;
    ReleaseGameGuiSounds();
    state.audio.Shutdown();
    state.audioInitialized = false;
    LrcLog("[MENU_GAME] FMOD shut down after menu/movie channels released\n");
}
void GameProcessMenuGame::InitializeMode() {
    auto& state = *state_;
    const bool created = !state.mode;
    InitializeGameMode();
    // The recovered constructor leaves channel+30 untouched. The process
    // host owns that live stream slot and must clear it before any FMOD
    // failure/disabled-sound path can leave EnterMainMenu without a channel.
    if (created && state.mode) state.mode->channel = nullptr;
}
void GameProcessMenuGame::EnterMainMenu() {
    auto& state = *state_;
    InitializeMode();
    if (!state.mode) throw std::runtime_error("Native main menu mode allocation failed");
    state.mode->methods->initialize(state.mode);
}
void GameProcessMenuGame::UpdateAudio() {
    if (auto* events = state_->audioEvents) (void)events->methods->update(events);
}
void GameProcessMenuGame::Shutdown() {
    auto& state = *state_;
    if (state.shutdown) return;
    if (state.mode) {
        //The scene module has already transitioned the mode to-1 on the
        //full shutdown path. Repeating Transition(-1) begins another splash
        //and WorkCycle while render/audio modules are being retired.
        if (state.mode->methods->current(state.mode)>=0)
            state.mode->methods->shutdown(state.mode);
        DestroyGameMode();
    }
    if (state.guiSounds) ReleaseGameGuiSounds();
    if (state.networkClient) CloseGameNetwork();
    lrc_score_players::ClearPlayers();
    GamePlayerCarServices::Required().ClearModels();
    state.ReleaseOwnedStorage();
    state.shutdown = true;
    LrcLog("[MENU_GAME] Native mode and players shut down\n");
}
GameAudioRuntime& GameProcessMenuGame::Audio() noexcept { return state_->audio; }
GameAudioState& GameProcessMenuGame::AudioState() noexcept { return state_->audioState; }
const GameAudioImports& GameProcessMenuGame::AudioImports() const noexcept { return state_->imports; }
NativeLadaGameMode*& GameProcessMenuGame::Mode() noexcept { return state_->mode; }
GameTrackCatalogServices& GameProcessMenuGame::Tracks() noexcept { return state_->tracks; }
dagor_native::textures::DxtEncoderRuntime& GameProcessMenuGame::DxtEncoder() noexcept { return state_->dxt; }
}
