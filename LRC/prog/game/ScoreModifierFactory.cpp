#include "scoremods.h"
#include "ScoreGameplayContext.h"
#include "ScoreNativeString.h"
#include "ScoreModifierNames.h"
#include "ScoreBasicModifiers.h"
#include "ScoreAccuracyModifier.h"
#include "ScoreContactModifiers.h"
#include "ScoreRotationModifiers.h"
#include "ScoreTimedModifiers.h"
#include "ScoreRaceInteractionModifiers.h"
#include "ScoreCleanTurnModifier.h"
#include "ScoreCleanLandingModifier.h"
#include "integration/GameFoundationBridge.h"
#include "integration/GameIniFiles.h"
#include <cstdio>
#include <cstring>

void ScoreMods::appendModifier(ScoreModifier* modifier) {
    // Append first, then construct/load a separate reader in native 004d1b88.
    // Keeping its section state separate preserves load's score_mod_list cursor.
    modifiers.append(modifier);
    lrc::foundation::IniReader reader;
    lrc::game::GameIniFiles files(lrc::game::GameFoundationBridge::Required().Files());
    reader.LoadFile("resources/game/score_params.cfg", files);
    if (!reader.SelectSection(modifier->methods->name(modifier))) return;
    const char* coefficients = reader.GetString("race_mode_coef");
    std::int32_t offset = 0;
    for (auto& coefficient : modifier->raceModeCoefficients) {
        coefficient = 1.0f;
        if (!coefficients) continue;
        std::int32_t consumed = 0;
        if (std::sscanf(coefficients + offset, "%f%n", &coefficient, &consumed) < 1)
            coefficients = nullptr;
        else offset += consumed + 1;
    }
}

bool ScoreMods::addNamed(const NativeScoreString* text) {
    const char* name = text->characters && text->count > 0 ? text->characters : "";
    if (find(name)) return false;
    using Factory = ScoreModifier* (*)(NativeScoreModifierOwner*);
    struct Entry { const char* name; Factory construct; };
    // The ordering and mutable name pointers are the native 004d1554 chain.
    const Entry entries[]{
        {lrc_score_names::speed, CreateSpeedModifier}, {lrc_score_names::accuracy, CreateAccuracyModifier},
        {lrc_score_names::jump, lrc::game::CreateJumpModifier}, {lrc_score_names::knockdown, CreateKnockdownModifier},
        {lrc_score_names::knockout, CreateKnockoutModifier}, {lrc_score_names::damage, CreateDamageModifier},
        {lrc_score_names::policeturn, CreatePoliceTurnModifier}, {lrc_score_names::skid, CreateSkidModifier},
        {lrc_score_names::overturn, CreateOverturnModifier}, {lrc_score_names::fastestlap, CreateFastestLapModifier},
        {lrc_score_names::overtake, CreateOvertakeModifier}, {lrc_score_names::blocking, CreateBlockingModifier},
        {lrc_score_names::twoWheel, lrc::game::CreateTwoWheelModifier}, {lrc_score_names::cleanTurn, CreateCleanTurnModifier},
        {lrc_score_names::pressure, lrc::game::CreatePressureModifier}, {lrc_score_names::cleanLanding, CreateCleanLandingModifier},
    };
    for (const auto& entry : entries) {
        if (_stricmp(name, entry.name) != 0) continue;
        auto* modifier = entry.construct(owner);
        if (!modifier) return false;
        appendModifier(modifier);
        return true;
    }
    return false;
}

std::uint32_t ScoreMods::load(lrc::foundation::IniReader& reader) {
    clear();
    if (!reader.SelectSection("score_mod_list")) return 1;
    auto& races = lrc::game::ScoreGameplayContext::Required().races;
    for (std::int32_t index = 1; index <= 20; ++index) {
        const char* name;
        {
            ScoreLocalString key;
            key.format(8, "%d", &index);
            name = reader.GetString(key.text());
        }
        if (!name) break;
        const auto* group = races.getGroup(races.selectedGroupIndex);
        bool directionBypass = false;
        if (group) {
            if (group->directionBypass) directionBypass = true;
            else if (group->getRace(group->selectedRaceIndex))
                directionBypass = group->getRace(group->selectedRaceIndex)->directionBypass != 0;
        }
        bool excluded = false;
        if (directionBypass) {
            const char* unavailableNames[]{"accuracy", "fastestlap", "blocking", "overtake2", "clean_turn"};
            for (const char* unavailable : unavailableNames) {
                if (_stricmp(name, unavailable) == 0) { excluded = true; break; }
            }
        }
        if (!excluded) {
            ScoreLocalString copied;
            copied.assign(name);
            addNamed(&copied.value);
        }
    }
    const auto count = modifiers.count;
    if (accumulated.capacity < count) {
        auto* allocator = accumulated.allocator;
        auto* replacement = static_cast<float*>(allocator->methods->reallocate(
            allocator, accumulated.entries, static_cast<std::uint32_t>(count) * 4));
        const auto bytes = allocator->methods->blockSize(allocator, replacement);
        if (replacement) {
            accumulated.count = count;
            accumulated.capacity = static_cast<std::int32_t>(bytes >> 2);
            accumulated.entries = replacement;
        }
        // 004d1534 deliberately retains the old count on realloc failure.
    } else accumulated.count = count;
    for (std::int32_t index = 0; index < accumulated.count; ++index) accumulated.entries[index] = 0.0f;
    return 1;
}
