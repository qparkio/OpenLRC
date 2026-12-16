#pragma once

#include "GameActorEngine.h"

struct NativeActorAlignController {
    NativeActorPostBlendNode node;
    NativeScoreString target; //+14
    NativeScoreString source; //+24
    NativeScoreTransform offset; //+34
    std::int32_t inlineParameter; //+64, type5, 8 bytes
};
struct NativeActorRotateController {
    NativeActorPostBlendNode node;
    ScoreNativeTable<NativeScoreString> targets; //+14
    float multiplier; //+24
    float addition; //+28
    std::int32_t inlineParameter; //+2c, ctor=-1; factory allocates count*4
    std::int32_t angleParameter; //+30, type1
    std::int32_t courseParameter; //+34, type1
    float courseAddition; //+38
};

namespace lrc::game {
std::int32_t RegisterNativeActorPostBlend(NativeActorAnimationGraph&, NativeActorPostBlendNode*); //005aa4f8
void RemoveNativeActorPostBlend(NativeActorAnimationGraph&, std::int32_t, NativeActorPostBlendNode*); //005aa708
NativeActorAlignController* ConstructNativeActorAlign(NativeActorAlignController*, NativeActorAnimationGraph&,
                                                     const char*); //005bd810
NativeActorRotateController* ConstructNativeActorRotate(NativeActorRotateController*, NativeActorAnimationGraph&,
                                                       const char*, const char*); //005c0260
void CreateNativeActorAlign(NativeActorAnimationGraph&, const foundation::DataBlock&); //005bccd0
void CreateNativeActorRotate(NativeActorAnimationGraph&, const foundation::DataBlock&); //005bfb90
std::int32_t FindActorGeometryIndex(NativeActorGeometryTree&, const char*); //00703804
void __fastcall CalculateActorGeometryThrough(NativeActorGeometryTree*, void*, std::int32_t); //00703afc
void InvalidateActorGeometryAfter(NativeActorGeometryTree&, std::int32_t); //00703e80
}

static_assert(sizeof(NativeActorPostBlendNodeMethods) == 0x50);
static_assert(offsetof(NativeActorPostBlendNodeMethods, bindTree) == 0x48);
static_assert(offsetof(NativeActorPostBlendNodeMethods, apply) == 0x4c);
static_assert(sizeof(NativeActorPostBlendNode) == 0x14);
static_assert(offsetof(NativeActorPostBlendNode, weightSlot) == 0x10);
static_assert(sizeof(NativeActorAlignController) == 0x68);
static_assert(offsetof(NativeActorAlignController, offset) == 0x34);
static_assert(offsetof(NativeActorAlignController, inlineParameter) == 0x64);
static_assert(sizeof(NativeActorRotateController) == 0x3c);
static_assert(offsetof(NativeActorRotateController, inlineParameter) == 0x2c);
