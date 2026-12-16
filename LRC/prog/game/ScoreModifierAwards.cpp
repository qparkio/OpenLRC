#include "scoremods.h"
#include "ScoreGameplayContext.h"
#include "ScoreNativeString.h"
#include <cstring>

namespace {
bool zeroOrUnordered(float value) {
    unsigned char result;
    __asm {
        fld value
        ftst
        fnstsw ax
        sahf
        sete result
        fstp st(0)
    }
    return result != 0;
}

bool orderedPositive(const float* value) {
    unsigned char result;
    __asm {
        mov ecx, value
        fld dword ptr [ecx]
        ftst
        fnstsw ax
        sahf
        seta result
        fstp st(0)
    }
    return result != 0;
}

void addStoredFloat(float* destination, const float* value) {
    __asm {
        mov ecx, value
        fld dword ptr [ecx]
        mov ecx, destination
        fadd dword ptr [ecx]
        fstp dword ptr [ecx]
    }
}

void addChannelSum(float* destination, const float* channels) {
    __asm {
        mov ecx, channels
        fld dword ptr [ecx]
        fadd dword ptr [ecx+4]
        fadd dword ptr [ecx+8]
        mov ecx, destination
        fadd dword ptr [ecx]
        fstp dword ptr [ecx]
    }
}

void writeChannelSum(float* destination, const float* channels) {
    __asm {
        mov ecx, channels
        fld dword ptr [ecx]
        fadd dword ptr [ecx+4]
        fadd dword ptr [ecx+8]
        mov ecx, destination
        fstp dword ptr [ecx]
    }
}

void growEnergy(float* energy, float coefficient, const float* raw, const float* limit) {
    // 004d08e5..0911 stores once before comparing the still-live result.
    // An unordered comparison selects the limit, like the original JC.
    __asm {
        fld coefficient
        mov ecx, raw
        fmul dword ptr [ecx]
        mov edx, energy
        fadd dword ptr [edx]
        fst dword ptr [edx]
        mov ecx, limit
        fld dword ptr [ecx]
        fcom st(1)
        fnstsw ax
        sahf
        fxch st(1)
        jc selectLimit
        fst st(1)
    selectLimit:
        fstp st(0)
        fstp dword ptr [edx]
    }
}

bool growCombo(float* level, const float* raw, float growth, float limit, float activation) {
    unsigned char activated;
    __asm {
        mov ecx, raw
        fld dword ptr [ecx]
        fmul growth
        mov edx, level
        fadd dword ptr [edx]
        fst dword ptr [edx]
        fld limit
        fcom st(1)
        fnstsw ax
        sahf
        fxch st(1)
        jc selectLimit
        fst st(1)
    selectLimit:
        fstp st(0)
        fst dword ptr [edx]
        fcomp activation
        fnstsw ax
        sahf
        setae activated
    }
    return activated != 0;
}

bool storeGain(float* gain, float multiplier, const float* raw, float coefficient) {
    unsigned char negativeOrUnordered;
    constexpr float zero = 0.0f;
    __asm {
        fld multiplier
        mov ecx, raw
        fmul dword ptr [ecx]
        fmul coefficient
        mov ecx, gain
        fst dword ptr [ecx]
        fcomp zero
        fnstsw ax
        sahf
        setb negativeOrUnordered
    }
    return negativeOrUnordered != 0;
}

bool performanceAccepted(const float* performance) {
    unsigned char result;
    __asm {
        fldz
        mov ecx, performance
        fcomp dword ptr [ecx]
        fnstsw ax
        sahf
        setb result
    }
    // 004d1061 uses JNC: an unordered performance also reaches addSessionScore.
    return result != 0;
}

std::int32_t readNativeLevelWord(const std::int32_t* levelWord) {
    std::int32_t result;
    __asm {
        mov ecx, levelWord
        mov eax, dword ptr [ecx]
        mov result, eax
    }
    return result;
}

void levelPopup(lrc::game::ScoreGameplayContext& game, std::int32_t channel, std::int32_t level) {
    ScoreLocalString reached;
    reached.assign(game.localization.Lookup("/adrenalin/events/reached"));
    ScoreLocalString levelLabel;
    levelLabel.assign(game.localization.Lookup("/adrenalin/events/level"));
    ScoreLocalString channelLabel;
    {
        ScoreLocalString key;
        key.format(128, "/adrenalin/events/st%d", &channel);
        channelLabel.assign(game.localization.Lookup(key.text()));
    }
    ScoreLocalString message;
    const std::int32_t arguments[]{level,
        static_cast<std::int32_t>(reinterpret_cast<std::uintptr_t>(channelLabel.text()))};
    message.format(64, "%d %s", arguments);
    const char* texts[]{reached.text(), message.text(), levelLabel.text()};
    game.scripts.AddPopup(1, 3, texts);
}
}

void ScoreModifier::processAward(float dt, float* total) {
    // Native early returns do not initialize the caller's output word.
    if (zeroOrUnordered(dt) || !owner) return;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto mode = game.races.currentRaceMode();
    const float coefficient = raceModeCoefficients[mode];
    auto* manager = owner->modifiers; // captured before virtual calculation
    auto& scratch = game.awardScratch;
    methods->calculateChannels(this, dt, scratch.channels, &scratch.performance);
    if (mode == 3) {
        if (orderedPositive(scratch.channels + 2))
            addStoredFloat(&owner->raceModeScore, scratch.channels + 2);
    } else if (mode == 6 && specialRace) {
        addChannelSum(&owner->raceModeScore, scratch.channels);
    }
    // The native previous-level array persists across channels. A changing
    // local-player query can expose unwritten words; do not invent zeros.
    std::int32_t previousLevels[3];
    for (std::int32_t channel = 0; channel < 3; ++channel) {
        const auto* raw = scratch.channels + channel;
        if (!orderedPositive(raw)) continue;
        auto* capturedPlayer = owner->player;
        auto* vehicle = owner->vehicle;
        if (vehicle && (vehicle->methods->command(vehicle, 0x10000001u) & 0xffu)) {
            auto* currentOwner = owner;
            growEnergy(&currentOwner->vehicle->energy, currentOwner->energyScoreCoefficient,
                       raw, &capturedPlayer->energyLimit);
        }
        auto& comboParameters = game.parameters.combo;
        if (growCombo(manager->combo.level + channel, raw, comboParameters.c_grow,
                      comboParameters.limit, comboParameters.activate_level)) {
            std::memcpy(manager->combo.remaining + channel, &comboParameters.duration, 4);
        }
        // Re-read the owner's manager after calls, as in 00741e9c.
        const float multiplier = owner->modifiers->combo.isActive(channel, comboParameters) ? 2.0f : 1.0f;
        float gained;
        if (storeGain(&gained, multiplier, raw, coefficient)) methods->name(this);
        auto* holder = owner->player->score;
        if (owner->methods->query(owner, 0x434364ebu) & 0xffu) {
            for (std::int32_t index = 0; index < 3; ++index)
                previousLevels[index] = holder->getLevel(index, ScoreLevelType::Total);
        }
        holder->addScore(channel, gained);
        if (owner->methods->query(owner, 0x434364ebu) & 0xffu) {
            for (std::int32_t index = 0; index < 3; ++index) {
                const auto level = holder->getLevel(index, ScoreLevelType::Total);
                if (level > readNativeLevelWord(previousLevels + index)) levelPopup(game, index, level);
            }
        }
        addStoredFloat(&earnedScore, &gained);
    }
    writeChannelSum(total, scratch.channels);
    if (performanceAccepted(&scratch.performance)) owner->player->score->addSessionScore(scratch.performance);
}

void ScoreMods::update(float dt) {
    if (owner->scorePaused) return;
    combo.decay(dt, lrc::game::ScoreGameplayContext::Required().parameters.combo);
    float currentTotal; // original stack output, shared by iterations and not initialized
    for (std::int32_t index = 0; index < modifiers.count; ++index) {
        auto* modifier = modifiers.entries[index];
        if (!modifier->owner || !modifier->owner->player->score->active) continue;
        modifier->processAward(dt, &currentTotal);
        addStoredFloat(accumulated.entries + index, &currentTotal);
    }
}
