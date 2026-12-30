#pragma once
#include "GameVehiclePhysicalStorage.h"
#include "ScoreReplayServices.h"

namespace lrc::game {
NativeScoreTransform PhysicalSegmentFrame(const NativePhysicalObjectStorage&, NativeReplaySegment&);
void IncludePhysicalSegment(NativeScoreBoundingBox& bounds, const NativeReplaySegment& segment,
                            const NativeScoreTransform& frame);
void __fastcall WritePhysicalTransform(NativePhysicalObjectStorage* obj, void*, NativeScoreTransform* result);
void __fastcall RefreshPhysicalPose(NativePhysicalObjectStorage* obj);
void __fastcall ApplyPhysicalTransform(NativePhysicalObjectStorage* obj, void*, const NativeScoreTransform* transform);
void __fastcall SolvePhysicalConstraints(NativePhysicalObjectStorage* obj);
void __fastcall PreparePhysicalSegments(NativePhysicalObjectStorage* obj);
void __fastcall PreparePhysicalWheels(NativePhysicalVehicleStorage* car);
void __fastcall PredictPhysicalMotion(NativePhysicalObjectStorage* obj);
}
