#include "GameCareer.h"
#include "include/NumericConversion.h"
#include "GamePlayer.h"
#include "GamePlayerCar.h"
#include "GameTrackStorage.h"
#include "LadaGameMode.h"
#include "ScorePlayerRanking.h"
#include "integration/GameLuaStrings.h"
#include "integration/GameCareerResultTransaction.h"
#include "memory/MathCpuDispatch.h"
#include <cstring>

namespace lrc::game {
namespace {
bool contains(const ScoreNativeTable<NativeScoreString>& table, const char* value) {
    for (std::int32_t i = 0; i < table.count; ++i)
        if (_stricmp(track_storage::Text(table.entries[i]), value) == 0) return true;
    return false;
}
bool contains(const ScoreNativeTable<const char*>& table, const char* value) {
    for (std::int32_t i = 0; i < table.count; ++i)
        if (_stricmp(table.entries[i], value) == 0) return true;
    return false;
}
std::int32_t add(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}
std::int32_t subtract(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}
void awardString(ScoreNativeTable<NativeScoreString>& table, const char* name) {
    if (contains(table, name)) return;
    AppendCareerAwardString(table, name);
}
}

double NativeGameCareer::StakeRate() const {
    if (!statistics.count) return 1.0;
    // Newer wins weigh more. Fill a short history with alternating results.
    std::uint32_t weighted = 0;
    std::int32_t i = 0;
    for (; i < statistics.count; ++i)
        weighted += statistics.entries[i] * (10u - static_cast<std::uint32_t>(i));
    for (; i < 10; ++i)
        if (i & 1) weighted += 10u - static_cast<std::uint32_t>(i);
    const double exponent = (27.5 - static_cast<std::int32_t>(weighted)) / 55.0;
    const auto power = math::PowDouble(GameCareerServices::Required().math, 10.0, exponent);
    return TruncateToInt(power * 10.0) / 10.0;
}

void NativeCareerStage::MissingUpgrades(ScoreNativeTable<const char*>& missing) const {
    missing.count = 0;
    ScoreNativeTable<const char*> all;
    all.initialize(lrc_score_host::defaultAllocator);
    try {
        const ScoreNativeTable<NativeCareerRace>* sets[] = {&commonRaces, &finalRaces};
        for (const auto* races : sets) for (std::int32_t i = 0; i < races->count; ++i) {
            const auto& required = races->entries[i].upgrades;
            for (std::int32_t j = 0; j < required.count; ++j) {
                const auto* name = track_storage::Text(required.entries[j]);
                if (!contains(all, name) && all.append(name) < 0) throw std::bad_alloc();
            }
        }
        for (std::int32_t i = 0; i < all.count; ++i)
            if (!contains(playerUpgrades, all.entries[i]) && missing.append(all.entries[i]) < 0) throw std::bad_alloc();
    } catch (...) { all.release(); throw; }
    all.release();
}
void NativeCareerRace::WriteResult(foundation::DataBlock& result, std::uint8_t apply,
                                 std::uint8_t forceWin, const NativeCareerStage& stage) {
    previewCompleted = previewWon = 0;
    if (!forceWin) {
        lrc_score_players::RefreshRegisteredRanking(0);
        for (const auto mode : {1, 2, 4, 5, 6, 7}) lrc_score_players::RefreshRanking(mode);
    } else lrc_score_players::getLocalPlayer()->rankingField = 1;
    ClearProfileContents(*ProfileHandle(result));
    auto* player = lrc_score_players::getLocalPlayer();
    if (player->cancelledRace) { result.SetBool("cancelled", 1); return; }
    if (player->raceStatus < 0 || player->raceStatus >= 7)
        throw std::out_of_range("Race result status is outside the seven native statuses");
    result.SetStr("status", playerStatusNames[player->raceStatus]);
    // Maxspeed and survival can end by elimination without a finish-line
    // event. In a normal race the same initial status means no finish.
    if (player->raceStatus == 2) result.SetBool("cancelled", 1);
    const bool rankedByElimination = player->raceStatus == 0 && (mode == 2 || mode == 5);
    if (player->raceStatus != 1 && !rankedByElimination) return;
    if (player->rankingField < 1)
        throw std::out_of_range("Race result has no valid one-based finishing place");
    result.SetInt("place", player->rankingField);
    if (player->rankingField < 3) {
        const auto prize = (&prizeMoney.x)[player->rankingField - 1];
        if (prize > 0.0f) {
            if (apply) player->money = add(player->money, TruncateToInt(prize));
            result.SetReal("prizeMoney", prize);
        }
    }
    if (player->rankingField == 1 && prizeUpgrade.count > 1 &&
        !contains(stage.playerUpgrades, track_storage::Text(prizeUpgrade)))
        result.SetStr("prizeUpgrade", track_storage::Text(prizeUpgrade));
    if (player->rankingField == 1 && prizeTextBonus.count > 1 &&
        !contains(stage.playerTextBonuses, track_storage::Text(prizeTextBonus)))
        result.SetStr("textBonus", track_storage::Text(prizeTextBonus));
    if (player->rankingField <= winPlace) {
        result.SetBool("justCompleted", 1);
        if (apply) completed = 1;
        else previewCompleted = previewWon = 1;
        result.SetBool("completed", 1);
        result.SetBool("win", 1);
    } else result.SetBool("completed", completed);
}
void NativeGameCareer::ChargeRaceEntry() {
    auto* player = lrc_score_players::getLocalPlayer();
    player->money = subtract(player->money, TruncateToInt(stake));
    player->money = subtract(player->money, TruncateToInt(currentRace->cost));
}
void RecordCareerWin(ScoreNativeTable<std::uint8_t>& history, std::uint8_t won) {
    if (history.count >= 9) {
        const auto tail = history.count - 10;
        if (tail > 0) std::memmove(history.entries + 9, history.entries + 10, tail);
        --history.count;
    }
    if (lrc_score_host::insertArray(reinterpret_cast<void**>(&history.entries), &history.capacity,
        &history.count, history.allocator, 0, 1, 1, &won, 8) < 0) throw std::bad_alloc();
}
void SaveCareerRaceResult(foundation::DataBlock& result, std::uint8_t apply, std::uint8_t forceWin) {
    NativeCareerOwner()->WriteRaceResult(result, apply, forceWin);
}
void NativeGameCareer::WriteRaceResult(foundation::DataBlock& result, std::uint8_t apply,
                                     std::uint8_t forceWin) {
    auto* player = lrc_score_players::getLocalPlayer();
    ClearProfileContents(*ProfileHandle(result));
    if (!currentRace) { result.SetStr("error", "no_race"); return; }
    if (!player || !player->score || !player->getSelectedCar()
        || !player->getSelectedCar()->equipment)
        throw std::logic_error("Career results require a selected player garage car");
    if (currentStage < 0 || currentStage >= stages.count
        || maximumStage < currentStage || maximumStage >= stages.count)
        throw std::out_of_range("Career result stage indices are outside the loaded stages");
    auto* registry = GamePlayerCarServices::Required().ModelRegistry();
    if (currentStage >= registry->classes.count)
        throw std::out_of_range("Career result has no corresponding garage class");

    CareerResultTransaction transaction(*this, *player, apply != 0);
    CareerResultString outgoingModel;
    NativeScoreEquipment* nextModel = nullptr;
    std::int32_t nextStage = -1, nextSelection = -1;
    bool showNextModel = false;
    try {
        currentRace->WriteResult(result, apply, forceWin, stages.entries[currentStage]);
        // The live ranking can still say first after a retirement. Only the
        // classified result is allowed to grant awards or advance a stage.
        const auto place = result.GetInt("place", 0);
        if (forceWin || result.GetBool("win", 0)) {
            const std::int32_t points[] = {6, 3, 1};
            if (place >= 1 && place <= 3) {
                if (apply) stages.entries[currentStage].winPoints =
                    add(stages.entries[currentStage].winPoints, points[place - 1]);
                result.SetInt("winPoints", points[place - 1]);
            }
        }
        if (apply && result.GetStr("prizeUpgrade", nullptr))
            awardString(stages.entries[currentStage].playerUpgrades, result.GetStr("prizeUpgrade", nullptr));
        if (apply && result.GetStr("textBonus", nullptr))
            awardString(stages.entries[currentStage].playerTextBonuses, result.GetStr("textBonus", nullptr));
        if (player->penaltyCharge > 0.0f) {
            result.SetReal("penaltyCharge", player->penaltyCharge);
            if (apply) {
                player->money = subtract(player->money, TruncateToInt(player->penaltyCharge));
                player->penaltyCharge = 0.0f;
            }
        }
        ScoreNativeTable<const char*> missing;
        missing.initialize(lrc_score_host::defaultAllocator);
        try {
            if (place) stages.entries[currentStage].MissingUpgrades(missing);
            if (place && missing.count == 0) {
                auto* model = registry->classes.entries[currentStage].raceModel;
                if (model) {
                    result.SetStr("raceCar", track_storage::Text(model->modelName));
                    if (apply) AddGarageCar(player, model, false);
                }
            }
            if (place && currentStage == maximumStage) {
                bool finished = true;
                const auto& races = stages.entries[currentStage].finalRaces;
                for (std::int32_t i = 0; i < races.count && finished; ++i) {
                    const auto& race = races.entries[i];
                    if (!race.completed &&
                        (&race != currentRace || !race.previewCompleted || !race.previewWon)) finished = false;
                }
                if (finished) {
                    result.SetBool("completedStage", 1);
                    if (currentStage == stages.count - 1 && !player->haveWonTheGame) {
                        // Preview must not consume the one-time persisted win
                        // flag before the applied result has committed.
                        if (apply) player->haveWonTheGame = 1;
                        result.SetBool("wonTheGame", 1);
                    }
                    if (apply && currentStage < stages.count - 1) {
                        nextStage = add(currentStage, 1);
                        if (nextStage >= registry->classes.count)
                            throw std::out_of_range("Next career stage has no garage class");
                        const auto& carClass = registry->classes.entries[nextStage];
                        nextModel = carClass.civilianModels.count > 0
                            ? carClass.civilianModels.entries[0] : nullptr;
                        if (!nextModel) throw std::logic_error("Next career stage has no civilian model");
                        outgoingModel.Copy(player->getSelectedCar()->equipment->modelName);
                        AddGarageCar(player, nextModel, false);
                        nextSelection = GarageCarIndex(*player, nextModel);
                        if (nextSelection < 0) throw std::logic_error("Next career car was not registered");
                        auto* mode = GameModeServices::Required().state.mode;
                        showNextModel = mode->methods->current(mode) != 1;
                        if (showNextModel) {
                            transaction.PreparedModel(*nextModel);
                            SetGarageCarEnabled(player->cars[nextSelection], true, true);
                        }
                    }
                }
            }
        } catch (...) { missing.release(); throw; }
        missing.release();
        const std::uint8_t won = place == 1;
        if (won) {
            // Compare before rounding the prize to the saved binary32 value.
            const float rate = static_cast<float>(StakeRate());
            const double scaled = double(rate) * stake;
            const float prize = static_cast<float>(scaled);
            if (scaled >= 1.0) result.SetReal("stakePrize", prize);
            if (apply) player->money = add(player->money, TruncateToInt(double(stake) + prize));
        }
        if (apply) {
            RecordCareerWin(statistics, won);
            stake = 0.0f;
        }

        // All allocation-prone awards, output, history and next-car work has
        // succeeded. Retire the old menu placement before publishing indices;
        // a running race keeps its native actors until normal race teardown.
        if (nextModel) {
            if (showNextModel) {
                transaction.BeginRetirement();
                player->releaseCarResources();
                ClearGaragePlacedVehiclesExcept(nextModel);
            }
            player->selectedCarIndex = nextSelection;
            player->score->importEquipmentLevels(player);
            std::swap(stages.entries[currentStage].playerCarModel, outgoingModel.value);
            currentStage = nextStage;
            maximumStage = nextStage;
        }
    } catch (...) {
        transaction.Rollback();
        throw;
    }
    outgoingModel.Clear();
    transaction.Commit();
}
}
