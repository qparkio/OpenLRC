#include "ScoreAffineTransform.h"
#include "GamePhysicalVector.h"
#include "ScoreRotationModifiers.h"
#include "ScoreModifierNames.h"
#include "ScoreGameplayContext.h"
#include <cmath>
#include <cstring>

namespace {

std::int32_t __fastcall extremeChannel(const ScoreModifier*, void*) { return 2; } // 00803f64
void __fastcall destroySimple(ScoreModifier* self, void*, std::uint32_t flags) { self->destroyBase(flags); }
const char* __fastcall skidName(const ScoreModifier*, void*) { return lrc_score_names::skid; } // 004d2bf4
const char* __fastcall policeName(const ScoreModifier*, void*) { return lrc_score_names::policeturn; } // 004d2bfc
const char* __fastcall overturnName(const ScoreModifier*, void*) { return lrc_score_names::overturn; } // 004d2c04
void __fastcall resetSkid(ScoreModifier* self, void*) { reinterpret_cast<ScoreSkidModifier*>(self)->reset(); }
void __fastcall resetPolice(ScoreModifier* self, void*) { reinterpret_cast<ScorePoliceTurnModifier*>(self)->reset(); }
void __fastcall resetOverturn(ScoreModifier* self, void*) { reinterpret_cast<ScoreOverturnModifier*>(self)->reset(); }
float __fastcall calculateSkid(ScoreModifier* self, void*, float dt, float* performance) {
    return reinterpret_cast<ScoreSkidModifier*>(self)->calculate(dt, performance);
}
float __fastcall calculatePolice(ScoreModifier* self, void*, float dt, float* performance) {
    return reinterpret_cast<ScorePoliceTurnModifier*>(self)->calculate(dt, performance);
}
float __fastcall calculateOverturn(ScoreModifier* self, void*, float dt, float* performance) {
    return reinterpret_cast<ScoreOverturnModifier*>(self)->calculate(dt, performance);
}
void __fastcall genericChannels(ScoreModifier* self, void*, float dt, float* scores, float* performance) {
    self->calculateDefaultChannels(dt, scores, performance);
}

const ScoreModifierMethods skidMethods{ // 009cce10
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&extremeChannel),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroySimple),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&skidName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetSkid),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&calculateSkid),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&genericChannels),
};
const ScoreModifierMethods policeMethods{ // 009cce28
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&extremeChannel),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroySimple),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&policeName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetPolice),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&calculatePolice),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&genericChannels),
};
const ScoreModifierMethods overturnMethods{ // 009cce40
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&extremeChannel),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroySimple),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&overturnName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetOverturn),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&calculateOverturn),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&genericChannels),
};

void increment32(std::int32_t& value) {
    const auto bits = static_cast<std::uint32_t>(value) + 1u;
    std::memcpy(&value, &bits, sizeof(value));
}
std::int32_t sumInteger32(std::int32_t first, std::int32_t second) {
    const auto bits = static_cast<std::uint32_t>(first) + static_cast<std::uint32_t>(second);
    std::int32_t result;
    std::memcpy(&result, &bits, sizeof(result));
    return result;
}

bool above(float first, float second) {
    return first > second;
}
bool belowOrUnordered(float first, float second) {
    return !(first >= second);
}
bool productAbove(float first, float second, float threshold) {
    return double(first) * second > threshold;
}
float sum32(float first, float second) {
    return first + second;
}

// Bounds can be reversed. Growth and decay choose different endpoints when a bound is NaN.
void clampSkidTimer(ScoreSkidTimer* timer, bool growing = false) {
    const float lower = timer->lower, upper = timer->upper;
    const float low = upper > lower ? lower : upper;
    const float high = lower > upper ? lower : upper;
    if (!(timer->value >= low))
        timer->value = growing && !(lower >= upper) ? lower : low;
    else if (timer->value > high)
        timer->value = !growing && !(upper >= lower) ? lower : high;
}

void fallSkidTimer(ScoreSkidTimer* timer, float dt) {
    if (dt < 0 || dt > 0) {
        timer->value = float(-double(dt) * timer->fall + timer->value);
        clampSkidTimer(timer);
    }
}

bool sampleDue(float* countdown, float dt) {
    const double remaining = double(*countdown) - dt;
    *countdown = float(remaining);
    return !(remaining > 0);
}

void sampleRingLength(ScoreSkidModifier* self) {
    using lrc::game::vehicle_math::Vector;
    double length = 0;
    const unsigned head = self->positionHead;
    for (int i = 1; i < self->positionCount; ++i) {
        const Vector start = self->positions[(head + i - 1) % 4];
        const Vector end = self->positions[(head + i) % 4];
        length += (end - start).length();
    }
    self->sampledLength = float(length);
}

bool speedAtLeast(const ScoreModifier* self, float minimum) {
    return lrc::game::ModifierSpeed(self) >= minimum;
}

// Detect crossing the half-second mark before rounding the new duration to float.
bool growSkid(ScoreSkidTimer* timer, float dt, float* duration, float skidLength,
              float worldLow, float worldHigh, float* lengthFactor) {
    if (dt < 0 || dt > 0) {
        timer->value = float(double(timer->grow) * dt + timer->value);
        clampSkidTimer(timer, true);
    }
    const double next = double(*duration) + dt;
    *duration = float(next);
    const double factor = (double(skidLength) - worldLow) / worldHigh;
    *lengthFactor = factor <= 1 ? float(factor) : 1.0f;
    return !(next <= 0.5) && !(next - dt > 0.5);
}

float skidGain(const ScoreModifier* self, float dt, float factor, float multiplier,
               float coefficient, float performanceCoefficient, float* integrated,
               float* accumulated, float* performance) {
    *integrated = float(double(lrc::game::ModifierSkidValue(*self)) * dt + *integrated);
    const double base = lrc::game::ModifierSpeed(self) * multiplier * dt * factor;
    *performance = float(performanceCoefficient * base);
    const double gain = coefficient * base;
    *accumulated = float(gain + *accumulated);
    return float(gain);
}

float velocityMagnitude(const NativeScoreVector* velocity) {
    return float(lrc::game::vehicle_math::Vector(*velocity).length());
}

// Round only normalized X before projecting movement onto the car axis.
bool policeMovement(ScorePoliceTurnModifier* self, const NativeScoreVector* velocity,
                    const NativeScoreVector* forward, float minimum, float* alignment) {
    using lrc::game::vehicle_math::Vector;
    const Vector movement(*velocity), axis(*forward);
    const double speed = movement.length();
    Vector direction = speed > 0 ? movement / speed : Vector{};
    direction.x = float(direction.x);
    *alignment = float(direction.dot(axis));
    if (self->active) return true;
    self->directionSign = *alignment > 0 ? 1.0f : -1.0f;
    return movement.dot(axis) * self->directionSign >= minimum;
}

float policeUpAlignment(const NativeScoreTransform* transform) {
    return float(lrc::game::vehicle_math::axis(*transform, 1).dot({0, 1, 0}));
}

bool belowDoubleOrUnordered(float first, double second) {
    return !(first >= second);
}
bool policeCompleted(float alignment, float sign, float cosine) {
    return -cosine > double(alignment) * sign;
}

// The native cos call (007abd90) takes a double and stores its return as
// double. Calling the linked CRT through its address prevents constant folding.
double policeUpCosine() {
    volatile double argument = 0.78539818525314331; // bytes at 008fbaa8
    double (__cdecl* volatile cosine)(double) = static_cast<double (__cdecl*)(double)>(&std::cos);
    return cosine(argument);
}

void inverseAngularVelocity(const NativeScoreTransform& transform,
                            const NativeScoreVector& angularVelocity, NativeScoreVector& result) {
    auto inverse = lrc::game::inverseAxes(transform);
    for (int i = 0; i < 4; ++i) inverse[i] = float(inverse[i]);
    const auto component = [&](int row) {
        return float(inverse[row + 6] * angularVelocity.z + inverse[row + 3] * angularVelocity.y
                     + inverse[row] * angularVelocity.x);
    };
    result = {component(0), component(1), component(2)};
}

bool smallAngularVelocity(float velocity) {
    return !(std::abs(velocity) >= 0.1f);
}

bool updateOverturnAngle(float* angle, std::int32_t* count, float angularVelocity,
                         float dt, bool damp, float fullTurnThreshold) {
    constexpr float twoDegrees = 0.034906584769487381f;
    constexpr float twoPi = 6.2831854820251465f;
    const double next = damp ? double(0.1f) * *angle : double(angularVelocity) * dt + *angle;
    *angle = float(next);
    if (damp && !(std::abs(next) >= twoDegrees)) *count = 0;
    if (double(twoPi) - fullTurnThreshold >= std::abs(next)) return false;
    if (!(next <= 0)) *angle = float(next - twoPi);
    else if (next < 0) *angle = float(next + twoPi);
    return true;
}

void overturnGain(std::int32_t count, float coefficient, float performanceCoefficient,
                  float* frameScore, float* accumulated, float* performance) {
    const double factor = lrc::math::SquareRoot(count);
    const double gain = factor * coefficient;
    *frameScore = float(gain + *frameScore);
    *accumulated = float(gain + *accumulated);
    *performance = float(factor * performanceCoefficient + *performance);
}

bool __fastcall skidHud(std::int32_t event, ScoreHudRecord* record) { // 004d3e04
    auto* self = static_cast<ScoreSkidModifier*>(record->context);
    if (event == 0) { self->hudActive = 0; return true; }
    if (event != 1 || !above(self->skidDuration, 0.5f)) return false;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    record->score = lrc::game::ModifierDisplayScore(self->base, 2, self->accumulatedScore,
                                                  game.races, game.parameters);
    return true;
}

bool __fastcall overturnHud(std::int32_t event, ScoreHudRecord* record) { // 004d48d8
    auto* context = static_cast<ScoreOverturnHudContext*>(record->context);
    auto* self = context->modifier;
    const auto axis = context->axis;
    if (event == 0) {
        self->hudActive[axis] = 0;
        self->accumulatedScore[axis] = 0.0f;
        return true;
    }
    if (event != 1) return true;
    if (!self->turnCount[axis]) return false;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    record->score = lrc::game::ModifierDisplayScore(self->base, 2, self->accumulatedScore[axis],
                                                  game.races, game.parameters);
    record->count = context->modifier->turnCount[context->axis];
    return true;
}

} // namespace

void ScoreSkidModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&skidMethods, owner);
    auto& game = lrc::game::ScoreGameplayContext::Required();
    timer.lower = 0.0f;
    timer.upper = game.parameters.skid.time_maxlimit;
    timer.grow = 1.0f;
    timer.fall = game.parameters.skid.time_fallspeed;
    timer.value = 0.0f;
    integratedSkid = 0.0f;
    skidDuration = 0.0f;
    hudActive = 0;
    accumulatedScore = 0.0f;
    positionCount = positionHead = 0;
    sampleCountdown = sampledLength = 0.0f;
    // The inline points and unknown padding receive no constructor stores.
    base.hudTrickId = game.scripts.ResolveHudTrickId("skid");
    game.SelectSpecialRace(base);
    game.InitializeToken(base, "skid");
}

void ScoreSkidModifier::reset() {
    integratedSkid = 0.0f;
    skidDuration = 0.0f;
    timer.value = 0.0f;
    clampSkidTimer(&timer);
}

float ScoreSkidModifier::calculate(float dt, float* performance) {
    *performance = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& p = game.parameters.skid;
    if (sampleDue(&sampleCountdown, dt)) {
        NativeScoreVector position;
        lrc::game::ModifierVehiclePosition(base.owner->vehicle, &position);
        sampleRingLength(this); // Length is computed before appending position.
        const auto index = sumInteger32(positionHead, positionCount) % 4;
        std::memcpy(&positions[index], &position, sizeof(position));
        if (positionCount < 4) increment32(positionCount);
        else increment32(positionHead);
        sampleCountdown = p.point_take_rate;
    }
    if (!lrc::game::ModifierIsSkidding(base, game.parameters) || game.Suppressed(base) ||
        !speedAtLeast(&base, p.min_speed) || belowOrUnordered(sampledLength, p.world_dist_low)) {
        fallSkidTimer(&timer, dt);
        integratedSkid = skidDuration = accumulatedScore = 0.0f;
        return 0.0f;
    }
    float lengthFactor;
    if (growSkid(&timer, dt, &skidDuration, sampledLength, p.world_dist_low,
                 p.world_dist_high, &lengthFactor)) {
        increment32(base.countField);
        game.RecordTrick(base, 6);
        if (lrc::game::ModifierIsLocal(base) && !hudActive && above(accumulatedScore, 1.0f)) {
            game.ShowTrick(base, 2, accumulatedScore, -1, &skidHud, this);
            hudActive = 1;
        }
    }
    const float score = skidGain(&base, dt, lengthFactor, p.nativeMultiplier, p.C, p.C_perf,
                                  &integratedSkid, &accumulatedScore, performance);
    lrc::game::ModifierIsLocal(base); // 004d3d6f, result is unused.
    return score;
}

void ScorePoliceTurnModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&policeMethods, owner);
    active = 0;
    // capturedForward, directionSign, airborneDuration and padding are not
    // assigned by 004d3e48; their first assignments belong to calculation.
    auto& game = lrc::game::ScoreGameplayContext::Required();
    base.hudTrickId = game.scripts.ResolveHudTrickId("policeturn");
    game.SelectSpecialRace(base);
    game.InitializeToken(base, "policeturn");
}

void ScorePoliceTurnModifier::reset() { active = 0; }

void ScorePoliceTurnModifier::onDamage(float damage) {
    const auto maximum = lrc::game::ScoreGameplayContext::Required().parameters.policeturn.max_allowed_damage;
    if (above(damage, maximum)) active = 0;
}

float ScorePoliceTurnModifier::calculate(float dt, float* performance) {
    *performance = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& p = game.parameters.policeturn;
    // 004f5584 follows the player's liveCar+08, not an equipped-car index.
    auto* liveCar = base.owner->player->liveCar;
    auto* vehicle = liveCar ? liveCar->vehicle : nullptr;
    NativeScoreVector velocity;
    vehicle->methods->writeVelocity(vehicle, &velocity);
    const float speed = velocityMagnitude(&velocity);
    NativeScoreTransform transform;
    vehicle->methods->writeTransform(vehicle, &transform);
    NativeScoreVector forward;
    std::memcpy(&forward, transform.columns + 6, sizeof(forward));
    float alignment;
    if (!policeMovement(this, &velocity, &forward, p.min_start_speed, &alignment)) return 0.0f;
    // This is the byte actually read at 004d40f4. Its wider vehicle meaning
    // is not inferred; the native owner/vehicle view supplies the storage.
    const auto startFlag = reinterpret_cast<const std::uint8_t*>(base.owner->vehicle)[0x4d8];
    if (!active && productAbove(directionSign, alignment, 0.89999997615814209f) && startFlag) {
        if (!game.Suppressed(base)) {
            active = 1;
            std::memcpy(&capturedForward, &forward, sizeof(forward));
            airborneDuration = 0.0f;
        }
    }
    const double cosine = policeUpCosine(); // Called even if no attempt starts.
    const float upAlignment = policeUpAlignment(&transform);
    if (active && lrc::game::ModifierAirborne(base)) airborneDuration = sum32(airborneDuration, dt);
    if (active && (belowOrUnordered(speed, p.min_speed) ||
        belowDoubleOrUnordered(upAlignment, cosine) || above(airborneDuration, p.max_fly_time))) active = 0;
    if (!active || !policeCompleted(alignment, directionSign, game.parameters.policeTurnCosine)) return 0.0f;
    increment32(base.countField);
    game.RecordTrick(base, 7);
    const float score = above(directionSign, 0.0f) ? p.C_score : p.C_back_score;
    if (lrc::game::ModifierIsLocal(base)) game.ShowTrick(base, 2, score);
    active = 0;
    *performance = above(directionSign, 0.0f) ? p.C_perf : p.C_back_perf;
    return score;
}

void ScoreOverturnModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&overturnMethods, owner);
    for (std::int32_t axis = 0; axis < 3; ++axis) {
        angle[axis] = 0.0f;
        turnCount[axis] = 0;
        hudActive[axis] = 0;
        hudContext[axis].axis = axis;
        hudContext[axis].modifier = this;
    }
    auto& game = lrc::game::ScoreGameplayContext::Required();
    axisHudId[0] = game.scripts.ResolveHudTrickId("overturn_x"); // 009cd268
    axisHudId[1] = game.scripts.ResolveHudTrickId("overturn_y"); // 009cd274
    axisHudId[2] = game.scripts.ResolveHudTrickId("overturn_z"); // 009cd280
    for (auto& score : accumulatedScore) score = 0.0f;
    game.SelectSpecialRace(base);
    game.InitializeToken(base, "overturn2");
}

void ScoreOverturnModifier::reset() {
    for (std::int32_t axis = 0; axis < 3; ++axis) {
        angle[axis] = 0.0f;
        turnCount[axis] = 0;
    }
}

float ScoreOverturnModifier::calculate(float dt, float* performance) {
    float score = 0.0f;
    *performance = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    auto* vehicle = base.owner->vehicle;
    NativeScoreVector angularVelocity;
    vehicle->methods->writeAngularVelocity(vehicle, &angularVelocity);
    NativeScoreTransform transform;
    vehicle->methods->writeTransform(vehicle, &transform);
    NativeScoreVector localAngularVelocity;
    inverseAngularVelocity(transform, angularVelocity, localAngularVelocity);
    float components[3];
    std::memcpy(components, &localAngularVelocity, sizeof(components));
    for (std::int32_t axis = 0; axis < 3; ++axis) {
        const bool damp = smallAngularVelocity(components[axis]) ||
                           (axis == 1 && !lrc::game::ModifierAirborne(base));
        if (!updateOverturnAngle(&angle[axis], &turnCount[axis], components[axis], dt, damp,
                                  game.parameters.overturn2.full_turn_tr)) continue;
        if (game.Suppressed(base)) continue; // Wrapping precedes suppression.
        increment32(turnCount[axis]);
        increment32(base.countField);
        overturnGain(turnCount[axis], game.parameters.overturn2.C_turnover[axis],
                       game.parameters.overturn2.C_perf[axis], &score,
                       &accumulatedScore[axis], performance);
        if (lrc::game::ModifierIsLocal(base) && turnCount[axis] == 1 && !hudActive[axis]) {
            const float shown = lrc::game::ModifierDisplayScore(base, 2, accumulatedScore[axis],
                                                               game.races, game.parameters);
            game.hud.append(game.scripts, axisHudId[axis], shown, turnCount[axis],
                            &overturnHud, &hudContext[axis]);
            hudActive[axis] = 1;
        }
        lrc::game::ModifierIsLocal(base); // 004d47ea, result is unused.
        if (turnCount[axis] == 1) game.RecordTrick(base, 9 + axis);
    }
    return score;
}

ScoreModifier* CreateSkidModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* storage = static_cast<ScoreSkidModifier*>(allocator->methods->allocate(allocator, sizeof(ScoreSkidModifier)));
    if (!storage) return nullptr;
    storage->initialize(owner);
    return &storage->base;
}
ScoreModifier* CreatePoliceTurnModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* storage = static_cast<ScorePoliceTurnModifier*>(allocator->methods->allocate(allocator, sizeof(ScorePoliceTurnModifier)));
    if (!storage) return nullptr;
    storage->initialize(owner);
    return &storage->base;
}
ScoreModifier* CreateOverturnModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* storage = static_cast<ScoreOverturnModifier*>(allocator->methods->allocate(allocator, sizeof(ScoreOverturnModifier)));
    if (!storage) return nullptr;
    storage->initialize(owner);
    return &storage->base;
}
