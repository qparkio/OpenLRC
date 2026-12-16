#pragma once

#include "game/GamePlayerCar.h"
#include "game/GameSavedProfiles.h"
#include "game/scoreholder.h"
#include <stdexcept>

namespace lrc::game {

// These operations can invoke callbacks or the fatal-shutdown path. Never let
// shutdown save a half-built selection. Restore permission only after either
// a complete commit or a verified rollback; failed cleanup leaves disk intact.
class GarageProfileWritePause final {
public:
    GarageProfileWritePause()
        : profiles_(NativeSavedProfileOwner()), enabled_(profiles_.enabled) {
        ++depth_;
        profiles_.SetEnabled(0);
    }
    static bool Active() noexcept { return depth_ != 0; }
    void Complete() noexcept {
        if (!pending_) return;
        pending_ = false;
        if (--depth_ == 0) profiles_.SetEnabled(enabled_);
    }
    GarageProfileWritePause(const GarageProfileWritePause&) = delete;
    GarageProfileWritePause& operator=(const GarageProfileWritePause&) = delete;
private:
    static inline std::uint32_t depth_ = 0;
    NativeSavedProfiles& profiles_;
    std::uint8_t enabled_;
    bool pending_ = true;
};

class ScopedGarageFlag final {
public:
    explicit ScopedGarageFlag(std::uint8_t& flag, std::uint8_t value = 1) noexcept
        : flag_(flag), previous_(flag) { flag_ = value; }
    ~ScopedGarageFlag() noexcept { flag_ = previous_; }
    ScopedGarageFlag(const ScopedGarageFlag&) = delete;
    ScopedGarageFlag& operator=(const ScopedGarageFlag&) = delete;
private:
    std::uint8_t& flag_;
    std::uint8_t previous_;
};

inline std::int32_t GarageCarIndex(const NativeScorePlayer& player,
                                  const NativeScoreEquipment* model) noexcept {
    for (std::int32_t index = 0; index < player.carCount; ++index)
        if (player.cars[index] && player.cars[index]->equipment == model) return index;
    return -1;
}

inline bool GarageClassContainsModel(const NativeGarageCarClass& carClass,
                                     const NativeScoreEquipment* model) noexcept {
    if (!model) return false;
    if (model == carClass.raceModel) return true;
    for (std::int32_t i = 0; i < carClass.civilianModels.count; ++i)
        if (model == carClass.civilianModels.entries[i]) return true;
    return false;
}

inline std::int32_t PrepareGarageSelection(NativeScorePlayer& player,
    NativeScoreEquipment& model, const NativeScoreCar* previous, bool showModel) {
    AddGarageCar(&player, &model, false);
    const auto index = GarageCarIndex(player, &model);
    if (index < 0) throw std::logic_error("Prepared garage car was not registered");
    auto* car = player.cars[index];
    if (car != previous) ReleaseGarageCarResource(car);
    if (showModel) SetGarageCarEnabled(car, true, true);
    return index;
}

// AddGarageCar(false) publishes only complete cars. A failed operation removes
// any newly added rows without allocating, before profile saving is restored.
class GarageCarListCheckpoint final {
public:
    explicit GarageCarListCheckpoint(NativeScorePlayer& player) noexcept
        : player_(player), count_(player.carCount), selection_(player.selectedCarIndex) {}
    void Rollback() {
        player_.selectedCarIndex = selection_;
        if (player_.getSelectedCar()) player_.score->importEquipmentLevels(&player_);
        while (player_.carCount > count_) {
            auto* car = player_.cars[--player_.carCount];
            player_.cars[player_.carCount] = nullptr;
            if (car) DestroyGarageCar(car, 1);
        }
    }
    GarageCarListCheckpoint(const GarageCarListCheckpoint&) = delete;
    GarageCarListCheckpoint& operator=(const GarageCarListCheckpoint&) = delete;
private:
    NativeScorePlayer& player_;
    std::int32_t count_;
    std::int32_t selection_;
};

inline void DiscardPreparedGarageModel(NativeScoreEquipment& model,
                                      NativeScoreVehicle* originalVehicle) {
    // A preexisting hidden model remains owned by the registry. The caller
    // owns only the new placement created by this attempted operation.
    SetGarageModelEnabled(&model, 0, 0);
    if (!originalVehicle && model.resource.vehicle) ReleaseGarageModel(&model);
}

} // namespace lrc::game
