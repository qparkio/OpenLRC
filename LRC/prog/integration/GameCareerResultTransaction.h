#pragma once

#include "game/GameCareer.h"
#include "GameGarageTransactions.h"
#include <cstring>
#include <limits>
#include <new>
#include <utility>

namespace lrc::game {

class CareerResultString final {
public:
    NativeScoreString value{};
    CareerResultString() = default;
    ~CareerResultString() noexcept(false) { Clear(); }
    CareerResultString(const CareerResultString&) = delete;
    CareerResultString& operator=(const CareerResultString&) = delete;
    void Copy(const NativeScoreString& from) {
        Clear();
        value.allocator = from.allocator;
        if (from.count < 0 || (from.count && (!from.characters || !from.allocator)))
            throw std::logic_error("Invalid career string owner");
        if (!from.count) return;
        value.characters = static_cast<char*>(from.allocator->methods->allocate(from.allocator, from.count));
        if (!value.characters) throw std::bad_alloc();
        value.capacity = from.allocator->methods->blockSize(from.allocator, value.characters);
        value.count = from.count;
        std::memcpy(value.characters, from.characters, from.count);
    }
    NativeScoreString Take() noexcept {
        const auto result = value;
        value = {};
        return result;
    }
    void Clear() {
        const auto previous = Take();
        if (previous.characters) previous.allocator->methods->release(previous.allocator, previous.characters);
    }
};

class CareerResultStrings final {
public:
    ScoreNativeTable<NativeScoreString> value{};
    ~CareerResultStrings() noexcept(false) { Clear(); }
    CareerResultStrings() = default;
    CareerResultStrings(const CareerResultStrings&) = delete;
    CareerResultStrings& operator=(const CareerResultStrings&) = delete;
    void Copy(const ScoreNativeTable<NativeScoreString>& from) {
        Clear();
        value.initialize(from.allocator);
        if (from.count < 0 || static_cast<std::uint32_t>(from.count) >
            (std::numeric_limits<std::uint32_t>::max)() / sizeof(NativeScoreString))
            throw std::length_error("Career string table exceeds native allocation size");
        if (!from.count) return;
        if (!from.entries || !from.allocator) throw std::logic_error("Invalid career string table owner");
        const auto bytes = static_cast<std::uint32_t>(from.count) * sizeof(NativeScoreString);
        value.entries = static_cast<NativeScoreString*>(from.allocator->methods->allocate(from.allocator, bytes));
        if (!value.entries) throw std::bad_alloc();
        value.capacity = from.allocator->methods->blockSize(from.allocator, value.entries) / sizeof(NativeScoreString);
        for (std::int32_t i = 0; i < from.count; ++i) {
            CareerResultString text;
            text.Copy(from.entries[i]);
            value.entries[value.count++] = text.Take();
        }
    }
    void Clear() {
        while (value.count > 0) {
            CareerResultString text;
            text.value = value.entries[--value.count];
            value.entries[value.count] = {};
            text.Clear();
        }
        auto* entries = value.entries;
        auto* memory = value.allocator;
        value.entries = nullptr;
        value.capacity = 0;
        if (entries) memory->methods->release(memory, entries);
    }
};

class CareerResultHistory final {
public:
    ScoreNativeTable<std::uint8_t> value{};
    CareerResultHistory() = default;
    ~CareerResultHistory() noexcept(false) { Clear(); }
    CareerResultHistory(const CareerResultHistory&) = delete;
    CareerResultHistory& operator=(const CareerResultHistory&) = delete;
    void Copy(const ScoreNativeTable<std::uint8_t>& from) {
        Clear();
        value.initialize(from.allocator);
        if (from.count < 0 || (from.count && (!from.entries || !from.allocator)))
            throw std::logic_error("Invalid career history owner");
        if (!from.count) return;
        value.entries = static_cast<std::uint8_t*>(from.allocator->methods->allocate(from.allocator, from.count));
        if (!value.entries) throw std::bad_alloc();
        value.capacity = from.allocator->methods->blockSize(from.allocator, value.entries);
        value.count = from.count;
        std::memcpy(value.entries, from.entries, from.count);
    }
    void Clear() {
        auto* entries = value.entries;
        auto* memory = value.allocator;
        value.entries = nullptr;
        value.capacity = value.count = 0;
        if (entries) memory->methods->release(memory, entries);
    }
};

// Build the string before publishing a new table row. Neither native String
// allocation nor native Tab insertion is allowed to silently drop an award.
inline void AppendCareerAwardString(ScoreNativeTable<NativeScoreString>& table, const char* name) {
    const auto length = std::strlen(name);
    if (length >= static_cast<std::size_t>((std::numeric_limits<std::int32_t>::max)()))
        throw std::length_error("Career award string exceeds native allocation size");
    NativeScoreString source{0, static_cast<std::int32_t>(length + 1),
        const_cast<char*>(name), lrc_score_host::stringAllocator};
    CareerResultString text;
    text.Copy(source);
    const auto index = table.appendUninitialized(1);
    if (index < 0) throw std::bad_alloc();
    table.entries[index] = text.Take();
}

// This snapshot preserves the persistent fields touched by WriteRaceResult.
// Ranking refresh is transient; selected-car equipment levels are restored by
// GarageCarListCheckpoint. Snapshot construction finishes before the first
// prize, completion, fine, history or stage mutation.
class CareerResultTransaction final {
public:
    CareerResultTransaction(NativeGameCareer& career, NativeScorePlayer& player, bool apply)
        : career_(career), player_(player), stage_(career.stages.entries[career.currentStage]),
          race_(*career.currentRace), cars_(player), apply_(apply),
          currentStage_(career.currentStage), maximumStage_(career.maximumStage), stake_(career.stake),
          winPoints_(stage_.winPoints), money_(player.money), penalty_(player.penaltyCharge),
          wonGame_(player.haveWonTheGame), completed_(race_.completed),
          previewCompleted_(race_.previewCompleted), previewWon_(race_.previewWon),
          originalModel_(player.getSelectedCar() ? player.getSelectedCar()->equipment : nullptr) {
        if (apply_) {
            try {
                stageModel_.Copy(stage_.playerCarModel);
                upgrades_.Copy(stage_.playerUpgrades);
                bonuses_.Copy(stage_.playerTextBonuses);
                history_.Copy(career_.statistics);
            } catch (...) {
                // No live career state has been changed yet. A constructor
                // failure must restore the caller's original save state.
                profile_.Complete();
                throw;
            }
        }
    }
    CareerResultTransaction(const CareerResultTransaction&) = delete;
    CareerResultTransaction& operator=(const CareerResultTransaction&) = delete;
    void PreparedModel(NativeScoreEquipment& model) noexcept {
        preparedModel_ = &model;
        originalVehicle_ = model.resource.vehicle;
    }
    void BeginRetirement() noexcept { retiring_ = true; }
    void Rollback() {
        career_.currentStage = currentStage_;
        career_.maximumStage = maximumStage_;
        career_.stake = stake_;
        stage_.winPoints = winPoints_;
        player_.money = money_;
        player_.penaltyCharge = penalty_;
        player_.haveWonTheGame = wonGame_;
        race_.completed = completed_;
        race_.previewCompleted = previewCompleted_;
        race_.previewWon = previewWon_;
        if (apply_) {
            std::swap(stage_.playerCarModel, stageModel_.value);
            std::swap(stage_.playerUpgrades, upgrades_.value);
            std::swap(stage_.playerTextBonuses, bonuses_.value);
            std::swap(career_.statistics, history_.value);
        }
        if (preparedModel_ && preparedModel_ != originalModel_)
            DiscardPreparedGarageModel(*preparedModel_, originalVehicle_);
        cars_.Rollback();
        ClearCopies();
        // After destructive native cleanup fails, protect the on-disk profile
        // even when persistent scalars could be restored without allocating.
        if (!retiring_) profile_.Complete();
    }
    void Commit() {
        ClearCopies();
        profile_.Complete();
    }
private:
    void ClearCopies() { stageModel_.Clear(); upgrades_.Clear(); bonuses_.Clear(); history_.Clear(); }
    GarageProfileWritePause profile_;
    NativeGameCareer& career_;
    NativeScorePlayer& player_;
    NativeCareerStage& stage_;
    NativeCareerRace& race_;
    GarageCarListCheckpoint cars_;
    bool apply_;
    std::int32_t currentStage_, maximumStage_;
    float stake_;
    std::int32_t winPoints_, money_;
    float penalty_;
    std::uint8_t wonGame_, completed_, previewCompleted_, previewWon_;
    NativeScoreEquipment* originalModel_;
    NativeScoreEquipment* preparedModel_ = nullptr;
    NativeScoreVehicle* originalVehicle_ = nullptr;
    bool retiring_ = false;
    CareerResultString stageModel_;
    CareerResultStrings upgrades_, bonuses_;
    CareerResultHistory history_;
};

} // namespace lrc::game
