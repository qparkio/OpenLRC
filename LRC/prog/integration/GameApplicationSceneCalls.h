#pragma once
#include "game/ScoreGameplayNative.h"
#include "GameAmbientVideoMaterials.h"
#include "GameDynamicActors.h"
#include "game/GameParticles.h"
#include "game/GameDemoPlayback.h"

namespace lrc::game {
// Game-owned endpoints consumed by the original main.cpp frame. Recovered
// implementations stay with their canonical owners; the explicitly requested
// missing-entry placeholders are isolated in GameApplicationSceneStubs.cpp.
void AdvanceGameSparkTrails(float); //00418c50
void PrepareGameSparkTrails(float); //00418d40
void DrawGameSparkTrails(); //00419364
void AdvanceGameExplosions(float); //00426a98
void PrepareGameExplosions(std::int32_t); //00426ad8
void DrawGameExplosionsOpaque(); //00426b20
void DrawGameExplosionsTransparent(); //00426bc4
void __stdcall AdvanceGameSceneResources(float); //0040442c,RET04
void __fastcall PrepareGameSceneResources(std::int32_t); //004058ec,ECXmilliseconds
void DrawGameSceneResourcesOpaque(); //00405984
void DrawGameSceneResourcesTransparent(); //00405a30
void __stdcall AdvanceGameCheckpointActors(float); //004071f8,RET04
void __fastcall PrepareGameCheckpointActors(std::int32_t); //00407350,ECXmilliseconds
void DrawGameCheckpointActorsOpaque(); //004073b4
void DrawGameCheckpointActorsTransparent(); //0040742c
void UpdateGameSceneTextures(); //0042a74c
void AdvanceGameSceneTextures(float); //0042a5b0
void DrawGameLighting2D(); //0042320c, projector.cpp LightGrid2D owner009306a0
void DrawGameSunFlares(); //0043953c
void DrawGameSceneProjectors(); //0043c6ac
void AdvanceGamePhysicalVehicle(NativeScoreVehicle*, float); //004780e8
void AdvanceGamePhysicalImpactEffects(NativeVehicleImpactEffects*, float); //00461f98
void ApplyGameReplayVehicleState(NativeScoreVehicle*); //004a44e8
void PrepareGamePhysicalVehicles(std::int32_t); //00476460
void DrawGamePhysicalVehiclesOpaque(); //00476914
void DrawGamePhysicalVehiclesTransparent(); //0047697c
void PrepareGamePhysicalWheelEffects(); //004cc910
void DrawGamePhysicalWheelEffects(); //004ccbdc
void __fastcall DrawGamePhysicalEnvironment(std::uint32_t); //004aaf94, ECX=0
void DrawGamePhysicalDebugGeometry(); //0049ce60
void* ActiveGameSceneContext(); //0049d140, same native scene owner
NativeScoreVector* __fastcall ReplayVehicleVelocity(NativeScoreVector*, NativeScoreVehicle*); //0050d2bc
}
