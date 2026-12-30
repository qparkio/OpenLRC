#include "ScoreTimedModifiers.h"
#include "ScoreGameplayContext.h"
#include "ScoreModifierNames.h"
#include "GamePhysicalVector.h"
#include <cstring>
#include <climits>
#include <new>

namespace lrc::game {
namespace {

static_assert(offsetof(TwoWheelParameters, C_perf) == 0x04);
static_assert(offsetof(TwoWheelParameters, time_threshold) == 0x0c);
static_assert(offsetof(PressureParameters, C_perf) == 0x04);

static_assert(sizeof(NativeScoreWheel) == 0x12c);
static_assert(offsetof(NativeScoreWheel, contact) == 0xec);
static_assert(offsetof(NativeScoreVehicle, velocity) == 0x168);
static_assert(offsetof(NativeScoreVehicle, wheelCount) == 0x4b8);
static_assert(offsetof(NativeScoreVehicle, wheels) == 0x4bc);

void increment32(std::int32_t& value) {
    const auto bits = static_cast<std::uint32_t>(value) + 1u;
    std::memcpy(&value, &bits, sizeof(value));
}

std::int32_t jumpQuantum(ScoreJumpModifier* self, float dt, float interval) {
    const double duration = double(self->flightDuration) + dt;
    self->flightDuration = float(duration);
    const double quantum = duration / interval;
    return quantum >= INT_MIN && quantum < 2147483648.0 ? int(quantum) : INT_MIN;
}

float jumpReward(ScoreJumpModifier* self, const JumpParameters* parameters, float* performance) {
    const double time = self->timer.value;
    const double gain = parameters->C * time;
    *performance = float(time * parameters->C_perf);
    self->accumulatedScore = float(gain + self->accumulatedScore);
    return float(gain);
}

bool jumpHudCrossing(float duration, float dt) {
    return duration > .5f && double(duration) - dt <= .5;
}

bool twoWheelGrowReward(ScoreTwoWheelModifier* self, const TwoWheelParameters* parameters,
                       float dt, float* channels, float* performance, float* returnedGain) {
    const double time = self->timer.advanceLive(dt, false);
    *returnedGain = 0;
    if (parameters->time_threshold > time) return false;

    // Credit the whole elapsed interval on entry, then only the new frame.
    const double credit = time - dt >= parameters->time_threshold ? dt : time;
    const float gain = float(credit * parameters->C);
    channels[self->base.methods->channel(&self->base)] = gain;
    *performance = parameters->C_perf;
    self->duration = float(double(dt) * parameters->C_perf + self->duration);
    self->accumulatedScore += gain;
    *returnedGain = gain;

    const double stored = self->timer.value;
    if (parameters->time_threshold > stored || stored - dt >= parameters->time_threshold) return false;
    self->duration = self->timer.value;
    return true;
}

void pressureImpulseValue(ScoreTimedValue* timer, float impulse, float coefficient, bool existing) {
    const double gain = double(coefficient) * impulse;
    timer->value = float(existing ? gain + timer->value : gain);
    timer->clamp();
}

void pressureReward(const PressureParameters* parameters, float dt, float* frameScore, float* performance) {
    *frameScore += parameters->C;
    *performance = float(double(dt) * parameters->C * parameters->C_perf + *performance);
}

bool __fastcall jumpHud(std::int32_t event, ScoreHudRecord* record) { // 004d4dd4
    auto* self = static_cast<ScoreJumpModifier*>(record->context);
    if (event == 0) {
        self->hudActive = 0;
        self->accumulatedScore = 0.0f;
        return true;
    }
    if (event != 1) return true;
    if (!(self->flightDuration > .5f)) return false; // 008fbb64
    auto& game = ScoreGameplayContext::Required();
    record->score = ModifierDisplayScore(self->base, 2, self->accumulatedScore,
                                         game.races, game.parameters);
    return true;
}

bool __fastcall twoWheelHud(std::int32_t event, ScoreHudRecord* record) { // 004d7d9c
    auto* self = static_cast<ScoreTwoWheelModifier*>(record->context);
    if (event == 0) {
        self->hudActive = 0;
        return true;
    }
    if (event != 1) return true;
    if (!(self->duration > 0)) return false; // 008fbbbc
    auto& game = ScoreGameplayContext::Required();
    record->score = ModifierDisplayScore(self->base, 2, self->accumulatedScore,
                                         game.races, game.parameters);
    return true;
}

bool __fastcall pressureHud(std::int32_t event, ScoreHudRecord* record) { // 004d9098
    auto* self = static_cast<ScorePressureModifier*>(record->context);
    if (event == 0) {
        self->hudActive = 0;
        return true;
    }
    if (event != 1) return true;
    if (self->targets.count == 0) return false;
    auto& game = ScoreGameplayContext::Required();
    record->score = ModifierDisplayScore(self->base, 1, self->accumulatedScore,
                                         game.races, game.parameters);
    return true;
}

// ECX is the native this pointer. The explicit unused EDX makes these
// fastcall definitions ABI-compatible with the six thiscall table slots.
std::int32_t __fastcall channelExtreme(const ScoreModifier*, void*) { return 2; } // 00803f64
std::int32_t __fastcall channelAggressive(const ScoreModifier*, void*) { return 1; } // 00525288
const char* __fastcall jumpName(const ScoreModifier*, void*) { return lrc_score_names::jump; } // 004d2c0c
const char* __fastcall twoWheelName(const ScoreModifier*, void*) { return lrc_score_names::twoWheel; } // 004d2c54
const char* __fastcall pressureName(const ScoreModifier*, void*) { return lrc_score_names::pressure; } // 004d2c7c
void __fastcall destroySimple(ScoreModifier* self, void*, std::uint32_t flags) { self->destroyBase(flags); }
void __fastcall destroyPressure(ScoreModifier* self, void*, std::uint32_t flags) {
    reinterpret_cast<ScorePressureModifier*>(self)->targets.release();
    self->destroyBase(flags);
}
void __fastcall resetUnchanged(ScoreModifier*, void*) {} // 00453994
void __fastcall jumpReset(ScoreModifier* self, void*) { reinterpret_cast<ScoreJumpModifier*>(self)->reset(); }
float __fastcall scalarZero(ScoreModifier*, void*, float, float*) { return 0.0f; }
float __fastcall jumpCalculate(ScoreModifier* self, void*, float dt, float* performance) {
    return reinterpret_cast<ScoreJumpModifier*>(self)->calculate(dt, performance);
}
void __fastcall genericChannels(ScoreModifier* self, void*, float dt, float* channels, float* performance) {
    self->calculateDefaultChannels(dt, channels, performance);
}
void __fastcall twoWheelCalculate(ScoreModifier* self, void*, float dt, float* channels, float* performance) {
    reinterpret_cast<ScoreTwoWheelModifier*>(self)->calculate(dt, channels, performance);
}
void __fastcall pressureCalculate(ScoreModifier* self, void*, float dt, float* channels, float* performance) {
    reinterpret_cast<ScorePressureModifier*>(self)->calculate(dt, channels, performance);
}

const ScoreModifierMethods jumpMethods{ // 009cce58
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&channelExtreme),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroySimple),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&jumpName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&jumpReset),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&jumpCalculate),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&genericChannels),
};
const ScoreModifierMethods twoWheelMethods{ // 009ccee8
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&channelExtreme),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroySimple),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&twoWheelName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetUnchanged),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&scalarZero),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&twoWheelCalculate),
};
const ScoreModifierMethods pressureMethods{ // 009ccf18
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&channelAggressive),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroyPressure),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&pressureName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetUnchanged),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&scalarZero),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&pressureCalculate),
};

template<class T>
ScoreModifier* createTimed(NativeScoreModifierOwner* owner) {
    // Required context is checked before allocating a native owned instance.
    ScoreGameplayContext::Required();
    auto* allocator = lrc_score_host::scoreAllocator;
    void* storage = allocator->methods->allocate(allocator, sizeof(T));
    if (!storage) return nullptr;
    auto* self = ::new (storage) T;
    try {
        self->initialize(owner);
    } catch (...) {
        lrc_score_host::releaseAnyMemory(storage);
        throw;
    }
    return &self->base;
}

}

void ScoreJumpModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&jumpMethods, owner);
    auto& game = ScoreGameplayContext::Required();
    const auto& parameters = game.parameters.jump;
    timer.lower = 0.0f;
    timer.upper = parameters.time_maxlimit;
    timer.grow = 1.0f;
    timer.fall = parameters.time_fallspeed;
    timer.value = 0.0f;
    flightDuration = 0.0f;
    scoreQuantum = 0;
    hasSeenGround = 0;
    hudActive = 0;
    accumulatedScore = 0.0f;
    game.InitializePresentation(base, "jump", true);
}

void ScoreJumpModifier::reset() {
    timer.value = 0.0f;
    timer.clamp();
    flightDuration = 0.0f;
    scoreQuantum = 0;
    hasSeenGround = 0;
}

float ScoreJumpModifier::calculate(float dt, float* performance) {
    *performance = 0.0f;
    float gain = 0.0f;
    if (!hasSeenGround) {
        if (ModifierAirborne(base)) return gain;
        hasSeenGround = 1;
    }
    auto& game = ScoreGameplayContext::Required();
    if (ModifierAirborne(base) && !game.Suppressed(base)) {
        timer.advance(dt, false);
        const auto previous = scoreQuantum;
        scoreQuantum = jumpQuantum(this, dt, game.parameters.jump.score_add_interval);
        if (scoreQuantum > previous) {
            if (previous == 0) {
                game.RecordTrick(base, 8);
                increment32(base.countField);
            }
            gain = jumpReward(this, &game.parameters.jump, performance);
        }
        if (ModifierIsLocal(base) && jumpHudCrossing(flightDuration, dt) && !hudActive) {
            game.ShowTrick(base, 2, accumulatedScore, -1, &jumpHud, this);
            hudActive = 1;
        }
        ModifierIsLocal(base); // Original unused local-player query.
    } else {
        timer.advance(dt, true);
        flightDuration = 0.0f;
        scoreQuantum = 0;
    }
    return gain;
}

void ScoreTwoWheelModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&twoWheelMethods, owner);
    auto& game = ScoreGameplayContext::Required();
    const auto& parameters = game.parameters.two_wheel_riding;
    timer.lower = 0.0f;
    timer.upper = parameters.time_maxlimit;
    timer.grow = 1.0f;
    timer.fall = parameters.time_fallspeed;
    timer.value = 0.0f;
    hudActive = 0;
    duration = 0.0f;
    accumulatedScore = 0.0f;
    game.InitializePresentation(base, "two_wheel_riding");
}

void ScoreTwoWheelModifier::calculate(float dt, float* channels, float* performance) {
    channels[0] = channels[1] = channels[2] = *performance = 0.0f;
    auto& game = ScoreGameplayContext::Required();
    const auto& parameters = game.parameters.two_wheel_riding;
    auto* car = base.owner->player->liveCar;
    auto* vehicle = car ? car->vehicle : nullptr;
    int zeroContacts = 0;
    if (vehicle) {
        for (int i = 0; i < vehicle->wheelCount; ++i) {
            const float contact = vehicle->wheels[i].contact;
            if (!(contact < 0 || contact > 0)) ++zeroContacts;
        }
    }
    const bool eligible = zeroContacts == 2 &&
        vehicle_math::Vector(vehicle->velocity).length() > parameters.min_speed && !game.Suppressed(base);
    if (!eligible) {
        timer.advance(dt, true);
        if (!(timer.value >= parameters.time_threshold)) {
            duration = accumulatedScore = 0.0f;
        }
        return;
    }
    float gain;
    if (twoWheelGrowReward(this, &parameters, dt, channels, performance, &gain)) {
        game.RecordTrick(base, 17);
        if (!hudActive && ModifierIsLocal(base)) {
            game.ShowTrick(base, 2, gain, -1, &twoWheelHud, this);
            hudActive = 1;
            increment32(base.countField);
        }
        ModifierIsLocal(base);
    }
}

void ScorePressureModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&pressureMethods, owner);
    targets.initialize(lrc_score_host::scoreAllocator);
    hudActive = 0;
    accumulatedScore = 0.0f;
    ScoreGameplayContext::Required().InitializePresentation(base, "pressure");
}

void ScorePressureModifier::onImpulse(std::uintptr_t key, float impulse) {
    auto& game = ScoreGameplayContext::Required();
    const auto& parameters = game.parameters.pressure;
    if (!(impulse >= parameters.min_impulse)) return;
    for (std::int32_t i = 0; i < targets.count; ++i) {
        if (targets.entries[i].targetKey == key) {
            pressureImpulseValue(&targets.entries[i].timer, impulse, parameters.imp_gain_k, true);
            return;
        }
    }
    if (targets.count >= INT_MAX / int(sizeof(ScorePressureEntry)) - 8) throw std::bad_alloc();
    const auto at = targets.appendUninitialized(1);
    if (at < 0) throw std::bad_alloc();
    auto* entry = targets.entries + at;
    entry->timer = {0, parameters.time_maxlimit, 1, parameters.time_fallspeed, 0};
    entry->targetKey = key;
    pressureImpulseValue(&entry->timer, impulse, parameters.imp_gain_k, false);
    increment32(base.countField);
    if (at == 0) game.RecordTrick(base, 18);
}

void ScorePressureModifier::calculate(float dt, float* channels, float* performance) {
    channels[0] = channels[1] = channels[2] = *performance = 0.0f;
    float frameScore = 0.0f;
    auto& game = ScoreGameplayContext::Required();
    const auto& parameters = game.parameters.pressure;
    for (std::int32_t i = targets.count - 1; i >= 0; --i) {
        auto& entry = targets.entries[i];
        if (entry.timer.value >= parameters.time_threshold && !game.Suppressed(base)) {
            pressureReward(&parameters, dt, &frameScore, performance);
            if (ModifierIsLocal(base) && !hudActive) {
                hudActive = 1;
                game.ShowTrick(base, 1, frameScore, -1, &pressureHud, this);
            }
        }
        const auto remaining = entry.timer.advanceLive(dt, true);
        if (!(remaining < 0 || remaining > 0)) targets.erase(i);
    }
    accumulatedScore += frameScore;
    const auto channel = base.methods->channel(&base);
    channels[channel] += frameScore;
    ModifierIsLocal(base);
    if (targets.count == 0) accumulatedScore = 0.0f;
}

ScoreModifier* CreateJumpModifier(NativeScoreModifierOwner* owner) { return createTimed<ScoreJumpModifier>(owner); }
ScoreModifier* CreateTwoWheelModifier(NativeScoreModifierOwner* owner) { return createTimed<ScoreTwoWheelModifier>(owner); }
ScoreModifier* CreatePressureModifier(NativeScoreModifierOwner* owner) { return createTimed<ScorePressureModifier>(owner); }

}
