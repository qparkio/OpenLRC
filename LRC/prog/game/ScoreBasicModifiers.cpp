#include "ScoreBasicModifiers.h"
#include "ScoreGameplayContext.h"
#include <cstring>

namespace {
std::int32_t __fastcall channelSport(const ScoreModifier*, void*) { return 0; } // 007ef7e8
void __fastcall destroySimple(ScoreModifier* self, void*, std::uint32_t flags) { self->destroyBase(flags); }
const char* __fastcall speedName(const ScoreModifier*, void*) { return lrc_score_names::speed; } // 004d2bec
const char* __fastcall lapName(const ScoreModifier*, void*) { return lrc_score_names::fastestlap; } // 004d2be4
void __fastcall resetUnchanged(ScoreModifier*, void*) {} // 00453994
void __fastcall genericChannels(ScoreModifier* self, void*, float dt, float* scores, float* perf) {
    self->calculateDefaultChannels(dt, scores, perf);
}
float __fastcall speedCalculate(ScoreModifier* self, void*, float dt, float* perf) {
    return reinterpret_cast<ScoreSpeedModifier*>(self)->calculate(dt, perf);
}
float __fastcall lapCalculate(ScoreModifier* self, void*, float dt, float* perf) {
    return reinterpret_cast<ScoreFastestLapModifier*>(self)->calculate(dt, perf);
}

const ScoreModifierMethods speedMethods{
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&channelSport),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroySimple),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&speedName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetUnchanged),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&speedCalculate),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&genericChannels),
};
const ScoreModifierMethods lapMethods{
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&channelSport),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroySimple),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&lapName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetUnchanged),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&lapCalculate),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&genericChannels),
};

void increment32(std::int32_t& value) {
    auto bits = static_cast<std::uint32_t>(value) + 1u;
    std::memcpy(&value, &bits, sizeof(value));
}

float sum32(float a, float b) {
    float result;
    __asm {
        fld a
        fadd b
        fstp result
    }
    return result;
}

float product32(float a, float b) {
    float result;
    __asm {
        fld a
        fmul b
        fstp result
    }
    return result;
}

bool belowOrUnordered(float a, float b) {
    unsigned char below;
    __asm {
        fld a
        fcomp b
        fnstsw ax
        sahf
        setb below
    }
    return below != 0;
}

bool speedAboveThreshold(const ScoreModifier* self, const float* threshold, float* cachedKmh) {
    constexpr float toKmh = 3.5999999046325684f; // 008fbafc
    float metresPerSecond;
    unsigned char above;
    __asm {
        mov ecx, self
        call lrc::game::ModifierSpeed
        fstp metresPerSecond
        fld metresPerSecond
        fmul toKmh
        mov edx, cachedKmh
        fst dword ptr [edx]
        mov edx, threshold
        fcomp dword ptr [edx]
        fnstsw ax
        sahf
        seta above
    }
    return above != 0;
}
}

void ScoreSpeedModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&speedMethods, owner);
    lastSpeedKmh = 0.0f;
    thresholdIndex = 0;
    lrc::game::ScoreGameplayContext::Required().InitializePresentation(base, "speed");
}

float ScoreSpeedModifier::calculate(float, float* performance) {
    *performance = 0.0f;
    auto* vehicle = base.owner->vehicle;
    if (lrc::game::ModifierAirborne(base)) return 0.0f;
    // A live vehicle is the original valid-input contract for this method.
    if ((vehicle->flags5f4 | vehicle->flags5f5) & 1u) return 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& params = game.parameters;
    float cachedKmh;
    const auto crossed = speedAboveThreshold(&base,
        &params.speedThresholds.entries[thresholdIndex], &cachedKmh);
    float score = 0.0f;
    // The native threshold read precedes the count check. The index advances
    // even when the later went-back/ranking predicate suppresses the reward.
    if (crossed && thresholdIndex < params.speedThresholds.count - 1) {
        increment32(thresholdIndex);
        if (!game.Suppressed(base)) {
            const auto reward = params.speedRewards.entries[thresholdIndex];
            score = product32(params.speed.C, reward);
            *performance = product32(params.speed.C_perf, reward);
            increment32(base.countField);
            game.RecordTrick(base, 0);
            if (lrc::game::ModifierIsLocal(base)) game.ShowTrick(base, 0, score);
        }
    }
    lastSpeedKmh = cachedKmh;
    return score;
}

void ScoreFastestLapModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&lapMethods, owner);
    lastLap = 0;
    lapTime = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    game.bestLap = -1.0f;
    game.InitializePresentation(base, "fastestlap");
}

float ScoreFastestLapModifier::calculate(float dt, float* performance) {
    *performance = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    if (game.races.currentRaceMode() == 1) return 0.0f;
    const auto lap = base.owner->lapCounter;
    if (lap <= lastLap) {
        lapTime = sum32(lapTime, dt);
        return 0.0f;
    }
    float score = 0.0f;
    if (lap > 1 && (belowOrUnordered(game.bestLap, 0.0f) ||
                    belowOrUnordered(lapTime, game.bestLap))) {
        game.bestLap = lapTime;
        score = game.parameters.fastestlap.C_lap_score;
        *performance = game.parameters.fastestlap.C_perf;
        // This accessor is called in the original even though its value is unused.
        lrc_score_players::getLocalPlayer();
        increment32(base.countField);
        game.RecordTrick(base, 3);
        if (lrc::game::ModifierIsLocal(base)) game.ShowTrick(base, 0, score);
    }
    lastLap = lap;
    lapTime = 0.0f;
    return score;
}

ScoreModifier* CreateSpeedModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* storage = static_cast<ScoreSpeedModifier*>(allocator->methods->allocate(allocator, sizeof(ScoreSpeedModifier)));
    if (!storage) return nullptr;
    storage->initialize(owner);
    return &storage->base;
}

ScoreModifier* CreateFastestLapModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* storage = static_cast<ScoreFastestLapModifier*>(allocator->methods->allocate(allocator, sizeof(ScoreFastestLapModifier)));
    if (!storage) return nullptr;
    storage->initialize(owner);
    return &storage->base;
}
