#pragma once
#include "GameActorEngine.h"
#include "anim_v20/AnimPose.h"

// evaluate receives the first slot of a contiguous array, one per leaf.
struct NativeActorBlendContext { float weight; };
static_assert(sizeof(NativeActorBlendContext) == sizeof(float));
using NativeActorBlendVectorRecord = dagor::animation::AnimationVectorAccumulator;
using NativeActorBlendQuaternionRecord = dagor::animation::AnimationQuaternionAccumulator;
//Observed borrowed graph+0c prefix. Actual ownership remains in graph ctor/dtor;
//this view neither wraps an STL class nor makes a second set of native globals.
struct NativeActorBlendOwner {
    ScoreNativeTable<NativeActorReferenceObject*> leaves; //+00
    ScoreNativeTable<NativeActorGraphBuffer> records; //+10
    NativeActorBlendContext* weights; //+20
    std::int32_t weightCount; //+24, number of float words
    NativeScoreVector linearVelocity; // +28
    NativeScoreVector angularVelocity; // +34
    NativeActorBlendVectorRecord* positions; //+40
    NativeActorBlendVectorRecord* scales; //+44
    NativeActorBlendQuaternionRecord* rotations; //+48
    lrc::foundation::NameMap32 names; //+4c, count+5c
    ScoreNativeTable<std::uint8_t> nodeFlags; //+68, native one-byte allocation/count
    ScoreNativeTable<NativeActorPostBlendNode*> postBlends; //+78
    float* postBlendWeights; //+88
    std::int32_t postBlendWeightCount; //+8c
    std::uint8_t ready; //+90
    std::uint8_t padding[3];
};

namespace lrc::game {
NativeActorBlendOwner& ActorBlendOwner(NativeActorAnimationGraph&); //graph+0c, explicit native view
void PrepareNativeActorBlend(NativeActorBlendOwner&); //005a9c94, lazy real buffers/name mapping
void __fastcall EvaluateNativeActorBlend(NativeActorBlendOwner*, void* unusedEdx,
    NativeActorAnimationState*, NativeActorAnimationNode*); //005aa830 RET8
std::uint32_t __fastcall WriteNativeActorBlendMatrix(NativeActorBlendOwner*, void* unusedEdx,
    std::int32_t nodeIndex, NativeScoreTransform*); //005ad3f8 RET8
void __fastcall ApplyNativeActorPostBlends(NativeActorBlendOwner*, void* unusedEdx,
    NativeActorAnimationState*, NativeActorGeometryTree*); //005ad38c RET8
void __fastcall EvaluateNativeActorOriginVelocity(NativeActorBlendOwner*, void* unusedEdx,
    NativeActorAnimationState*, NativeActorAnimationNode*, std::uint8_t); //005acca0 RET0c
}

static_assert(sizeof(NativeActorBlendVectorRecord) == 0x78);
static_assert(offsetof(NativeActorBlendVectorRecord, count) == 0x74);
static_assert(sizeof(NativeActorBlendQuaternionRecord) == 0x94);
static_assert(sizeof(NativeActorBlendOwner) == 0x94);
static_assert(offsetof(NativeActorBlendOwner, positions) == 0x40);
static_assert(offsetof(NativeActorBlendOwner, names) == 0x4c);
static_assert(offsetof(NativeActorBlendOwner, postBlendWeights) == 0x88);
static_assert(offsetof(NativeActorAnimationGraph, contextNames)-0x0c == offsetof(NativeActorBlendOwner, names));
