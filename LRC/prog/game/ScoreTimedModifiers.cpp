#include "ScoreTimedModifiers.h"
#include "ScoreGameplayContext.h"
#include "ScoreModifierNames.h"
#include <cstring>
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

float sum32(float a, float b) {
    float result;
    __asm {
        fld a
        fadd b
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

bool aboveOrdered(float a, float b) {
    unsigned char above;
    __asm {
        fld a
        fcomp b
        fnstsw ax
        sahf
        seta above
    }
    return above != 0;
}

bool zeroOrUnordered(float value) {
    unsigned char equal;
    __asm {
        fldz
        fcomp value
        fnstsw ax
        sahf
        sete equal
    }
    return equal != 0;
}

// The clamp at 004d4d68..4dbf, also used after stored timer updates.
// The two bounds are compared in their native order. In particular, NaN is
// not equivalent to std::clamp, and the selected bound is copied bit-for-bit.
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
        jbe cs_min_upper
        mov edi, esi
        jmp cs_compare_min
    cs_min_upper:
        mov edi, edx
    cs_compare_min:
        fld dword ptr [esi + 10h]
        fcom dword ptr [edi]
        fnstsw ax
        sahf
        jnc cs_compare_max
        fstp st(0)
        fcompp
        fnstsw ax
        sahf
        ja cs_floor_lower
        jmp cs_store_bound
    cs_floor_lower:
        mov edx, esi
        jmp cs_store_bound
    cs_compare_max:
        fxch st(2)
        fcom st(1)
        fnstsw ax
        sahf
        jbe cs_max_upper
        mov edi, esi
        jmp cs_compare_value_max
    cs_max_upper:
        mov edi, edx
    cs_compare_value_max:
        fxch st(2)
        fcomp dword ptr [edi]
        fnstsw ax
        sahf
        ja cs_ceiling
        fstp st(1)
        fstp st(0)
        jmp cs_done
    cs_ceiling:
        fcompp
        fnstsw ax
        sahf
        jnc cs_store_bound
        mov edx, esi
    cs_store_bound:
        mov eax, dword ptr [edx]
        mov dword ptr [esi + 10h], eax
    cs_done:
        pop edi
        pop esi
        ret
    }
}

// Jump grows/falls with FSTP before the clamp; TwoWheel's falling branch also
// compares a float32 cached value. Zero and unordered dt both skip the update.
__declspec(naked) void __fastcall advanceStored(
    ScoreTimedValue*, void*, float, std::int32_t) {
    __asm {
        fldz
        fld dword ptr [esp + 4]
        fcompp
        fnstsw ax
        sahf
        jz as_done
        cmp dword ptr [esp + 8], 0
        jne as_fall
        fld dword ptr [ecx + 8]
        fmul dword ptr [esp + 4]
        jmp as_add
    as_fall:
        fld dword ptr [esp + 4]
        fchs
        fmul dword ptr [ecx + 0ch]
    as_add:
        fadd dword ptr [ecx + 10h]
        fstp dword ptr [ecx + 10h]
        call clampStored
    as_done:
        ret 8
    }
}

// TwoWheel growth (004d7bde..7c4f) and Pressure decay (004d8f57..8fdc)
// retain the unrounded update in ST0 when neither bound is selected. Native
// callers compare this result before deciding where to store it.
__declspec(naked) float __fastcall advanceLive(
    ScoreTimedValue*, void*, float, std::int32_t) {
    __asm {
        push esi
        push edi
        mov esi, ecx
        fldz
        fld dword ptr [esp + 0ch]
        fcompp
        fnstsw ax
        sahf
        jz al_cached
        cmp dword ptr [esp + 10h], 0
        jne al_fall
        fld dword ptr [esi + 8]
        fmul dword ptr [esp + 0ch]
        fadd dword ptr [esi + 10h]
        jmp al_clamp
    al_fall:
        // Pressure adds the product to the already loaded old value.
        fld dword ptr [esi + 10h]
        fld dword ptr [esp + 0ch]
        fchs
        fmul dword ptr [esi + 0ch]
        faddp st(1), st(0)
    al_clamp:
        fst dword ptr [esi + 10h]
        lea edx, [esi + 4]
        fld dword ptr [esi]
        fld dword ptr [edx]
        fcom st(1)
        fnstsw ax
        sahf
        jbe al_min_upper
        mov edi, esi
        jmp al_compare_min
    al_min_upper:
        mov edi, edx
    al_compare_min:
        fld dword ptr [esi + 10h]
        fcom dword ptr [edi]
        fnstsw ax
        sahf
        jnc al_compare_max
        fstp st(3)
        fstp st(2)
        fcompp
        fnstsw ax
        sahf
        jnc al_selected
        mov edx, esi
        jmp al_selected
    al_compare_max:
        fxch st(2)
        fcom st(1)
        fnstsw ax
        sahf
        jbe al_max_upper
        mov edi, esi
        jmp al_compare_value_max
    al_max_upper:
        mov edi, edx
    al_compare_value_max:
        fxch st(2)
        fcomp dword ptr [edi]
        fnstsw ax
        sahf
        ja al_ceiling
        fstp st(1)
        fstp st(0)
        jmp al_done
    al_ceiling:
        fstp st(2)
        fcompp
        fnstsw ax
        sahf
        jbe al_selected
        mov edx, esi
    al_selected:
        mov eax, dword ptr [edx]
        mov dword ptr [esi + 10h], eax
        fld dword ptr [edx]
        jmp al_done
    al_cached:
        fld dword ptr [esi + 10h]
    al_done:
        pop edi
        pop esi
        ret 8
    }
}

__declspec(naked) bool __fastcall pressureDecayEmpty(ScoreTimedValue*, void*, float) {
    __asm {
        push 1
        push dword ptr [esp + 8]
        call advanceLive
        fldz
        fcompp
        fnstsw ax
        sahf
        sete al
        movzx eax, al
        ret 4
    }
}

std::int32_t jumpQuantum(ScoreJumpModifier* self, float dt, float interval) {
    unsigned short savedControl;
    unsigned short truncateControl;
    std::int32_t result;
    __asm {
        mov ecx, self
        fld dword ptr [ecx + 64h]
        fld dt
        faddp st(1), st(0)
        fst dword ptr [ecx + 64h]
        fld interval
        fdivp st(1), st(0)
        fnstcw savedControl
        movzx eax, savedControl
        or eax, 0c00h
        mov truncateControl, ax
        fldcw truncateControl
        fistp result
        fldcw savedControl
    }
    return result;
}

float jumpReward(ScoreJumpModifier* self, const JumpParameters* parameters, float* performance) {
    float gain;
    __asm {
        mov ecx, self
        mov edx, parameters
        fld dword ptr [ecx + 60h]
        fld dword ptr [edx]
        fmul st(0), st(1)
        fst gain
        fld dword ptr [edx + 4]
        fmulp st(2), st(0)
        fxch st(1)
        mov edx, performance
        fstp dword ptr [edx]
        fld dword ptr [ecx + 4ch]
        faddp st(1), st(0)
        fstp dword ptr [ecx + 4ch]
    }
    return gain;
}

bool jumpHudCrossing(float duration, float dt) {
    constexpr float halfSecond = 0.5f; // 008fbb5c
    unsigned char crossed = 0;
    __asm {
        fld duration
        fld halfSecond
        fcom st(1)
        fnstsw ax
        sahf
        jnc jh_not_above
        fld dt
        fsubp st(2), st(0)
        fcompp
        fnstsw ax
        sahf
        jc jh_done
        mov crossed, 1
        jmp jh_done
    jh_not_above:
        fstp st(1)
        fstp st(0)
    jh_done:
    }
    return crossed != 0;
}

bool twoWheelSpeedAbove(const NativeScoreVehicle* vehicle, float threshold) {
    unsigned char above;
    __asm {
        mov ecx, vehicle
        fld dword ptr [ecx + 168h]
        fmul st(0), st(0)
        fld dword ptr [ecx + 16ch]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fld dword ptr [ecx + 170h]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        fcomp threshold
        fnstsw ax
        sahf
        seta above
    }
    return above != 0;
}

bool twoWheelGrowReward(ScoreTwoWheelModifier* self, const TwoWheelParameters* parameters,
                       float dt, float* channels, float* performance, float* returnedGain) {
    float gain = 0.0f;
    unsigned char crossed = 0;
    __asm {
        mov ebx, self
        mov edi, parameters
        lea ecx, [ebx + 48h]
        xor edx, edx
        push 0
        push dt
        call advanceLive
        fld dword ptr [edi + 0ch]
        fcom st(1)
        fnstsw ax
        sahf
        ja tw_compare_crossing
        fld dword ptr [edi]
        fld st(2)
        fxch st(1)
        fstp gain
        fsub dt
        fcompp
        fnstsw ax
        sahf
        jc tw_credit_current
        fstp st(0)
        fld gain
        fmul dt
        fstp gain
        jmp tw_credit_ready
    tw_credit_current:
        fld gain
        fmulp st(1), st(0)
        fstp gain
    tw_credit_ready:
        mov eax, dword ptr [ebx]
        mov ecx, ebx
        call dword ptr [eax]
        fld gain
        mov edx, channels
        fst dword ptr [edx + eax * 4]
        fld dword ptr [edi + 4]
        fld dt
        fmul st(0), st(1)
        fxch st(1)
        mov edx, performance
        // 004d7cb5: performance is the constant, not C_perf * dt.
        fstp dword ptr [edx]
        fld dword ptr [ebx + 5ch]
        faddp st(1), st(0)
        fstp dword ptr [ebx + 5ch]
        fld dword ptr [ebx + 64h]
        faddp st(1), st(0)
        fstp dword ptr [ebx + 64h]
        fld dword ptr [ebx + 58h]
        fld dword ptr [edi + 0ch]
    tw_compare_crossing:
        fcom st(1)
        fnstsw ax
        sahf
        jbe tw_compare_previous
        fstp st(1)
        fstp st(0)
        jmp tw_done
    tw_compare_previous:
        fld dt
        fsubr st(0), st(2)
        fcompp
        fnstsw ax
        sahf
        jc tw_crossed
        fstp st(0)
        jmp tw_done
    tw_crossed:
        fstp dword ptr [ebx + 5ch]
        mov crossed, 1
    tw_done:
    }
    *returnedGain = gain;
    return crossed != 0;
}

void pressureImpulseValue(ScoreTimedValue* timer, float impulse, float coefficient, bool existing) {
    __asm {
        mov ecx, timer
        fld coefficient
        fmul impulse
        cmp existing, 0
        je pi_store
        fadd dword ptr [ecx + 10h]
    pi_store:
        fstp dword ptr [ecx + 10h]
    }
    clampStored(timer);
}

void pressureReward(const PressureParameters* parameters, float dt, float* frameScore, float* performance) {
    __asm {
        mov ecx, parameters
        mov edx, frameScore
        fld dword ptr [ecx]
        fld dt
        fmul st(0), st(1)
        fld dword ptr [edx]
        faddp st(2), st(0)
        fxch st(1)
        // 004d8ebc: the frame score adds C, while C * dt remains live.
        fstp dword ptr [edx]
        fld dword ptr [ecx + 4]
        fmulp st(1), st(0)
        mov edx, performance
        fadd dword ptr [edx]
        fstp dword ptr [edx]
    }
}

bool __fastcall jumpHud(std::int32_t event, ScoreHudRecord* record) { // 004d4dd4
    auto* self = static_cast<ScoreJumpModifier*>(record->context);
    if (event == 0) {
        self->hudActive = 0;
        self->accumulatedScore = 0.0f;
        return true;
    }
    if (event != 1) return true;
    if (!aboveOrdered(self->flightDuration, 0.5f)) return false; // 008fbb64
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
    if (!aboveOrdered(self->duration, 0.0f)) return false; // 008fbbbc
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
    clampStored(&timer);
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
        advanceStored(&timer, nullptr, dt, 0);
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
        advanceStored(&timer, nullptr, dt, 1);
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
    // 004f5584: player +94 -> GamePlayerCar +08. The original calculator
    // dereferences the resulting vehicle and requires a live physical car.
    auto* liveCar = base.owner->player->liveCar;
    auto* physical = liveCar ? liveCar->vehicle : nullptr;
    auto& vehicle = *physical;
    std::int32_t zeroContacts = 0;
    for (std::int32_t i = 0; i < vehicle.wheelCount; ++i) {
        if (zeroOrUnordered(vehicle.wheels[i].contact)) ++zeroContacts;
    }
    const bool eligible = zeroContacts == 2 &&
        twoWheelSpeedAbove(&vehicle, parameters.min_speed) && !game.Suppressed(base);
    if (!eligible) {
        advanceStored(&timer, nullptr, dt, 1);
        if (belowOrUnordered(timer.value, parameters.time_threshold)) {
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
    if (belowOrUnordered(impulse, parameters.min_impulse)) return;
    for (std::int32_t i = 0; i < targets.count; ++i) {
        if (targets.entries[i].targetKey == key) {
            pressureImpulseValue(&targets.entries[i].timer, impulse, parameters.imp_gain_k, true);
            return;
        }
    }
    auto at = targets.count;
    const auto required = static_cast<std::int32_t>(static_cast<std::uint32_t>(at) + 1u);
    if (required <= targets.capacity) {
        targets.count = required;
    } else {
        const auto grown = static_cast<std::int32_t>(static_cast<std::uint32_t>(targets.capacity) + 8u);
        const auto requested = required > grown ? required : grown;
        auto* allocator = targets.allocator;
        auto* oldEntries = targets.entries;
        const auto lowByte = static_cast<std::uint8_t>(allocator->methods->hasCapacity(
            allocator, oldEntries, static_cast<std::uint32_t>(requested) * sizeof(ScorePressureEntry)));
        const auto bytes = allocator->methods->blockSize(allocator, oldEntries);
        if (lowByte) {
            targets.capacity = bytes / sizeof(ScorePressureEntry);
            // 004d8c38..8c59 writes the nonzero low byte as the entries pointer.
            // Its reachability is an allocator question, not permission to use realloc.
            targets.entries = reinterpret_cast<ScorePressureEntry*>(static_cast<std::uintptr_t>(lowByte));
            targets.count = required;
        } else {
            at = lrc_score_host::insertArray(reinterpret_cast<void**>(&targets.entries),
                &targets.capacity, &targets.count, allocator, targets.count, 1,
                sizeof(ScorePressureEntry), nullptr, 8);
        }
    }
    // The original skips timer construction for a negative fallback index,
    // but still performs the subsequent key/value writes at that index.
    const auto entryAddress = reinterpret_cast<std::uintptr_t>(targets.entries) +
        static_cast<std::uint32_t>(at) * static_cast<std::uint32_t>(sizeof(ScorePressureEntry));
    auto* entry = reinterpret_cast<ScorePressureEntry*>(entryAddress);
    if (at >= 0 && entry) {
        entry->timer.lower = 0.0f;
        entry->timer.upper = parameters.time_maxlimit;
        entry->timer.grow = 1.0f;
        entry->timer.fall = parameters.time_fallspeed;
        entry->timer.value = 0.0f;
    }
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
        if (!belowOrUnordered(entry.timer.value, parameters.time_threshold) && !game.Suppressed(base)) {
            pressureReward(&parameters, dt, &frameScore, performance);
            if (ModifierIsLocal(base) && !hudActive) {
                hudActive = 1;
                game.ShowTrick(base, 1, frameScore, -1, &pressureHud, this);
            }
        }
        if (pressureDecayEmpty(&entry.timer, nullptr, dt)) {
            const auto remaining = targets.count - i - 1;
            if (remaining > 0) std::memmove(&targets.entries[i], &targets.entries[i + 1],
                static_cast<std::size_t>(remaining) * sizeof(ScorePressureEntry));
            --targets.count;
        }
    }
    accumulatedScore = sum32(frameScore, accumulatedScore);
    const auto channel = base.methods->channel(&base);
    channels[channel] = sum32(frameScore, channels[channel]);
    ModifierIsLocal(base);
    if (targets.count == 0) accumulatedScore = 0.0f;
}

ScoreModifier* CreateJumpModifier(NativeScoreModifierOwner* owner) { return createTimed<ScoreJumpModifier>(owner); }
ScoreModifier* CreateTwoWheelModifier(NativeScoreModifierOwner* owner) { return createTimed<ScoreTwoWheelModifier>(owner); }
ScoreModifier* CreatePressureModifier(NativeScoreModifierOwner* owner) { return createTimed<ScorePressureModifier>(owner); }

}
