#pragma once

#include <cstddef>
#include <cstdint>
#include <type_traits>

#if !defined(_MSC_VER) || !defined(_M_IX86)
#error The recovered ScoreHolder ABI requires MSVC Win32 x86.
#endif

// Native diagnostic services: the family test supplies recorders; the game
// host must bind the actual engine services. There is no silent stub fallback.
namespace lrc_score_host {
void __fastcall setDiagnosticLocation(const char* file, std::int32_t line);
void __cdecl reportDiagnostic(const char* message, ...);
}

struct ScoreLevel {
    float threshold;       // entry +0
    float coefficient;     // entry +4
};

struct ScoreLevelTable {
    std::int32_t capacity;
    std::int32_t count;
    ScoreLevel* entries;
    void* allocator;
};

struct ScoreSnapshot {
    float pending[3];
    float sessionScore;
};

struct NativeScorePlayer;
struct NativeScoreProfileBlock;

enum class ScoreLevelType : std::int32_t {
    Base = 0, Equipment = 1, Pending = 2, Total = 3,
};

// Native scoring/state layout. The previously compared arithmetic kernel and
// the newly typed lifecycle have separate status in recovery notes.
// No vtable or STL container belongs in this layout. These methods borrow
// the table in arithmetic calls. initialize/loadScaleTable allocate its storage;
// the native owner releases that storage using levels.allocator.
// Indexed calls require channel 0..2, a positive table count, valid entries
// and a nonnegative coefficient index, as in the original executable.
struct ScoreHolder {
    float pending[3];                   // +00: current-session channel points
    float saved[3];                     // +0c: committed channel points
    std::int32_t baseLevels[3];          // +18
    std::int32_t equipmentLevels[3];     // +24
    std::int32_t pendingLevels[3];       // +30
    float sessionScore;                 // +3c: separate running score
    float scale;                        // +40
    ScoreLevelTable levels;             // +44..53
    std::uint8_t active;                 // +54
    std::uint8_t suspended;              // +55: only gates addScore
    std::uint8_t reserved[2];            // +56: preserved

    void reset();                                           // 004deb2c
    float getSessionScore() const;                           // 004deb74
    float getSavedScore(std::int32_t channel) const;          // 004deb78
    std::int32_t getLevel(std::int32_t channel,
                         ScoreLevelType type) const;         // 004deb84
    void addScore(std::int32_t channel, float rawScore);      // 004dec28
    float getLevelCoefficient(std::int32_t channel) const;    // 004decb8
    float scaledScore(std::int32_t channel, float raw) const; // 004decdc
    void addSessionScore(float value);                       // 004decf8
    void finishSession();                                   // 004ded10
    void addBaseLevel(std::int32_t channel, std::int32_t n);   // 004ded8c
    void setScale(float coefficient);                        // 004ded9c
    void getSnapshot(ScoreSnapshot* destination) const;       // 004df670
    void mergeSnapshot(const ScoreSnapshot* source);          // 004df690

    // Typed from the native instructions; this continuation has not been built
    // or tested. initialize mirrors the constructor without making a borrowed
    // aggregate automatically allocate a table. sessionScore/reserved survive.
    ScoreHolder* initialize();                               // 004deabc
    void loadScaleTable();                                   // 004df930
    void importEquipmentLevels(const NativeScorePlayer* player); // 004debe4
    void saveProfile(NativeScoreProfileBlock* profile) const;  // 004dedd8
    void loadProfile(const NativeScoreProfileBlock* profile); // 004df1e8
    static std::int32_t __fastcall channelFromName(const char* name); // 004df710
    void cancelSession();                                    // 004dfb58
    void beginSession();                                     // 004dfb74
    float getPendingScore(std::int32_t channel) const;        // 004dfb90
};

static_assert(sizeof(void*) == 4);
static_assert(sizeof(ScoreLevel) == 8);
static_assert(sizeof(ScoreLevelTable) == 16);
static_assert(sizeof(ScoreSnapshot) == 16);
static_assert(std::is_standard_layout_v<ScoreHolder>);
static_assert(std::is_trivially_copyable_v<ScoreHolder>);
static_assert(!std::is_polymorphic_v<ScoreHolder>);
static_assert(alignof(ScoreHolder) == 4);
static_assert(sizeof(ScoreHolder) == 0x58);
static_assert(offsetof(ScoreHolder, pending) == 0x00);
static_assert(offsetof(ScoreHolder, saved) == 0x0c);
static_assert(offsetof(ScoreHolder, baseLevels) == 0x18);
static_assert(offsetof(ScoreHolder, equipmentLevels) == 0x24);
static_assert(offsetof(ScoreHolder, pendingLevels) == 0x30);
static_assert(offsetof(ScoreHolder, sessionScore) == 0x3c);
static_assert(offsetof(ScoreHolder, scale) == 0x40);
static_assert(offsetof(ScoreHolder, levels) == 0x44);
static_assert(offsetof(ScoreHolder, levels) + offsetof(ScoreLevelTable, count) == 0x48);
static_assert(offsetof(ScoreHolder, levels) + offsetof(ScoreLevelTable, entries) == 0x4c);
static_assert(offsetof(ScoreHolder, levels) + offsetof(ScoreLevelTable, allocator) == 0x50);
static_assert(offsetof(ScoreHolder, active) == 0x54);
static_assert(offsetof(ScoreHolder, suspended) == 0x55);
static_assert(offsetof(ScoreHolder, reserved) == 0x56);
