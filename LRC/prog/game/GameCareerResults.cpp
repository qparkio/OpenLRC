#include "GameCareer.h"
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
std::int32_t truncate(float value) {
    std::uint16_t saved, truncating;
    std::int32_t result;
    __asm fnstcw saved
    truncating = saved | 0x0c00;
    __asm {
        fld value
        fldcw truncating
        fistp result
        fldcw saved
    }
    return result;
}
std::int32_t truncateSum(float first, float second) {
    std::uint16_t saved, truncating;
    std::int32_t result;
    __asm fnstcw saved
    truncating = saved | 0x0c00;
    __asm {
        fld first
        fadd second
        fldcw truncating
        fistp result
        fldcw saved
    }
    return result;
}
std::int32_t add(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) + static_cast<std::uint32_t>(b));
}
std::int32_t subtract(std::int32_t a, std::int32_t b) {
    return static_cast<std::int32_t>(static_cast<std::uint32_t>(a) - static_cast<std::uint32_t>(b));
}
double __cdecl careerPower(double base, double exponent) {
    return math::PowDouble(GameCareerServices::Required().math, base, exponent);
}
float stakeMultiplier(const ScoreNativeTable<std::uint8_t>& history) {
    if (!history.count) return 1.0f;
    std::uint32_t weighted = 0;
    std::int32_t i = 0;
    for (; i < history.count; ++i)
        weighted += static_cast<std::uint32_t>(history.entries[i]) * (10u - static_cast<std::uint32_t>(i));
    for (; i < 10; ++i)
        weighted += (static_cast<std::uint32_t>(i) & 1u) * (10u - static_cast<std::uint32_t>(i));
    const auto sum = static_cast<std::int32_t>(weighted);
    const float center = 27.5f, divisor = 55.0f, tenth = 10.0f;
    const double ten = 10.0;
    double exponent;
    float result;
    std::int32_t truncated;
    std::uint16_t saved, truncating;
    __asm {
        fild sum
        fsubr center
        fdiv divisor
        fstp exponent
        fnstcw saved
    }
    truncating = saved | 0x0c00;
    __asm {
        sub esp, 16
        fld ten
        fstp qword ptr [esp]
        fld exponent
        fstp qword ptr [esp+8]
        call careerPower
        add esp, 16
        fmul ten
        fldcw truncating
        fistp truncated
        fldcw saved
        fild truncated
        fdiv tenth
        fstp result
    }
    return result;
}
//004eb41d compares the live x87 product before the binary32 local store.
float scaleStake(float multiplier, float stake, bool& show) {
    const float one = 1.0f;
    std::uint8_t orderedAtLeastOne;
    float result;
    __asm {
        fld multiplier
        fmul stake
        fcom one
        fnstsw ax
        sahf
        setae orderedAtLeastOne
        fstp result
    }
    show = orderedAtLeastOne != 0;
    return result;
}
void awardString(ScoreNativeTable<NativeScoreString>& table, const char* name) {
    if (contains(table, name)) return;
    AppendCareerAwardString(table, name);
}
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
    if (player->raceStatus == 3 || player->raceStatus == 5 || player->raceStatus == 4) return;
    if (player->rankingField < 1)
        throw std::out_of_range("Race result has no valid one-based finishing place");
    result.SetInt("place", player->rankingField);
    if (player->rankingField < 3) {
        const auto prize = (&prizeMoney.x)[player->rankingField - 1];
        if (prize > 0.0f) {
            if (apply) player->money = add(player->money, truncate(prize));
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
    player->money = subtract(player->money, truncate(stake));
    player->money = subtract(player->money, truncate(currentRace->cost));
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
        if (forceWin || result.GetBool("win", 0)) {
            const std::int32_t points[] = {6, 3, 1};
            const auto place = forceWin ? 1 : player->rankingField;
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
                player->money = subtract(player->money, truncate(player->penaltyCharge));
                player->penaltyCharge = 0.0f;
            }
        }
        ScoreNativeTable<const char*> missing;
        missing.initialize(lrc_score_host::defaultAllocator);
        try {
            stages.entries[currentStage].MissingUpgrades(missing);
            if (missing.count == 0) {
                auto* model = registry->classes.entries[currentStage].raceModel;
                if (model) {
                    result.SetStr("raceCar", track_storage::Text(model->modelName));
                    if (apply) AddGarageCar(player, model, false);
                }
            }
            if (currentStage == maximumStage) {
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
        const std::uint8_t won = player->rankingField == 1 && !player->cancelledRace;
        if (won) {
            bool show;
            const auto prize = scaleStake(stakeMultiplier(statistics), stake, show);
            if (show) result.SetReal("stakePrize", prize);
            if (apply) player->money = add(player->money, truncateSum(stake, prize));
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
