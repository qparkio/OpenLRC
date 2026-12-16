#pragma once
#include "scoremods.h"
#include "ScoreGameplayNative.h"

struct ScoreHitRecord {
    std::uintptr_t key;
    float age;
};

struct ScoreKnockdownModifier {
    ScoreModifier base;
    std::int32_t displayCount; // +48
    float accumulatedScore;   // +4c
    std::uint8_t hudActive;   // +50
    std::uint8_t reserved51[3];
    std::int32_t pendingHits; // +54
    ScoreNativeTable<ScoreHitRecord> hits; // +58

    void initialize(NativeScoreModifierOwner*); // 004d4e24
    void onImpulse(std::uintptr_t key, float impulse); // 004d4fa8
    float calculate(float dt, float* performance); // 004d50cc
    void destroy(std::uint32_t flags); // 004d2870
};

struct ScoreDamageRecord {
    NativeScorePlayer* player; // borrowed
    float pendingDamage;
};

struct ScoreDamageModifier {
    ScoreModifier base;
    std::int32_t criticalHudId; // +48
    ScoreNativeTable<ScoreDamageRecord> targets; // +4c
    float accumulatedDamage; // +5c

    void initialize(NativeScoreModifierOwner*); // 004d5274
    void onDamage(NativeScoreVehicle*, float damage, std::uint32_t unusedWord); // 004d54f0, RET0c
    void reset(); // 004d5568
    float calculate(float dt, float* performance); // 004d5588
    void destroy(std::uint32_t flags); // 004d28f8
};

struct ScoreKnockoutModifier {
    ScoreModifier base;
    std::int32_t pendingKnockouts; // +48
    float multiEventDuration; // +4c, not constructor-initialized
    ScoreNativeTable<ScoreHitRecord> candidates; // +50, key = vehicle*

    void initialize(NativeScoreModifierOwner*); // 004d587c
    void onCollision(NativeScoreVehicle* a, NativeScoreVehicle* b,
                     const NativeScoreVector* impulse); // 004d59f8, RET0c
    void onVehicleReset(NativeScoreVehicle*); // 004d5c3c
    void removeFirstCandidate(NativeScoreVehicle*); // inline in 004d5588
    float calculate(float dt, float* performance); // 004d5fbc
    void destroy(std::uint32_t flags); // 004d2980
};

ScoreModifier* CreateKnockdownModifier(NativeScoreModifierOwner*);
ScoreModifier* CreateDamageModifier(NativeScoreModifierOwner*);
ScoreModifier* CreateKnockoutModifier(NativeScoreModifierOwner*);
static_assert(sizeof(ScoreHitRecord) == 8);
static_assert(sizeof(ScoreDamageRecord) == 8);
static_assert(sizeof(ScoreKnockdownModifier) == 0x68);
static_assert(offsetof(ScoreKnockdownModifier, hits) == 0x58);
static_assert(sizeof(ScoreDamageModifier) == 0x60);
static_assert(offsetof(ScoreDamageModifier, targets) == 0x4c);
static_assert(sizeof(ScoreKnockoutModifier) == 0x60);
static_assert(offsetof(ScoreKnockoutModifier, candidates) == 0x50);
