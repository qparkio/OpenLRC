#pragma once
#include "scoremods.h"
#include "ScoreGameplayNative.h"

struct ScoreCleanLandingModifier {
    ScoreModifier base;
    float flightDuration;       // +48
    float partialGroundDuration;// +4c
    float elapsed;              // +50
    std::uint8_t invalid;       // +54
    std::uint8_t reserved55[3];

    void initialize(NativeScoreModifierOwner*); // 004d90dc
    void reset(); // 004d9610
    void onDamage(float damage, float impulse); // 004d9294
    void calculate(float dt, float* channels, float* performance); // 004d92c0
};

ScoreModifier* CreateCleanLandingModifier(NativeScoreModifierOwner*);
static_assert(sizeof(ScoreCleanLandingModifier) == 0x58);
static_assert(offsetof(ScoreCleanLandingModifier, flightDuration) == 0x48);
static_assert(offsetof(ScoreCleanLandingModifier, elapsed) == 0x50);
static_assert(offsetof(ScoreCleanLandingModifier, invalid) == 0x54);

