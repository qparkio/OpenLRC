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
    float result;
    __asm {
        fld a
        fadd b
        fstp result
    }
    return result;
}

// Store flightDuration but compare its still-live sum, as 004d2f7d does.
bool addFlightTime(float* value, float dt, float maximum) {
    unsigned char above;
    __asm {
        mov edx, value
        fld dword ptr [edx]
        fld dt
        faddp st(1), st(0)
        fst dword ptr [edx]
        fcomp maximum
        fnstsw ax
        sahf
        seta above
    }
    return above != 0;
}

bool speedBelow(const ScoreModifier* self, float minimum) {
    unsigned char below;
    __asm {
        mov ecx, self
        call lrc::game::ModifierSpeed
        fcomp minimum
        fnstsw ax
        sahf
        setb below
    }
    return below != 0; // native JC also treats an unordered speed as below
}

bool validDelta(float current, float previous, float dt, float* storedDelta) {
    constexpr float maximumSpeed = 138.88890075683594f; // 008fbad4
    unsigned char valid;
    __asm {
        fld previous
        fsubr current
        mov edx, storedDelta
        fst dword ptr [edx]
        fabs
        fld maximumSpeed
        fmul dt
        fcompp
        fnstsw ax
        sahf
        setae valid
    }
    return valid != 0;
}

void integrateSpeed(const ScoreModifier* self, float dt, float* integral) {
    __asm {
        mov ecx, self
        call lrc::game::ModifierSpeed
        fld dt
        fmulp st(1), st(0)
        mov edx, integral
        fadd dword ptr [edx]
        fstp dword ptr [edx]
    }
}

bool diagnosticDistance(float quantum, float distance) {
    unsigned char excessive;
    __asm {
        fld quantum
        fadd st(0), st(0)
        fcomp distance
        fnstsw ax
        sahf
        setbe excessive
    }
    return excessive != 0;
}

bool crossedQuantum(float quantum, float distance) {
    unsigned char crossed;
    __asm {
        fld quantum
        fcomp distance
        fnstsw ax
        sahf
        setb crossed
    }
    return crossed != 0;
}

float averageSpeedKmh(float integral, float duration) {
    constexpr float toKmh = 3.5999999046325684f; // 008fbad8
    float average;
    __asm {
        fld integral
        fdiv duration
        fmul toKmh
        fstp average
    }
    return average;
}

void addGain(float average, float minimum, float speedCoefficient, float coefficient,
             float* frameScore, float* accumulated) {
    constexpr float one = 1.0f; // 008fbadc
    __asm {
        fld minimum
        fsubr average
        fmul speedCoefficient
        fadd one
        fmul coefficient
        mov edx, frameScore
        fld dword ptr [edx]
        fadd st(0), st(1)
        fstp dword ptr [edx]
        mov edx, accumulated
        fadd dword ptr [edx]
        fstp dword ptr [edx]
    }
}

void addPerformance(float average, float minimum, float speedCoefficient,
                    float coefficient, float* performance) {
    constexpr float one = 1.0f;
    __asm {
        fld average
        fsub minimum
        fmul speedCoefficient
        fadd one
        fmul coefficient
        mov edx, performance
        fadd dword ptr [edx]
        fstp dword ptr [edx]
    }
}

double diagnosticSpeed(const ScoreModifier* self) {
    double result;
    __asm {
        mov ecx, self
        call lrc::game::ModifierSpeed
        fstp result
    }
    return result;
}

bool __fastcall hudCallback(std::int32_t event, ScoreHudRecord* record) { // 004d3220
    auto* self = static_cast<ScoreAccuracyModifier*>(record->context);
    if (event == 0) { self->hudActive = 0; return true; }
    if (event != 1) return false;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    if (self->quantumCount == 0) {
        const float quantum = game.parameters.accuracy.quantum_len;
        const float distance = self->distance;
        constexpr float half = 0.5f; // 008fbae4
        unsigned char keep;
        __asm {
            fld quantum
            fmul half
            fcomp distance
            fnstsw ax
            sahf
            setb keep
        }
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
    unsigned char invalidate;
    __asm {
        mov edx, impulse
        fld dword ptr [edx]
        fld dword ptr [edx + 4]
        fxch st(1)
        fmul st(0), st(0)
        fxch st(1)
        fmul st(0), st(0)
        fld dword ptr [edx + 8]
        fxch st(1)
        faddp st(2), st(0)
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        fcomp maximum
        fnstsw ax
        sahf
        seta invalidate
    }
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
        const float quantum = p.quantum_len;
        float* value = &distance;
        __asm {
            mov edx, value
            fld dword ptr [edx]
            fsub quantum
            fstp dword ptr [edx]
        }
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
