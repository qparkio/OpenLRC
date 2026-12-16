#pragma once

#include "ScoreParameters.h"
#include "ScoreModifierNames.h"
#include <cstddef>
#include <cstdint>
#include <type_traits>

struct NativeScoreModifierOwner;
struct ScoreModifier;
struct lua_State;

// The six observed slots, including the generic three-channel implementation
// at 004cf834. This explicit prefix preserves the original 0x48-byte base;
// the old std::string/baseScore facade did not represent the native class.
struct ScoreModifierMethods {
    std::int32_t (__thiscall* channel)(const ScoreModifier*); // +00
    void (__thiscall* destroy)(ScoreModifier*, std::uint32_t); // +04
    const char* (__thiscall* name)(const ScoreModifier*);     // +08
    void (__thiscall* reset)(ScoreModifier*);                 // +0c
    float (__thiscall* calculateSingle)(ScoreModifier*, float, float*); // +10
    void (__thiscall* calculateChannels)(ScoreModifier*, float, float*, float*); // +14
};

struct ScoreModifier {
    const ScoreModifierMethods* methods; // +00
    float raceModeCoefficients[11];      // +04..+2c
    std::int32_t countField;              // +30, meaning beyond observed uses open
    float earnedScore;                   // +34
    std::int32_t hudTrickId;              // +38
    std::uint8_t specialRace;             // +3c
    std::uint8_t reserved3d[3];
    std::uintptr_t trickToken;            // +40
    NativeScoreModifierOwner* owner;      // +44

    // Common stores of 004d1ec8; the concrete constructor supplies its vtable.
    // trickToken/reserved bytes are not initialized by this common body.
    void initializeCommon(const ScoreModifierMethods*, NativeScoreModifierOwner*) noexcept;
    void destroyBase(std::uint32_t flags); // 004d2bc4
    static const ScoreModifierMethods* BaseMethods() noexcept; // 009cc590
    void calculateDefaultChannels(float dt, float* channels, float* performance); // 004cf834
    void processAward(float dt, float* total); // 004d07e4
};

struct ScoreCombo {
    float level[3];
    float remaining[3];

    void reset() noexcept; // 004d0534
    bool isActive(std::int32_t channel, const lrc::game::ComboParameters&) const; // 004d1148
    // Initial arithmetic block of 004d0648; modifier dispatch follows it.
    void decay(float dt, const lrc::game::ComboParameters&);
};

struct ScoreMods {
    NativeScoreModifierOwner* owner;            // +00, same GamePlayerCar as +44
    ScoreNativeTable<ScoreModifier*> modifiers; // +04..+10
    ScoreCombo combo;                          // +14..+28
    ScoreNativeTable<float> accumulated;       // +2c..+38

    ScoreMods* initialize(NativeScoreModifierOwner*, NativeScoreAllocator* defaultAllocator); // 004d04f4
    void clear();                              // 004d05d8
    void release();                            // 004d0550
    ScoreModifier* find(const char* name) const; // 004d11b4
    void resetModifiers();                     // 004d1d30
    void update(float dt);                     // 004d0648
    void pushStatistics(lua_State*) const;     // 004d1d64
    void appendModifier(ScoreModifier*, lrc::foundation::IniReader&); // 004d1b88
    void appendModifier(ScoreModifier*); // native creates a fresh score_params.cfg reader
    bool addNamed(const NativeScoreString*); // 004d1554
    std::uint32_t load(lrc::foundation::IniReader&); // 004d1204, returns1 even without section
};

static_assert(sizeof(ScoreModifierMethods) == 0x18, "Modifier virtual prefix");
static_assert(sizeof(ScoreModifier) == 0x48, "Native common modifier size");
static_assert(offsetof(ScoreModifier, raceModeCoefficients) == 0x04, "Mode coefficients");
static_assert(offsetof(ScoreModifier, owner) == 0x44, "Modifier owner");
static_assert(sizeof(ScoreCombo) == 0x18, "Three channels and three durations");
static_assert(sizeof(ScoreMods) == 0x3c, "Native modifier manager");
static_assert(offsetof(ScoreMods, combo) == 0x14, "Combo prefix");
static_assert(offsetof(ScoreMods, accumulated) == 0x2c, "Per-modifier accumulated scores");
static_assert(std::is_standard_layout<ScoreMods>::value, "Explicit native layout");
