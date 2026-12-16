#include "ScoreGameplayNative.h"
#include "GamePlayerParameters.h"
#include "ScoreGameplayContext.h"
#include "scoremods.h"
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
namespace {
// Compare the live x87 subtraction, not a prematurely stored float. JBE in
// the original makes an unordered result return false as well.
bool differenceAbove(float a, float b, float threshold) {
    unsigned char above;
    __asm {
        fld a
        fsub b
        fcomp threshold
        fnstsw ax
        sahf
        seta above
    }
    return above != 0;
}

float displayProduct32(float combo, float raw, float coefficient) {
    float result;
    __asm {
        fld combo
        fmul raw
        fmul coefficient
        fstp result
    }
    return result;
}
}

bool PlayerWentBack(const NativeScoreModifierOwner& car,
                   const NativeScoreRaceRegistry& races, const ScoreParameters& params) {
    if (!params.check_for_player_went_back) return false;
    const auto* race = races.getCurrentRace();
    if (race && race->mode == 1) return false;
    const auto* group = races.getGroup(races.selectedGroupIndex);
    if (group) {
        if (group->directionBypass) return false;
        race = group->getRace(group->selectedRaceIndex);
        if (race && race->directionBypass) return false;
    }
    const float reference = car.progressc4;
    const float current = car.progress94;
    constexpr float backwardsMargin = -5.0f; // 008fba90
    unsigned char wentBack;
    __asm {
        fld backwardsMargin
        fadd reference
        fcomp current
        fnstsw ax
        sahf
        seta wentBack
    }
    return wentBack != 0;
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
            differenceAbove(player->liveCar->progressc4, car.progressc4,
                            params.lastPlaceRatingDistance)) return false;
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

__declspec(naked) float __fastcall ModifierSpeed(const ScoreModifier*) noexcept {
    __asm {
        sub esp, 0ch
        mov eax, dword ptr [ecx + 44h]
        mov ecx, dword ptr [eax + 8]
        test ecx, ecx
        jz noVehicle
        mov eax, dword ptr [ecx]
        lea edx, [esp]
        push edx
        call dword ptr [eax + 4]
        fld dword ptr [esp]
        fmul st(0), st(0)
        fld dword ptr [esp + 4]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fld dword ptr [esp + 8]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        add esp, 0ch
        ret
    noVehicle:
        fldz
        add esp, 0ch
        ret
    }
}

bool ModifierComboActive(const ScoreModifier& modifier, std::int32_t channel,
                         const ScoreParameters& params) {
    return modifier.owner->modifiers->combo.isActive(channel, params.combo);
}

NativeScoreVector* ModifierVehiclePosition(NativeScoreVehicle* vehicle, NativeScoreVector* output) {
    return ScoreGameplayContext::Required().telemetry.VehiclePosition(vehicle, output);
}

ScoreHolder* __cdecl prepareDisplayScore(const ScoreModifier& modifier, std::int32_t channel,
    float raw, const NativeScoreRaceRegistry& races, const ScoreParameters& params, float* value) {
    auto* holder = modifier.owner->player->score;
    const float combo = ModifierComboActive(modifier, channel, params) ? 2.0f : 1.0f;
    *value = displayProduct32(combo, raw,
        modifier.raceModeCoefficients[races.currentRaceMode()]);
    return holder;
}

__declspec(naked) float ModifierDisplayScore(const ScoreModifier&, std::int32_t, float,
    const NativeScoreRaceRegistry&, const ScoreParameters&) {
    // Preserve the live scaledScore result across the C++ context lookup.
    // A C++ float return expression may otherwise insert a rounding store.
    __asm {
        push ebp
        mov ebp, esp
        sub esp, 4
        lea eax, [ebp - 4]
        push eax
        push dword ptr [ebp + 18h]
        push dword ptr [ebp + 14h]
        push dword ptr [ebp + 10h]
        push dword ptr [ebp + 0ch]
        push dword ptr [ebp + 8]
        call prepareDisplayScore
        add esp, 18h
        push dword ptr [ebp - 4]
        push dword ptr [ebp + 0ch]
        mov ecx, eax
        call ScoreHolder::scaledScore
        mov esp, ebp
        pop ebp
        ret
    }
}
}
