#pragma once

#include "scoremods.h"

struct ScoreSpeedModifier {
    ScoreModifier base;
    float lastSpeedKmh;           // +48
    std::int32_t thresholdIndex;  // +4c

    void initialize(NativeScoreModifierOwner*); // 004d3510
    float calculate(float dt, float* performance); // 004d3670
};

struct ScoreFastestLapModifier {
    ScoreModifier base;
    std::int32_t lastLap; // +48
    float lapTime;        // +4c

    void initialize(NativeScoreModifierOwner*); // 004d3278
    float calculate(float dt, float* performance); // 004d33e0
};

ScoreModifier* CreateSpeedModifier(NativeScoreModifierOwner*);
ScoreModifier* CreateFastestLapModifier(NativeScoreModifierOwner*);

static_assert(sizeof(ScoreSpeedModifier) == 0x50);
static_assert(offsetof(ScoreSpeedModifier, thresholdIndex) == 0x4c);
static_assert(sizeof(ScoreFastestLapModifier) == 0x50);
static_assert(offsetof(ScoreFastestLapModifier, lapTime) == 0x4c);
