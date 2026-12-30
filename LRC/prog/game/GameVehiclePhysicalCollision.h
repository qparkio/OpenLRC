#pragma once
#include "GameVehiclePhysicalStorage.h"
#include "ScoreReplayServices.h"

namespace lrc::game {
void __fastcall TransformPhysicalSegment(NativeReplaySegment* segment, void*,
        const NativeScoreTransform* transform, std::uint32_t mask);
int __fastcall PhysicalBoundsIntersect(const NativeScoreBoundingBox* a, void*,
        const NativeScoreBoundingBox* b);
int __fastcall ContactSegmentGround(const NativeReplaySegment* segment, void*,
        NativeScoreVector* onElement, NativeScoreVector* onTriangle, NativeScoreVector* normal,
        NativePhysicalObjectStorage* body, int* groundMaterial, int* ownMaterial,
        std::uint32_t* part);
int __fastcall ContactSegments(const NativeReplaySegment* a, void*,
        const NativeReplaySegment* b, NativeScoreVehicle* vehicleA,
        NativeScoreVector* onA, NativeScoreVector* onB, NativeScoreVector* normal,
        NativeScoreVehicle* vehicleB, NativePhysicalSegmentMaterial** partA,
        NativePhysicalSegmentMaterial** partB);
void __cdecl BeginPhysicalCollisionPass();
void __fastcall MarkPhysicalCollisionVisit(NativePhysicalObjectStorage* body);
void __fastcall PreparePhysicalCollision(NativeScoreVehicle* vehicle);
void __fastcall ErasePhysicalVehicle(ScoreNativeTable<NativeScoreVehicle*>* vehicles, void*, int index);
void __fastcall AppendPhysicalVehicle(ScoreNativeTable<NativeScoreVehicle*>* vehicles, void*,
        NativeScoreVehicle* vehicle);
ScoreNativeTable<NativeScoreVehicle*>* __fastcall FindPhysicalCollisionCell(NativeScoreAllocator**, void*,
        int x, int y, int z);
}
