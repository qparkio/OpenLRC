#pragma once

#include "GameActorResources.h"

struct NativeActorAnimationLeafMethods {
    NativeActorAnimationNodeMethods node; //+00..43
    const char* (__thiscall* leafKind)(NativeActorReferenceObject*); //+44,005a49f4 literal name, not resource getter
    double (__thiscall* currentPhase)(NativeActorReferenceObject*); //+48, consumed before rounding to float
};
struct NativeActorLeafTag { std::int32_t first, last, tag; };
struct NativeActorBlendLeaf {
    NativeActorAnimationNode node; //+00
    NativeActorAnimationResource* resource; //+0c, owned
    NativeActorAnimationGraph* graph; //+10, borrowed
    float playbackRate; //+14,005a87e4 stores same x87 result as timed.rate
    std::int32_t currentTick; //+18
    std::int32_t weightSlot; //+1c, registered context owner
    std::int32_t timeScaleParameter; //+20, default-1
    std::uint8_t disableOriginVelocity; //+24
    std::uint8_t additive; //+25
    std::uint8_t preserved26[2];
    NativeScoreVector addedMovement; //+28
    ScoreNativeTable<NativeActorLeafTag> tags; //+34
};
struct NativeActorTimedLeaf {
    NativeActorBlendLeaf leaf; //+00..43
    std::int32_t parameter; //+44, type3
    std::int32_t firstTick; //+48
    std::int32_t tickSpan; //+4c, signed inclusive span
    float rate; //+50
    float seconds; //+54
    float synchronizationTime; //+58
    std::uint8_t endNotification; //+5c
    std::uint8_t rewindOnResume; //+5d
    std::uint8_t preserved5e[2];
};
struct NativeActorParametricLeaf {
    NativeActorBlendLeaf leaf;
    std::int32_t parameter; //+44, type1
    std::int32_t firstTick; //+48
    std::int32_t tickSpan; //+4c
    float parameterStart; //+50
    float parameterSpan; //+54
    float multiplier; //+58
    float offset; //+5c
    std::uint8_t looping; //+60
    std::uint8_t preserved61[3];
};

namespace lrc::game {

using NativeActorSortCompare = std::int32_t (__cdecl*)(const void*, const void*);
void SortNativeActorRecords(void*, std::uint32_t count, std::uint32_t stride,
                           NativeActorSortCompare); //007c0210, original CRT partitions

std::int32_t RegisterNativeActorLeafContext(NativeActorAnimationGraph&, NativeActorBlendLeaf*); //005aa230
void RemoveNativeActorLeafContext(NativeActorAnimationGraph&, std::int32_t, NativeActorBlendLeaf*); //005aa3d4
void ClearNativeActorLeafResource(NativeActorBlendLeaf&); //005a478c
void DestroyNativeActorBlendLeaf(NativeActorBlendLeaf*, std::uint32_t); //005a46b8 +deleting wrappers
NativeActorTimedLeaf* ConstructNativeActorContinuousLeaf(NativeActorTimedLeaf*,
    NativeActorAnimationGraph&, NativeActorAnimationResource*, const char*); //005a88f8
NativeActorTimedLeaf* ConstructNativeActorSingleLeaf(NativeActorTimedLeaf*,
    NativeActorAnimationGraph&, NativeActorAnimationResource*, const char*); //005a88d0
NativeActorBlendLeaf* ConstructNativeActorStillLeaf(NativeActorBlendLeaf*,
    NativeActorAnimationGraph&, NativeActorAnimationResource*, std::int32_t); //005a8cd4/8cf8
NativeActorParametricLeaf* ConstructNativeActorParametricLeaf(NativeActorParametricLeaf*,
    NativeActorAnimationGraph&, NativeActorAnimationResource*, const char*); //005a8e00
void SetNativeActorLeafTags(NativeActorBlendLeaf&, const foundation::DataBlock*); //005a4ddc
void ConfigureNativeActorTimedLeaf(NativeActorTimedLeaf&, const foundation::DataBlock&); //005b4378
void ConfigureNativeActorLeafMovement(NativeActorBlendLeaf&, const foundation::DataBlock&); //005b3c40
void SetNativeActorTimedLeafRange(NativeActorTimedLeaf&, std::int32_t, std::int32_t, float); //005a87e4
void SetNativeActorTimedLeafRange(NativeActorTimedLeaf&, const char*, const char*, float); //005a87a4
void SetNativeActorTimedLeafSync(NativeActorTimedLeaf&, const char*); //005a8860
void SetNativeActorParametricLeafRange(NativeActorParametricLeaf&, std::int32_t, std::int32_t,
    float, float); //005a9178
void SetNativeActorParametricLeafRange(NativeActorParametricLeaf&, const char*, const char*,
    float, float); //005a9134
void CreateNativeActorContinuousLeaf(NativeActorAnimationGraph&, const foundation::DataBlock&, NativeActorAnimationResource*); //005b4dc4
void CreateNativeActorSingleLeaf(NativeActorAnimationGraph&, const foundation::DataBlock&, NativeActorAnimationResource*); //005b3e3c
void CreateNativeActorStillLeaf(NativeActorAnimationGraph&, const foundation::DataBlock&, NativeActorAnimationResource*); //005b3d24
void CreateNativeActorParametricLeaf(NativeActorAnimationGraph&, const foundation::DataBlock&, NativeActorAnimationResource*); //005b3240

}

static_assert(sizeof(NativeActorAnimationLeafMethods) == 0x4c);
static_assert(offsetof(NativeActorAnimationLeafMethods, currentPhase) == 0x48);
static_assert(sizeof(NativeActorLeafTag) == 0x0c);
static_assert(sizeof(NativeActorBlendLeaf) == 0x44);
static_assert(offsetof(NativeActorBlendLeaf, currentTick) == 0x18);
static_assert(sizeof(NativeActorTimedLeaf) == 0x60);
static_assert(offsetof(NativeActorTimedLeaf, parameter) == 0x44);
static_assert(sizeof(NativeActorParametricLeaf) == 0x64);
