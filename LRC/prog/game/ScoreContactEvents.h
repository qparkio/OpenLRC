#pragma once

#include "ScoreGameplayNative.h"

struct ScoreAccuracyModifier;
struct ScoreCleanTurnModifier;
struct ScoreKnockdownModifier;
struct ScoreKnockoutModifier;
struct ScoreCleanLandingModifier;
namespace lrc::game { struct ScorePressureModifier; }

namespace lrc::game {

struct NativeScoreContactState;
struct NativeScoreContactStateMethods {
    std::uintptr_t unknown00;
    std::int32_t (__thiscall* currentState)(NativeScoreContactState*); // +04
};
struct NativeScoreContactState { const NativeScoreContactStateMethods* methods; };

struct NativeScoreImpactSound;
struct NativeScoreImpactSoundMethods {
    std::uintptr_t unknown00[2];
    void (__thiscall* play)(NativeScoreImpactSound*, std::int32_t, std::int32_t); // +08
    std::uintptr_t unknown0c[2];
    void (__thiscall* reset)(NativeScoreImpactSound*); // +14
    std::uintptr_t unknown18[5];
    void (__thiscall* setIntensity)(NativeScoreImpactSound*, float); // +2c
};
struct NativeScoreImpactSound { const NativeScoreImpactSoundMethods* methods; };

// Required concrete owner for the actual native storage references. The game
// composition supplies its state pointer, runtime scale, selected physical
// vehicle and sound objects; the owner creates no substitute state or sounds.
class ScoreContactServices {
public:
    ScoreContactServices(NativeScoreContactState*& state, float& impulseScale,
                         NativeScoreVehicle*& selectedVehicle,
                         NativeScoreImpactSound* (&impactSounds)[3]) noexcept;
    ~ScoreContactServices();
    ScoreContactServices(const ScoreContactServices&) = delete;
    ScoreContactServices& operator=(const ScoreContactServices&) = delete;
    void Activate();
    void Deactivate() noexcept;
    static ScoreContactServices& Required();
    std::int32_t CurrentState() const; // 00931ec0 object virtual +04
    float ImpulseScale() const;       // live 009316a4, not a PE literal
    void PlayImpactSound(NativeScoreVehicle*, std::int32_t tier, float intensity); // 0049d148
private:
    NativeScoreContactState*& state_;
    float& impulseScale_;
    NativeScoreVehicle*& selectedVehicle_; // 00931818
    NativeScoreImpactSound* (&impactSounds_)[3]; // 009314f0..009314f8
};

}

struct ScoreContactRecord {
    NativeScoreVehicle* vehicle; // +00, borrowed physical vehicle
    NativeScoreVector first;     // +04
    NativeScoreVector second;    // +10
};

// Native physical Vehicle owns this separate 0x54-byte contact accumulator
// through its +794 pointer. +38 is the associated GamePlayerCar's ScoreMods.
struct ScoreContactEvents {
    ScoreNativeTable<ScoreContactRecord> primary;   // +00
    ScoreNativeTable<ScoreContactRecord> secondary; // +10
    NativeScoreVector filtered;                    // +20
    NativeScoreVector total;                       // +2c
    ScoreMods* modifiers;                          // +38, assigned by bind
    ScoreAccuracyModifier* accuracy;               // +3c
    ScoreCleanTurnModifier* cleanTurn;             // +40
    lrc::game::ScorePressureModifier* pressure;     // +44
    ScoreKnockdownModifier* knockdown;              // +48
    ScoreKnockoutModifier* knockout;                // +4c
    ScoreCleanLandingModifier* cleanLanding;       // +50

    void initialize(); // 004cf870; does not assign +38..50
    void destroy();    // 004cf8ac; frees table storage, does not zero words
    void clear();      // 004cf92c; zeroes record vectors and totals, keeps keys/counts
    void bind(ScoreMods*); // 004d25ec; zeroes counts and resolves cached pointers
    void accumulate(NativeScoreVehicle*, const NativeScoreVector*, const NativeScoreVector*); // 004d00fc, RET0c
    void accumulateAmbient(const NativeScoreVector*, std::uint8_t); // 004d027c, RET8
    void process(); // 004cf9d8, no stack arguments
};

// 004d1e3c uses identity of the native mutable name pointers. The second
// argument is forwarded only to Accuracy's RET8 damage hook.
void DispatchScoreDamage(ScoreMods&, float damage, std::uint32_t unused);

// 004a828c is the physical Vehicle's direct contact-to-accumulator bridge.
void AccumulateVehicleScoreContact(NativeScoreVehicle* owner, NativeScoreVehicle* other,
                                   const NativeScoreVector*, const NativeScoreVector*);

// Rating tail00482fb1..00483112 of the physical collision callback00482cd4.
// Upstream physics supplies its filtered physical vehicles, both native damage
// results/unused flag words and the two original impulse vectors.
void DispatchVehicleScoreCollision(NativeScoreVehicle* first, NativeScoreVehicle* second,
                                   float damageTakenByFirst, float damageTakenBySecond,
                                   std::uint32_t firstUnusedWord, std::uint32_t secondUnusedWord,
                                   const NativeScoreVector* firstImpulse,
                                   const NativeScoreVector* secondImpulse);

static_assert(sizeof(ScoreContactRecord) == 0x1c);
static_assert(offsetof(ScoreContactRecord, first) == 0x04);
static_assert(offsetof(ScoreContactRecord, second) == 0x10);
static_assert(sizeof(ScoreContactEvents) == 0x54);
static_assert(offsetof(ScoreContactEvents, secondary) == 0x10);
static_assert(offsetof(ScoreContactEvents, filtered) == 0x20);
static_assert(offsetof(ScoreContactEvents, total) == 0x2c);
static_assert(offsetof(ScoreContactEvents, modifiers) == 0x38);
static_assert(offsetof(ScoreContactEvents, accuracy) == 0x3c);
static_assert(offsetof(ScoreContactEvents, cleanLanding) == 0x50);
static_assert(offsetof(lrc::game::NativeScoreContactStateMethods, currentState) == 0x04);
static_assert(offsetof(lrc::game::NativeScoreImpactSoundMethods, play) == 0x08);
static_assert(offsetof(lrc::game::NativeScoreImpactSoundMethods, reset) == 0x14);
static_assert(offsetof(lrc::game::NativeScoreImpactSoundMethods, setIntensity) == 0x2c);
