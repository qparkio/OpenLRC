#pragma once
#include "GameAIPlayer.h"
#include "recovery/foundation_datablock.h"

struct NativeAIStateStackMethods {
    void (__thiscall* destroy)(NativeAIStateStack*, std::uint32_t);
    const char* (__thiscall* name)(NativeAIStateStack*);
    void (__thiscall* load)(NativeAIStateStack*, const lrc::foundation::DataBlock*);
    void (__thiscall* advance)(NativeAIStateStack*, float);
    void (__thiscall* activate)(NativeAIStateStack*);
    void (__thiscall* deactivate)(NativeAIStateStack*);
    float (__thiscall* priority)(NativeAIStateStack*); //+18, liveST0
    std::uint32_t (__thiscall* emptyResult)(NativeAIStateStack*);
};
struct NativeAIStateStack { //common0x20, constructors in00445044 etc
    const NativeAIStateStackMethods* methods;
    NativeAIPlayer* owner;
    using Handler = void (__thiscall*)(NativeAIStateStack*, std::uint32_t, std::uint32_t, std::uint32_t);
    Handler onEvent;
    ScoreNativeTable<NativeAIStateStack*> children;
    NativeAIStateStack* activeChild;
};
struct NativeAIBlockingState { NativeAIStateStack base; float maximumLateralVelocity; };
struct NativeAIDriftState { NativeAIStateStack base; float minimumSpeedSquared; };
struct NativeAINormalDriveState {
    NativeAIStateStack base;
    std::uint8_t accelerating, padding[3];
    float turboDelay, sportAccelerationDistance, turboUseInterval;
};
struct NativeAIAirAdjustState { NativeAIStateStack base; float elapsed; float minimumGroundRotationVelocity; };
struct NativeAITurboAlignState { NativeAIStateStack base; std::uint8_t active, padding[3]; float sideSpeed, lookupDistance; };
struct NativeAITwoWheelState {
    NativeAIStateStack base;
    std::uint32_t side;
    std::uint8_t reserved, padding[3];
};
struct NativeAIDMRootState { NativeAIStateStack base; float timeAway, maximumFarFromHumanTime; };
struct NativeAIDMSeekState { NativeAIStateStack base; float reselectIn, reverseLock, selectionRate; };
struct NativeAIDMEvadeState {
    NativeAIStateStack base;
    float activeTime, remaining;
    std::uint8_t jumping, padding[3];
};
struct NativeAIDMGatherState { NativeAIStateStack base; std::uint8_t active, reverse, padding[2]; float neededDistance; };
struct NativeAIDMAttackRootState { NativeAIStateStack base; float attackDistance; };
struct NativeAIDMPushState { NativeAIStateStack base; float pushTime, releaseTime, accumulatedFallSpeed, strength, elapsed; };
struct NativeAIDMAdrAttackState { NativeAIStateStack base; float attackDistance, usageTimeout; std::uint32_t word28; };
struct NativeAIDMAdrShockState { NativeAIStateStack base; float usageTimeout; };
struct NativeAINoHurryState { NativeAIStateStack base; float resetDelay, bumpedResetWorldImpulse, minimumVelocityBeforeReset, resetInterval; };
struct NativeAIRoadMarkupCache;
struct NativeAIJumpMarkupCache;
namespace lrc::game {
// These are borrowed cells. Physics globals, device-name pointers and the
// road markup owner must be the canonical storage used by their other callers.
struct NativeAIStrategyState {
    std::uint32_t& roadMarkupControl; //00930f20,ctor stores0
    std::uint32_t& roadMarkupDisplay; //00930f24,ctor stores1
    NativeAIRoadMarkupCache& roadMarkup; //00930f28,three native Tabs
    NativeAIJumpMarkupCache& jumpMarkup; //00930f58,header+Tab
    float& brakeLookupStart; //00930dec
    float& brakeLookupEnd; //00930df0
    float& brakeMaximumSpeed; //0092a6c0,float,not a Boolean byte
    float& nativeCell9315e0;
    float& nativeCell9315e4;
    float& nativeCell931600;
    float& nativeCell93166c;
    float& nativeCell9316bc;
    float& nativeCell9316c8;
    const char*& twoWheel; //008fc300
    const char*& brakedOverturn; //008fc308
    const char*& flyRotate; //008fc30c
    const char*& turbo; //008fc310
    const char*& airAutoAdjust; //008fc318
    const char*& attack1; //008fc31c
    const char*& attack2; //008fc320
    const char*& shockWave; //008fc324
};
class GameAIStrategyServices {
public:
    explicit GameAIStrategyServices(NativeAIStrategyState) noexcept;
    ~GameAIStrategyServices();
    void Activate();
    void Deactivate() noexcept;
    static GameAIStrategyServices& Required();
    NativeAIStrategyState state;
};
void BuildAIPlayerStateStack(NativeAIPlayer*); //00452afc,all observed race-mode roots
}
static_assert(sizeof(NativeAIStateStackMethods) == 0x20);
static_assert(sizeof(NativeAIStateStack) == 0x20);
static_assert(sizeof(NativeAITwoWheelState) == 0x28 && sizeof(NativeAIDMEvadeState) == 0x2c);
static_assert(sizeof(NativeAIBlockingState) == 0x24);
static_assert(sizeof(NativeAINormalDriveState) == 0x30);
static_assert(sizeof(NativeAIDMPushState) == 0x34);
static_assert(sizeof(NativeAINoHurryState) == 0x30);
