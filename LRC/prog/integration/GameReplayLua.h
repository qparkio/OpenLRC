#pragma once
#include "game/ScoreReplayServices.h"
#include "game/ScoreRoadGeometry.h"
struct lua_State;
namespace lrc::game {
// Native 40-byte entry in the ReplayScene +50 sequence.
struct NativeReplaySmartStep {
    std::int32_t firstFrame;          // +00, 0050618F
    std::int32_t pastEndFrame;        // +04, 0050611B
    float playbackStart;            // +08, recorded time at the start of this step
    float playbackEnd;              // +0c, inclusive event lookahead limit
    float presentationStart;        // +10, accumulated time across steps
    float timestamp;                // +14, end of the step on the presentation clock
    std::int32_t playerIndex;        // +18, 005062BE
    float score, activity;          // +1c/+20, accumulated player signals
    NativeReplaySceneStage* cameraStage; // +24, 00509994
};
struct GameReplayLuaState {
    std::uint8_t& stopRequested; //0092ab66
    std::uint8_t& progressSuppressed; //0092ab65
    std::uint8_t& smartMode; //0092ab64
    std::uint8_t& paused; //00932138
    float& currentTime; //0093213c
    float& otherTime; //00932140
    float& timeScale; //009a14a0, existing render-module manager+18
    ScoreNativeTable<NativeReplaySmartStep>& smartSequence; //00932110
};
class GameReplayLuaServices {
public:
    GameReplayLuaServices(GameReplayLuaState state, ScoreReplayServices& replay,
        ScoreRoadGeometry& roads) noexcept : state(state), replay(replay), roads(roads) {}
    ~GameReplayLuaServices();
    void Activate();
    void Deactivate() noexcept;
    static GameReplayLuaServices& Required();
    GameReplayLuaState state;
    ScoreReplayServices& replay;
    ScoreRoadGeometry& roads;
};
void FormatRaceTime(NativeScoreString&, float); //0051ef34
void RegisterReplayLua(lua_State*); //00512044
static_assert(sizeof(NativeReplaySmartStep) == 0x28);
static_assert(offsetof(NativeReplaySmartStep, playbackEnd) == 0x0c);
static_assert(offsetof(NativeReplaySmartStep, timestamp) == 0x14);
static_assert(offsetof(NativeReplaySmartStep, playerIndex) == 0x18);
static_assert(offsetof(NativeReplaySmartStep, cameraStage) == 0x24);
}
