#include "ScoreCleanLandingModifier.h"
#include "ScoreGameplayContext.h"
#include <cstring>

namespace {
std::int32_t __fastcall channel(const ScoreModifier*, void*) { return 0; }
const char* __fastcall name(const ScoreModifier*, void*) { return lrc_score_names::cleanLanding; }
void __fastcall destroy(ScoreModifier* self, void*, std::uint32_t flags) { self->destroyBase(flags); }
void __fastcall reset(ScoreModifier* self, void*) { reinterpret_cast<ScoreCleanLandingModifier*>(self)->reset(); }
// 004d2c98 does not write through the performance argument.
float __fastcall single(ScoreModifier*, void*, float, float*) { return 0.0f; }
void __fastcall channels(ScoreModifier* self, void*, float dt, float* scores, float* perf) {
    reinterpret_cast<ScoreCleanLandingModifier*>(self)->calculate(dt, scores, perf);
}
const ScoreModifierMethods methods{
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&channel),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroy),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&name),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&reset),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&single),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&channels),
};

float add32(float a, float b) {
    float value;
    __asm {
        fld a
        fadd b
        fstp value
    }
    return value;
}

bool addElapsed(float* elapsed, float dt, bool skipComparison) {
    constexpr float minimumElapsed = 2.0f; // 008fbc14
    unsigned char below = 0;
    __asm {
        mov edx, elapsed
        fld dword ptr [edx]
        fadd dt
        fst dword ptr [edx]
        cmp skipComparison, 0
        jne discardSum
        fcomp minimumElapsed
        fnstsw ax
        sahf
        setb below
        jmp finished
    discardSum:
        fstp st(0)
    finished:
    }
    return below != 0; // JC includes an unordered live sum.
}

bool belowOrUnordered(float a, float b) {
    unsigned char result;
    __asm {
        fld a
        fcomp b
        fnstsw ax
        sahf
        setb result
    }
    return result != 0;
}

std::int32_t groundedWheels(const NativeScoreVehicle& vehicle) {
    std::int32_t count = 0;
    for (std::int32_t i = 0; i < vehicle.wheelCount; ++i) {
        constexpr float zero = 0.0f; // 008fbc10 / 008fbc18
        const float contact = vehicle.wheels[i].contact;
        if (belowOrUnordered(zero, contact)) ++count;
    }
    return count;
}

std::uint32_t __fastcall debugText(std::uint32_t event, lrc::gui::ScreenLogEntry* entry) {
    if (event != 1) return 1;
    const auto* self = reinterpret_cast<const ScoreCleanLandingModifier*>(entry->argumentWord);
    const auto* vehicle = self->base.owner->vehicle;
    if (vehicle) {
        lrc::game::ScoreGameplayContext::Required().FormatDebugText(*entry,
            "ft = %.1f, lt=%.1f, nwl = %d",
            static_cast<double>(self->flightDuration),
            static_cast<double>(self->partialGroundDuration), groundedWheels(*vehicle));
        entry->color = 0xffffffffu;
    } else {
        lrc::foundation::AssignStringStorage(entry->text, *entry->textAllocator, "NO CAR");
        entry->color = 0xffff0000u;
    }
    return 1;
}

void increment32(std::int32_t& value) {
    const auto bits = static_cast<std::uint32_t>(value) + 1u;
    std::memcpy(&value, &bits, sizeof(value));
}
}

void ScoreCleanLandingModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&methods, owner);
    invalid = 0;
    flightDuration = 0.0f;
    partialGroundDuration = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    game.InitializePresentation(base, "clean_landing");
    if (lrc::game::ModifierIsLocal(base) && game.parameters.clean_landing.debug)
        game.AddDebugText("<debug>", &debugText, this);
    elapsed = 0.0f;
}

void ScoreCleanLandingModifier::reset() {
    elapsed = 0.0f;
    invalid = 1;
}

void ScoreCleanLandingModifier::onDamage(float damage, float impulse) {
    const auto& params = lrc::game::ScoreGameplayContext::Required().parameters.clean_landing;
    if (damage > params.max_allowed_damage) invalid = 1;
    if (impulse > params.max_allowed_impulse) invalid = 1;
}

void ScoreCleanLandingModifier::calculate(float dt, float* scores, float* perf) {
    scores[0] = scores[1] = scores[2] = 0.0f;
    *perf = 0.0f;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& params = game.parameters.clean_landing;
    auto* vehicle = base.owner->vehicle;
    const bool belowMinimum = addElapsed(&elapsed, dt, invalid != 0);
    if (invalid || belowMinimum || game.Suppressed(base)) {
        flightDuration = partialGroundDuration = 0.0f;
        invalid = 0;
        return;
    }
    if (vehicle->cleanLandingAirborne) {
        flightDuration = add32(dt, flightDuration);
        return;
    }
    if (!(flightDuration > params.min_fly_time)) {
        flightDuration = partialGroundDuration = 0.0f;
        return;
    }
    if (groundedWheels(*vehicle) != vehicle->wheelCount) {
        partialGroundDuration = add32(dt, partialGroundDuration);
        return;
    }
    if (belowOrUnordered(partialGroundDuration, params.landing_time)) {
        scores[base.methods->channel(&base)] = params.C;
        *perf = params.C_perf;
        increment32(base.countField);
        game.RecordTrick(base, 20);
        if (lrc::game::ModifierIsLocal(base)) game.ShowTrick(base, 0, params.C);
    }
    flightDuration = partialGroundDuration = 0.0f;
}

ScoreModifier* CreateCleanLandingModifier(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* self = static_cast<ScoreCleanLandingModifier*>(
        allocator->methods->allocate(allocator, sizeof(ScoreCleanLandingModifier)));
    if (!self) return nullptr;
    self->initialize(owner);
    return &self->base;
}
