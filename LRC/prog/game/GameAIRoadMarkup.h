#pragma once
#include "ScoreGameplayNative.h"
#include "recovery/foundation_ini.h"

struct NativeAIRoadMarkupSection {
    std::int32_t road;
    float begin, end;
};
struct NativeAIRoadMarkupCache { //00930f28,0045b26c
    ScoreNativeTable<NativeAIRoadMarkupSection> groundGapSections; //+00,jump-height filter
    ScoreNativeTable<NativeAIRoadMarkupSection> straightSections; //+10,straight curvature
    ScoreNativeTable<NativeAIRoadMarkupSection> handbrakeSections; //+20,handbrake curvature
};
struct NativeAIJumpMarkupRecord { //00446398/0045c310, index*19*8
    NativeScoreVector first, second, direction; //+00/+0c/+18
    NativeScoreVector firstCopy, secondCopy, displacement; //+24/+30/+3c
    NativeScoreVector normalizedDisplacement, inverseLengthDisplacement; //+48/+54
    float radius, radiusSquared, length, lengthSquared; //+60/+64/+68/+6c
    float firstPlane, secondPlane, firstPlaneCopy, secondPlaneCopy; //+70..7c
    NativeScoreVector minimum, maximum; //+80/+8c
};
struct NativeAIJumpMarkupCache { //00930f58,0045ca2c
    float parameter;
    ScoreNativeTable<NativeAIJumpMarkupRecord> sections;
};
namespace lrc::game {
void BuildAIRoadMarkup(); //0045b26c,source producer
void LoadAIJumpMarkup(lrc::foundation::IniReader&); //0045d088→0045ca4c
void __fastcall DrawRoadSections(const NativeAIRoadMarkupCache*);
void __fastcall DrawJumpSections(const NativeAIJumpMarkupCache*);
void DrawAIRoadMarkup(); //0045bf38
void DrawAIJumpMarkup(); //0045c310
void InitializeAIBehaviorRoadCaches(); //0045c824
void DestroyAIBehaviorRoadCaches(); //0045c9cc then0045c924,CRT order
void ClearAIRoadMarkup(); //0045bee0
void ClearAIJumpMarkup(); //0045ca2c
void ClearAIBehaviorRoadCaches(); //00450e48
}
static_assert(sizeof(NativeAIRoadMarkupSection) == 0x0c);
static_assert(sizeof(NativeAIRoadMarkupCache) == 0x30);
static_assert(sizeof(NativeAIJumpMarkupRecord) == 0x98);
static_assert(offsetof(NativeAIJumpMarkupRecord, radius) == 0x60);
static_assert(offsetof(NativeAIJumpMarkupRecord, minimum) == 0x80);
static_assert(sizeof(NativeAIJumpMarkupCache) == 0x14);
