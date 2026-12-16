#include "ScoreContactEvents.h"
#include "scoremods.h"
#include "ScoreModifierNames.h"
#include "ScoreAccuracyModifier.h"
#include "ScoreCleanTurnModifier.h"
#include "ScoreCleanLandingModifier.h"
#include "ScoreContactModifiers.h"
#include "ScoreTimedModifiers.h"
#include "ScoreRotationModifiers.h"
#include "ScoreRaceInteractionModifiers.h"
#include <cstring>
#include <stdexcept>

namespace {

void addVector(NativeScoreVector* destination, const NativeScoreVector* source) {
    // 004d0232..004d0249 / 004d0289..004d02ba load each input component
    // before FADD of the accumulated float and store each result immediately.
    __asm {
        mov edx, destination
        mov ecx, source
        fld dword ptr [ecx]
        fadd dword ptr [edx]
        fstp dword ptr [edx]
        fld dword ptr [ecx + 4]
        fadd dword ptr [edx + 4]
        fstp dword ptr [edx + 4]
        fld dword ptr [ecx + 8]
        fadd dword ptr [edx + 8]
        fstp dword ptr [edx + 8]
    }
}

} // namespace

namespace lrc::game {
namespace { ScoreContactServices* activeContactServices = nullptr; }

ScoreContactServices::ScoreContactServices(NativeScoreContactState*& state, float& scale,
    NativeScoreVehicle*& selected, NativeScoreImpactSound* (&sounds)[3]) noexcept
    : state_(state), impulseScale_(scale), selectedVehicle_(selected), impactSounds_(sounds) {}

ScoreContactServices::~ScoreContactServices() { Deactivate(); }

void ScoreContactServices::Activate() {
    if (activeContactServices && activeContactServices != this)
        throw std::logic_error("LRC contact services already active");
    activeContactServices = this;
}
void ScoreContactServices::Deactivate() noexcept {
    if (activeContactServices == this) activeContactServices = nullptr;
}
ScoreContactServices& ScoreContactServices::Required() {
    if (!activeContactServices)
        throw std::logic_error("LRC contact state/audio owners have not been connected");
    return *activeContactServices;
}
std::int32_t ScoreContactServices::CurrentState() const {
    return state_->methods->currentState(state_);
}
float ScoreContactServices::ImpulseScale() const {
    const float* value = &impulseScale_;
    float result;
    __asm {
        mov ecx, value
        fld dword ptr [ecx]
        fstp result
    }
    return result;
}
void ScoreContactServices::PlayImpactSound(NativeScoreVehicle* vehicle,
                                         std::int32_t tier, float intensity) {
    // 0049d148: fastcall physical vehicle in ECX, signed tier in EDX,
    // float on the stack, RET4. Selected vehicle and sounds are live references.
    if (vehicle != selectedVehicle_ || tier < 0 || tier >= 3) return;
    auto* sound = impactSounds_[tier];
    if (!sound) return;
    sound->methods->setIntensity(sound, intensity);
    // Original code reloads the sound array after each virtual call.
    sound = impactSounds_[tier];
    sound->methods->reset(sound);
    sound = impactSounds_[tier];
    sound->methods->play(sound, 1, 0);
}

} // namespace lrc::game

void ScoreContactEvents::initialize() {
    primary.initialize(lrc_score_host::scoreAllocator);
    secondary.initialize(lrc_score_host::scoreAllocator);
    filtered.x = filtered.y = filtered.z = 0.0f;
    total.x = total.y = total.z = 0.0f;
    // Native constructor ends at +34. Cached fields +38..50 stay unassigned.
}

void ScoreContactEvents::destroy() {
    // 004cf8ee..004cf918 frees the secondary table first, then primary.
    // Table::release would add null/count/capacity stores absent here.
    if (secondary.entries)
        secondary.allocator->methods->release(secondary.allocator, secondary.entries);
    if (primary.entries)
        primary.allocator->methods->release(primary.allocator, primary.entries);
}

void ScoreContactEvents::clear() {
    for (std::int32_t at = 0; at < primary.count; ++at) {
        auto& record = primary.entries[at];
        record.first.x = record.first.y = record.first.z = 0.0f;
        record.second.x = record.second.y = record.second.z = 0.0f;
    }
    // 004cf993 uses one live zero loaded from 008fba18 for all secondary
    // record and aggregate stores. The zero is exact; keys/counts are retained.
    for (std::int32_t at = 0; at < secondary.count; ++at) {
        auto& record = secondary.entries[at];
        record.first.x = record.first.y = record.first.z = 0.0f;
        record.second.x = record.second.y = record.second.z = 0.0f;
    }
    filtered.x = filtered.y = filtered.z = 0.0f;
    total.x = total.y = total.z = 0.0f;
}

void ScoreContactEvents::accumulate(NativeScoreVehicle* vehicle,
                                  const NativeScoreVector* first,
                                  const NativeScoreVector* second) {
    // 004d010a..004d011c consumes only the command result's low byte.
    auto& records = static_cast<std::uint8_t>(vehicle->methods->command(vehicle, 0x10000000u))
        ? primary : secondary;
    for (std::int32_t at = 0; at < records.count; ++at) {
        if (records.entries[at].vehicle != vehicle) continue;
        addVector(&records.entries[at].first, first);
        // The native sequence rereads the table pointer before the second sum.
        addVector(&records.entries[at].second, second);
        return;
    }
    const auto at = records.appendUninitialized(1);
    records.entries[at].vehicle = vehicle;
    std::memcpy(&records.entries[at].first, first, sizeof(*first));
    std::memcpy(&records.entries[at].second, second, sizeof(*second));
}

void ScoreContactEvents::accumulateAmbient(const NativeScoreVector* value, std::uint8_t flag) {
    if (!flag) addVector(&filtered, value);
    addVector(&total, value);
}

void ScoreContactEvents::bind(ScoreMods* manager) {
    primary.count = 0;
    secondary.count = 0;
    modifiers = manager;
    accuracy = nullptr;
    cleanTurn = nullptr;
    pressure = nullptr;
    knockdown = nullptr;
    knockout = nullptr;
    cleanLanding = nullptr;
    // 004d25ec resolves these six in order by case-insensitive contents.
    accuracy = reinterpret_cast<ScoreAccuracyModifier*>(modifiers->find(lrc_score_names::accuracy));
    cleanTurn = reinterpret_cast<ScoreCleanTurnModifier*>(modifiers->find(lrc_score_names::cleanTurn));
    pressure = reinterpret_cast<lrc::game::ScorePressureModifier*>(modifiers->find(lrc_score_names::pressure));
    knockdown = reinterpret_cast<ScoreKnockdownModifier*>(modifiers->find(lrc_score_names::knockdown));
    knockout = reinterpret_cast<ScoreKnockoutModifier*>(modifiers->find(lrc_score_names::knockout));
    cleanLanding = reinterpret_cast<ScoreCleanLandingModifier*>(modifiers->find(lrc_score_names::cleanLanding));
}

void DispatchScoreDamage(ScoreMods& manager, float damage, std::uint32_t unused) {
    for (std::int32_t at = 0; at < manager.modifiers.count; ++at) {
        auto* modifier = manager.modifiers.entries[at];
        const auto* name = modifier->methods->name(modifier);
        // 004d1e67/6f/77 compare POINTERS, not string contents or type IDs.
        if (name == lrc_score_names::accuracy)
            reinterpret_cast<ScoreAccuracyModifier*>(manager.modifiers.entries[at])->onDamage(damage, unused);
        else if (name == lrc_score_names::cleanTurn)
            reinterpret_cast<ScoreCleanTurnModifier*>(manager.modifiers.entries[at])->onDamage(damage, 0.0f);
        else if (name == lrc_score_names::policeturn)
            reinterpret_cast<ScorePoliceTurnModifier*>(manager.modifiers.entries[at])->onDamage(damage);
    }
}

void AccumulateVehicleScoreContact(NativeScoreVehicle* owner, NativeScoreVehicle* other,
                                   const NativeScoreVector* first, const NativeScoreVector* second) {
    auto* events = owner->contacts;
    if (events) events->accumulate(other, first, second);
}

namespace {

bool nonzeroVector(const NativeScoreVector* vector) {
    // FCOM/JZ regards unordered as equal. A vector containing only zero/NaN
    // components is therefore absent here, unlike ordinary C++ != zero.
    unsigned char present = 0;
    __asm {
        mov edx, vector
        fldz // 008fba1c
        fld dword ptr [edx]
        fcom st(1)
        fnstsw ax
        sahf
        jne contactVectorPresent
        fxch st(1)
        fcom dword ptr [edx + 4]
        fnstsw ax
        sahf
        fxch st(1)
        jne contactVectorPresent
        fxch st(1)
        fcom dword ptr [edx + 8]
        fnstsw ax
        sahf
        fxch st(1)
        je contactVectorFinished
    contactVectorPresent:
        mov present, 1
    contactVectorFinished:
        fstp st(0)
        fstp st(0)
    }
    return present != 0;
}

bool orderedAbove(float first, float second) {
    unsigned char result;
    __asm {
        fld first
        fcomp second
        fnstsw ax
        sahf
        seta result
    }
    return result != 0;
}

float vectorNorm32(const NativeScoreVector* vector) {
    float result;
    __asm {
        mov edx, vector
        fld dword ptr [edx]
        fmul st(0), st(0)
        fld dword ptr [edx + 4]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fld dword ptr [edx + 8]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        fstp result
    }
    return result;
}

float scaledVectorNorm32(const NativeScoreVector* vector, float scale) {
    // 004cfd1e..004cfd44 multiplies the still-live FSQRT result by scale;
    // rounding the norm before that multiplication would change this branch.
    float result;
    __asm {
        mov edx, vector
        fld dword ptr [edx]
        fmul st(0), st(0)
        fld dword ptr [edx + 4]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fld dword ptr [edx + 8]
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        fmul scale
        fstp result
    }
    return result;
}

float multiply32(float first, float second) {
    float result;
    __asm {
        fld first
        fmul second
        fstp result
    }
    return result;
}

void scaledVector(const NativeScoreVector* vector, float scale, NativeScoreVector* output) {
    // 004cfceb..004cfd0d preserves the original three live products and
    // their X/Y/Z FSTP order before Accuracy receives the native Point3.
    __asm {
        mov edx, vector
        mov ecx, output
        fld dword ptr [edx]
        fld scale
        fmul st(1), st(0)
        fld dword ptr [edx + 4]
        fmul st(0), st(1)
        fld dword ptr [edx + 8]
        fmulp st(2), st(0)
        fxch st(2)
        fstp dword ptr [ecx]
        fxch st(1)
        fstp dword ptr [ecx + 4]
        fstp dword ptr [ecx + 8]
    }
}

bool primaryPressureImpulse(const NativeScoreVector* first, NativeScoreVehicle* other,
                            NativeScoreVehicle* self, lrc::game::ScorePressureModifier* pressure,
                            float* impulse) {
    constexpr float minimumDot = -0.5f; // 008fba20
    constexpr float minimumLength = 9.999999747378752e-05f; // 008fba24, 17b7d138
    unsigned char accepted = 0;
    __asm {
        mov esi, first
        // 004cfad0 plus004d0069: keep the original first X live through
        // both the nonzero test and the full seven-value pressure gate.
        fldz
        fld dword ptr [esi]
        fcom st(1)
        fnstsw ax
        sahf
        jne contactFirstPresent
        fxch st(1)
        fcom dword ptr [esi + 4]
        fnstsw ax
        sahf
        fxch st(1)
        jne contactFirstPresent
        fxch st(1)
        fcom dword ptr [esi + 8]
        fnstsw ax
        sahf
        fxch st(1)
        jne contactFirstPresent
        fstp st(0)
        fstp st(0)
        jmp contactPressureFinished
    contactFirstPresent:
        fstp st(1)
        mov edx, other
        mov ecx, dword ptr [edx + 0x794]
        mov eax, self
        fld dword ptr [ecx + 0x20]
        fld dword ptr [ecx + 0x24]
        fld dword ptr [ecx + 0x28]
        fld dword ptr [edx + 0x180]
        fsub dword ptr [eax + 0x180]
        fld dword ptr [edx + 0x184]
        fsub dword ptr [eax + 0x184]
        fld dword ptr [edx + 0x188]
        fsub dword ptr [eax + 0x188]
        // Native null tests are AFTER these reads (004cfb30..004cfb45).
        // The real vehicle/contact owners are required; no early safe fallback.
        cmp pressure, 0
        je contactPressureDropSeven
        test edx, edx
        je contactPressureDropSeven
        test ecx, ecx
        je contactPressureDropSeven
        fxch st(2)
        fmul st(0), st(5)
        fxch st(1)
        fmul st(0), st(4)
        faddp st(1), st(0)
        fxch st(1)
        fmul st(0), st(2)
        faddp st(1), st(0)
        fcomp minimumDot
        fnstsw ax
        sahf
        jb contactPressureDistance
        // 004cfb66..004cfb6c: four remaining values.
        fstp st(3)
        fstp st(0)
        fstp st(1)
        fstp st(0)
        jmp contactPressureFinished
    contactPressureDistance:
        fxch st(2)
        fmul st(0), st(0)
        fxch st(1)
        fmul st(0), st(0)
        faddp st(1), st(0)
        fxch st(1)
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        fcomp minimumLength
        fnstsw ax
        sahf
        ja contactPressureAccepted
        fstp st(0)
        jmp contactPressureFinished
    contactPressureAccepted:
        fld dword ptr [esi + 4]
        fxch st(1)
        fmul st(0), st(0)
        fxch st(1)
        fmul st(0), st(0)
        fld dword ptr [esi + 8]
        fxch st(1)
        faddp st(2), st(0)
        fmul st(0), st(0)
        faddp st(1), st(0)
        fsqrt
        mov ecx, impulse
        fstp dword ptr [ecx]
        mov accepted, 1
        jmp contactPressureFinished
    contactPressureDropSeven:
        // Exact cold cleanup004d00b5,00c8,00db; no value is awarded.
        fstp st(6)
        fstp st(0)
        fstp st(4)
        fstp st(3)
        fstp st(0)
        fstp st(1)
        fstp st(0)
    contactPressureFinished:
    }
    return accepted != 0;
}

float impactIntensity(float norm, float negativeThreshold, double impactOffset) {
    constexpr float divisor = 100.0f; // 008fba3c
    float result;
    __asm {
        fld norm
        fadd negativeThreshold
        fdiv divisor
        fadd impactOffset
        fstp result
    }
    return result;
}

} // namespace

void ScoreContactEvents::process() {
    auto& services = lrc::game::ScoreContactServices::Required();
    if (services.CurrentState() != 1) return;
    auto* owner = modifiers->owner;
    if (!owner->player) return;

    for (std::int32_t at = 0; at < primary.count; ++at) {
        // Original retains the record-vector pointer, but rereads the table
        // key after the command call before querying the other GamePlayerCar.
        auto* observedRecord = &primary.entries[at];
        auto* other = observedRecord->vehicle;
        other->methods->command(other, 0x10000001u);
        other = primary.entries[at].vehicle;
        if (static_cast<std::uint8_t>(other->gameOwner->methods->query(other->gameOwner, 0x70637274u)))
            continue;
        if (nonzeroVector(&observedRecord->second)) {
            if (accuracy) accuracy->onImpulse(&observedRecord->second);
            if (cleanTurn) cleanTurn->onDamage(0.0f, vectorNorm32(&observedRecord->second));
        }
        float impulse;
        if (primaryPressureImpulse(&observedRecord->first, other, modifiers->owner->vehicle,
                                   pressure, &impulse)) {
            pressure->onImpulse(reinterpret_cast<std::uintptr_t>(other), impulse);
        }
        // CleanLanding is reached even when the first-vector gate is false.
        if (cleanLanding) cleanLanding->onDamage(0.0f, vectorNorm32(&observedRecord->second));
    }

    float scale = 1.0f; // 008fba28
    if (owner->vehicle &&
        static_cast<std::uint8_t>(owner->vehicle->methods->command(owner->vehicle, 0x10000001u)) &&
        orderedAbove(owner->vehicle->contactScaleGate, 0.0f)) {
        scale = services.ImpulseScale();
    }
    for (std::int32_t at = 0; at < secondary.count; ++at) {
        auto& record = secondary.entries[at];
        if (nonzeroVector(&record.first) && knockdown)
            knockdown->onImpulse(reinterpret_cast<std::uintptr_t>(record.vehicle), vectorNorm32(&record.first));
        if (nonzeroVector(&record.second)) {
            if (accuracy) {
                NativeScoreVector scaled;
                scaledVector(&record.second, scale, &scaled);
                accuracy->onImpulse(&scaled);
            }
            if (cleanTurn) cleanTurn->onDamage(0.0f, scaledVectorNorm32(&record.second, scale));
            if (cleanLanding) cleanLanding->onDamage(0.0f, scaledVectorNorm32(&record.second, scale));
        }
    }

    // Knockout receives contacts for EVERY active player with a live car;
    // the cached +4c pointer is not the receiver for this broadcast.
    owner->vehicle->methods->command(owner->vehicle, 0x10000001u);
    auto* self = owner->vehicle;
    for (std::int32_t playerIndex = 0; playerIndex < lrc_score_players::getActivePlayerCount(); ++playerIndex) {
        auto* player = lrc_score_players::getActivePlayer(playerIndex);
        if (!player->liveCar) continue;
        auto* receiver = reinterpret_cast<ScoreKnockoutModifier*>(
            player->liveCar->modifiers->find(lrc_score_names::knockout));
        if (!receiver) continue;
        for (std::int32_t at = 0; at < primary.count; ++at)
            receiver->onCollision(self, primary.entries[at].vehicle, &primary.entries[at].first);
    }

    const float totalNorm = vectorNorm32(&total);
    const float filteredNorm = vectorNorm32(&filtered);
    if (nonzeroVector(&total)) {
        if (cleanTurn) cleanTurn->onDamage(0.0f, multiply32(totalNorm, scale));
        // 004cff11 loads stored FILTERED norm (+18), unlike CleanTurn's +1c.
        if (cleanLanding) cleanLanding->onDamage(0.0f, multiply32(filteredNorm, scale));
    }
    if (orderedAbove(totalNorm, 500.0f))
        services.PlayImpactSound(owner->vehicle, 2, impactIntensity(totalNorm, -500.0f, 0.6));
    else if (orderedAbove(totalNorm, 250.0f))
        services.PlayImpactSound(owner->vehicle, 1, impactIntensity(totalNorm, -250.0f, 0.4));
    else if (orderedAbove(totalNorm, 150.0f))
        services.PlayImpactSound(owner->vehicle, 0, impactIntensity(totalNorm, -150.0f, 0.2));
    // Accumulation is cleared by Vehicle's separate frame call004a3a1c.
}

void DispatchVehicleScoreCollision(NativeScoreVehicle* first, NativeScoreVehicle* second,
                                   float damageTakenByFirst, float damageTakenBySecond,
                                   std::uint32_t firstUnusedWord, std::uint32_t secondUnusedWord,
                                   const NativeScoreVector* firstImpulse,
                                   const NativeScoreVector* secondImpulse) {
    // 00482fb1..00483049 sends the OTHER vehicle's damage result to the
    // source vehicle's Damage modifier. Manager absence is an observed branch;
    // gameOwner is the required GamePlayerCar of each filtered physical car.
    if (first) {
        auto* manager = first->gameOwner->modifiers;
        if (manager) {
            auto* modifier = reinterpret_cast<ScoreDamageModifier*>(manager->find(lrc_score_names::damage));
            if (modifier) {
                if (!second) return;
                modifier->onDamage(second, damageTakenBySecond, firstUnusedWord);
            }
        }
    }
    if (second) {
        auto* manager = second->gameOwner->modifiers;
        if (manager) {
            auto* modifier = reinterpret_cast<ScoreDamageModifier*>(manager->find(lrc_score_names::damage));
            if (modifier) {
                if (!first) return;
                modifier->onDamage(first, damageTakenByFirst, secondUnusedWord);
            }
        }
    }
    if (!first || !second) return;

    // Both norms are stored as float BEFORE either owner lookup/impact hook.
    // 0048305b saves both owner associations before the first callback can act.
    NativeScoreModifierOwner* owners[2]{first->gameOwner, second->gameOwner};
    NativeScoreVehicle* targets[2]{second, first};
    const float impulses[2]{vectorNorm32(firstImpulse), vectorNorm32(secondImpulse)};
    for (std::int32_t side = 0; side < 2; ++side) {
        auto* manager = owners[side]->modifiers;
        if (!manager) continue;
        auto* blocking = reinterpret_cast<ScoreBlockingModifier*>(manager->find(lrc_score_names::blocking));
        if (blocking) blocking->onImpact(targets[side], impulses[side]);
        // Overtake is resolved after Blocking's call, using the same manager.
        auto* overtake = reinterpret_cast<ScoreOvertakeModifier*>(manager->find(lrc_score_names::overtake));
        if (overtake) overtake->onImpact(targets[side], impulses[side]);
    }
}
