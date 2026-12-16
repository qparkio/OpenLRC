#pragma once

#include "GameVehicleSceneServices.h"
#include "GameGarageVisualServices.h"

struct NativeFactoryVisualSetup {
    NativeActorSceneInstance base; //0041e178 constructs the real0xa4 owner first
    NativeScoreTransform transform; //+a4,mutable root transform,ctor identity copy
};

namespace lrc::game {
NativeFactoryVisualSetup* ConstructFactoryVisualSetup(NativeFactoryVisualSetup*,
    NativeGarageVisualResource*); //0041e178
void InitializeVehicleProjectorRenderer(); //00420b64,actual startup writes
NativeActorSceneRenderOwner* VehicleProjectorRenderer(); //00420b5c→00930678
NativeActorReferenceObject* QueryFactoryVisualResource(NativeActorSceneInstance*); //0041bb58
}
static_assert(sizeof(NativeFactoryVisualSetup) == 0xd4);
static_assert(offsetof(NativeFactoryVisualSetup, transform) == 0xa4);
