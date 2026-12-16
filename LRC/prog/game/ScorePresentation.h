#pragma once

#include "ScoreNativeStorage.h"
#include "ScriptSys/ScriptRuntime.h"

struct ScoreHudRecord;
using ScoreHudCallback = bool (__fastcall*)(std::int32_t event, ScoreHudRecord*);

struct ScoreHudRecord {
    ScoreHudCallback callback; // +00
    void* context;             // +04
    float score;               // +08, callbacks may update this value
    std::int32_t count;        // +0c, callbacks may update this value
    std::int32_t luaHandle;    // +10, result of addHudBonus
};

namespace lrc::game {

// A reference to the real game VM global (009323dc). Null has the original
// optional-script behavior. This object never creates a second VM.
class ScoreScriptBridge {
public:
    explicit ScoreScriptBridge(lua_State*& state) noexcept : state_(state) {}
    std::int32_t ResolveHudTrickId(const char*); // 004d2084
    std::int32_t AddHudBonus(std::int32_t id, float score, std::int32_t count); // 0051fbdc
    void AddPopup(std::int32_t kind, std::int32_t count, const char* const* texts); // 0051fd68
private:
    lua_State*& state_;
};

}

struct ScoreHudTable {
    ScoreNativeTable<ScoreHudRecord> records; // 00931c58
    float elapsed;                           // 00931c68

    void initialize(NativeScoreAllocator*) noexcept;
    void append(lrc::game::ScoreScriptBridge&, std::int32_t id, float score,
                std::int32_t count, ScoreHudCallback, void* context); // 004d02c0
    void remove(std::int32_t luaHandle); // 004d0390
    void update(float dt);               // 004d0440
    void release();                     // 004d04b4
};

static_assert(sizeof(ScoreHudRecord) == 0x14);
static_assert(offsetof(ScoreHudRecord, score) == 0x08);
static_assert(offsetof(ScoreHudRecord, luaHandle) == 0x10);
static_assert(sizeof(ScoreHudTable) == 0x14);
