#include "GameRaceSessionServices.h"

#include "GameApplicationSceneLoadingCalls.h"
#include "GameApplicationWorld.h"
#include "GameAudioRuntime.h"
#include "GameProcessCameraGate.h"
#include "GameProcessFoundation.h"
#include "GameProcessPhysicalControls.h"
#include "GameProcessRaceVehicles.h"
#include "GameProcessScreenLog.h"
#include "GameProcessStreamingEnvironment.h"
#include "GameRaceParticipants.h"
#include "GameRacePhysicalSceneServices.h"
#include "GameRadioProfiles.h"
#include "GameStartupProgress.h"
#include "LrcLog.h"
#include "game/GameCareer.h"
#include "game/GameModeRoutines.h"
#include "game/GamePlayerActors.h"
#include "game/GameSavedProfiles.h"
#include "game/GameTrackStorage.h"
#include "game/GameVehicleFactory.h"
#include "game/GameVehiclePhysicalRuntime.h"
#include "game/PlayerTab.h"
#include "game/scoreholder_native.h"
#include "UserPrefs.h"
#include <cstring>
#include <stdexcept>

namespace lrc::game {
namespace {
GameRaceSessionServices* activeRaceSession;
const char* const modeSource = "../..\\LRC/prog/game\\LadaGameMode.cpp";

void VerifyRaceChannel(GameModeServices& services, std::int32_t result,
    std::int32_t line, const char* condition) {
    if (result == 0) return;
    services.foundation.Diagnostics().SetContext(modeSource, line);
    services.foundation.Diagnostics().FatalWithShutdown(
        "verify failed in %s:%i:%s:%s", modeSource, line,
        "LadaGameModeMgr::enterRace", condition);
}
} //namespace

GameRaceSessionServices::GameRaceSessionServices(GameProcessFoundation& process,
    GameModeServices& mode, GameApplicationWorldServices& world,
    GameProcessStreamingEnvironment& environment, GameProcessPhysicalControls& controls,
    GameProcessCameraGate& gate, GameVehiclePhysicalRuntime& physical,
    ScoreReplayServices& replay, GameRaceReplayLifecycleServices& lifecycle,
    const NativeDefaultRaceReplayHandlers& handlers, GameProcessScreenLog& screenLog,
    GameRacePhysicalSceneServices& physicalLifecycle, NativeReplaySceneActivation& physicalScene,
    GameRaceSessionBackend& backend) noexcept
    : process_(process), mode_(mode), world_(world), environment_(environment),
      controls_(controls), gate_(gate), physical_(physical), replay_(replay),
      replayLifecycle_(lifecycle), replayHandlers_(handlers),
      screenLog_(screenLog), physicalLifecycle_(physicalLifecycle),
      physicalScene_(physicalScene), backend_(backend) {}

GameRaceSessionServices::~GameRaceSessionServices() { DeactivateBindings(); }

void GameRaceSessionServices::ActivateBindings() {
    if (activeRaceSession && activeRaceSession != this)
        throw std::logic_error("The original race session already has a process binding");
    //Native addresses shared by the complete body must denote ONE backing,
    //not copies in a replay/physics adapter. These checks do not publish it.
    if (&physical_.state.selectedVehicle != &controls_.CurrentVehicle() ||
        &physical_.state.replayGate != &gate_.Native() ||
        static_cast<void*>(&physicalScene_) != static_cast<void*>(&controls_.SceneStorage()) ||
        &physical_.state.sceneContext != &controls_.SceneStorage().sceneContext ||
        &GameModeServices::Required() != &mode_ ||
        ScoreReplayServices::Bound() != &replay_ ||
        &replayLifecycle_.replay != &replay_ ||
        &GameRaceReplayLifecycleServices::Required() != &replayLifecycle_ ||
        &GameRacePhysicalSceneServices::Required() != &physicalLifecycle_ ||
        &physicalLifecycle_.SceneStorage() != &controls_.SceneStorage() ||
        &physicalLifecycle_.CurrentVehicle() != &controls_.CurrentVehicle())
        throw std::logic_error("Race session owners do not borrow the canonical physical/replay cells");
    if (!mode_.audio.createSound || !mode_.audio.setChannelCallback)
        throw std::logic_error("The original race sound requires createSound and Channel::setCallback");
    GameRaceReplayLifecycleServices::ValidateDefaultHandlers(replayHandlers_);
    activeRaceSession = this;
}

void GameRaceSessionServices::DeactivateBindings() noexcept {
    if (activeRaceSession == this) activeRaceSession = nullptr;
}

GameRaceSessionServices* GameRaceSessionServices::Bound() noexcept { return activeRaceSession; }
GameRaceSessionServices& GameRaceSessionServices::Required() {
    if (!activeRaceSession)
        throw std::logic_error("The complete original EnterGame/ExitGame service graph is not bound");
    return *activeRaceSession;
}

void GameRaceSessionServices::PreloadRacePositions(NativeCarPlayerPathRegistry* paths) {
    if (!world_.state.environment) return; //native004e1104 optional Environment
    auto& data = environment_.Native();
    if (world_.state.environment != static_cast<void*>(&data))
        throw std::logic_error("Race preload was given a different canonical streaming Environment");
    if (paths->selectedIndex >= 0) {
        auto* segment = paths->paths.entries[paths->selectedIndex];
        const auto* methods = reinterpret_cast<const NativeCarPathSegmentMethods*>(segment->methods);
        NativeScoreVector position;
        methods->position(segment, &position, 50.0f); //004e112d
        environment_.PreloadAt({position.x, position.y, position.z}, -50.0f); //004e113e
    }
    NativeScoreTransform placement;
    const auto& identity = process_.MathTables().IdentityAffine(); //original009787c8
    std::memcpy(placement.columns, identity.data(), sizeof placement.columns);
    GameVehicleFactory::Required().WritePlacementTransform(0, &placement); //005043e4
    environment_.PreloadAt({placement.columns[9], placement.columns[10],
        placement.columns[11]}, -50.0f); //004e1212
}

void GameRaceSessionServices::PlayRaceBackground(NativeLadaGameMode& owner) {
    if (!mode_.state.audioSystem) return;
    foundation::DataBlock music;
    LoadGameDataBlockFile(music, "music/music.blk");
    //The native lookup creates/clears the same shared empty block first.
    auto& empty = GamePlayerCarServices::Required().EmptyBlock();
    const auto* race = music.GetBlockByName("race");
    if (!race) race = &empty;
    const char* filename = race->GetStr("bgSnd", nullptr);
    if (!filename) return;
    //004e1380 calls0059c866=createSound. PlayMusic's createStream0059c8c0
    //is a different original path and must not replace this race call.
    if (mode_.audio.createSound(mode_.state.audioSystem, filename,
        mode_.state.soundCreationMode | 0x0au, nullptr, &owner.sound) != 0) return;
    NativePreferenceChannel* channel;
    if (mode_.audio.playSound(mode_.state.audioSystem, -1, owner.sound, false, &channel) != 0) return;
    VerifyRaceChannel(mode_, mode_.audio.setChannelLoopCount(channel, -1), 0x24e,
        "chn->setLoopCount(-1) == FMOD_OK");
    VerifyRaceChannel(mode_, mode_.audio.setChannelPriority(channel, 10), 0x24f,
        "chn->setPriority(10) == FMOD_OK");
    VerifyRaceChannel(mode_, mode_.audio.setChannelCallback(channel, 0,
        &GameModeChannelCallback, 0), 0x250,
        "chn->setCallback(FMOD_CHANNEL_CALLBACKTYPE_END, sndCallback, 0) == FMOD_OK");
    owner.channel = channel;
    UserPreferenceServices::Required().ApplyModeMusicVolume(); //004e05a8
}

void GameRaceSessionServices::EnterGameBody(NativeLadaGameMode& owner, std::int32_t previousMode) {
    auto entry = PrepareNativeRaceEntry(owner);
    if (entry.replayAlreadyActive) return; //original004e09e9
    if (entry.resourcesOnly) {
        backend_.ReloadTrafficDefinitions(); //004e190d,004061fc
        backend_.PrepareTrafficActors(); //00406084
        return;
    }
    auto& placements = GameVehicleFactory::Required().PlacementRegistry();
    {
        foundation::DataBlock layout;
        LoadGameDataBlockFile(layout, track_storage::Text(entry.careerRace->layout));
        LoadNativeRacePlacements(placements, layout);
    } //original destroys layout before PreparePlayers
    lrc_score_players::PreparePlayers();
    InitializeNativeRaceParticipants(owner, entry);
    LoadNativeRaceParticipantPaths(entry);
    InitializeNativeRaceScenePhysics(entry);
    ContinueEnterGame(owner, previousMode, entry);
}

void GameRaceSessionServices::ContinueEnterGame(NativeLadaGameMode& owner,
    std::int32_t previousMode, const NativeRaceEntryPreparation& entry) {
    //004e10fd captures this registry BEFORE rebuild and uses that same pointer
    //afterwards. No new paths, spawn position, World or renderer is invented.
    auto* paths = CurrentGameCarPlayerPaths();
    PreloadRacePositions(paths);
    backend_.RebuildPlayerVehicles(0); //004e1219, native CL0
    LrcLog("[RACE_ENTRY] Player vehicles rebuilt\n");
    if (paths && paths->table38.count != 0 && !mode_.state.quickRace) {
        for (std::int32_t i = 0; i < lrc_score_players::getActivePlayerCount(); ++i) {
            auto* player = lrc_score_players::getActivePlayer(i);
            AssignGameRacePlayerPath(GameCarPlayerStorage(player->liveCar), nullptr,
                &paths->table38.entries[i % paths->table38.count]->path); //004e125b
        }
    }
    physicalLifecycle_.Initialize(); //004e126a/0049d328; FIRST selectedVehicle write
    LrcLog("[RACE_ENTRY] Physical lifecycle initialized\n");
    ResetGameRaceTimes(); //004e126f
    if (!entry.noHuman) {
        controls_.CurrentVehicle() = PhysicalPlayerVehicle(lrc_score_players::getLocalPlayer()); //0049d56c
        if (controls_.CurrentVehicle()) SetGameSceneActivation(&physicalScene_); //0049d12c native guard
    }
    if (previousMode != 1) NativeCareerOwner()->ChargeRaceEntry(); //004e12a1
    LrcLog("[RACE_ENTRY] Scene activation completed\n");
    if (SavedProfileNetworkActive()) backend_.BeginNetworkRace(); //00543d94
    else if (NativeUserOptions()->enableTraffic) {
        backend_.ReloadTrafficDefinitions(); //004e153a
        LrcLog("[RACE_ENTRY] Traffic definitions loaded\n");
        backend_.PrepareTrafficActors();
        LrcLog("[RACE_ENTRY] Traffic actors prepared\n");
    }
    LoadGameMenu("resources/gui/scripts/hud/hud.gui"); //004e12cf
    LrcLog("[RACE_ENTRY] HUD loaded\n");
    NativeUserOptions()->applyVolumes(nullptr); //00411040
    StartGameRadio(0); //00413710
    PlayRaceBackground(owner);
    backend_.InitializeCheckpointActors(); //004075b4
    LrcLog("[RACE_ENTRY] Checkpoint actors initialized\n");
    SetGameCubemapEnabled(NativeGameCubemapOwner(), 1); //004c6028
    replayLifecycle_.Initialize(); //00510e04
    replayLifecycle_.RegisterDefaultHandlers(replayHandlers_); //0050db14
    replayLifecycle_.StartRecording(); //0050afe0; original conditional branch
    FinishGameStartupProgress(); //00438730
    mode_.state.gameActive = 1; //004e1439, only after EVERY genuine native stage returns
    LrcLog("[RACE_ENTRY] Race active\n");
}

void GameRaceSessionServices::StopModeAudio(NativeLadaGameMode& owner) {
    if (owner.channel) {
        mode_.audio.stopChannel(owner.channel);
        owner.channel = nullptr;
    }
    if (owner.sound) {
        mode_.audio.releaseSound(owner.sound);
        owner.sound = nullptr;
    }
}

void GameRaceSessionServices::ExitGameBody(NativeLadaGameMode& owner, std::int32_t nextMode) {
    StopModeAudio(owner);
    mode_.state.gameActive = 0;
    if (PlaybackSceneActive()) return; //004e0868 original command-line early return
    if (SavedProfileNetworkActive()) GameNetworkLeaveRace();
    StopGameRadio();
    if (nextMode != -1 && nextMode != 1) {
        foundation::DataBlock result;
        SaveCareerRaceResult(result, 1, 0);
    }
    backend_.ClearCheckpointActors();
    replayLifecycle_.UnregisterDefaultHandlers(replayHandlers_);
    replayLifecycle_.StopRecording();
    backend_.StopReplayPlayback(0); //native CL0, not an opaque pointer argument
    replayLifecycle_.ClearStorage();
    ClearGameMenu();
    screenLog_.Log().Clear(); //actual005c05c4 on same009333c4 queue
    SelectGameHudVehicle(nullptr); //0051fbb8
    backend_.ClearTrafficActors();
    for (auto i = lrc_score_players::PlayerCount() - 1; i >= 0; --i) {
        if (lrc_score_players::PlayerAt(i) != lrc_score_players::getLocalPlayer())
            lrc_score_players::RemovePlayer(i);
    }
    lrc_score_players::getLocalPlayer()->releaseCarResources(); //004f6e28
    ClearGameCarPlayerPaths(); //0043cff8
    physicalLifecycle_.Release(); //0049d574 complete camera/input/vehicle teardown
    //00453994 is the proven RET-only leaf.
    if (nextMode != -1) {
        NativeSavedProfileOwner().SetEnabled(1);
        NativeSavedProfileOwner().Save(0);
    }
    if (mode_.state.restoreProfile)
        NativeSavedProfileOwner().Select(mode_.state.previousProfile);
    mode_.state.quickRace = mode_.state.restoreProfile = 0;
}

} //namespace lrc::game
