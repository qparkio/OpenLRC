#pragma once

#include "scoremods.h"
#include "ScoreGameplayNative.h"

// Borrowed players are the native table keys. Padding and the constructor's
// unassigned aggressive bytes retain their original initialization contract.
struct ScoreOvertakeOpponent {
    NativeScorePlayer* player;         // +00
    float previousProgress;           // +04
    std::uint8_t active;              // +08
    std::uint8_t unknown09[3];
    float leadDuration;                // +0c
    float airborneDuration;            // +10
    float accumulatedImpact;           // +14
    std::uint8_t aggressiveImpact;     // +18, not initialized by constructor
    std::uint8_t unknown19[3];
};

struct ScoreOvertakeModifier {
    ScoreModifier base;
    ScoreNativeTable<ScoreOvertakeOpponent> opponents; // +48
    float previousSelfProgress;         // +58
    std::int32_t hudId[3];               // +5c
    std::int32_t multiHudId[3];          // +68
    std::uintptr_t channelTrickToken[3]; // +74, temporary buffer lifetime

    void initialize(NativeScoreModifierOwner*); // 004d614c
    void destroy(std::uint32_t flags);          // 004d2a08
    void reset();                              // 004d7168
    void onImpact(NativeScoreVehicle*, float);  // 004d6560, RET8
    void calculate(float dt, float scores[3], float* performance); // 004d65cc
};

struct ScoreBlockingOpponent {
    NativeScorePlayer* player;        // +00
    std::uint8_t active;             // +04
    std::uint8_t unknown05[3];
    float duration;                   // +08
    float previousProgress;           // +0c
    std::uint8_t aggressive;          // +10, not initialized by constructor
    std::uint8_t unknown11[3];
};

struct ScoreBlockingModifier {
    ScoreModifier base;
    ScoreNativeTable<ScoreBlockingOpponent> opponents; // +48
    std::int32_t activeAttemptCount; // +58
    std::int32_t hudId[2];           // +5c, sport/aggressive

    void initialize(NativeScoreModifierOwner*); // 004d71b8
    void destroy(std::uint32_t flags);          // 004d2a90
    void reset();                              // 004d7848
    void onImpact(NativeScoreVehicle*, float);  // 004d744c, RET8
    void calculate(float dt, float scores[3], float* performance); // 004d74bc
};

ScoreModifier* CreateOvertakeModifier(NativeScoreModifierOwner*);
ScoreModifier* CreateBlockingModifier(NativeScoreModifierOwner*);

static_assert(sizeof(ScoreOvertakeOpponent) == 0x1c);
static_assert(offsetof(ScoreOvertakeOpponent, active) == 0x08);
static_assert(offsetof(ScoreOvertakeOpponent, accumulatedImpact) == 0x14);
static_assert(offsetof(ScoreOvertakeOpponent, aggressiveImpact) == 0x18);
static_assert(sizeof(ScoreOvertakeModifier) == 0x80);
static_assert(offsetof(ScoreOvertakeModifier, opponents) == 0x48);
static_assert(offsetof(ScoreOvertakeModifier, previousSelfProgress) == 0x58);
static_assert(offsetof(ScoreOvertakeModifier, hudId) == 0x5c);
static_assert(offsetof(ScoreOvertakeModifier, multiHudId) == 0x68);
static_assert(offsetof(ScoreOvertakeModifier, channelTrickToken) == 0x74);
static_assert(sizeof(ScoreBlockingOpponent) == 0x14);
static_assert(offsetof(ScoreBlockingOpponent, duration) == 0x08);
static_assert(offsetof(ScoreBlockingOpponent, previousProgress) == 0x0c);
static_assert(offsetof(ScoreBlockingOpponent, aggressive) == 0x10);
static_assert(sizeof(ScoreBlockingModifier) == 0x64);
static_assert(offsetof(ScoreBlockingModifier, opponents) == 0x48);
static_assert(offsetof(ScoreBlockingModifier, activeAttemptCount) == 0x58);
static_assert(offsetof(ScoreBlockingModifier, hudId) == 0x5c);
