#pragma once

#include "scoremods.h"
#include "ScoreGameplayNative.h"

struct ScoreAccuracyModifier {
    ScoreModifier base;
    std::uint8_t hudActive;            // +48
    std::uint8_t reserved49[3];
    float accumulatedScore;           // +4c
    float flightDuration;             // +50
    std::int32_t cleanLapHudId;        // +54
    std::int32_t quantumCount;         // +58
    float distance;                   // +5c
    float integratedSpeed;            // +60
    float quantumDuration;            // +64
    float previousProgress;           // +68
    std::uint8_t cleanLap;             // +6c
    std::uint8_t reserved6d[3];
    std::int32_t lastLap;              // +70

    void initialize(NativeScoreModifierOwner*); // 004d2ca4
    void reset();                      // 004d31f4 / virtual 004d3218
    void onImpulse(const NativeScoreVector*); // 004d2e24, RET4
    void onDamage(float damage, std::uint32_t unused); // 004d2e5c, RET8
    float calculate(float dt, float* performance); // 004d2e78
};

ScoreModifier* CreateAccuracyModifier(NativeScoreModifierOwner*);

static_assert(sizeof(ScoreAccuracyModifier) == 0x74);
static_assert(offsetof(ScoreAccuracyModifier, accumulatedScore) == 0x4c);
static_assert(offsetof(ScoreAccuracyModifier, cleanLapHudId) == 0x54);
static_assert(offsetof(ScoreAccuracyModifier, previousProgress) == 0x68);
static_assert(offsetof(ScoreAccuracyModifier, lastLap) == 0x70);
