#include "ScoreCleanTurnModifier.h"
#include "ScoreGameplayContext.h"
#include "GamePhysicalVector.h"
#include <cstring>

namespace {
using lrc::game::ModifierSpeed;
using lrc::game::RoadSplineCurvature;
using lrc::game::vehicle_math::Vector;

std::int32_t __fastcall channel(const ScoreModifier*, void*) { return 0; }
const char* __fastcall name(const ScoreModifier*, void*) { return lrc_score_names::cleanTurn; }
void __fastcall destroy(ScoreModifier* self, void*, std::uint32_t flags) { self->destroyBase(flags); }
void __fastcall reset(ScoreModifier* self, void*) { reinterpret_cast<ScoreCleanTurnModifier*>(self)->reset(); }
// 004d2c70 returns zero without storing through the performance argument.
float __fastcall single(ScoreModifier*, void*, float, float*) { return 0.0f; }
void __fastcall channels(ScoreModifier* self, void*, float dt, float* scores, float* performance) {
    reinterpret_cast<ScoreCleanTurnModifier*>(self)->calculate(dt, scores, performance);
}
const ScoreModifierMethods methods{
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&channel),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroy),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&name),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&reset),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&single),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&channels),
};

std::uint32_t __fastcall debugText(std::uint32_t event, lrc::gui::ScreenLogEntry* entry) {
    // The original reads its argument before the event comparison.
    const auto* self = reinterpret_cast<const ScoreCleanTurnModifier*>(entry->argumentWord);
    if (event != 1) return 1;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    auto* owner = self->base.owner;
    auto* spline = game.roads.FindSpline(owner->methods->roadId(owner));
    const double curvature = RoadSplineCurvature(spline, owner);
    game.FormatDebugText(*entry, "t=%.1f, l=%.1f, c = %.03f",
        static_cast<double>(self->timer.value), static_cast<double>(self->lengthPassed), curvature);
    return 1;
}

void increment32(std::int32_t& value) {
    const auto bits = static_cast<std::uint32_t>(value) + 1u;
    std::memcpy(&value, &bits, sizeof(value));
}
}

void ScoreCleanTurnModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&methods, owner);
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& params = game.parameters.clean_turn;
    timer = {0.0f, params.time_maxlimit, 1.0f, params.time_fallspeed, 0.0f};
    unknownState = 0;
    lengthPassed = 0.0f;
    invalid = 0;
    lrc::game::ModifierVehiclePosition(owner->vehicle, &previousPosition);
    std::memcpy(&previousProgress, &owner->progressc4, sizeof(previousProgress));
    game.InitializePresentation(base, "clean_turn");
    if (lrc::game::ModifierIsLocal(base) && params.debug)
        game.AddDebugText("<debug>", &debugText, this);
}

void ScoreCleanTurnModifier::reset() { invalid = 1; }

void ScoreCleanTurnModifier::onDamage(float damage, float impulse) {
    const auto& params = lrc::game::ScoreGameplayContext::Required().parameters.clean_turn;
    if (damage > params.max_allowed_damage) invalid = 1;
    if (impulse > params.max_allowed_impulse) invalid = 1;
}

void ScoreCleanTurnModifier::calculate(float dt, float* scores, float* performance) {
    scores[0] = scores[1] = scores[2] = 0.0f;
    *performance = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& params = game.parameters.clean_turn;
    auto* owner = base.owner;
    const double curvature = owner->path
        ? owner->path->curvature(owner->roadSegment, owner->pathParameter)
        : RoadSplineCurvature(game.roads.FindSpline(owner->methods->roadId(owner)), owner);
    if (curvature > params.curv_threshold && ModifierSpeed(&base) >= params.min_speed
        && !(double(previousProgress) - .5 > owner->progressc4)
        && !game.Suppressed(base) && !invalid) {
        NativeScoreVector current;
        lrc::game::ModifierVehiclePosition(owner->vehicle, &current);
        lengthPassed = float((Vector(current) - previousPosition).length() + lengthPassed);
        timer.advance(dt, false);
    } else {
        timer.advance(dt, true);
        if (invalid) {
            lengthPassed = timer.value = 0.0f;
            timer.clamp();
        }
        if (!(timer.value >= params.time_threshold)) {
            if (lengthPassed > params.min_length_passed && !invalid) {
                const float gain = params.C * lengthPassed;
                scores[base.methods->channel(&base)] += gain;
                *performance = params.C_perf * lengthPassed;
                increment32(base.countField);
                game.RecordTrick(base, 19);
                if (lrc::game::ModifierIsLocal(base)) game.ShowTrick(base, 0, gain);
            }
            lengthPassed = 0.0f;
            invalid = 0;
        }
    }
    // Even the eligible branch samples again here; this is an observable call.
    lrc::game::ModifierVehiclePosition(owner->vehicle, &previousPosition);
    std::memcpy(&previousProgress, &owner->progressc4, sizeof(previousProgress));
}

ScoreModifier* CreateCleanTurnModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* self = static_cast<ScoreCleanTurnModifier*>(
        allocator->methods->allocate(allocator, sizeof(ScoreCleanTurnModifier)));
    if (!self) return nullptr;
    self->initialize(owner);
    return &self->base;
}
