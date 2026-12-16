#include "EndRace.h"
#include "TrackInfo.h"
#include "PlayerTab.h"
#include "ScorePlayerRanking.h"
#include "scoreholder.h"
#include "GameModeRoutines.h"
#include "LadaGameMode.h"
#include "integration/GameGuiLua.h"
#include "integration/GameHudState.h"
#include "gui/GameMenuController.h"
#include "net/GameNetworkNative.h"
#include <stdexcept>

namespace lrc::game {
namespace { GameRaceFinishServices* activeRaceFinish = nullptr; }
GameRaceFinishServices::~GameRaceFinishServices() { Deactivate(); }
void GameRaceFinishServices::Activate() {
    if (activeRaceFinish && activeRaceFinish != this)
        throw std::logic_error("Race-finish owner already composed");
    activeRaceFinish = this;
}
void GameRaceFinishServices::Deactivate() noexcept {
    if (activeRaceFinish == this) activeRaceFinish = nullptr;
}
GameRaceFinishServices& GameRaceFinishServices::Required() {
    if (!activeRaceFinish) throw std::logic_error("Race-finish owner is not composed");
    return *activeRaceFinish;
}
void FinalizeGameRaceScores() { //0051239c,87 instructions
    lrc_score_players::RefreshRegisteredRanking(0);
    lrc_score_players::RefreshRanking(1);
    lrc_score_players::RefreshRanking(2);
    lrc_score_players::RefreshRanking(4);
    lrc_score_players::RefreshRanking(5);
    lrc_score_players::RefreshRanking(6);
    lrc_score_players::RefreshRanking(7);
    auto* firstCatalog = &NativeTrackCatalog();
    auto* secondCatalog = &NativeTrackCatalog();
    const auto selectedFinalGroup = firstCatalog->selectedGroupIndex == secondCatalog->field00;
    auto& currentCatalog = NativeTrackCatalog();
    auto* group = currentCatalog.getGroup(currentCatalog.selectedGroupIndex);
    auto* race = group ? group->getRace(group->selectedRaceIndex) : nullptr;
    const auto cancelled = lrc_score_players::getLocalPlayer()->cancelledRace;
    if (race && race->finalRace && !SavedProfileNetworkActive() && selectedFinalGroup && !cancelled)
        GameGuiLuaServices::Required().initialRaceInformationPending = 1;
    // Both loops reload the live player count after callbacks. Result writers
    // and ScoreHolder callbacks can change the shared registry.
    for (std::int32_t index = 0; index < lrc_score_players::PlayerCount(); ++index) {
        auto* player = lrc_score_players::PlayerAt(index);
        const auto ratingPlace = player->totalScoreRank;
        const auto racePlace = player->rankingField;
        player->writeRaceResult(racePlace, ratingPlace);
    }
    for (std::int32_t index = 0; index < lrc_score_players::PlayerCount(); ++index) {
        auto* player = lrc_score_players::PlayerAt(index);
        if (!cancelled) player->score->finishSession();
        else player->score->cancelSession();
    }
}
void __fastcall FinishGameRace(std::uint8_t requested) { //005124b8,43 instructions
    auto& state = GameRaceFinishServices::Required().state;
    state.pending = static_cast<std::uint8_t>((state.pending | requested) != 0);
    state.requested = requested;
    if (requested) ModeOwnerCall00510d50();
    auto* race = NativeTrackCatalog().getCurrentRace();
    if (race && race->mode == 9) {
        state.pending = 0;
        SelectGameHudVehicle(nullptr);
        SetGameSceneActivation(nullptr);
        NativeTrackCatalog().selectedGroupIndex = -1; //005a7b38
        ClearGameMenu();
        auto* mode = GameModeServices::Required().state.mode;
        mode->methods->transition(mode, 3);
        return;
    }
    SetGameSceneActivation(&state.scene);
}
}