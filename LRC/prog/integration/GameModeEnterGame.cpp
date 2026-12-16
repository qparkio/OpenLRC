#include "GameModeEnterGame.h"
#include "GameApplicationModules.h"
#include "GameApplicationSceneLoading.h"
#include "GameApplicationSceneLoadingCalls.h"
#include "GameApplicationWorld.h"
#include "GameFoundationBridge.h"
#include "GameLuaStrings.h"
#include "GameProcessRaceVehicles.h"
#include "GameRaceComposition.h"
#include "GameRaceSessionServices.h"
#include "GameRaceParticipants.h"
#include "GameSceneSelection.h"
#include "GameStartupProgress.h"
#include "GameStartupSettings.h"
#include "game/GameCareer.h"
#include "game/GamePlayerCar.h"
#include "game/GameTrackStorage.h"
#include "game/GameVehicleFactory.h"
#include "game/PlayerTab.h"
#include "game/ScoreReplayServices.h"
#include "game/TrackInfo.h"
#include <stdexcept>

namespace lrc::game {
namespace {
//004e0a05..004e0a8a: the original reads four chunks to warm the level VFS.
//It advances the same game-wide LCG for each read unless size is exactly1KiB.
void warmLevelFile(NativeGameModeState& state) {
    auto* file = lrc_score_host::openFile("levels/levels.pak.bin", 0x11);
    if (!file) return;
    void* buffer = nullptr;
    try {
        const auto bytes = lrc_score_host::fileSize(file);
        auto* allocator = GameModeServices::Required().foundation.TemporaryAllocator();
        buffer = allocator->methods->allocate(allocator, 0x400);
        if (bytes >= 0x400) {
            for (std::int32_t i = 0; i < 4; ++i) {
                if (bytes != 0x400)
                    state.random = state.random * 0x41c64e6du + 0x3039u;
                lrc_score_host::readFile(file, buffer, 0x400);
            }
        }
    } catch (...) {
        lrc_score_host::releaseAnyMemory(buffer);
        lrc_score_host::closeFile(file);
        throw;
    }
    lrc_score_host::releaseAnyMemory(buffer);
    lrc_score_host::closeFile(file);
}

NativeCareerRace& firstStageRace(NativeGameCareer& career) {
    //The original directly indexes currentStage/first common race. Reject a
    //malformed loaded file instead of manufacturing the missing native data.
    if (career.currentStage < 0 || career.currentStage >= career.stages.count ||
        !career.stages.entries)
        throw std::runtime_error("Native race entry requires a loaded career stage");
    auto& races = career.stages.entries[career.currentStage].commonRaces;
    if (races.count < 1 || !races.entries)
        throw std::runtime_error("Native race entry requires the stage's first common race");
    return races.entries[0];
}
}

NativeRaceEntryPreparation PrepareNativeRaceEntry(NativeLadaGameMode& mode) {
    NativeRaceEntryPreparation result;
    if (PlaybackSceneActive()) { //004e09e9: original early return, RET4
        result.replayAlreadyActive = true;
        return result;
    }
    auto& services = GameModeServices::Required();
    auto& state = services.state;
    warmLevelFile(state);
    auto& catalog = NativeTrackCatalog(); //004e0a8f
    //004e0a9c calls virtual+08 (startup selection), not currentState+04.
    if (mode.methods->startup(&mode) == 1 || state.restoreProfile) {
        foundation::IniReader settings;
        GameIniFiles files(services.foundation.Files());
        LoadSettingsSection(settings, files, "game"); //009bc6f4 literal
        foundation::DataBlock defaults;
        LoadGameDataBlockFile(defaults, "resources/game/ladagame.blk");
        auto* career = NativeCareerOwner();
        if (!career) throw std::runtime_error("Native career owner has not been initialized");
        LoadSavedCareer(defaults);
        //004e0b21 captures this pointer before loading the quickRace override.
        auto& race = firstStageRace(*career);
        if (state.restoreProfile) {
            const auto* quickRace = defaults.GetBlockByName("quickRace");
            if (quickRace) race.Load(*quickRace);
        }
        career->currentRace = &race; //004e0b86
        result.careerRace = &race;
        if (settings.GetBool("no_racers", false)) { //004e0b96/004e1889
            lrc_score_players::PreparePlayers();
            lrc_score_host::assignString(&race.layout, settings.GetString("race_layout", ""));
            result.resourcesOnly = true;
            //Next native calls are004061fc/00406084, not scene/race success.
            return result;
        }
        if (!state.restoreProfile) {
            lrc_score_host::assignString(&race.layout, settings.GetString("race_layout", ""));
            race.mode = DecodeNativeRaceMode(settings.GetString("race_mode", nullptr));
            result.opponentCount = settings.GetInt("num_opponents", 3);
        }
        result.noHuman = settings.GetBool("no_human", false);
        settings.SelectSection("general");
        SelectNativeTrackByName(catalog, settings.GetString("scene", "Moscow"));
    } else {
        SelectNativeTrackByName(catalog, "Moscow"); //004e0cd4
        auto* career = NativeCareerOwner();
        if (career) result.careerRace = career->currentRace;
    }
    if (!result.careerRace)
        throw std::runtime_error("Native race entry requires the selected career race");

    auto* track = catalog.getGroup(catalog.selectedGroupIndex); //004e0ce7
    result.track = track;
    if (track) {
        for (std::int32_t i = 0; i < track->races.count; ++i) {
            auto* race = track->getRace(i); //004ff5cc
            if (!race) throw std::runtime_error("Native track contains a missing race");
            //00932598 marks free ride. QuickRace uses0093259c restoreProfile.
            const auto wanted = state.quickRace ? 10 : result.careerRace->mode;
            if (race->mode == wanted) {
                track->selectedRaceIndex = i;
                if (!state.quickRace)
                    LoadNativeRaceSettings(*race, result.careerRace->parameters.Get());
                break;
            }
        }
    }
    const auto& layout = result.careerRace->layout;
    if (layout.count > 0 && layout.count != 1)
        StartGameStartupProgress(track_storage::Text(layout), 200); //004e0d4d,EDX0xc8
    return result;
}

void InitializeNativeRaceScenePhysics(const NativeRaceEntryPreparation& entry) {
    auto& services = GameModeServices::Required();
    GameIniFiles files(services.foundation.Files());
    GameLuaString sceneConfiguration; //same native String allocator009b6a34
    {
        foundation::IniReader settings;
        LoadSettingsSection(settings, files, "general"); //00435740
        ResolveNativeSceneConfiguration(ReadSceneName(settings),
            &sceneConfiguration.value, 0); //00435799 ->00430740, forceDefault0
    }
    foundation::IniReader configuration;
    //004e1638 uses the native empty string for an empty String output. The
    //existing owned-string view has the same null/count fallback semantics.
    configuration.LoadFileAndSelect(sceneConfiguration.CStr(), "jeep", files); //004e10cf
    const auto selected = configuration.SelectedSection();
    const foundation::IniSection emptySection;
    const auto& section = selected >= 0 &&
        static_cast<std::size_t>(selected) < configuration.Sections().size()
        ? configuration.Sections()[selected] : emptySection; //007991cc
    InitializeScenePhysics004aa5ac(section); //004e10e8, genuine owner or explicit missing continuation
    if (entry.noHuman) { //004e10f0, only after successful physical initialization
        auto* player = lrc_score_players::getLocalPlayer();
        if (!player) throw std::runtime_error("Native no-human race entry requires the local player");
        player->loaderFlag7d = 0;
    }
}

void RequireNativeRaceEntryOwners() {
    if (PlaybackSceneActive()) return; //preserve original EnterGame early out
    //Required() performs no lazy allocation or scene initialization. The
    //current menu build stops at the first genuinely absent process owner.
    GameVehicleFactory::Required();
    GameApplicationSceneLoadingServices::Required();
    GameApplicationSceneServices::Required();
    GameApplicationWorldServices::Required();
    GameApplicationModules::Required();
    //The complete race order is composed lazily on first entry; a missing owner throws from there.
    if (!GameRaceSessionServices::Bound()) RunRaceCompositionProvider();
    GameRaceSessionServices::Required();
}
}

void NativeLadaGameMode::EnterGame(std::int32_t previousMode) { //004e09bc
    if (!lrc::game::GameRaceSessionServices::Bound()) lrc::game::RunRaceCompositionProvider();
    if (auto* session = lrc::game::GameRaceSessionServices::Bound()) { //complete composed order
        session->EnterGameBody(*this, previousMode);
        return;
    }
    auto entry = lrc::game::PrepareNativeRaceEntry(*this);
    if (entry.replayAlreadyActive) return;
    if (entry.resourcesOnly)
        throw std::logic_error("Native no_racers reload 004061fc/00406084 is not reconstructed");
    auto& placements = lrc::game::GameVehicleFactory::Required().PlacementRegistry(); //004e0d52,00503fcc
    {
        lrc::foundation::DataBlock layout;
        lrc::game::LoadGameDataBlockFile(layout,
            lrc::game::track_storage::Text(entry.careerRace->layout)); //004e0d7e,00682000
        lrc::game::LoadNativeRacePlacements(placements, layout); //004e0d94,00504118
    } //004e0da6 destroys the loaded DataBlock before preparing players
    lrc_score_players::PreparePlayers(); //004e0dab,004de710
    lrc::game::InitializeNativeRaceParticipants(*this, entry); //004e0db0..004e101c
    lrc::game::LoadNativeRaceParticipantPaths(entry); //004e101c..004e1069
    lrc::game::InitializeNativeRaceScenePhysics(entry); //004e106e..004e10fd
    //Do not publish gameActive00934f94 or silently return from an empty world.
    throw std::logic_error("Native EnterGame world/environment continuation 004e1104..004e1888 is not reconstructed");
}
