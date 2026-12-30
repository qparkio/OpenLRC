#pragma once
#include "GameVehiclePhysicalStorage.h"

struct NativeActorSceneResource;

namespace lrc::game {
struct NativePhysicalSegmentMaterial;
struct NativePhysicalSegmentElement;
void AppendPhysicalPointIndex(NativeReplaySegment&, int index);
void AssignPhysicalCapsule(NativePhysicalObjectStorage&, NativeReplaySegment&,
    const NativePhysicalSegmentElement&, const char* name, NativePhysicalSegmentMaterial);
void __fastcall LinkPhysicalPoints(NativePhysicalObjectStorage* object, void*, NativeGameSectorNode* node, int mode);
void __fastcall LoadPhysicalObject(NativePhysicalObjectStorage* self, void*, NativeGameSectorNode* root,
        NativeActorSceneResource* resource, void* ini, const char* section);
void __fastcall LoadPhysicalNode(NativePhysicalObjectStorage* object, void*, NativeGameSectorNode* node,
        std::uint8_t consume);
}
