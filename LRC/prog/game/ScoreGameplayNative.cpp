#include "ScoreGameplayNative.h"
#include "GamePlayerParameters.h"
#include "ScoreGameplayContext.h"
#include "scoremods.h"
#include "GamePhysicalVector.h"
#include <cstring>

NativeScoreRace* NativeScoreRaceGroup::getRace(std::int32_t index) const noexcept {
    if (index < 0 || index >= races.count) return nullptr;
    return races.entries[index];
}

void NativeScoreRaceRegistry::initialize(NativeScoreAllocator* allocator) noexcept {
    field04.initialize(allocator);
    field14 = 0;
    selectedGroupIndex = -1;
    field1c = 0;
    groups.initialize(allocator);
    field00 = -1;
}

NativeScoreRaceGroup* NativeScoreRaceRegistry::getGroup(std::int32_t index) const noexcept {
    if (index < 0 || index >= groups.count) return nullptr;
    return groups.entries[index];
}

NativeScoreRace* NativeScoreRaceRegistry::getCurrentRace() const noexcept {
    auto* group = getGroup(selectedGroupIndex);
    return group ? group->getRace(group->selectedRaceIndex) : nullptr;
}

std::int32_t NativeScoreRaceRegistry::currentRaceMode() const noexcept {
    const auto* race = getCurrentRace();
    const auto mode = race ? race->mode : -1;
    return mode == -1 ? 0 : mode;
}

namespace lrc::game {
bool PlayerWentBack(const NativeScoreModifierOwner& car,
                   const NativeScoreRaceRegistry& races, const ScoreParameters& params) {
    if (!params.check_for_player_went_back) return false;
    const auto* race = races.getCurrentRace();
    if (race && race->mode == 1) return false;
    if (races.directionBypassed()) return false;
    return double(car.progressc4) - 5 > car.progress94;
}

bool PlayerCanScore(const NativeScoreModifierOwner& car,
                    const NativeScoreRaceRegistry& races, const GamePlayerParameters& params) {
    const auto* group = races.getGroup(races.selectedGroupIndex);
    if (!group) return true;
    const auto* race = group->getRace(group->selectedRaceIndex);
    if (race && race->mode != 0) return true;
    if (!car.player) return true;
    if (lrc_score_players::getActivePlayerCount() > car.player->rankingField) return true;
    // DEC is 32-bit wrapping in the native body.
    const auto previousBits = static_cast<std::uint32_t>(car.player->rankingField) - 1u;
    std::int32_t previous;
    std::memcpy(&previous, &previousBits, sizeof(previous));
    for (std::int32_t index = 0; index < lrc_score_players::getActivePlayerCount(); ++index) {
        const auto* player = lrc_score_players::getActivePlayer(index);
        if (!player || !player->liveCar || player->liveCar == &car) continue;
        if (player->rankingField == previous &&
            double(player->liveCar->progressc4) - car.progressc4 > params.lastPlaceRatingDistance) return false;
    }
    return true;
}

bool ModifierIsLocal(const ScoreModifier& modifier) noexcept {
    return lrc_score_players::getLocalPlayer() == modifier.owner->player;
}

bool ModifierAirborne(const ScoreModifier& modifier) noexcept {
    const auto* vehicle = modifier.owner->vehicle;
    return vehicle && vehicle->airborne != 0;
}

float ModifierSkidValue(const ScoreModifier& modifier) noexcept {
    const auto* vehicle = modifier.owner->vehicle;
    return vehicle ? vehicle->skidValue : 0.0f;
}

bool ModifierIsSkidding(const ScoreModifier& modifier, const ScoreParameters& params) {
    // 004d1f4c returns the result of the ordered >= comparison.
    return ModifierSkidValue(modifier) >= params.skid.skid_threshold;
}

bool ModifierScoreSuppressed(const ScoreModifier& modifier, const NativeScoreRaceRegistry& races,
                            const ScoreParameters& params, const GamePlayerParameters& playerParams) {
    return PlayerWentBack(*modifier.owner, races, params) ||
           !PlayerCanScore(*modifier.owner, races, playerParams);
}

double __fastcall ModifierSpeed(const ScoreModifier* modifier) noexcept {
    auto* vehicle = modifier->owner->vehicle;
    if (!vehicle) return 0;
    NativeScoreVector velocity;
    vehicle->methods->writeVelocity(vehicle, &velocity);
    return vehicle_math::Vector(velocity).length();
}

bool ModifierComboActive(const ScoreModifier& modifier, std::int32_t channel,
                         const ScoreParameters& params) {
    return modifier.owner->modifiers->combo.isActive(channel, params.combo);
}

NativeScoreVector* ModifierVehiclePosition(NativeScoreVehicle* vehicle, NativeScoreVector* output) {
    return ScoreGameplayContext::Required().telemetry.VehiclePosition(vehicle, output);
}

float ModifierDisplayScore(const ScoreModifier& modifier, std::int32_t channel, float raw,
                           const NativeScoreRaceRegistry& races, const ScoreParameters& params) {
    auto* holder = modifier.owner->player->score;
    const double combo = ModifierComboActive(modifier, channel, params) ? 2 : 1;
    const auto coefficient = modifier.raceModeCoefficients[races.currentRaceMode()];
    return float(holder->scaledScore(channel, float(combo * raw * coefficient)));
}
}
