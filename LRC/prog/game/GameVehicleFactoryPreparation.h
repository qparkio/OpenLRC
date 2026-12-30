#pragma once

#include "GameVehicleFactory.h"
#include "ScoreReplayServices.h"

namespace lrc::game {

struct NativeGameSectorNode;
int __fastcall AddPhysicalScenePart(NativePhysicalObjectStorage*, void*,
    const NativeGameSectorNode*); //004881f0

NativeScoreTransform RelativePhysicalTransform(const NativeScoreTransform& parent,
    const NativeScoreTransform& world, bool configuredPart = false);
NativeReplaySegment* ConstructPhysicalSegment(NativeReplaySegment*); //0046eeec
NativeReplaySegment* AddPhysicalBodyPart(NativePhysicalObjectStorage&,
    const NativeScoreTransform&, const NativeScoreString&);
NativeReplaySegment* AddPhysicalFactoryPart(NativePhysicalFactoryCar*,
    const NativeScoreTransform*, const NativeScoreString*); //00563a40
NativeDriverTransformOwner* CreatePhysicalFactoryHelper(NativePhysicalFactoryCar*,
    const foundation::DataBlock&); //0055e77c,owns one entry in helper Tab+48c

void __fastcall SetPhysicalBodyData(NativeScoreVehicle*, void*, std::int32_t,
    float, const NativeScoreVector*); //0055edcc,RET0c
NativePhysicalBodyConstraint* __fastcall SortPhysicalBodyConstraint(
    NativePhysicalBodyConstraint*, void*, std::int32_t, std::int32_t); //00561898,RET08
std::int32_t __fastcall InsertPhysicalBodyConstraint(
    ScoreNativeTable<NativePhysicalBodyConstraint>*, void*,
    const NativePhysicalBodyConstraint*); //005618b8,RET04
void __fastcall InitializePhysicalSegment(NativeReplaySegment*, void*,
    const NativeReplayBody*); //004710bc,RET04
void CalculatePhysicalConstraintLengths(const NativePhysicalObjectStorage&);
void CalculatePhysicalConstraintLengths(NativePhysicalFactoryCar*); //005600bd..0056012d
void __fastcall BindPhysicalIndicator(NativeVehicleParameterBinding*, void*, const char*,
    NativeActorSceneInstance*, const foundation::DataBlock*); //00471000,RET0c
void ConfigurePhysicalIndicators(NativePhysicalFactoryCar*, NativeActorSceneInstance*,
    const foundation::DataBlock&); //005663b8,23bindings and actual shared LCG

}
