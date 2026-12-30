#pragma once

#include "GameCarPlayer.h"

struct NativeAIPathPlanner;
struct NativeAIPathCallback;
struct NativeAIPathCallbackMethods {
    void (__thiscall* destroy)(NativeAIPathCallback*, std::uint32_t); //+00,00450d90 RET4
    std::uint32_t (__thiscall* choose)(NativeAIPathCallback*, float*, float*); //+04,00455870 RET8
    std::uint32_t (__thiscall* minimum)(NativeAIPathCallback*, float, float*); //+08,00455738 RET8
};
struct NativeAIPathCallback {
    const NativeAIPathCallbackMethods* methods;
    NativeAIPathPlanner* planner;
};
struct NativeAIPathProbe {
    float cost, coefficient;
    std::int32_t linkedIndex, interval;
    std::uint32_t active;
};
struct NativeAIPathPlanner { //00453998,allocation0xfd4
    std::int32_t positiveLimit, negativeLimit; //+00/+04
    NativeAIPathProbe forward[100]; //+08
    NativeAIPathProbe reverse[100]; //+7d8
    NativeScoreVector velocity; // +fa8
    float halfWidth;
    float ownerOffset;
    NativeGameCarPlayer* owner;
    float range, parameter;
    std::int32_t roadId;
    std::uint32_t directions; // +fcc, forward bit 0 and reverse bit 1
    NativeAIPathCallback* callback; //+fd0,owned
};
struct NativeAIHandbrakeTurn;
struct NativeAIDriveBack;
struct NativeAISelectBlocking;
struct NativeAISelectAttack;
struct NativeAIWaitForHuman;
struct NativeAIAdjustToHuman;
struct NativeAIPathTracking;
struct NativeAIStateStack;
struct NativeAISharedState;
namespace lrc::game { struct NativeReplaySceneGate; struct NativeReplaySceneStage; }
using NativeReplaySceneGate = lrc::game::NativeReplaySceneGate;
using NativeReplaySceneStage = lrc::game::NativeReplaySceneStage;
namespace lrc::foundation { class IniReader; }
namespace lrc::console { class CommandDispatcher; }
struct NativeAITrafficBox {
    NativeScoreVector minimum, maximum; //native BBox3,0x18
    NativeScoreTransform transform; //+18
    NativeScoreVector velocity; //+48
};

struct NativeAIJumpMarkupRecord;
struct NativeAITargets {
    NativeScorePlayer* fallback;
    std::uint8_t seekHuman, padding[3];
    float shockCooldown, attackCooldown;
    NativeScorePlayer* blocking;
    NativeScorePlayer* attack;
    float raceTimer;
    const NativeAIJumpMarkupRecord* jump;
    float jumpElapsed, jumpDelay, airborneTime;
    NativeScoreVector roadDirection;
};
static_assert(offsetof(NativeAITargets, roadDirection) == 0x2c);
static_assert(sizeof(NativeAITargets) == 0x38);
static_assert(offsetof(NativeAITargets, jump) == 0x1c);

struct NativeAIPlayer { //00451314 allocation0x18c
    NativeGameCarPlayer base;
    NativeScoreVehicle* specialVehicle; //+d0,command(0x10000001) low-byte condition
    NativeAIPathPlanner* planner; //+d4
    float stylePreference[3]; //+d8..e0,004dd228
    std::uint8_t debug, preservede5[3];
    float minimumOvertakeRadius, maximumOvertakeRadius, maximumOvertakeTime, actionRate; //+e8..f4
    std::uint32_t wordf8;
    float overtakeTimeLeft;
    std::uint32_t word100;
    NativeAIStateStack* stateStack; //+104
    std::uint8_t initialized, preserved109[3];
    std::int32_t raceMode; //+10c
    float fixedTargetDistance, velocityTargetDistance, maximumObstacleDistance, optionalSelectCoefficient; //+110..11c
    float actionTimer; //+120
    ScoreNativeTable<std::int32_t> obstacles; //+124
    NativeAIPathTracking* pathTracking; //+134,0x34
    NativeAISharedState* sharedState; //+138,00453904 refcounted singleton00930e74/78
    NativeAIHandbrakeTurn* handbrakeTurn; //+13c,0x9c
    NativeAIDriveBack* driveBack; //+140,0x1c
    NativeAISelectBlocking* selectBlocking; //+144,0x14
    NativeAISelectAttack* selectAttack; //+148,0x14
    NativeAIWaitForHuman* waitForHuman; //+14c,0x38
    NativeAIAdjustToHuman* adjustToHuman; //+150,0x2c
    NativeAITargets targets; // +154
};

namespace lrc::game {
// The native GameTraffic proximity query fills physical bounds, matrices and
// velocities through this typed boundary, preserving its native0x54 stride.
class AIPlayerTrafficBoundary {
public:
    virtual ~AIPlayerTrafficBoundary() = default;
    virtual void QueryBoxes(const NativeScoreVector&, float,
        ScoreNativeTable<NativeAITrafficBox>&) = 0; //00405b30, ECXposition/EDXTab/stackradius
};
struct NativeGameAIPlayerState {
    std::uint8_t& enabled; //0092a6c4, native advance gate
    std::int32_t& sharedReferences; //00930e74
    NativeAISharedState*& sharedState; //00930e78
    NativeReplaySceneGate& sceneGate; //00931420, same owner as Replay
    std::uint8_t& choiceFlags; //00930e84,lazy bounds initialization in00455870
    float& choiceMinimum; //00930e88
    float& choiceMaximum; //00930e8c
    float& choiceSearchLimit; //00930eb0
};
class GameAIPlayerServices {
public:
    GameAIPlayerServices(NativeGameAIPlayerState, console::CommandDispatcher&, AIPlayerTrafficBoundary&) noexcept;
    ~GameAIPlayerServices();
    void Activate();
    void Deactivate() noexcept;
    static GameAIPlayerServices& Required();
    NativeReplaySceneStage* CurrentSceneStage(); //006e0bc4->006e0264
    NativeGameAIPlayerState state;
    console::CommandDispatcher& commands; //actual0067d8c8 owner
    AIPlayerTrafficBoundary& traffic;
};
NativeAIPlayer* ConstructAIPlayer(NativeAIPlayer*, NativeScoreVehicle*, NativeScorePlayer*, const char*); //00451314
NativeAIPlayer* CreateAIPlayer(NativeScoreVehicle*, NativeScorePlayer*, const char*);
void DestroyAIPlayer(NativeAIPlayer*, std::uint32_t); //00450bfc/00450c1c
const NativeGameCarPlayerMethods& AIPlayerMethods(); //009c5b00,15slots
std::uint32_t InitializeAIPlayer(NativeAIPlayer*); //00453160
using BaseCarAdvance = void (__thiscall*)(NativeGameCarPlayer*, float);
using PlannerAdvance = void (__thiscall*)(NativeAIPathPlanner*);
void ReadAIPlayerParameters(NativeAIPlayer*, const foundation::IniReader*, std::uint32_t&);
void AdvanceAIPlayerFrame(NativeAIPlayer*, float, const std::uint8_t&, BaseCarAdvance, PlannerAdvance);
void __fastcall AdvanceAIPlayer(NativeAIPlayer*, void*, float); //00451688,RET4
void __fastcall ApplyAIPlayerControls(NativeAIPlayer*, void*, float); //004517e4,RET4
void __fastcall UpdateAIPlayerSteering(NativeAIPlayer*, void*, const NativeScoreTransform*, float); //004518e4,RET8
NativeScoreVector* __fastcall WriteAIPlayerTarget(NativeAIPlayer*, void*, NativeScoreVector*,
    float lateral, std::uint8_t reverse); //004519f8,RET0c
void SelectAIPlayerOptionalRoad(NativeAIPlayer*); //004521ac,plainRET,no stack arguments
NativeAISharedState* AcquireAISharedState(); //00453904
void ReleaseAISharedState(); //00453954
void __fastcall UpdateAIPlayerRoadParameter(NativeAIPlayer*, void*, const NativeScoreVector*); //00452578
void __fastcall UpdateGameCarPlayerRoadRange(NativeGameCarPlayer*, void*); //0046843c
std::uint32_t __fastcall AIPlayerFollowingDistance(NativeGameCarPlayer*, void*, NativeGameCarPlayer*, float, float*); //00452690
std::uint32_t __fastcall CompareAIPlayerRoadPositions(NativeGameCarPlayer*, void*, NativeGameCarPlayer*, float*, float*); //004528dc
float __fastcall AIPlayerPathClearance(NativeAIPlayer*, void*); //004527e8,liveST0
std::uint32_t __fastcall IsAIPlayerFeaturedRace(); //004529f0
std::uint32_t __fastcall CanAIPlayerUseStyle(NativeAIPlayer*, void*); //00452a40
float __fastcall EvaluatePhysicalVehicleTorque(NativeScoreVehicle*, void*, float); //0049cf54
}

static_assert(sizeof(NativeAIPathCallbackMethods) == 0x0c);
static_assert(sizeof(NativeAITrafficBox) == 0x54);
static_assert(sizeof(NativeAIPathCallback) == 8);
static_assert(sizeof(NativeAIPathProbe) == 0x14);
static_assert(sizeof(NativeAIPathPlanner) == 0xfd4);
static_assert(offsetof(NativeAIPathPlanner, owner) == 0xfbc);
static_assert(offsetof(NativeAIPathPlanner, directions) == 0xfcc);
static_assert(offsetof(NativeAIPathPlanner, callback) == 0xfd0);
static_assert(sizeof(NativeAIPlayer) == 0x18c);
static_assert(offsetof(NativeAIPlayer, planner) == 0xd4);
static_assert(offsetof(NativeAIPlayer, initialized) == 0x108);
static_assert(offsetof(NativeAIPlayer, obstacles) == 0x124);
static_assert(offsetof(NativeAIPlayer, pathTracking) == 0x134);
