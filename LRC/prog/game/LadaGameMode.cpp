#include "LadaGameMode.h"
#include "GameModeRoutines.h"
#include "GameCareer.h"
#include "GameTrackStorage.h"
#include "GamePlayerActors.h"
#include "GamePlayerCar.h"
#include "GameSavedProfiles.h"
#include "PlayerTab.h"
#include "ScoreReplayServices.h"
#include "integration/GameAudioRuntime.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameGarageTransactions.h"
#include "integration/GameLuaStrings.h"
#include "integration/GameStartupSettings.h"
#include "integration/GameRaceSessionServices.h"
#include "core/UserInputEvents.h"
#include "recovery/game_resources.h"
#include "ScriptSys/GameLuaRuntime.h"
#include <cstdio>
#include <new>
#include <stdexcept>
#include <utility>

namespace {
lrc::game::GameModeServices* activeMode = nullptr;
void __fastcall transition(NativeLadaGameMode* self, void*, std::int32_t next) { self->Transition(next); }
std::int32_t __fastcall current(NativeLadaGameMode* self, void*) { return self->Current(); }
std::int32_t __fastcall startup(NativeLadaGameMode* self, void*) { return self->Startup(); }
void __fastcall initialize(NativeLadaGameMode* self, void*) { self->Initialize(); }
void __fastcall shutdown(NativeLadaGameMode* self, void*) { self->Shutdown(); }
void __fastcall destroy(NativeLadaGameMode* self, void*) { if (self) self->Destroy(1); }
#define MODE_CALLBACK(name, member) \
    void __fastcall name(NativeLadaGameMode* self, void*, std::int32_t other) { self->member(other); }
MODE_CALLBACK(enterMainMenu, EnterMainMenu)
MODE_CALLBACK(exitMainMenu, ExitMainMenu)
MODE_CALLBACK(enterGame, EnterGame)
MODE_CALLBACK(exitGame, ExitGame)
MODE_CALLBACK(enterNewGame, EnterNewGame)
MODE_CALLBACK(exitNewGame, ExitNewGame)
MODE_CALLBACK(enterContinue, EnterContinue)
MODE_CALLBACK(exitContinue, ExitContinue)
#undef MODE_CALLBACK
const NativeLadaGameModeMethods modeMethods{
    reinterpret_cast<decltype(NativeLadaGameModeMethods::transition)>(&transition),
    reinterpret_cast<decltype(NativeLadaGameModeMethods::current)>(&current),
    reinterpret_cast<decltype(NativeLadaGameModeMethods::startup)>(&startup),
    reinterpret_cast<decltype(NativeLadaGameModeMethods::initialize)>(&initialize),
    reinterpret_cast<decltype(NativeLadaGameModeMethods::shutdown)>(&shutdown),
    reinterpret_cast<decltype(NativeLadaGameModeMethods::destroy)>(&destroy)
};
void stopMusic(NativeLadaGameMode& owner) {
    auto& audio = lrc::game::GameModeServices::Required().audio;
    if (owner.channel) { audio.stopChannel(owner.channel); owner.channel = nullptr; }
    if (owner.sound) { audio.releaseSound(owner.sound); owner.sound = nullptr; }
}
void removeOtherPlayers() {
    auto index = lrc_score_players::PlayerCount() - 1;
    for (; index >= 0; --index) {
        auto* player = lrc_score_players::PlayerAt(index);
        if (player != lrc_score_players::getLocalPlayer()) lrc_score_players::RemovePlayer(index);
    }
}
void finishGarageCarVisual(NativeScoreCar& car) {
    auto* vehicle = car.resource.vehicle ? car.resource.vehicle : car.equipment->resource.vehicle;
    vehicle->methods->updateScene(vehicle);
    lrc::game::ApplyGarageCarAppearance(&car, true);
}

bool repairLoadedGarageSelection(NativeScorePlayer& player, const NativeGarageModelRegistry& registry) {
    using namespace lrc::game;
    auto* career = NativeCareerOwner();
    auto* previous = player.getSelectedCar();
    const auto index = career->currentStage;
    if (!previous || !previous->equipment || index < 0 || index >= career->stages.count
        || index >= registry.classes.count || index > career->maximumStage)
        return false;
    const auto& carClass = registry.classes.entries[index];
    if (GarageClassContainsModel(carClass, previous->equipment)) return false;

    GarageProfileWritePause profile;
    auto& stage = career->stages.entries[index];
    auto* target = ModelIndex(track_storage::Text(stage.playerCarModel));
    if (!GarageClassContainsModel(carClass, target) || GarageCarIndex(player, target) < 0) {
        target = nullptr;
        for (std::int32_t i = 0; i < player.carCount; ++i) {
            auto* owned = player.cars[i]->equipment;
            if (GarageClassContainsModel(carClass, owned)) {
                target = owned;
                break;
            }
        }
    }
    if (!target && carClass.civilianModels.count > 0) target = carClass.civilianModels.entries[0];
    if (!target) throw std::logic_error("Saved career stage has no usable garage model");
    const auto* name = track_storage::Text(target->modelName);
    GameLuaString modelName(name);
    if (modelName.value.count != static_cast<std::int32_t>(std::strlen(name) + 1))
        throw std::bad_alloc();

    GarageCarListCheckpoint cars(player);
    auto* previousPlacement = target->resource.vehicle;
    std::int32_t selection;
    try {
        selection = PrepareGarageSelection(player, *target, previous, true);
        finishGarageCarVisual(*player.cars[selection]);
    } catch (...) {
        DiscardPreparedGarageModel(*target, previousPlacement);
        cars.Rollback();
        // The rollback restores a legacy mismatched selection. Preserve its
        // disk record if shutdown follows this failed repair.
        throw;
    }
    player.releaseCarResources();
    ClearGaragePlacedVehiclesExcept(target);
    player.selectedCarIndex = selection;
    player.score->importEquipmentLevels(&player);
    std::swap(stage.playerCarModel, modelName.value);
    profile.Complete();
    return true;
}

const char* const modeSource = "../..\\LRC/prog/game\\LadaGameMode.cpp";
void unsupported(std::int32_t line) {
    auto& diagnostics = lrc::game::GameModeServices::Required().foundation.Diagnostics();
    diagnostics.SetContext(modeSource, line);
    diagnostics.FatalWithShutdown("not supported");
}
}

namespace lrc::game {
GameModeServices::GameModeServices(NativeGameModeState nativeState, GameFoundationBridge& memory,
    resources::GameResources& resourceOwner, input::InputEventRuntime& inputOwner,
    dagor::script::GameLuaRuntime& luaOwner, const GameAudioImports& importedAudio) noexcept
    : state(nativeState), foundation(memory), resources(resourceOwner), input(inputOwner),
      lua(luaOwner), audio(importedAudio) {}
GameModeServices::~GameModeServices() { Deactivate(); }
void GameModeServices::Activate() {
    if (activeMode && activeMode != this) throw std::logic_error("LRC game mode already composed");
    if (!audio.createStream || !audio.playSound || !audio.setChannelPriority ||
        !audio.setChannelLoopCount || !audio.preferences.setChannelVolume ||
        !audio.stopChannel || !audio.releaseSound)
        throw std::logic_error("LRC mode requires the actual FMOD imports");
    activeMode = this;
}
void GameModeServices::Deactivate() noexcept { if (activeMode == this) activeMode = nullptr; }
GameModeServices& GameModeServices::Required() {
    if (!activeMode) throw std::logic_error("LRC game mode is not composed");
    return *activeMode;
}
void InitializeGameMode() {
    auto& services = GameModeServices::Required();
    if (services.state.mode) return;
    foundation::IniReader settings;
    GameIniFiles files(services.foundation.Files());
    LoadSettingsSection(settings, files, "general");
    GameLuaString name(ReadStartupModeName(settings)); // captured009b6a34, no fallback
    const auto choice = static_cast<std::int32_t>(DecodeStartupMode(name.CStr()));
    auto* allocator = lrc_score_host::temporaryAllocator;
    auto* result = static_cast<NativeLadaGameMode*>(allocator->methods->allocate(allocator, 0x34));
    if (result) {
        result->methods = &modeMethods;
        result->currentState = -1;
        result->startupMode = choice;
        for (auto& slot : result->exit) slot = nullptr;
        for (auto& slot : result->enter) slot = nullptr;
        result->exit[0] = reinterpret_cast<NativeGameModeCallback>(&exitMainMenu);
        result->exit[1] = reinterpret_cast<NativeGameModeCallback>(&exitGame);
        result->exit[3] = reinterpret_cast<NativeGameModeCallback>(&exitContinue);
        result->exit[2] = reinterpret_cast<NativeGameModeCallback>(&exitNewGame);
        result->enter[0] = reinterpret_cast<NativeGameModeCallback>(&enterMainMenu);
        result->enter[1] = reinterpret_cast<NativeGameModeCallback>(&enterGame);
        result->enter[3] = reinterpret_cast<NativeGameModeCallback>(&enterContinue);
        result->enter[2] = reinterpret_cast<NativeGameModeCallback>(&enterNewGame);
        result->sound = nullptr;
    }
    services.state.mode = result; //004e1d89, publication after all constructor writes
}
void DestroyGameMode() {
    auto& pointer = GameModeServices::Required().state.mode;
    if (pointer) { pointer->methods->destroy(pointer); pointer = nullptr; }
}
std::int32_t __stdcall GameModeChannelCallback(NativePreferenceChannel* channel,
    std::int32_t, std::int32_t, std::uint32_t, std::uint32_t) {
    auto* owner = GameModeServices::Required().state.mode;
    if (owner->channel == channel) owner->channel = nullptr;
    return 0;
}
void SetGameSceneActivation(NativeReplaySceneActivation* next) {
    auto& currentScene = GameModeServices::Required().state.currentScene;
    if (currentScene == next) return;
    if (currentScene) currentScene->methods->deactivate(currentScene);
    currentScene = next;
    if (next) next->methods->activate(next);
}
}

std::int32_t NativeLadaGameMode::Current() const noexcept { return currentState; }
std::int32_t NativeLadaGameMode::Startup() const noexcept { return startupMode; }
void NativeLadaGameMode::Initialize() {
    if (currentState == -1) methods->transition(this, startupMode);
}
void NativeLadaGameMode::Shutdown() { methods->transition(this, -1); }
void NativeLadaGameMode::Destroy(std::uint32_t flags) {
    methods = &modeMethods;
    if (flags & 1u) lrc::game::GameModeServices::Required().foundation.ReleaseAnyMemory(this);
}
void NativeLadaGameMode::Transition(std::int32_t next) {
    auto& services = lrc::game::GameModeServices::Required();
    auto old = currentState;
    const bool progress = old == 1 || next == 1 || old == -1;
    if (progress) { lrc::game::BeginTransitionProgress("resources/tex/splash/main"); old = currentState; }
    if (old >= 0 && exit[old]) { exit[old](this, next); old = currentState; }
    currentState = next;
    if (next >= 0) {
        services.resources.FreeUnused();
        if (enter[next]) enter[next](this, old);
        services.resources.FreeUnused();
    }
    while (auto* event = lrc::input::ReadNextInputEvent(services.input)) {
        // ReadNextInputEvent constructs exactly these two native event classes.
        if (event->virtualTable == 0x9e5500u) lrc::input::DeletePcInputEvent(event, 1, services.input);
        else lrc::input::DeleteJoystickInputEvent(event, 1, services.input);
    }
    if (progress) {
        lrc::game::EndTransitionProgress();
    }
}
void NativeLadaGameMode::PlayMusic(const char* section) {
    auto& services = lrc::game::GameModeServices::Required();
    if (!services.state.audioSystem) return;
    lrc::foundation::DataBlock music;
    lrc::game::LoadGameDataBlockFile(music, "music/music.blk");
    auto& empty = lrc::game::GamePlayerCarServices::Required().EmptyBlock();
    const auto* songs = music.GetBlockByName(section);
    if (!songs) songs = &empty;
    const auto count = songs->ParamCount();
    if (count == 0) return;
    auto& random = services.state.random;
    random = random * 0x41c64e6du + 0x3039u;
    const auto index = static_cast<std::int32_t>((random >> 16) & 0x7fffu) % count;
    const auto* path = songs->GetStr(index);
    if (services.audio.createStream(services.state.audioSystem, path,
        services.state.soundCreationMode | 0x0au, nullptr, &sound) != 0) return;
    NativePreferenceChannel* playing;
    if (services.audio.playSound(services.state.audioSystem, -1, sound, false, &playing) != 0) return;
    services.audio.setChannelPriority(playing, 10);
    services.audio.setChannelLoopCount(playing, -1);
    const float gain = lrc::game::GamePreferenceGain(lrc::game::NativeUserOptions()->musicDecibels);
    services.audio.preferences.setChannelVolume(playing, gain);
    channel = playing;
}
void NativeLadaGameMode::EnterMainMenu(std::int32_t old) {
    //Developer switch (not in the original): an empty file skip_intro.txt in the working directory skips the three intro movies.
    bool skipIntro = false;
    if (std::FILE* flag = std::fopen("skip_intro.txt", "r")) { std::fclose(flag); skipIntro = true; }
    if (old == -1 && !skipIntro) {
        lrc::foundation::DataBlock movies;
        lrc::game::LoadGameDataBlockFile(movies, "resources/game/movies.blk");
        const auto intro = movies.FindName("intro");
        for (std::int32_t i = 0; i < movies.ParamCount(); ++i)
            if (movies.FindName(movies.ParamName(i)) == intro) lrc::game::PlayGameMovie(movies.GetStr(i));
    }
    lrc::foundation::DataBlock career;
    lrc::game::LoadGameDataBlockFile(career, "resources/game/ladagame.blk");
    lrc::game::LoadSavedCareer(career);
    lrc_score_players::ClearPlayers();
    lrc_score_players::PreparePlayers();
    PlayMusic("mainMenu");
    lrc::game::OpenGameMenu();
    lrc::game::LoadGameMenu("resources/gui/scripts/shop/mainmenu.gui");
    auto* state = lrc::game::GameMenuScript();
    dagor::script::loadGameLuaFile(lrc::game::GameModeServices::Required().lua, state,
        "resources/gui/scripts/shop/credits.gui");
}
void NativeLadaGameMode::ExitMainMenu(std::int32_t) {
    stopMusic(*this);
    lrc::game::ClearGameMenu();
}
void NativeLadaGameMode::EnterContinue(std::int32_t old) {
    lrc::game::ClearCareerCurrentRace();
    lrc::game::NativeUserOptions()->applyVolumes(nullptr);
    lrc_score_players::PreparePlayers();
    auto* profile = lrc::game::NativeSavedProfileOwner().Current();
    const bool loadedProfile = profile && old != 1 && profile->LoadPlayer();
    const bool loadedOfflineProfile = loadedProfile && !lrc::game::SavedProfileNetworkActive();
    auto* player = lrc_score_players::getLocalPlayer();
    lrc::game::GamePlayerCarServices::Required().ModelRegistry();
    auto* registry = lrc::game::GamePlayerCarServices::Required().ModelRegistry();
    const auto& name = registry->models.entries[0]->modelName;
    auto* model = lrc::game::ModelIndex(name.characters && name.count > 0 ? name.characters : "");
    if (!player->hasGarageModel(model))
        lrc::game::AddGarageCar(player, model, !loadedOfflineProfile || !player->getSelectedCar());
    lrc::game::SetupGameShopCamera();
    const bool repaired = loadedOfflineProfile && repairLoadedGarageSelection(*player, *registry);
    if (!repaired && player && player->getSelectedCar()) {
        auto* car = player->getSelectedCar();
        lrc::game::SetGarageCarEnabled(car, true, true);
        finishGarageCarVisual(*car);
    }
    lrc::game::SetGameCubemapEnabled(lrc::game::NativeGameCubemapOwner(), 0);
    lrc::game::BindGameCubemapShaders(lrc::game::NativeGameCubemapOwner());
    lrc::game::UpdateGameCubemap(lrc::game::NativeGameCubemapOwner(), 0.0f, 0);
    lrc::game::OpenGameMenu();
    lrc::game::LoadGameMenu("resources/gui/scripts/shop/shop.gui");
    PlayMusic("shop");
}
void NativeLadaGameMode::ExitContinue(std::int32_t next) {
    stopMusic(*this);
    if (!lrc::game::GarageProfileWritePause::Active()) {
        if (next == 0 || next == -1) {
            lrc::game::NativeSavedProfileOwner().SetEnabled(1);
            lrc::game::NativeSavedProfileOwner().Save(1);
        } else if (next == 1 && lrc::game::SavedProfileNetworkActive()) {
            lrc::game::NativeSavedProfileOwner().SetEnabled(1);
            lrc::game::NativeSavedProfileOwner().Save(0);
        }
    }
    lrc::game::ClearGameMenu();
    removeOtherPlayers();
    lrc_score_players::getLocalPlayer()->releaseCarResources();
    lrc::game::ClearGaragePlacedVehicles();
    lrc::game::SetGameSceneActivation(nullptr);
}
void NativeLadaGameMode::EnterNewGame(std::int32_t) { unsupported(788); }
void NativeLadaGameMode::ExitNewGame(std::int32_t) { unsupported(793); }
void NativeLadaGameMode::ExitGame(std::int32_t next) {
    //004e0810: use the same composed graph as EnterGame. The old duplicate
    //sequence still called empty replay teardown adapters and left recording
    //enabled across races, so the next scene captured uninitialized writers.
    lrc::game::GameRaceSessionServices::Required().ExitGameBody(*this, next);
}
