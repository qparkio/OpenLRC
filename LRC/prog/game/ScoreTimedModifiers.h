#pragma once

#include "scoremods.h"
#include "ScorePresentation.h"

namespace lrc::game {

// Five native floats, embedded at different offsets in the concrete classes.
// Keeping these as fields preserves the original stores and native clamp order.
struct ScoreTimedValue {
    float lower;
    float upper;
    float grow;
    float fall;
    float value;

    void clamp() noexcept {
        const float minimum = upper > lower ? lower : upper;
        const float maximum = lower > upper ? lower : upper;
        if (!(value >= minimum)) value = minimum;
        else if (value > maximum) value = upper >= lower ? upper : lower;
    }

    void advance(float dt, bool falling) noexcept {
        if (!(dt > 0 || dt < 0)) return;
        value = float((falling ? -double(dt) * fall : double(grow) * dt) + value);
        clamp();
    }

    // Two-wheel rewards and pressure decay test the unrounded update when
    // neither bound was selected. The bounds themselves use the stored float.
    double advanceLive(float dt, bool falling) noexcept {
        if (!(dt > 0 || dt < 0)) return value;
        const double next = falling ? value + -double(dt) * fall : double(grow) * dt + value;
        value = float(next);
        if (!(value >= (upper > lower ? lower : upper)))
            value = lower >= upper ? upper : lower;
        else if (value > (lower > upper ? lower : upper))
            value = lower > upper ? lower : upper;
        else return next;
        return value;
    }
};

struct ScoreJumpModifier {
    ScoreModifier base;
    std::uint8_t hudActive;                   // +48
    std::uint8_t unknown49[3];
    float accumulatedScore;                  // +4c
    ScoreTimedValue timer;                   // +50
    float flightDuration;                    // +64
    std::int32_t scoreQuantum;               // +68
    std::uint8_t hasSeenGround;              // +6c
    std::uint8_t unknown6d[3];

    void initialize(NativeScoreModifierOwner*); // 004d4940
    void reset();                            // 004d4d58
    float calculate(float dt, float* performance); // 004d4ad8
};

struct ScoreTwoWheelModifier {
    ScoreModifier base;
    ScoreTimedValue timer;                   // +48
    float duration;                          // +5c
    std::uint8_t hudActive;                  // +60
    std::uint8_t unknown61[3];
    float accumulatedScore;                  // +64

    void initialize(NativeScoreModifierOwner*); // 004d7888
    void calculate(float dt, float* channels, float* performance); // 004d7a14
};

struct ScorePressureEntry {
    std::uintptr_t targetKey;                // +00, borrowed opaque event key
    ScoreTimedValue timer;                   // +04
};

struct ScorePressureModifier {
    ScoreModifier base;
    ScoreNativeTable<ScorePressureEntry> targets; // +48
    std::uint8_t hudActive;                  // +58
    std::uint8_t unknown59[3];
    float accumulatedScore;                  // +5c

    void initialize(NativeScoreModifierOwner*); // 004d8a08
    void onImpulse(std::uintptr_t targetKey, float impulse); // 004d8b84
    void calculate(float dt, float* channels, float* performance); // 004d8e00
};

// Factory entry points allocate through the game's score allocator. The
// manager owns the returned instances and destroys through their native slots.
ScoreModifier* CreateJumpModifier(NativeScoreModifierOwner*);
ScoreModifier* CreateTwoWheelModifier(NativeScoreModifierOwner*);
ScoreModifier* CreatePressureModifier(NativeScoreModifierOwner*);

}

static_assert(sizeof(lrc::game::ScoreTimedValue) == 0x14);
static_assert(offsetof(lrc::game::ScoreTimedValue, value) == 0x10);
static_assert(sizeof(lrc::game::ScoreJumpModifier) == 0x70);
static_assert(offsetof(lrc::game::ScoreJumpModifier, base) == 0);
static_assert(offsetof(lrc::game::ScoreJumpModifier, hudActive) == 0x48);
static_assert(offsetof(lrc::game::ScoreJumpModifier, accumulatedScore) == 0x4c);
static_assert(offsetof(lrc::game::ScoreJumpModifier, timer) == 0x50);
static_assert(offsetof(lrc::game::ScoreJumpModifier, flightDuration) == 0x64);
static_assert(offsetof(lrc::game::ScoreJumpModifier, scoreQuantum) == 0x68);
static_assert(offsetof(lrc::game::ScoreJumpModifier, hasSeenGround) == 0x6c);
static_assert(sizeof(lrc::game::ScoreTwoWheelModifier) == 0x68);
static_assert(offsetof(lrc::game::ScoreTwoWheelModifier, base) == 0);
static_assert(offsetof(lrc::game::ScoreTwoWheelModifier, timer) == 0x48);
static_assert(offsetof(lrc::game::ScoreTwoWheelModifier, duration) == 0x5c);
static_assert(offsetof(lrc::game::ScoreTwoWheelModifier, hudActive) == 0x60);
static_assert(offsetof(lrc::game::ScoreTwoWheelModifier, accumulatedScore) == 0x64);
static_assert(sizeof(lrc::game::ScorePressureEntry) == 0x18);
static_assert(offsetof(lrc::game::ScorePressureEntry, timer) == 0x04);
static_assert(sizeof(lrc::game::ScorePressureModifier) == 0x60);
static_assert(offsetof(lrc::game::ScorePressureModifier, base) == 0);
static_assert(offsetof(lrc::game::ScorePressureModifier, targets) == 0x48);
static_assert(offsetof(lrc::game::ScorePressureModifier, hudActive) == 0x58);
static_assert(offsetof(lrc::game::ScorePressureModifier, accumulatedScore) == 0x5c);
