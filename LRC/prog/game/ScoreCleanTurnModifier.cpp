#include "ScoreCleanTurnModifier.h"
#include "ScoreGameplayContext.h"
#include <cstring>

namespace {
using lrc::game::ModifierSpeed;
using lrc::game::RoadSplineCurvature;
using lrc::game::RoadSplineDebugCurvature;
using lrc::game::ScoreTimedValue;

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

bool pathCurvatureAbove(NativeScorePath* path, std::int32_t hint, float distance, float threshold) {
    unsigned char above;
    __asm {
        mov ecx, path
        push distance
        push hint
        call NativeScorePath::curvature
        fcomp threshold
        fnstsw ax
        sahf
        seta above
    }
    return above != 0;
}

bool splineCurvatureAbove(NativeScoreSpline* spline, NativeScoreModifierOwner* owner, float threshold) {
    unsigned char above;
    __asm {
        mov ecx, spline
        mov edx, owner
        call RoadSplineCurvature
        fcomp threshold
        fnstsw ax
        sahf
        seta above
    }
    return above != 0;
}

bool speedEnough(const ScoreModifier* modifier, float threshold) {
    unsigned char enough;
    __asm {
        mov ecx, modifier
        call ModifierSpeed
        fcomp threshold
        fnstsw ax
        sahf
        setae enough
    }
    return enough != 0;
}

bool progressWentBack(float previous, float current) {
    constexpr float progressOffset = -0.5f; // 008fbbe0
    unsigned char wentBack;
    __asm {
        fld progressOffset
        fadd previous
        fcomp current
        fnstsw ax
        sahf
        seta wentBack
    }
    return wentBack != 0;
}

bool zeroOrUnordered(float value) {
    unsigned char equal;
    __asm {
        fld value
        fldz
        fcompp
        fnstsw ax
        sahf
        sete equal
    }
    return equal != 0;
}

bool belowOrUnordered(float value, float threshold) {
    unsigned char below;
    __asm {
        fld value
        fcomp threshold
        fnstsw ax
        sahf
        setb below
    }
    return below != 0;
}

// The grow, fall and invalid branches at 004d8124/81b2/822c choose bounds
// in the same comparison order. Copy the selected float word, including NaNs.
__declspec(naked) void __fastcall clampStored(ScoreTimedValue*) {
    __asm {
        push esi
        push edi
        mov esi, ecx
        lea edx, [esi + 4]
        fld dword ptr [esi]
        fld dword ptr [edx]
        fcom st(1)
        fnstsw ax
        sahf
        jbe ct_min_upper
        mov edi, esi
        jmp ct_compare_min
    ct_min_upper:
        mov edi, edx
    ct_compare_min:
        fld dword ptr [esi + 10h]
        fcom dword ptr [edi]
        fnstsw ax
        sahf
        jnc ct_compare_max
        fstp st(0)
        fcompp
        fnstsw ax
        sahf
        ja ct_floor_lower
        jmp ct_store_bound
    ct_floor_lower:
        mov edx, esi
        jmp ct_store_bound
    ct_compare_max:
        fxch st(2)
        fcom st(1)
        fnstsw ax
        sahf
        jbe ct_max_upper
        mov edi, esi
        jmp ct_compare_value_max
    ct_max_upper:
        mov edi, edx
    ct_compare_value_max:
        fxch st(2)
        fcomp dword ptr [edi]
        fnstsw ax
        sahf
        ja ct_ceiling
        fstp st(1)
        fstp st(0)
        jmp ct_done
    ct_ceiling:
        fcompp
        fnstsw ax
        sahf
        jnc ct_store_bound
        mov edx, esi
    ct_store_bound:
        mov eax, dword ptr [edx]
        mov dword ptr [esi + 10h], eax
    ct_done:
        pop edi
        pop esi
        ret
    }
}

void advance(ScoreTimedValue& timer, float dt, bool falling) {
    if (zeroOrUnordered(dt)) return;
    auto* value = &timer;
    if (falling) {
        __asm {
            mov ecx, value
            fld dt
            fchs
            fmul dword ptr [ecx + 0ch]
            fadd dword ptr [ecx + 10h]
            fstp dword ptr [ecx + 10h]
        }
    } else {
        __asm {
            mov ecx, value
            fld dword ptr [ecx + 8]
            fmul dt
            fadd dword ptr [ecx + 10h]
            fstp dword ptr [ecx + 10h]
        }
    }
    clampStored(value);
}

void addTravelledLength(ScoreCleanTurnModifier* self, const NativeScoreVector* current) {
    __asm {
        mov ecx, self
        mov edx, current
        fld dword ptr [edx]
        fsub dword ptr [ecx + 60h]
        fmul st(0), st(0)
        fld dword ptr [edx + 4]
        fsub dword ptr [ecx + 64h]
        fld dword ptr [edx + 8]
        fxch st(1)
        fmul st(0), st(0)
        faddp st(2), st(0)
        fsub dword ptr [ecx + 68h]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        fadd dword ptr [ecx + 5ch]
        fstp dword ptr [ecx + 5ch]
    }
}

float multiply32(float a, float b) {
    float result;
    __asm {
        fld a
        fmul b
        fstp result
    }
    return result;
}

void add32(float* value, float addition) {
    __asm {
        mov ecx, value
        fld dword ptr [ecx]
        fadd addition
        fstp dword ptr [ecx]
    }
}

double debugCurvature(NativeScoreSpline* spline, NativeScoreModifierOwner* owner) {
    double result;
    __asm {
        mov ecx, spline
        mov edx, owner
        call RoadSplineDebugCurvature
        fstp result
    }
    return result;
}

std::uint32_t __fastcall debugText(std::uint32_t event, lrc::gui::ScreenLogEntry* entry) {
    // The original reads its argument before the event comparison.
    const auto* self = reinterpret_cast<const ScoreCleanTurnModifier*>(entry->argumentWord);
    if (event != 1) return 1;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    auto* owner = self->base.owner;
    auto* spline = game.roads.FindSpline(owner->methods->roadId(owner));
    const double curvature = debugCurvature(spline, owner);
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
    const bool curved = owner->path
        ? pathCurvatureAbove(owner->path, owner->roadSegment, owner->pathParameter, params.curv_threshold)
        : splineCurvatureAbove(game.roads.FindSpline(owner->methods->roadId(owner)), owner, params.curv_threshold);
    if (curved && speedEnough(&base, params.min_speed)
        && !progressWentBack(previousProgress, owner->progressc4)
        && !game.Suppressed(base) && !invalid) {
        NativeScoreVector current;
        lrc::game::ModifierVehiclePosition(owner->vehicle, &current);
        addTravelledLength(this, &current);
        advance(timer, dt, false);
    } else {
        advance(timer, dt, true);
        if (invalid) {
            lengthPassed = timer.value = 0.0f;
            clampStored(&timer);
        }
        if (belowOrUnordered(timer.value, params.time_threshold)) {
            if (lengthPassed > params.min_length_passed && !invalid) {
                const float gain = multiply32(params.C, lengthPassed);
                add32(scores + base.methods->channel(&base), gain);
                *performance = multiply32(params.C_perf, lengthPassed);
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
