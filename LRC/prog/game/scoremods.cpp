#include "scoremods.h"
#include <cstdio>
#include <cstring>
#include <exception>

extern "C" int __cdecl _purecall();

namespace {
std::int32_t __fastcall pureChannel(const ScoreModifier*, void*) { _purecall(); std::terminate(); }
const char* __fastcall pureName(const ScoreModifier*, void*) { _purecall(); std::terminate(); }
float __fastcall pureCalculate(ScoreModifier*, void*, float, float*) { _purecall(); std::terminate(); }
void __fastcall resetBase(ScoreModifier*, void*) {} // 00453994
void __fastcall destroyBase(ScoreModifier* self, void*, std::uint32_t flags) { self->destroyBase(flags); }
void __fastcall genericChannels(ScoreModifier* self, void*, float dt, float* scores, float* perf) {
    self->calculateDefaultChannels(dt, scores, perf);
}
const ScoreModifierMethods baseMethods{
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&pureChannel),
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroyBase),
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&pureName),
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetBase),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&pureCalculate),
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&genericChannels),
};
}

const ScoreModifierMethods* ScoreModifier::BaseMethods() noexcept { return &baseMethods; }

void ScoreModifier::destroyBase(std::uint32_t flags) {
    methods = BaseMethods();
    if (flags & 1u) lrc_score_host::releaseAnyMemory(this);
}

void ScoreModifier::initializeCommon(const ScoreModifierMethods* table,
                                    NativeScoreModifierOwner* car) noexcept {
    methods = table;
    owner = car;
    for (auto& coefficient : raceModeCoefficients) coefficient = 1.0f;
    countField = 0;
    earnedScore = 0.0f;
    hudTrickId = 0;
    specialRace = 0;
}

void ScoreModifier::calculateDefaultChannels(float dt, float* channels, float* performance) {
    channels[0] = channels[1] = channels[2] = 0.0f;
    *performance = 0.0f;
    const float score = methods->calculateSingle(this, dt, performance);
    channels[methods->channel(this)] = score;
}

void ScoreCombo::reset() noexcept {
    level[0] = level[1] = level[2] = 0.0f;
    remaining[0] = remaining[1] = remaining[2] = 0.0f;
}

bool ScoreCombo::isActive(std::int32_t channel, const lrc::game::ComboParameters& params) const {
    // These positive predicates also preserve the two original unordered
    // x87 comparisons: neither a NaN level nor a NaN duration activates it.
    return level[channel] >= params.activate_level || remaining[channel] > 0.0f;
}

namespace {
void decayChannel(float* level, float* remaining, float dt, float fall,
                  float activate, float duration, std::int32_t first) {
    const float old = *level;
    __asm {
        fld fall
        fchs
        fmul dt
        fadd old
        fldz
        fcom st(1)
        fnstsw ax
        sahf
        jnc clampLevel
        cmp first, 0
        jne retainLevel
        // Channels 1/2 use an ordered positive comparison; channel 0's
        // native JC also retains an unordered result.
        fld st(1)
        fcom st(1)
        fnstsw ax
        sahf
        fstp st(0)
        jp clampLevel
        jmp retainLevel
    clampLevel:
        fst st(1)
    retainLevel:
        fxch st(1)
        mov ecx, level
        fst dword ptr [ecx]
        fld activate
        fld old
        fcomp st(1)
        fnstsw ax
        sahf
        jc decayDuration
        fxch st(1)
        fcom st(1)
        fnstsw ax
        sahf
        jnc decayDuration
        mov ecx, remaining
        mov eax, duration
        mov dword ptr [ecx], eax
        fstp st(0)
        fstp st(0)
        fstp st(0)
        jmp finished
    decayDuration:
        fstp st(0)
        fstp st(0)
        fstp st(0)
        mov ecx, remaining
        fld dword ptr [ecx]
        fsub dt
        fldz
        fcom st(1)
        fnstsw ax
        sahf
        jnc clampDuration
        jp clampDuration
        jmp retainDuration
    clampDuration:
        fst st(1)
    retainDuration:
        fxch st(1)
        fstp dword ptr [ecx]
        fstp st(0)
    finished:
    }
}
}

void ScoreCombo::decay(float dt, const lrc::game::ComboParameters& params) {
    for (std::int32_t channel = 0; channel < 3; ++channel)
        decayChannel(level + channel, remaining + channel, dt, params.c_fall,
                     params.activate_level, params.duration, channel == 0);
}

ScoreMods* ScoreMods::initialize(NativeScoreModifierOwner* game,
                                NativeScoreAllocator* defaultAllocator) {
    owner = game;
    modifiers.initialize(defaultAllocator);
    combo.reset();
    accumulated.initialize(lrc_score_host::scoreAllocator);
    return this;
}

void ScoreMods::clear() {
    for (std::int32_t index = 0; index < modifiers.count; ++index) {
        auto* modifier = modifiers.entries[index];
        if (modifier) modifier->methods->destroy(modifier, 1);
    }
    modifiers.release();
    accumulated.release();
}

void ScoreMods::release() {
    clear();
    // The native destructor repeats these guarded releases after clear,
    // including in its unwind map. Both pointers have already been nulled.
    accumulated.release();
    modifiers.release();
}

ScoreModifier* ScoreMods::find(const char* name) const {
    for (std::int32_t index = 0; index < modifiers.count; ++index) {
        auto* modifier = modifiers.entries[index];
        if (_stricmp(modifier->methods->name(modifier), name) == 0) return modifier;
    }
    return nullptr;
}

void ScoreMods::resetModifiers() {
    for (std::int32_t index = 0; index < modifiers.count; ++index) {
        auto* modifier = modifiers.entries[index];
        modifier->methods->reset(modifier);
    }
}

void ScoreMods::appendModifier(ScoreModifier* modifier, lrc::foundation::IniReader& reader) {
    modifiers.append(modifier);
    if (!reader.SelectSection(modifier->methods->name(modifier))) return;
    const auto* coefficients = reader.GetString("race_mode_coef");
    std::int32_t offset = 0;
    for (auto& coefficient : modifier->raceModeCoefficients) {
        coefficient = 1.0f;
        if (!coefficients) continue;
        std::int32_t consumed = 0;
        if (std::sscanf(coefficients + offset, "%f%n", &coefficient, &consumed) < 1)
            coefficients = nullptr;
        else
            offset += consumed + 1;
    }
}
