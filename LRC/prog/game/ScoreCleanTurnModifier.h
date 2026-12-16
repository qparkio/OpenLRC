#pragma once
#include "ScoreTimedModifiers.h"
#include "ScoreGameplayNative.h"

struct ScoreCleanTurnModifier {
    ScoreModifier base;
    lrc::game::ScoreTimedValue timer; // +48..58
    float lengthPassed;              // +5c
    NativeScoreVector previousPosition; // +60
    float previousProgress;          // +6c
    std::uint8_t invalid;             // +70
    std::uint8_t unknownState;        // +71, zero in 004d7de8 only
    std::uint8_t reserved72[2];

    void initialize(NativeScoreModifierOwner*); // 004d7de8
    void reset(); // 004d8a00
    void onDamage(float damage, float impulse); // 004d7ff8
    void calculate(float dt, float* channels, float* performance); // 004d8024
};

ScoreModifier* CreateCleanTurnModifier(NativeScoreModifierOwner*);
static_assert(sizeof(ScoreCleanTurnModifier) == 0x74);
static_assert(offsetof(ScoreCleanTurnModifier, timer) == 0x48);
static_assert(offsetof(ScoreCleanTurnModifier, lengthPassed) == 0x5c);
static_assert(offsetof(ScoreCleanTurnModifier, previousPosition) == 0x60);
static_assert(offsetof(ScoreCleanTurnModifier, previousProgress) == 0x6c);
static_assert(offsetof(ScoreCleanTurnModifier, invalid) == 0x70);
