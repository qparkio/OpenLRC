#pragma once
#include "GameAIPlayer.h"
#include "recovery/foundation_datablock.h"

struct NativeAIPathTracking { //0044f170/0044f104,allocation0x34
    float resetValue, resetRate;
    std::uint8_t boost, handbrake, preserved0a[2];
    float turn;
    std::uint8_t directionAssist, preserved11[3];
    std::uint32_t targetMode;
    NativeScoreVector target;
    float lateral;
    std::uint8_t reverse, padding29[3];
    std::uint32_t device;
    NativeAIPlayer* owner;
};
struct NativeAIHandbrakeTurn { //0044f180,allocation0x9c
    NativeAIPlayer* owner;
    float elapsed, active, turnCurvature, turnAngle;
    std::uint32_t debugValues[9]; //+14..34, writtenffffffff when debug is enabled
    float* curvatureSamples; //+38,004502f0 owns10 entries
    std::int32_t curvatureCapacity, curvatureIndex;
    float curvatureSum;
    float* yawSamples; //+48, owns5 entries
    std::int32_t yawCapacity, yawIndex;
    float yawSum;
    float lookupStartFixed, lookupStartVelocity, lookupEndFixed, lookupEndVelocity;
    float wheelVelocityRatioOn, wheelVelocityRatioOff, useVelocity, releaseVelocity;
    float minimumOnCurvature, minimumOffCurvature, timeout, maximumWheelAngle;
    float requestGrowth, requestFall, maximumRequest, activateRequest;
    std::uint8_t debug, preserved99[3];
};
struct NativeAIDriveBack {
    std::uint8_t reversing, padding[3];
    float stoppedTime, reverseTime;
    float bumpedTimeout, minimumSpeed, driveBackTime;
    NativeAIPlayer* owner;
};
struct NativeAISelectBlocking {
    float elapsed, reselectTime, distance, probability;
    NativeAIPlayer* owner;
};
struct NativeAISelectAttack {
    float elapsed, reselectTime, distance, probability;
    NativeAIPlayer* owner;
};
struct NativeAIWaitForHuman {
    std::uint8_t expired, waiting, padding[2];
    float elapsed, speedLimit;
    std::uint8_t enabled, preserved0d[3];
    float worldDistance, maximumWaitTime, splineDistanceBegin, splineDistanceEnd;
    float splineDistanceMinimumSpeed, waitSpeedHigh, waitSpeedLow;
    float drainAdrenalineDistance, drainAdrenalineSpeed;
    NativeAIPlayer* owner;
};
struct NativeAIAdjustToHuman {
    std::uint8_t enabled, preserved01[3];
    float adrenalineGrowth, adrenalineGainDistance;
    std::int32_t maximumTricksLastPlace, deathMatchLastPlace;
    float torqueDistance, torqueAddition;
    std::int32_t mode;
    std::uint8_t boostActive, preserved21[3];
    float savedDrag;
    NativeAIPlayer* owner;
};
#pragma pack(push, 1)
struct NativeAISharedState { std::uint32_t words[3]; std::uint8_t flag; }; //00453944 allocation0xd
#pragma pack(pop)

namespace lrc::game {
const foundation::DataBlock& AIBehaviorChild(const foundation::DataBlock&, const char*);
void __fastcall ResetAIPathTracking(NativeAIPathTracking*, void*); //0044f104
void __fastcall ConstructAIPathTracking(NativeAIPathTracking*, void*, NativeAIPlayer*); //0044f170
void ConstructAIHandbrakeTurn(NativeAIHandbrakeTurn*); //0044f180
void DestroyAIHandbrakeTurn(NativeAIHandbrakeTurn*, std::uint32_t); //00450bdc/0044f20c
void __fastcall ResetAIHandbrakeSamples(NativeAIHandbrakeTurn*, void* unusedEDX=nullptr); //004502f0,ECX/RET0
void LoadAIHandbrakeTurn(NativeAIHandbrakeTurn*, NativeAIPlayer*, const foundation::DataBlock&); //004509d8
void LoadAIDriveBack(NativeAIDriveBack*, NativeAIPlayer*, const foundation::DataBlock&); //0045097c
void LoadAISelectBlocking(NativeAISelectBlocking*, NativeAIPlayer*, const foundation::DataBlock&); //00450924
void LoadAISelectAttack(NativeAISelectAttack*, NativeAIPlayer*, const foundation::DataBlock&); //004508cc
void LoadAIWaitForHuman(NativeAIWaitForHuman*, NativeAIPlayer*, const foundation::DataBlock&); //004505f8
void LoadAIAdjustToHuman(NativeAIAdjustToHuman*, NativeAIPlayer*, const foundation::DataBlock&, std::int32_t); //00450380
void __fastcall AdvanceAIBehaviorTimers(NativeAIPlayer*, void*, float); //004525f0
void __fastcall AdvanceAIHandbrakeTurn(NativeAIHandbrakeTurn*, void*, float); //0044f238
void __fastcall AdvanceAIDriveBack(NativeAIDriveBack*, void*, float); //0044fc48
void __fastcall AdvanceAISelectBlocking(NativeAISelectBlocking*, void*, float); //0044fd20
void __fastcall AdvanceAISelectAttack(NativeAISelectAttack*, void*, float); //0044fe38
void __fastcall AdvanceAIWaitForHuman(NativeAIWaitForHuman*, void*, float); //0044ff40
void __fastcall AdvanceAIAdjustToHuman(NativeAIAdjustToHuman*, void*, float); //004501b4
}

static_assert(sizeof(NativeAIPathTracking) == 0x34);
static_assert(sizeof(NativeAIHandbrakeTurn) == 0x9c);
static_assert(offsetof(NativeAIHandbrakeTurn, curvatureSamples) == 0x38);
static_assert(offsetof(NativeAIHandbrakeTurn, yawSamples) == 0x48);
static_assert(sizeof(NativeAIDriveBack) == 0x1c);
static_assert(sizeof(NativeAISelectBlocking) == 0x14);
static_assert(sizeof(NativeAISelectAttack) == 0x14);
static_assert(sizeof(NativeAIWaitForHuman) == 0x38);
static_assert(sizeof(NativeAIAdjustToHuman) == 0x2c);
static_assert(sizeof(NativeAISharedState) == 0xd);
