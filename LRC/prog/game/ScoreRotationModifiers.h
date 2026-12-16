#pragma once

#include "scoremods.h"
#include "ScoreGameplayNative.h"
#include "ScorePresentation.h"

// The five-float value embedded at Skid+4c. Unknown bytes in the concrete
// layouts are not initialized unless an original store assigns them.
struct ScoreSkidTimer {
    float lower;
    float upper;
    float grow;
    float fall;
    float value;
};

struct ScoreSkidModifier {
    ScoreModifier base;
    std::uint8_t hudActive;             // +48
    std::uint8_t unknown49[3];
    ScoreSkidTimer timer;               // +4c
    float integratedSkid;               // +60
    float skidDuration;                 // +64
    float accumulatedScore;             // +68
    float sampleCountdown;              // +6c
    NativeScoreVector positions[4];     // +70, uninitialized until sampled
    std::int32_t positionCount;         // +a0
    std::int32_t positionHead;          // +a4, signed remainder by four
    float sampledLength;                // +a8

    void initialize(NativeScoreModifierOwner*); // 004d37b4
    void reset();                            // 004d3d90
    float calculate(float dt, float* performance); // 004d395c
};

struct ScorePoliceTurnModifier {
    ScoreModifier base;
    std::uint8_t active;                 // +48
    std::uint8_t unknown49[3];
    NativeScoreVector capturedForward;  // +4c, first assigned at attempt start
    float directionSign;                // +58, first assigned by calculation
    float airborneDuration;             // +5c, first assigned at attempt start

    void initialize(NativeScoreModifierOwner*); // 004d3e48
    void reset();                            // 004d42e4
    void onDamage(float damage);             // 004d42ec, thiscall RET4
    float calculate(float dt, float* performance); // 004d3fa8
};

struct ScoreOverturnModifier;
struct ScoreOverturnHudContext {
    std::int32_t axis;                   // +00
    ScoreOverturnModifier* modifier;     // +04, borrowed enclosing owner
};

struct ScoreOverturnModifier {
    ScoreModifier base;
    std::uint8_t hudActive[3];           // +48
    std::uint8_t unknown4b;
    std::int32_t turnCount[3];           // +4c
    float angle[3];                      // +58
    std::int32_t axisHudId[3];           // +64
    float accumulatedScore[3];          // +70
    ScoreOverturnHudContext hudContext[3]; // +7c

    void initialize(NativeScoreModifierOwner*); // 004d4304
    void reset();                            // 004d48c0
    float calculate(float dt, float* performance); // 004d44d4
};

ScoreModifier* CreateSkidModifier(NativeScoreModifierOwner*);
ScoreModifier* CreatePoliceTurnModifier(NativeScoreModifierOwner*);
ScoreModifier* CreateOverturnModifier(NativeScoreModifierOwner*);

static_assert(sizeof(ScoreSkidTimer) == 0x14);
static_assert(sizeof(ScoreSkidModifier) == 0xac);
static_assert(offsetof(ScoreSkidModifier, timer) == 0x4c);
static_assert(offsetof(ScoreSkidModifier, positions) == 0x70);
static_assert(offsetof(ScoreSkidModifier, sampledLength) == 0xa8);
static_assert(sizeof(ScorePoliceTurnModifier) == 0x60);
static_assert(offsetof(ScorePoliceTurnModifier, capturedForward) == 0x4c);
static_assert(offsetof(ScorePoliceTurnModifier, directionSign) == 0x58);
static_assert(offsetof(ScorePoliceTurnModifier, airborneDuration) == 0x5c);
static_assert(sizeof(ScoreOverturnHudContext) == 8);
static_assert(sizeof(ScoreOverturnModifier) == 0x94);
static_assert(offsetof(ScoreOverturnModifier, turnCount) == 0x4c);
static_assert(offsetof(ScoreOverturnModifier, angle) == 0x58);
static_assert(offsetof(ScoreOverturnModifier, axisHudId) == 0x64);
static_assert(offsetof(ScoreOverturnModifier, accumulatedScore) == 0x70);
static_assert(offsetof(ScoreOverturnModifier, hudContext) == 0x7c);
