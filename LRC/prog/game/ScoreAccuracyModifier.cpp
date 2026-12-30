#include "GamePhysicalVector.h"
#include "ScoreAccuracyModifier.h"
#include "ScoreGameplayContext.h"
#include <cstring>

namespace {
std::int32_t __fastcall channel(const ScoreModifier*, void*) { return 0; }
const char* __fastcall name(const ScoreModifier*, void*) { return lrc_score_names::accuracy; } // 004d2bdc
void __fastcall destroy(ScoreModifier* self, void*, std::uint32_t flags) { self->destroyBase(flags); }
void __fastcall reset(ScoreModifier* self, void*) { reinterpret_cast<ScoreAccuracyModifier*>(self)->reset(); }
float __fastcall calculate(ScoreModifier* self, void*, float dt, float* perf) {
    return reinterpret_cast<ScoreAccuracyModifier*>(self)->calculate(dt, perf);
}
void __fastcall genericChannels(ScoreModifier* self, void*, float dt, float* scores, float* perf) {
    self->calculateDefaultChannels(dt, scores, perf);
}
const ScoreModifierMethods methods{
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&channel),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroy),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&name),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&reset),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&calculate),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&genericChannels),
};

void increment32(std::int32_t& value) {
    const auto bits = static_cast<std::uint32_t>(value) + 1u;
    std::memcpy(&value, &bits, sizeof(value));
}

float sum32(float a, float b) {
    return a + b;
}

// Store flightDuration but compare its still-live sum, as 004d2f7d does.
bool addFlightTime(float* value, float dt, float maximum) {
    const double next = double(*value) + dt;
    *value = float(next);
    return next > maximum;
}

bool speedBelow(const ScoreModifier* self, float minimum) {
    return !(lrc::game::ModifierSpeed(self) >= minimum);
}

bool validDelta(float current, float previous, float dt, float* storedDelta) {
    constexpr float maximumSpeed = 138.88890075683594f;
    const double delta = double(current) - previous;
    *storedDelta = float(delta);
    return double(maximumSpeed) * dt >= std::abs(delta);
}

void integrateSpeed(const ScoreModifier* self, float dt, float* integral) {
    *integral = float(lrc::game::ModifierSpeed(self) * dt + *integral);
}

bool diagnosticDistance(float quantum, float distance) {
    return !(double(quantum) * 2 > distance);
}

bool crossedQuantum(float quantum, float distance) {
    return !(quantum >= distance);
}

float averageSpeedKmh(float integral, float duration) {
    return float(double(integral) / duration * 3.6f);
}

void addGain(float average, float minimum, float speedCoefficient, float coefficient,
             float* frameScore, float* accumulated) {
    const double gain = ((double(average) - minimum) * speedCoefficient + 1) * coefficient;
    *frameScore = float(*frameScore + gain);
    *accumulated = float(gain + *accumulated);
}

void addPerformance(float average, float minimum, float speedCoefficient,
                    float coefficient, float* performance) {
    const double gain = ((double(average) - minimum) * speedCoefficient + 1) * coefficient;
    *performance = float(gain + *performance);
}

double diagnosticSpeed(const ScoreModifier* self) {
    return lrc::game::ModifierSpeed(self);
}

bool __fastcall hudCallback(std::int32_t event, ScoreHudRecord* record) { // 004d3220
    auto* self = static_cast<ScoreAccuracyModifier*>(record->context);
    if (event == 0) { self->hudActive = 0; return true; }
    if (event != 1) return false;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    if (self->quantumCount == 0) {
        const float quantum = game.parameters.accuracy.quantum_len;
        const float distance = self->distance;
        const bool keep = !(double(quantum) * .5 >= distance);
        if (!keep) return false;
    }
    record->score = lrc::game::ModifierDisplayScore(self->base, 0, self->accumulatedScore,
                                                 game.races, game.parameters);
    record->count = self->quantumCount;
    return true;
}
}

void ScoreAccuracyModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&methods, owner);
    reset();
    lastLap = 0;
    cleanLap = 0;
    hudActive = 0;
    accumulatedScore = 0.0f;
    flightDuration = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    base.hudTrickId = game.scripts.ResolveHudTrickId("accuracy");
    cleanLapHudId = game.scripts.ResolveHudTrickId("clean_lap");
    game.InitializeToken(base, "accuracy");
}

void ScoreAccuracyModifier::reset() {
    quantumCount = 0;
    distance = 0.0f;
    quantumDuration = 0.0f;
    integratedSpeed = 0.0f;
    accumulatedScore = 0.0f;
    flightDuration = 0.0f;
    std::memcpy(&previousProgress, &base.owner->progress94, sizeof(previousProgress));
}

void ScoreAccuracyModifier::onImpulse(const NativeScoreVector* impulse) {
    const auto maximum = lrc::game::ScoreGameplayContext::Required().parameters.accuracy.max_allowed_impulse;
    const bool invalidate = lrc::game::vehicle_math::Vector(*impulse).length() > maximum;
    if (invalidate) { cleanLap = 0; reset(); }
}

void ScoreAccuracyModifier::onDamage(float damage, std::uint32_t) {
    if (damage > lrc::game::ScoreGameplayContext::Required().parameters.accuracy.max_allowed_damage) {
        cleanLap = 0;
        reset();
    }
}

float ScoreAccuracyModifier::calculate(float dt, float* performance) {
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& p = game.parameters.accuracy;
    float score = 0.0f;
    *performance = 0.0f;
    if (lastLap < base.owner->lapCounter) {
        if (cleanLap && lastLap > 0) {
            score = sum32(p.C_wholelap, 0.0f);
            *performance = sum32(p.C_lap_perf, 0.0f);
            if (lrc::game::ModifierIsLocal(base)) {
                const float shown = lrc::game::ModifierDisplayScore(base, 0, p.C_wholelap,
                                                                  game.races, game.parameters);
                game.hud.append(game.scripts, cleanLapHudId, shown, -1, nullptr, nullptr);
            }
            game.RecordTrick(base, 2);
        }
        lastLap = base.owner->lapCounter;
        cleanLap = 1;
    }
    float currentProgress;
    std::memcpy(&currentProgress, &base.owner->progress94, sizeof(currentProgress));
    if (game.Suppressed(base)) { reset(); return 0.0f; }
    if (lrc::game::ModifierAirborne(base)) {
        if (addFlightTime(&flightDuration, dt, p.max_fly_time)) {
            reset();
            std::memcpy(&previousProgress, &currentProgress, sizeof(previousProgress));
            return 0.0f;
        }
    } else flightDuration = 0.0f;
    if (speedBelow(&base, p.min_speed)) {
        reset();
        std::memcpy(&previousProgress, &currentProgress, sizeof(previousProgress));
        return 0.0f;
    }
    float delta;
    if (!validDelta(currentProgress, previousProgress, dt, &delta)) {
        std::memcpy(&previousProgress, &currentProgress, sizeof(previousProgress));
        return 0.0f;
    }
    distance = sum32(distance, delta);
    quantumDuration = sum32(quantumDuration, dt);
    integrateSpeed(&base, dt, &integratedSpeed);
    if (diagnosticDistance(p.quantum_len, distance)) {
        lrc_score_host::setDiagnosticLocation("../..\\LRC/prog/game\\scoremods.cpp", 0x265);
        const auto road = base.owner->methods->roadId(base.owner);
        const double speed = diagnosticSpeed(&base);
        const auto& name = base.owner->player->name;
        const char* playerName = name.characters && name.count > 0 ? name.characters : "";
        lrc_score_host::reportDiagnostic(
            "Accuracy modifier error: car seems to be moving too fast.\n"
            "[quantumLenPassedClean = %g,  quantumLength = %g, deltaPos = %g]\n"
            "[cur pos = %g, prev pos = %g, cur road id = %d, prev road id = %d, car speed = %g]\n"
            "[player name = '%s']", static_cast<double>(distance), static_cast<double>(p.quantum_len),
            static_cast<double>(delta), static_cast<double>(currentProgress), static_cast<double>(previousProgress),
            road, game.previousAccuracyRoadId, speed, playerName);
    }
    game.previousAccuracyRoadId = base.owner->methods->roadId(base.owner);
    if (crossedQuantum(p.quantum_len, distance)) {
        const auto average = averageSpeedKmh(integratedSpeed, quantumDuration);
        // Subtraction is a separate float store in the native body.
        distance -= p.quantum_len;
        increment32(quantumCount);
        increment32(base.countField);
        game.RecordTrick(base, 1);
        addGain(average, p.min_speed, p.C_speed, p.C, &score, &accumulatedScore);
        if (quantumCount == 1 && lrc::game::ModifierIsLocal(base) && !hudActive) {
            game.ShowTrick(base, 0, accumulatedScore, quantumCount, &hudCallback, this);
            hudActive = 1;
        }
        lrc::game::ModifierIsLocal(base); // original unused call before performance calculation
        addPerformance(average, p.min_speed, p.C_speed, p.C_perf, performance);
        quantumDuration = 0.0f;
        integratedSpeed = 0.0f;
    }
    std::memcpy(&previousProgress, &currentProgress, sizeof(previousProgress));
    return score;
}

ScoreModifier* CreateAccuracyModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* storage = static_cast<ScoreAccuracyModifier*>(allocator->methods->allocate(allocator, sizeof(ScoreAccuracyModifier)));
    if (!storage) return nullptr;
    storage->initialize(owner);
    return &storage->base;
}
