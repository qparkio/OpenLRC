#pragma once

#include "ScoreGameplayNative.h"
#include "ScoreRoadGeometry.h"

struct NativeGameCarPlayer;
struct NativeCarPlayerRating;
struct NativeGameCarPlayerMethods {
    void (__thiscall* destroy)(NativeScoreModifierOwner*, std::uint32_t); //+00,RET4
    void (__thiscall* release)(NativeScoreModifierOwner*); //+04,RET0
    void (__thiscall* advance)(NativeScoreModifierOwner*, float); //+08,RET4
    std::uint32_t (__thiscall* query)(NativeScoreModifierOwner*, std::uint32_t); //+0c,RET4
    void (__thiscall* unusedWord)(NativeScoreModifierOwner*, std::uint32_t); //+10,004010c4 RET4
    void (__thiscall* unusedWords)(NativeScoreModifierOwner*, std::uint32_t, std::uint32_t, std::uint32_t); //+14,004010c0 RETc
    std::uint32_t (__thiscall* initialize)(NativeScoreModifierOwner*); //+18,RET0
    void (__thiscall* deactivate)(NativeScoreModifierOwner*); //+1c,RET0
    std::uint32_t (__thiscall* initializeScore)(NativeScoreModifierOwner*); //+20,RET0
    void (__thiscall* recordEvent)(NativeScoreModifierOwner*, std::uint32_t lap, std::uint32_t unused); //+24,RET8; first low byte is recorded
    std::uint32_t (__thiscall* emptyResult)(NativeScoreModifierOwner*); //+28,007ef7e8
    void (__thiscall* finish)(NativeScoreModifierOwner*); //+2c,RET0
    std::int32_t (__thiscall* roadId)(NativeScoreModifierOwner*); //+30,005942d0
    float (__thiscall* roadParameter)(NativeScoreModifierOwner*); //+34,004010c8
    void (__thiscall* selectRoad)(NativeScoreModifierOwner*, const NativeScoreVector*); //+38,00469cf8 RET4
};

struct NativeCarPlayerRating { //004daae4 allocation0x1c
    NativeScoreModifierOwner* owner;
    std::int32_t index;
    float elapsed, bestLap; //+08/+0c,004dab18
    std::uint32_t events, word14; //+10/+14, events bit2 is the004dabac cache flag
    float distanceTime; // +18, cached HUD gap to the leading opponent
};
using NativeCarPlayerRoadRange = NativeScoreRoadConnection;
struct NativeCarPlayerPathRegistry;

// Actual CarPlayer0xd0 constructed by004680bc. Its prefix is the same native
// object seen by scoring/collision code as NativeScoreModifierOwner, not a
// second controller or a semantic Engine facade.
struct NativeGameCarPlayer {
    const NativeGameCarPlayerMethods* methods; //+00,009c72f8
    std::uint32_t classWord; //+04,004680bc third input
    NativeScoreVehicle* vehicle; //+08
    float lateralOffset;
    std::uint8_t resetRequested, scorePaused, preserved12[2];
    NativeCarPlayerRoadRange* roadRange; //+14, borrowed registry record0x24
    std::int32_t knockoutCount; //+18
    float durability, raceModeScore; //+1c/+20
    NativeScorePath* path; //+24
    std::int32_t roadSegment; //+28
    float pathParameter; //+2c
    float furthestPathDistance, pathDistance; //+30/+34
    std::int32_t currentLap;
    std::int32_t lapCounter; //+3c
    std::uint8_t featuredMode, allDevicesAvailable, damageDisabled, preserved43;
    std::uint32_t word44;
    ScoreNativeTable<std::uint8_t> visitedCheckpoints; //one checkpoint byte,00468874
    ScoreNativeTable<float> checkpointParameters;
    std::int32_t rankingCounter; //+68
    float checkpointTime;
    std::uint8_t recalculateRoadPosition, preserved71[3];
    float energyScoreCoefficient, energyTimeGrowth; //+74/+78
    ScoreMods* modifiers; //+7c
    NativeScorePlayer* player; //+80
    std::int32_t roadIndex; //+84
    float roadPosition; //+88
    float reverseDistance;
    float mainRoadPosition, progress94;
    NativeScoreVector roadScanOrigin;
    float roadScanElapsed;
    NativeCarPlayerRating* rating; //+a8
    float speedLimit, fallSpeedTime; //+ac/+b0
    float belowLimitTime;
    float speedLimitDelta; //+b8
    std::int32_t speedLimitTries; //+bc
    float limitIncreaseTime;
    float progressc4;
    std::uint8_t startAfterMidpoint, preservedc9[3];
    float recalcRoadPosRange; //+cc,0046a104
};

namespace lrc::game {

struct NativeGameCarPlayerState {
    NativeCarPlayerPathRegistry*& paths; //00930ca0,distinct from RoadRegistry
    float& raceElapsed; //00931cc8
    float& bestLap; //00931ccc
    float& maximumPlayerScore; //00931e14
    float& roadPositionInterval; //0092a748
};
class GameCarPlayerServices {
public:
    explicit GameCarPlayerServices(NativeGameCarPlayerState) noexcept;
    ~GameCarPlayerServices();
    void Activate();
    void Deactivate() noexcept;
    static GameCarPlayerServices& Required();
    NativeGameCarPlayerState state;
};

inline NativeScoreVector CarPlayerPosition(NativeScoreVehicle* vehicle) {
    NativeScoreTransform pose;
    vehicle->methods->writeTransform(vehicle, &pose);
    return {pose.columns[9], pose.columns[10], pose.columns[11]};
}

inline NativeScoreModifierOwner* ScoreCarOwner(NativeGameCarPlayer* value) noexcept {
    return reinterpret_cast<NativeScoreModifierOwner*>(value); //same observed native prefix
}
inline NativeGameCarPlayer* GameCarPlayerStorage(NativeScoreModifierOwner* value) noexcept {
    return reinterpret_cast<NativeGameCarPlayer*>(value);
}
inline const NativeGameCarPlayerMethods& CarPlayerMethods(NativeScoreModifierOwner* value) noexcept {
    return *reinterpret_cast<const NativeGameCarPlayerMethods*>(value->methods); //complete0x3c source table
}

NativeGameCarPlayer* ConstructGameCarPlayer(NativeGameCarPlayer*, NativeScoreVehicle*,
    NativeScorePlayer*, std::uint32_t); //004680bc,RETc
void DestroyGameCarPlayer(NativeGameCarPlayer*, std::uint32_t); //00467dec/00467cc0
void CopyGameCarPlayerProgress(NativeScoreModifierOwner*, const NativeScoreModifierOwner*); //0046850c,RET4
const NativeGameCarPlayerMethods& BaseCarPlayerMethods(); //009c72f8
std::uint32_t InitializeGameCarPlayer(NativeGameCarPlayer*); //0046a104
std::uint32_t InitializeCarPlayerScore(NativeGameCarPlayer*); //0046a01c
void DeactivateGameCarPlayer(NativeGameCarPlayer*); //0046a0c0
NativeScoreVehicle* PhysicalPlayerVehicle(const NativeScorePlayer*) noexcept; //004f5584
void __fastcall UpdateGamePlayerMaximumScore(NativeScorePlayer*, void*, float); //004f5598 RET4
void FinishGameCarPlayer(NativeGameCarPlayer*); //00469d6c
void AdvanceGameCarPlayer(NativeGameCarPlayer*, float); //00468874
void __fastcall UpdateGameCarPlayerRoad(NativeGameCarPlayer*, void*, float); //00468d98 RET4

}

static_assert(sizeof(NativeGameCarPlayerMethods) == 0x3c);
static_assert(offsetof(NativeGameCarPlayerMethods, initialize) == 0x18);
static_assert(offsetof(NativeGameCarPlayerMethods, initializeScore) == 0x20);
static_assert(offsetof(NativeGameCarPlayerMethods, roadParameter) == 0x34);
static_assert(sizeof(NativeCarPlayerRating) == 0x1c);
static_assert(sizeof(NativeCarPlayerRoadRange) == 0x24);
static_assert(sizeof(NativeGameCarPlayer) == 0xd0);
static_assert(offsetof(NativeGameCarPlayer, lateralOffset) == 0x0c);
static_assert(offsetof(NativeGameCarPlayer, pathDistance) == 0x34);
static_assert(offsetof(NativeGameCarPlayer, reverseDistance) == 0x8c);
static_assert(offsetof(NativeGameCarPlayer, roadScanElapsed) == 0xa4);
static_assert(offsetof(NativeGameCarPlayer, player) == 0x80);
static_assert(offsetof(NativeGameCarPlayer, roadIndex) == 0x84);
static_assert(offsetof(NativeGameCarPlayer, progressc4) == 0xc4);
static_assert(offsetof(NativeGameCarPlayer, recalcRoadPosRange) == 0xcc);
