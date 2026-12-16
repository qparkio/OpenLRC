#include "ScoreContactModifiers.h"
#include "ScoreGameplayContext.h"
#include <cstring>

namespace {
std::int32_t __fastcall aggressive(const ScoreModifier*, void*) { return 1; }
const char* __fastcall knockdownName(const ScoreModifier*, void*) { return lrc_score_names::knockdown; }
const char* __fastcall damageName(const ScoreModifier*, void*) { return lrc_score_names::damage; }
const char* __fastcall knockoutName(const ScoreModifier*, void*) { return lrc_score_names::knockout; }
void __fastcall noReset(ScoreModifier*, void*) {}
void __fastcall damageReset(ScoreModifier* self, void*) { reinterpret_cast<ScoreDamageModifier*>(self)->reset(); }
void __fastcall destroyKnockdown(ScoreModifier* self, void*, std::uint32_t flags) {
    reinterpret_cast<ScoreKnockdownModifier*>(self)->destroy(flags);
}
void __fastcall destroyDamage(ScoreModifier* self, void*, std::uint32_t flags) {
    reinterpret_cast<ScoreDamageModifier*>(self)->destroy(flags);
}
void __fastcall destroyKnockout(ScoreModifier* self, void*, std::uint32_t flags) {
    reinterpret_cast<ScoreKnockoutModifier*>(self)->destroy(flags);
}
float __fastcall calculateKnockdown(ScoreModifier* self, void*, float dt, float* perf) {
    return reinterpret_cast<ScoreKnockdownModifier*>(self)->calculate(dt, perf);
}
float __fastcall calculateDamage(ScoreModifier* self, void*, float dt, float* perf) {
    return reinterpret_cast<ScoreDamageModifier*>(self)->calculate(dt, perf);
}
float __fastcall calculateKnockout(ScoreModifier* self, void*, float dt, float* perf) {
    return reinterpret_cast<ScoreKnockoutModifier*>(self)->calculate(dt, perf);
}
void __fastcall genericChannels(ScoreModifier* self, void*, float dt, float* scores, float* perf) {
    self->calculateDefaultChannels(dt, scores, perf);
}
#define CONTACT_METHODS(destroyFn, nameFn, resetFn, calculateFn) \
    reinterpret_cast<decltype(ScoreModifierMethods::channel)>(&aggressive), \
    reinterpret_cast<decltype(ScoreModifierMethods::destroy)>(&destroyFn), \
    reinterpret_cast<decltype(ScoreModifierMethods::name)>(&nameFn), \
    reinterpret_cast<decltype(ScoreModifierMethods::reset)>(&resetFn), \
    reinterpret_cast<decltype(ScoreModifierMethods::calculateSingle)>(&calculateFn), \
    reinterpret_cast<decltype(ScoreModifierMethods::calculateChannels)>(&genericChannels)
const ScoreModifierMethods knockdownMethods{CONTACT_METHODS(destroyKnockdown, knockdownName, noReset, calculateKnockdown)};
const ScoreModifierMethods damageMethods{CONTACT_METHODS(destroyDamage, damageName, damageReset, calculateDamage)};
const ScoreModifierMethods knockoutMethods{CONTACT_METHODS(destroyKnockout, knockoutName, noReset, calculateKnockout)};
#undef CONTACT_METHODS

void increment32(std::int32_t& value) {
    const auto bits = static_cast<std::uint32_t>(value) + 1u;
    std::memcpy(&value, &bits, sizeof(value));
}

float add32(float a, float b) {
    float value;
    __asm {
        fld a
        fadd b
        fstp value
    }
    return value;
}

bool ageAndCompare(float* age, float dt, float maximum) {
    unsigned char above;
    __asm {
        mov edx, age
        fld dword ptr [edx]
        fadd dt
        fst dword ptr [edx]
        fcomp maximum
        fnstsw ax
        sahf
        seta above
    }
    return above != 0;
}

void countGain(std::int32_t count, float coefficient, float perfCoefficient,
               float* score, float* performance, float* accumulated) {
    __asm {
        fild count
        fld coefficient
        fmul st(0), st(1)
        mov edx, score
        fst dword ptr [edx]
        mov edx, accumulated
        test edx, edx
        jz discardScore
        fld dword ptr [edx]
        faddp st(1), st(0)
        fstp dword ptr [edx]
        jmp addPerformance
    discardScore:
        fstp st(0)
    addPerformance:
        fld perfCoefficient
        fmulp st(1), st(0)
        mov edx, performance
        fstp dword ptr [edx]
    }
}

void addDamageGain(float coefficient, float perfCoefficient, float* score, float* perf) {
    __asm {
        fld coefficient
        mov edx, score
        fld dword ptr [edx]
        fadd st(0), st(1)
        fstp dword ptr [edx]
        fld perfCoefficient
        fmulp st(1), st(0)
        mov edx, perf
        fadd dword ptr [edx]
        fstp dword ptr [edx]
    }
}

bool zeroBelowOrUnordered(float value) {
    unsigned char positive;
    __asm {
        fldz
        fcomp value
        fnstsw ax
        sahf
        setb positive
    }
    return positive != 0;
}

bool impulseEnough(const NativeScoreVector* impulse, float minimum, bool ownCollision) {
    unsigned char result;
    __asm {
        mov edx, impulse
        fld dword ptr [edx]
        fmul st(0), st(0)
        fld dword ptr [edx + 4]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fld dword ptr [edx + 8]
        fmul st(0), st(0)
        faddp st(1), st(0)
        cmp ownCollision, 0
        je compareSquared
        fsqrt
        fcomp minimum
        fnstsw ax
        sahf
        setae result
        jmp finished
    compareSquared:
        fld minimum
        fmul st(0), st(0)
        fcompp
        fnstsw ax
        sahf
        setbe result
    finished:
    }
    return result != 0;
}

NativeScoreVehicle* playerVehicle(NativeScorePlayer* player) {
    return player->liveCar ? player->liveCar->vehicle : nullptr; // 004f5584
}

bool __fastcall knockdownHud(std::int32_t event, ScoreHudRecord* record) {
    auto* self = static_cast<ScoreKnockdownModifier*>(record->context);
    if (event == 0) {
        self->displayCount = 0;
        self->accumulatedScore = 0.0f;
        self->hudActive = 0;
        return true;
    }
    if (event != 1) return true;
    if (self->hits.count == 0) return false;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    record->score = lrc::game::ModifierDisplayScore(self->base, 1, self->accumulatedScore,
                                                 game.races, game.parameters);
    record->count = self->displayCount;
    return true;
}

template<class T>
ScoreModifier* construct(NativeScoreModifierOwner* owner) {
    auto* allocator = lrc_score_host::scoreAllocator;
    auto* self = static_cast<T*>(allocator->methods->allocate(allocator, sizeof(T)));
    if (!self) return nullptr;
    try { self->initialize(owner); }
    catch (...) { self->destroy(1); throw; }
    return &self->base;
}
}

void ScoreKnockdownModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&knockdownMethods, owner);
    hits.initialize(lrc_score_host::scoreAllocator);
    pendingHits = displayCount = 0;
    accumulatedScore = 0.0f;
    hudActive = 0;
    lrc::game::ScoreGameplayContext::Required().InitializePresentation(base, "knockdown");
}

void ScoreKnockdownModifier::destroy(std::uint32_t flags) {
    if (hits.entries) hits.allocator->methods->release(hits.allocator, hits.entries);
    base.destroyBase(flags);
}

void ScoreKnockdownModifier::onImpulse(std::uintptr_t key, float impulse) {
    auto& game = lrc::game::ScoreGameplayContext::Required();
    if (!(impulse >= game.parameters.knockdown.min_impulse) || game.Suppressed(base)) return;
    for (std::int32_t i = 0; i < hits.count; ++i) {
        if (hits.entries[i].key == key) {
            hits.entries[i].age = 0.0f;
            return;
        }
    }
    hits.append({key, 0.0f});
    increment32(pendingHits);
    increment32(displayCount);
    increment32(base.countField);
}

float ScoreKnockdownModifier::calculate(float dt, float* perf) {
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& params = game.parameters.knockdown;
    float score = 0.0f;
    *perf = 0.0f;
    if (pendingHits != 0) {
        if (!game.Suppressed(base))
            countGain(pendingHits, params.C, params.C_perf, &score, perf, &accumulatedScore);
        pendingHits = 0;
        if (lrc::game::ModifierIsLocal(base) && !hudActive) {
            game.ShowTrick(base, 1, accumulatedScore, displayCount, &knockdownHud, this);
            hudActive = 1;
        }
        lrc::game::ModifierIsLocal(base); // native unused result
        game.RecordTrick(base, 4);
    }
    for (std::int32_t i = hits.count - 1; i >= 0; --i) {
        auto& age = hits.entries[i].age;
        age = add32(age, dt); // Knockdown compares the stored age, unlike Knockout.
        if (age > params.hit_timeout) hits.erase(i);
    }
    return score;
}

void ScoreDamageModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&damageMethods, owner);
    targets.initialize(lrc_score_host::scoreAllocator);
    accumulatedDamage = 0.0f;
    const auto requested = lrc_score_players::getActivePlayerCount() - 1;
    targets.appendUninitialized(requested);
    std::int32_t at = 0;
    for (std::int32_t i = 0; i < lrc_score_players::getActivePlayerCount(); ++i) {
        auto* player = lrc_score_players::getActivePlayer(i);
        if (player != base.owner->player) targets.entries[at++] = {player, 0.0f};
    }
    auto& game = lrc::game::ScoreGameplayContext::Required();
    base.hudTrickId = game.scripts.ResolveHudTrickId("damage");
    criticalHudId = game.scripts.ResolveHudTrickId("critical_damage");
    game.InitializeToken(base, "damage2");
}

void ScoreDamageModifier::destroy(std::uint32_t flags) {
    if (targets.entries) targets.allocator->methods->release(targets.allocator, targets.entries);
    base.destroyBase(flags);
}

void ScoreDamageModifier::reset() {
    for (std::int32_t i = 0; i < targets.count; ++i) targets.entries[i].pendingDamage = 0.0f;
}

void ScoreDamageModifier::onDamage(NativeScoreVehicle* vehicle, float damage,
                                   std::uint32_t /*unusedWord*/) {
    auto& game = lrc::game::ScoreGameplayContext::Required();
    if (game.Suppressed(base)) return;
    for (std::int32_t i = 0; i < targets.count; ++i) {
        auto& record = targets.entries[i];
        if (playerVehicle(record.player) == vehicle) {
            record.pendingDamage = add32(record.pendingDamage, damage);
            break;
        }
    }
    accumulatedDamage = add32(accumulatedDamage, damage);
}

float ScoreDamageModifier::calculate(float, float* perf) {
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& params = game.parameters.damage2;
    float score = 0.0f;
    *perf = 0.0f;
    for (std::int32_t i = 0; i < targets.count; ++i) {
        auto& record = targets.entries[i];
        std::int32_t tier = -1;
        if (zeroBelowOrUnordered(record.pendingDamage)) {
            lrc::game::ModifierIsLocal(base); // unused call precedes tier selection
            for (tier = 2; tier >= 0; --tier)
                if (record.pendingDamage > params.damage_level[tier]) break;
        }
        if (tier >= 0) {
            const float gain = params.C_damage_score[tier];
            addDamageGain(gain, params.C_perf, &score, perf);
            increment32(base.countField);
            game.RecordTrick(base, 16);
            if (lrc::game::ModifierIsLocal(base)) {
                const float displayed = lrc::game::ModifierDisplayScore(base, 1, gain,
                                                                       game.races, game.parameters);
                game.hud.append(game.scripts, tier == 2 ? criticalHudId : base.hudTrickId,
                                displayed, -1, nullptr, nullptr);
            }
            if (tier == 2 && params.reset_opp_on_max_damage) {
                auto* target = playerVehicle(record.player);
                if (game.collisions.NetworkActive()) {
                    if (target->gameOwner->player == lrc_score_players::getLocalPlayer())
                        game.collisions.NetworkReset(target->gameOwner->player->networkId,
                                                     base.owner->player->networkId);
                } else {
                    auto* attacker = base.owner->vehicle;
                    attacker->methods->command(attacker, 0x10000001u);
                    game.collisions.ResetVehicle(target, attacker);
                }
                auto* knockout = base.owner->modifiers->find("knockout");
                if (knockout)
                    reinterpret_cast<ScoreKnockoutModifier*>(knockout)->removeFirstCandidate(target);
            }
        }
        record.pendingDamage = 0.0f;
    }
    return score;
}

void ScoreKnockoutModifier::initialize(NativeScoreModifierOwner* owner) {
    base.initializeCommon(&knockoutMethods, owner);
    candidates.initialize(lrc_score_host::scoreAllocator);
    pendingKnockouts = 0;
    // +4c is deliberately left as allocated memory until the first update.
    lrc::game::ScoreGameplayContext::Required().InitializePresentation(base, "knockout");
}

void ScoreKnockoutModifier::destroy(std::uint32_t flags) {
    if (candidates.entries) candidates.allocator->methods->release(candidates.allocator, candidates.entries);
    base.destroyBase(flags);
}

void ScoreKnockoutModifier::onCollision(NativeScoreVehicle* a, NativeScoreVehicle* b,
                                       const NativeScoreVector* impulse) {
    if (static_cast<std::uint8_t>(a->methods->command(a, 0x10000001u)) != 0)
        b->methods->command(b, 0x10000001u);
    if (a->resetting || b->resetting) return;
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto minimum = game.parameters.knockout.min_impulse;
    if (a->collisionOwner == base.owner) {
        if (!impulseEnough(impulse, minimum, true)) return;
        const auto key = reinterpret_cast<std::uintptr_t>(b);
        for (std::int32_t i = 0; i < candidates.count; ++i) {
            if (candidates.entries[i].key == key) {
                candidates.entries[i].age = 0.0f;
                return;
            }
        }
        candidates.append({key, 0.0f});
    } else if (b->collisionOwner != base.owner && impulseEnough(impulse, minimum, false)) {
        for (std::int32_t i = 0; i < candidates.count; ++i) {
            const auto key = candidates.entries[i].key;
            if (key == reinterpret_cast<std::uintptr_t>(a) || key == reinterpret_cast<std::uintptr_t>(b)) {
                candidates.erase(i--);
                if (game.parameters.knockout.debug) lrc::game::ModifierIsLocal(base);
            }
        }
    }
}

void ScoreKnockoutModifier::removeFirstCandidate(NativeScoreVehicle* vehicle) {
    const auto key = reinterpret_cast<std::uintptr_t>(vehicle);
    for (std::int32_t i = 0; i < candidates.count; ++i)
        if (candidates.entries[i].key == key) { candidates.erase(i); break; }
}

void ScoreKnockoutModifier::onVehicleReset(NativeScoreVehicle* vehicle) {
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& text = vehicle->gameOwner->player->name;
    const char* playerName = text.characters && text.count > 0 ? text.characters : "";
    if (game.parameters.knockout.debug && lrc::game::ModifierIsLocal(base))
        game.AddFormattedDebug(64, "queried '%s' reset", playerName);
    const auto key = reinterpret_cast<std::uintptr_t>(vehicle);
    for (std::int32_t i = 0; i < candidates.count; ++i) {
        if (candidates.entries[i].key == key) {
            if (game.parameters.knockout.debug && lrc::game::ModifierIsLocal(base))
                game.AddFormattedDebug(32, "'%s' reset", playerName);
            increment32(pendingKnockouts);
            candidates.erase(i--);
        }
    }
}

float ScoreKnockoutModifier::calculate(float dt, float* perf) {
    auto& game = lrc::game::ScoreGameplayContext::Required();
    const auto& params = game.parameters.knockout;
    __asm {
        mov edx, this
        fld dt
        fld dword ptr [edx + 4ch]
        fadd st(0), st(1)
        fstp dword ptr [edx + 4ch]
        fstp st(0)
    }
    *perf = 0.0f;
    for (std::int32_t i = 0; i < candidates.count; ++i)
        if (ageAndCompare(&candidates.entries[i].age, dt, params.knockout_time)) candidates.erase(i--);
    if (pendingKnockouts == 0) return 0.0f;
    float score = 0.0f;
    if (!game.Suppressed(base)) {
        countGain(pendingKnockouts, params.C, params.C_perf, &score, perf, nullptr);
        for (std::int32_t i = 0; i < pendingKnockouts; ++i) {
            increment32(base.owner->knockoutCount);
            increment32(base.countField);
        }
        if (lrc::game::ModifierIsLocal(base))
            game.ShowTrick(base, 1, score, pendingKnockouts > 1 ? pendingKnockouts : -1);
        game.RecordTrick(base, 5);
    }
    multiEventDuration = 0.0f;
    pendingKnockouts = 0;
    return score;
}

ScoreModifier* CreateKnockdownModifier(NativeScoreModifierOwner* owner) { return construct<ScoreKnockdownModifier>(owner); }
ScoreModifier* CreateDamageModifier(NativeScoreModifierOwner* owner) { return construct<ScoreDamageModifier>(owner); }
ScoreModifier* CreateKnockoutModifier(NativeScoreModifierOwner* owner) { return construct<ScoreKnockoutModifier>(owner); }
